#pragma once
#include <Arduino.h>

// Optionaler Temperatur- und Feuchtesensor SHT31-D am I2C-Bus von Touch und Lagesensor (Adresse 0x44
// oder 0x45). Ist keiner angeschlossen, passiert nichts: available() bleibt false und die
// Weboberflaeche blendet die Anzeige aus. Einstecken im laufenden Betrieb wird nach spaetestens 30 s erkannt.
namespace climate {
void begin();  // nach touch::begin, das den I2C-Bus startet
void loop();   // in jedem loop() aufrufen, blockiert nicht laenger als ein paar Millisekunden
bool available();
float tempC();     // Grad Celsius (mit CLIMATE_TEMP_OFFSET_C korrigiert)
float humidity();  // relative Feuchte in Prozent, 0..100
}  // namespace climate
