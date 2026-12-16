#pragma once
#include <Arduino.h>

// Optionaler Temperatur- und Feuchtesensor SHT31-D am I2C-Bus von Touch und Lagesensor (Adresse 0x44
// oder 0x45). Ist keiner angeschlossen, passiert nichts: available() bleibt false und die
// Weboberflaeche und Display zeigen nichts davon. Einstecken im laufenden Betrieb wird nach spaetestens 30 s erkannt.
namespace climate {
void begin();  // nach touch::begin, das den I2C-Bus startet
void loop();   // in jedem loop() aufrufen, blockiert nicht laenger als ein paar Millisekunden
bool available();  // Sensor gefunden und mindestens ein gueltiger Messwert
void setOffset(int8_t tenths);  // Abgleich in Zehntelgrad, z. B. -15, wenn der Sensor 1,5 Grad zu warm misst
float tempC();                  // Grad Celsius mit Abgleich
float humidity();               // relative Feuchte in Prozent (0..100), passend zur abgeglichenen Temperatur
}  // namespace climate
