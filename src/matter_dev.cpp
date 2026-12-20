#include "matter_dev.h"

// Matter belegt rund 600 KB Flash. Auf dem 8-MB-Board (env:esp32-c6-lcd) immer dabei,
// auf dem alten 4-MB-Board (env:esp32-c6-lcd-13) nicht.
#ifdef WITH_MATTER
#include <Matter.h>
#include <app/InteractionModelEngine.h>
#include <app/reporting/reporting.h>

#include "climate.h"

namespace matterdev {

bool available() { return true; }

namespace {
MatterEnhancedColorLight light;
// Nur angemeldet, wenn der Klimasensor beim Start von Matter da ist (Endpunkte gehen nur vorher)
MatterTemperatureSensor tempSensor;
MatterHumiditySensor humSensor;
bool hasClimate = false;
bool isStarted = false;

// Matter ruft die Rueckmeldungen in seiner eigenen Task auf. Dort nur merken,
// uebernommen wird in loop() im Hauptprogramm.
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
struct Pending {
  bool on = false, hasOn = false;
  uint8_t bri = 0; bool hasBri = false;
  CRGB color; bool hasColor = false;
  uint8_t hue = 0, sat = 0; bool fromHue = false;  // Farbe kam als Farbton/Saettigung
} pending;

// Melden wir selbst Werte an Matter, kommen sie sofort in unserer eigenen Task als Rueckmeldung zurueck;
// die sollen nichts ausloesen. Befehle aus der Home-App kommen in der Matter-Task und gehen so nie verloren.
volatile bool starting = false;  // Matter stellt beim Start seine gespeicherten Werte ein
TaskHandle_t loopTask = nullptr;
bool ownUpdate() { return starting || xTaskGetCurrentTaskHandle() == loopTask; }

// Was zuletzt an Matter gemeldet wurde
bool sentOn = false;
uint8_t sentBri = 0;
CRGB sentColor;

// Matter kennt nur die Stufen 1..254. 255 heisst dort "kein Wert" und wuerde beim naechsten Start
// zur kleinsten Stufe 1: der Staender waere nach dem Einstecken fast dunkel.
uint8_t toLevel(uint8_t bri) { return constrain(bri, 1, 254); }
uint8_t fromLevel(uint8_t level) { return level >= 254 ? 255 : max<uint8_t>(1, level); }

espHsvColor_t toHsv(const CRGB &c, uint8_t v) {
  espHsvColor_t h = espRgbColorToHsvColor({c.r, c.g, c.b});
  h.v = v;
  return h;
}

CRGB fromHsv(uint8_t h, uint8_t s) {
  espRgbColor_t c = espHsvColorToRgbColor({h, s, 255});
  return CRGB(c.r, c.g, c.b);
}

CRGB fromMireds(uint16_t ct) {
  espRgbColor_t c = espCTToRgbColor(ct);
  return CRGB(c.r, c.g, c.b);
}

// Direkt schreiben: light.setBrightness() und setOnOff() ueberspringen Werte, die sie fuer aktuell
// halten, kennen aber Aenderungen aus der Home-App bzw. Matters gespeicherte Werte nicht immer.
void writeLevel(uint8_t bri) {
  using namespace chip::app::Clusters;
  esp_matter_attr_val_t v;
  if (!light.getAttributeVal(LevelControl::Id, LevelControl::Attributes::CurrentLevel::Id, &v)) return;
  v.val.u8 = toLevel(bri);
  light.updateAttributeVal(LevelControl::Id, LevelControl::Attributes::CurrentLevel::Id, &v);
}

void writeOnOff(bool on) {
  using namespace chip::app::Clusters;
  esp_matter_attr_val_t v;
  if (!light.getAttributeVal(OnOff::Id, OnOff::Attributes::OnOff::Id, &v)) return;
  v.val.b = on;
  light.updateAttributeVal(OnOff::Id, OnOff::Attributes::OnOff::Id, &v);
}

uint8_t subs = 0;

// Nach einem Befehl aus der Home-App die Werte selbst als geaendert melden: Matter vergleicht dort nur mit
// seinem eigenen letzten Wert, kennt unsere Aenderungen (writeLevel) nicht und laesst die Meldung sonst
// manchmal aus. Die Home-App springt dann auf den alten Wert zurueck.
void confirmHome(bool level, bool color) {
  using namespace chip::app::Clusters;
  using namespace esp_matter;
  lock::status_t l = lock::chip_stack_lock(portMAX_DELAY);
  if (l == lock::FAILED) return;
  const uint16_t ep = light.getEndPointId();
  if (level) MatterReportingAttributeChangeCallback(ep, LevelControl::Id, LevelControl::Attributes::CurrentLevel::Id);
  if (color) {
    MatterReportingAttributeChangeCallback(ep, ColorControl::Id, ColorControl::Attributes::CurrentHue::Id);
    MatterReportingAttributeChangeCallback(ep, ColorControl::Id, ColorControl::Attributes::CurrentSaturation::Id);
    MatterReportingAttributeChangeCallback(ep, ColorControl::Id, ColorControl::Attributes::ColorTemperatureMireds::Id);
  }
  if (l == lock::SUCCESS) lock::chip_stack_unlock();
}

void countSubscriptions() {
  using namespace chip::app;
  using namespace esp_matter;
  lock::status_t l = lock::chip_stack_lock(1);  // kaum warten, dann eben beim naechsten Mal (0 versucht es gar nicht)
  if (l == lock::FAILED) return;
  subs = InteractionModelEngine::GetInstance()->GetNumActiveReadHandlers(ReadHandler::InteractionType::Subscribe);
  if (l == lock::SUCCESS) lock::chip_stack_unlock();
}

void report(const LedState &s) {
  if (s.on != sentOn) writeOnOff(s.on);
  if (s.brightness != sentBri) writeLevel(s.brightness);
  if (s.color1 != sentColor) light.setColorHSV(toHsv(s.color1, toLevel(s.brightness)));
  sentOn = s.on;
  sentBri = s.brightness;
  sentColor = s.color1;
}

// Temperatur (Hundertstelgrad) und Luftfeuchte (Hundertstelprozent) an Matter melden: hoechstens
// einmal pro Minute und nur ab 0,1 Grad bzw. 1 % Unterschied. Faellt der Sensor aus, wird
// "kein Wert" gemeldet, damit die Home-App keinen alten Wert als aktuell zeigt.
constexpr uint32_t CLIMATE_REPORT_MS = 60000;
constexpr int16_t NO_TEMP = INT16_MIN;    // in Matter der Wert fuer "null"
constexpr uint16_t NO_HUM = UINT16_MAX;
int16_t sentTemp = NO_TEMP;
uint16_t sentHum = NO_HUM;

int16_t rawTemp() { return lroundf(climate::tempC() * 100); }
uint16_t rawHum() { return lroundf(climate::humidity() * 100); }

void reportClimate() {
  static uint32_t last = 0;
  static bool lastValid = true;
  bool valid = climate::available();
  // Ausfall und Wiederkehr sofort melden; was nicht ankam, wird nach einer Minute wiederholt
  if (valid == lastValid && millis() - last < CLIMATE_REPORT_MS) return;
  last = millis();
  lastValid = valid;
  int16_t t = valid ? rawTemp() : NO_TEMP;
  uint16_t h = valid ? rawHum() : NO_HUM;
  using namespace chip::app::Clusters;
  esp_matter_attr_val_t v;
  if (tempSensor.getEndPointId() && (valid != (sentTemp != NO_TEMP) || abs(t - sentTemp) >= 10)) {
    constexpr uint32_t CL = TemperatureMeasurement::Id, AT = TemperatureMeasurement::Attributes::MeasuredValue::Id;
    if (tempSensor.getAttributeVal(CL, AT, &v)) {
      v.val.i16 = t;
      if (tempSensor.updateAttributeVal(CL, AT, &v)) sentTemp = t;
    }
  }
  if (humSensor.getEndPointId() && (valid != (sentHum != NO_HUM) || abs(h - sentHum) >= 100)) {
    constexpr uint32_t CL = RelativeHumidityMeasurement::Id, AT = RelativeHumidityMeasurement::Attributes::MeasuredValue::Id;
    if (humSensor.getAttributeVal(CL, AT, &v)) {
      v.val.u16 = h;
      if (humSensor.updateAttributeVal(CL, AT, &v)) sentHum = h;
    }
  }
}
}  // namespace

void begin(const LedState &s) {
  if (isStarted) return;
  sentOn = s.on;
  sentBri = s.brightness;
  sentColor = s.color1;
  light.begin(s.on, toHsv(s.color1, toLevel(s.brightness)), toLevel(s.brightness));

  light.onChangeOnOff([](bool on) {
    if (ownUpdate()) return true;
    portENTER_CRITICAL(&mux);
    pending.on = on;
    pending.hasOn = true;
    portEXIT_CRITICAL(&mux);
    return true;
  });
  light.onChangeBrightness([](uint8_t b) {
    if (ownUpdate()) return true;
    portENTER_CRITICAL(&mux);
    pending.bri = b;
    pending.hasBri = true;
    portEXIT_CRITICAL(&mux);
    return true;
  });
  light.onChangeColorHSV([](espHsvColor_t c) {
    if (ownUpdate()) return true;
    CRGB rgb = fromHsv(c.h, c.s);
    portENTER_CRITICAL(&mux);
    pending.color = rgb;
    pending.hasColor = true;
    pending.hue = c.h;
    pending.sat = c.s;
    pending.fromHue = true;
    portEXIT_CRITICAL(&mux);
    return true;
  });
  light.onChangeColorTemperature([](uint16_t ct) {
    if (ownUpdate()) return true;
    CRGB rgb = fromMireds(ct);
    portENTER_CRITICAL(&mux);
    pending.color = rgb;
    pending.hasColor = true;
    pending.fromHue = false;
    portEXIT_CRITICAL(&mux);
    return true;
  });

  // Nach der Lampe anlegen: sie behaelt so ihre Endpunkt-Nummer und die Kopplung bleibt gueltig
  if (climate::available()) {
    sentTemp = rawTemp();
    sentHum = rawHum();
    bool t = tempSensor.begin(sentTemp / 100.0), h = humSensor.begin(sentHum / 100.0);
    hasClimate = t || h;
    Serial.printf("Matter: Temperatur %s, Luftfeuchte %s\n", t ? "angemeldet" : "fehlt", h ? "angemeldet" : "fehlt");
  }

  // Beim Start stellt Matter seine eigenen gespeicherten Werte ein. Es gilt aber, was der Staender
  // gespeichert hat: Rueckmeldungen so lange ignorieren, danach An/Aus und Helligkeit neu melden.
  loopTask = xTaskGetCurrentTaskHandle();
  starting = true;
  Matter.begin();
  starting = false;
  writeOnOff(s.on);
  writeLevel(s.brightness);
  isStarted = true;
  Serial.printf("Matter gestartet, %s. Koppel-Code %s\n", paired() ? "gekoppelt" : "nicht gekoppelt",
                manualCode().c_str());
}

bool started() { return isStarted; }

bool paired() { return isStarted && Matter.isDeviceCommissioned(); }

uint8_t subscriptions() { return subs; }

bool loop(LedState &s, bool &effectChanged) {
  effectChanged = false;
  if (!isStarted) return false;
  if (hasClimate) reportClimate();

  Pending p;
  portENTER_CRITICAL(&mux);
  p = pending;
  pending = Pending();
  portEXIT_CRITICAL(&mux);

  static bool homeLevel = false, homeColor = false;
  homeLevel |= p.hasBri;
  homeColor |= p.hasColor;

  bool changed = false;
  if (p.hasOn && p.on != s.on) {
    s.on = p.on;
    changed = true;
  }
  if (p.hasBri) {
    uint8_t b = fromLevel(p.bri);
    if (b != s.brightness) {
      s.brightness = b;
      changed = true;
    }
  }
  // Falls Matter unsere eigene Meldung zurueckspielt: gleicher Farbton wie
  // zuletzt gemeldet = keine neue Farbe (sonst wuerde der Effekt umspringen).
  if (p.hasColor && p.fromHue) {
    espHsvColor_t mine = toHsv(sentColor, 255);
    if (abs(int(mine.h) - p.hue) <= 1 && abs(int(mine.s) - p.sat) <= 1) p.hasColor = false;
  }
  if (p.hasColor && p.color != s.color1) {
    // Eine Farbe aus der Home-App soll man sehen: auf "Einfarbig" wechseln.
    s.color1 = p.color;
    if (s.effect != 0) {
      s.effect = 0;
      effectChanged = true;
    }
    changed = true;
  }
  if (changed) {
    sentOn = s.on;
    sentBri = s.brightness;
    sentColor = s.color1;
  }

  // Aenderungen aus Weboberflaeche, Taster oder WLED-API an Matter melden,
  // damit die Home-App den richtigen Zustand zeigt. Hoechstens 4x pro Sekunde.
  static uint32_t lastReport = 0;
  if (millis() - lastReport > 250) {
    lastReport = millis();
    if (s.on != sentOn || s.brightness != sentBri || s.color1 != sentColor) report(s);
    if (homeLevel || homeColor) confirmHome(homeLevel, homeColor);
    homeLevel = homeColor = false;
    static uint32_t counted = 0;
    if (millis() - counted > 3000) {
      counted = millis();
      countSubscriptions();
    }
  }
  return changed;
}

void unpair() {
  if (!isStarted) return;
  Matter.decommission();
}

String manualCode() { return Matter.getManualPairingCode(); }

String qrPayload() {
  String url = Matter.getOnboardingQRCodeUrl();
  int i = url.indexOf("data=");
  return i >= 0 ? url.substring(i + 5) : url;
}

}  // namespace matterdev
#else

namespace matterdev {
bool available() { return false; }
void begin(const LedState &) {}
bool started() { return false; }
bool paired() { return false; }
uint8_t subscriptions() { return 0; }
bool loop(LedState &, bool &effectChanged) {
  effectChanged = false;
  return false;
}
void unpair() {}
String manualCode() { return ""; }
String qrPayload() { return ""; }
}  // namespace matterdev

#endif
