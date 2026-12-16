#include "climate.h"

#include "config.h"

#ifdef TOUCH_SDA  // nur Boards mit herausgefuehrtem I2C-Bus (1.9er)
#include <Wire.h>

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
float temp = 0, hum = 0;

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
  addr = present(0x44) ? 0x44 : present(0x45) ? 0x45 : 0;
  fails = 0;
  waiting = false;
  valid = false;
  if (addr) Serial.printf("SHT31 gefunden (0x%02X)\n", addr);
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
  temp = -45.0f + 175.0f * rawT / 65535.0f + CLIMATE_TEMP_OFFSET_C;
  hum = constrain(100.0f * rawH / 65535.0f, 0.0f, 100.0f);
  return true;
}
}  // namespace

void begin() {
  probe();
  lastAt = millis();
}

void loop() {
  uint32_t now = millis();
  if (!addr) {
    if (now - lastAt >= PROBE_EVERY_MS) {
      lastAt = now;
      probe();
    }
    return;
  }
  if (waiting) {
    if (now - lastAt < CONVERT_MS) return;
    if (readResult()) {
      fails = 0;
      valid = true;
    }
    else fail();
    waiting = false;
    return;
  }
  if (now - lastAt >= MEASURE_EVERY_MS) {
    lastAt = now;
    if (command(0x2400)) waiting = true;  // Einzelmessung, hohe Wiederholbarkeit, ohne Clock Stretching
    else fail();
  }
}

bool available() { return addr != 0 && valid; }
float tempC() { return temp; }
float humidity() { return hum; }
}  // namespace climate

#else  // altes Board ohne I2C-Bus

namespace climate {
void begin() {}
void loop() {}
bool available() { return false; }
float tempC() { return 0; }
float humidity() { return 0; }
}  // namespace climate

#endif
