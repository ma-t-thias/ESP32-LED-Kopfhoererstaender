#include "climate.h"

#include "config.h"

#ifdef CLIMATE_ADDR1  // nur Boards mit I2C-Bus an der Stiftleiste (1.9er)
#include <Wire.h>
#include <math.h>

namespace climate {
namespace {
constexpr uint32_t MEASURE_EVERY_MS = 5000;  // Messung alle 5 s, Temperatur und Feuchte aendern sich langsam
constexpr uint32_t PROBE_EVERY_MS = 30000;   // ohne Sensor alle 30 s nachsehen
constexpr uint32_t CONVERT_MS = 20;          // Messzeit "hohe Wiederholbarkeit" max. 15,5 ms
constexpr uint8_t MAX_FAILS = 3;             // so viele Fehler in Folge, dann gilt der Sensor als weg

uint8_t addr = 0;     // 0 = kein Sensor
bool waiting = false;  // Messung laeuft, Ergebnis abholen
uint32_t lastAt = 0;
uint8_t fails = 0;
bool valid = false;  // mindestens eine gueltige Messung seit dem Erkennen
float rawTemp = 0, rawHum = 0;  // Messwerte ohne Abgleich
float offset = 0;               // Abgleich in Grad

uint8_t crc8(const uint8_t *d, uint8_t n) {  // Polynom 0x31, Startwert 0xFF (Datenblatt SHT3x)
  uint8_t c = 0xFF;
  for (uint8_t i = 0; i < n; i++) {
    c ^= d[i];
    for (uint8_t b = 0; b < 8; b++) c = (c & 0x80) ? (c << 1) ^ 0x31 : c << 1;
  }
  return c;
}

bool present(uint8_t a) {
  Wire.beginTransmission(a);
  return Wire.endTransmission() == 0;
}

bool command(uint16_t cmd) {
  Wire.beginTransmission(addr);
  Wire.write(cmd >> 8);
  Wire.write(cmd & 0xFF);
  return Wire.endTransmission() == 0;
}

void probe() {
  addr = present(CLIMATE_ADDR1) ? CLIMATE_ADDR1 : present(CLIMATE_ADDR2) ? CLIMATE_ADDR2 : 0;
  fails = 0;
  waiting = false;
  valid = false;
  lastAt = millis();
  if (!addr) return;
  lastAt -= MEASURE_EVERY_MS;  // gleich im naechsten loop() messen
  Serial.printf("SHT31 gefunden (0x%02X)\n", addr);
}

void fail() {
  waiting = false;
  if (++fails >= MAX_FAILS) {
    addr = 0;
    valid = false;
    Serial.println("SHT31 antwortet nicht mehr");
  }
}

bool readResult() {
  uint8_t b[6];
  if (Wire.requestFrom((int)addr, 6) != 6) return false;
  for (uint8_t i = 0; i < 6; i++) b[i] = Wire.read();
  if (crc8(b, 2) != b[2] || crc8(b + 3, 2) != b[5]) return false;
  uint16_t rawT = (b[0] << 8) | b[1], rawH = (b[3] << 8) | b[4];
  rawTemp = -45.0f + 175.0f * rawT / 65535.0f;
  rawHum = 100.0f * rawH / 65535.0f;
  return true;
}

// Saettigungsdampfdruck nach Magnus (nur das Verhaeltnis zaehlt, daher ohne Vorfaktor)
float satPressure(float t) { return expf(17.62f * t / (243.12f + t)); }
float corrected(float hum, float temp) {
  return constrain(hum * satPressure(temp) / satPressure(temp + offset), 0.0f, 100.0f);
}

// Verlauf: Ringpuffer mit Mittelwerten. Gespeichert wird ohne Abgleich, damit er auch fuer alte Werte gilt.
struct Sample {
  int16_t t;   // Hundertstelgrad, GAP = kein Messwert in diesem Abschnitt
  uint16_t h;  // Zehntelprozent
};
constexpr int16_t GAP = INT16_MIN;
Sample hourBuf[60], dayBuf[288];
struct Track {
  Sample *buf;
  uint16_t cap, step;  // Plaetze, Sekunden je Wert
  uint16_t head = 0, count = 0, n = 0;
  int32_t sumT = 0, sumH = 0;
  uint32_t since = 0;  // Beginn des laufenden Abschnitts
  Track(Sample *b, uint16_t c, uint16_t s) : buf(b), cap(c), step(s) {}
};
Track tracks[] = {{hourBuf, 60, 60}, {dayBuf, 288, 300}};
bool recording = false;  // ab dem ersten Messwert, damit ohne Sensor nichts laeuft
uint16_t version = 0;

void record() {
  if (!recording) {
    recording = true;
    for (Track &k : tracks) k.since = millis();
  }
  for (Track &k : tracks) {
    k.sumT += lroundf(rawTemp * 100);
    k.sumH += lroundf(rawHum * 10);
    k.n++;
  }
}

// Abgelaufene Abschnitte ablegen; auch mehrere auf einmal, z. B. nach dem Selbsttest
void store(uint32_t now) {
  if (!recording) return;
  for (Track &k : tracks) {
    while (now - k.since >= k.step * 1000UL) {
      k.buf[k.head] = k.n ? Sample{(int16_t)(k.sumT / k.n), (uint16_t)(k.sumH / k.n)} : Sample{GAP, 0};
      k.head = (k.head + 1) % k.cap;
      if (k.count < k.cap) k.count++;
      k.sumT = k.sumH = k.n = 0;
      k.since += k.step * 1000UL;
      version++;
    }
  }
}
}  // namespace

void begin() { probe(); }

void loop() {
  uint32_t now = millis();
  store(now);
  if (!addr) {
    if (now - lastAt >= PROBE_EVERY_MS) probe();
    return;
  }
  if (waiting) {
    if (now - lastAt < CONVERT_MS) return;
    if (readResult()) {
      fails = 0;
      valid = true;
      waiting = false;
      record();
    } else {
      fail();
    }
    return;
  }
  if (now - lastAt >= MEASURE_EVERY_MS) {
    lastAt = now;
    if (command(0x2400)) waiting = true;  // Einzelmessung, hohe Wiederholbarkeit, ohne Clock Stretching
    else fail();
  }
}

bool available() { return addr != 0 && valid; }
void setOffset(int8_t tenths) {
  offset = tenths / 10.0f;
  version++;
}
float tempC() { return rawTemp + offset; }
// Warme Luft am Sensor hat eine kleinere relative Feuchte als die Raumluft: beim Abgleich mit umrechnen
float humidity() { return corrected(rawHum, rawTemp); }

uint16_t historyMax(Range r) { return tracks[r].cap; }
uint16_t historyCount(Range r) { return tracks[r].count; }
uint16_t historyStep(Range r) { return tracks[r].step; }
uint32_t historyAge(Range r) { return recording ? (millis() - tracks[r].since) / 1000 : 0; }
bool historyAt(Range r, uint16_t ago, float &temp, float &hum) {
  const Track &k = tracks[r];
  if (ago >= k.count) return false;
  const Sample &s = k.buf[(k.head + k.cap - 1 - ago) % k.cap];
  if (s.t == GAP) return false;
  float t = s.t / 100.0f;
  temp = t + offset;
  hum = corrected(s.h / 10.0f, t);
  return true;
}
uint16_t historyVersion() { return version; }
}  // namespace climate

#else  // altes Board ohne I2C-Bus

namespace climate {
void begin() {}
void loop() {}
bool available() { return false; }
void setOffset(int8_t) {}
uint16_t historyMax(Range) { return 0; }
uint16_t historyCount(Range) { return 0; }
uint16_t historyStep(Range) { return 0; }
uint32_t historyAge(Range) { return 0; }
bool historyAt(Range, uint16_t, float &, float &) { return false; }
uint16_t historyVersion() { return 0; }
float tempC() { return 0; }
float humidity() { return 0; }
}  // namespace climate

#endif
