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

// Verlauf im RAM (rund 1,4 KB, nach einem Neustart leer): HOUR = Mittelwert je Minute, letzte Stunde,
// DAY = Mittelwert je 5 Minuten, letzte 24 Stunden. Beginnt mit dem ersten Messwert.
enum Range : uint8_t { HOUR, DAY };
uint16_t historyMax(Range r);    // Plaetze im Speicher
uint16_t historyCount(Range r);  // davon belegt
uint16_t historyStep(Range r);   // Sekunden je Wert
uint32_t historyAge(Range r);    // Sekunden seit dem Ende des neuesten Werts
// ago = 0 ist der neueste Wert. false = Luecke (Sensor war weg) oder noch nichts gespeichert.
bool historyAt(Range r, uint16_t ago, float &temp, float &hum);
uint16_t historyVersion();       // aendert sich mit jedem neuen Wert und mit dem Abgleich
}  // namespace climate
