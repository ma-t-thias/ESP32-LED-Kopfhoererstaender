# ESP32-LED-Kopfhoererstaender

WLAN-Steuerung für die LED-Beleuchtung eines Kopfhörerständers. Ein Waveshare ESP32-C6-Touch-LCD-1.9 steuert einen WS2812B-Streifen (5 V, 144 LEDs, 1 m). Über eine Weboberfläche im Heimnetz wählst du Farben, Paletten und bewegte Effekte, ähnlich wie bei WLED. Das eingebaute Display zeigt IP-Adresse, Effekt, Helligkeit und eine LED-Vorschau. Tippen in die obere Hälfte oder Wischen nach rechts schaltet zum nächsten Effekt, Wischen nach links zum vorherigen (nur die Effekte, die du in der Weboberfläche unter „Effekte beim Wischen“ angewählt hast). Tippen in die untere Hälfte wechselt die Farbe (bei Farbeffekten wie Einfarbig) oder sonst die Palette.

<p align="center">
  <img src="docs/images/weboberflaeche-handy-licht.jpg" alt="Seite Licht mit Presets, Tempo und Effekten, heller Modus" width="250">
  <img src="docs/images/weboberflaeche-handy-farben.jpg" alt="Seite Farben mit Farbrad und Paletten, dunkler Modus" width="250">
  <img src="docs/images/weboberflaeche-handy-einstellungen.jpg" alt="Seite Einstellungen mit Aura, PC-Sync, Stromgrenze, Anzeige drehen und Nachtmodus, heller Modus" width="250">
</p>

<p align="center">
  <img src="docs/images/weboberflaeche-handy-wartung.jpg" alt="Einstellungen, Gruppe Wartung mit Firmware-Update, Selbsttest, WLAN und Werkseinstellungen, dunkler Modus" width="250">
  <img src="docs/images/weboberflaeche-handy-info.jpg" alt="Seite Info mit Firmware, Seriennummer, letztem Selbsttest und Netzwerkdaten, heller Modus" width="250">
</p>

<p align="center">
  <img src="docs/images/weboberflaeche-pc-dunkel.jpg" alt="Weboberfläche am PC, Seite Licht im dunklen Modus" width="800">
</p>

Die Weboberfläche hat vier Seiten, zwischen denen die Leiste unten umschaltet: **Licht** (Presets, Effekte, Tempo), **Farben** (Farbrad, Paletten), **Einstellungen** (ASUS Aura, PC-Sync, Matter, Stromgrenze, Display-Drehung mit „Auto“ über den Lagesensor, Nachtmodus, Effekte beim Wischen, Kopfhörer-Erkennung, Raumklima (nur mit Sensor), Zugang, Wartung mit Firmware-Update, Selbsttest, WLAN und Werkseinstellungen) und **Info** (Gerätedaten mit Firmware-Version, Seriennummer und letztem Selbsttest, Über dieses Projekt: Copyright, Lizenz, Herkunft, Quelltext). Kopfzeile mit Ein/Aus, Live-Streifen und Helligkeit bleiben auf jeder Seite oben. Jede Seite hat eine eigene Adresse (`#licht`, `#farben`, `#einst`, `#info`), und der Browser merkt sich die zuletzt offene.

Die Bilder zeigen die Weboberfläche mit Beispieldaten. Eine klickbare Vorschau ohne Gerät ist `web/index.html` mit `window.LED_DEMO = true`.

## Hardware

| Bauteil | Anschluss |
|---|---|
| ESP32-C6-Touch-LCD-1.9 | VBUS-Pin über Schottky-Diode 1N5819, GND, **GPIO3 = LED-Daten**, **GPIO23 = ARGB-Eingang** |
| ARGB-Kabel vom Mainboard | D über 1 kΩ / 2 kΩ an GPIO23, G an GND, 5V frei |
| 74AHCT125 | Pegelwandler 3,3 V → 5 V (Kanal 1), 100 nF an Pin 14 |
| WS2812B | DIN über 330 Ω, +5 V/GND direkt vom Netzteil |
| Netzteil | USB-C-Netzteil 5 V / 3 A über USB-C-Buchse mit 5,1-kΩ-CC-Widerständen, Stromgrenze 2400 mA |

Beim ESP32-C6-Touch-LCD-1.9 sind GPIO1 und GPIO2 mit der Lagesensor-IMU verbunden. Deshalb liegen LED-Daten und ARGB-Eingang hier auf **GPIO3** (Leiste mit 1, 2, 3) und **GPIO23** (Leiste mit 22, 23). Das alte ESP32-C6-LCD-1.3 nutzt weiter GPIO1 und GPIO2, siehe `env:esp32-c6-lcd-13`.

Schaltplan, Breadboard-Belegung und Bauteilliste: [`docs/hardware/schaltung.html`](docs/hardware/schaltung.html). Die Zeichnung zeigt das ESP32-C6-Touch-LCD-1.9 (VBUS = J4 Pin 1, GPIO3 = J3 Pin 7, GPIO23 = J4 Pin 9) mit Kopfhörer-Sensor (FSR402 an GPIO0 = J3 Pin 4), Mikrofon INMP441 (GPIO19/20/21 = J3 Pin 17/19/20, 3V3 = J4 Pin 5) sowie Polyfuse F1 und TVS-Diode D2 am Eingang, also denselben Stand wie die Platine v2. Im Browser öffnen. Die Seite wird mit `python3 docs/hardware/gen_schaltung.py` aus der Vorlage neu erzeugt.

### Aufbau (Explosionszeichnungen)

<p align="center">
  <img src="docs/hardware/gehaeuse/staender-v2/bilder/explosion_gesamt.png" alt="Explosionszeichnung des Ständers v2 mit 20 nummerierten Teilen" width="700">
</p>

Der Ständer v2 (eigene Neukonstruktion) mit allen 20 Teilen: Kopfhörer-Auflage mit FSR-Druckplatte, Säule mit Inlays, Sockel mit Display-Turm, USB-C-Platine, Platine v2, Boden, TPU-Füße (verschraubt), Klima-Deckel und optionale ARGB-Blende. Ausführliche Anleitung mit Teileliste, Schrauben, Vorbereitung und 8 Montageschritten und Maßen: [`docs/hardware/gehaeuse/staender-v2/`](docs/hardware/gehaeuse/staender-v2/README.md). Maßzeichnung im Browser: [`blueprint.html`](docs/hardware/gehaeuse/staender-v2/blueprint.html). Der ältere Ständer nach FaisLeFr (CC BY-NC) ist in [`docs/hardware/gehaeuse/`](docs/hardware/gehaeuse/) beschrieben.

<p align="center">
  <img src="docs/images/explosion/platine_explosion.png" alt="Explosionszeichnung der Sockel-Platine mit 16 nummerierten Bauteilen, Stiftleisten und Steckern" width="800">
</p>

Die Sockel-Platine v1 (46,5 × 46 mm, für den älteren Ständer; der Ständer v2 nutzt die Platine v2) mit allen Bauteilen: Pegelwandler U1 74AHCT125, R1 330 Ω in der Datenleitung, R3/R4 als Spannungsteiler für den ARGB-Eingang, Elko C1 1000 µF, C2 100 nF, Schottky-Diode D1 vor dem 5-V-Pin des ESP, dazu die Stiftleisten (2,54 mm) für ESP, LED-Streifen, USB-C-Strom und -Daten und den ARGB-Stecker vom Mainboard. Gesteckt werden im Ständer nur die beiden USB-Leitungen (Dupont); LED-Streifen und ESP-Leitung werden angelötet, weil über diesen Leisten zu wenig Platz ist (siehe Platinen-Doku). Rechts die USB-C-Buchsenplatine mit ihrer 8er-Leiste. Fertigungsdaten, Bestückungsplan und Bestellhinweise: [`docs/hardware/platine/`](docs/hardware/platine/). Für den Ständer v2 gibt es als Entwurf die [Platine v2](docs/hardware/platine-v2/) (64 × 52 mm) mit Anschluss für den Kopfhörer-Sensor (FSR an GPIO0), einem I2S-Mikrofon INMP441 (GPIO19/20/21), Polyfuse und TVS-Diode am Eingang und einem gemeinsamen 10-poligen Kabel zum ESP.

## Bauen und flashen

Voraussetzung: VS Code mit PlatformIO.

1. Repo mit Fork klonen, z. B. nach `K:\Fork-GitHub\ESP32-LED-Kopfhoererstaender`.
2. Den Ordner in VS Code öffnen. PlatformIO lädt beim ersten Bauen die Plattform `pioarduino` (Arduino-Core 3.x für den ESP32-C6) und die Bibliotheken FastLED und GFX Library for Arduino.
3. Board per USB-C anschließen, **Upload** in der PlatformIO-Leiste klicken.
4. Serieller Monitor mit 115200 Baud zeigt Verbindung und IP-Adresse.

Es gibt zwei Umgebungen, auswählbar unten in der VS-Code-Statusleiste:

| Umgebung | Inhalt | Update per WLAN |
|---|---|---|
| `esp32-c6-lcd` (Standard) | alles, mit Matter für Apple Home & Co. | möglich, siehe unten |
| `esp32-c6-lcd-13` | für das alte ESP32-C6-LCD-1.3 (4 MB), ohne Matter | möglich |

Die Partitionstabelle (`partitions_8mb.csv` bzw. `partitions.csv` beim 1.3er) wird nur per USB geschrieben. Nach dem Wechsel auf eine neue Tabelle deshalb einmal per USB flashen. Die Einstellungen und WLAN-Daten liegen in beiden Tabellen an derselben Stelle und bleiben erhalten. `otadata` muss bei `0xE000` liegen, denn dort setzt der USB-Upload den Merker „starte app0“ zurück. Bis November 2026 lag er bei `0x9000`. Mit diesem alten Stand startete nach einem Web-Update auch nach einem USB-Upload weiter die alte Firmware. Einmal per USB flashen behebt das; Einstellungen, WLAN und Matter-Kopplung bleiben erhalten.

Das USB-C-Netzteil für die LEDs darf beim Flashen angeschlossen sein. Die Diode verhindert, dass es in den USB-Anschluss zurückspeist.

### Versionskennung

Beim Bauen schreibt `tools/version.py` den Stand aus Git in die Firmware: letzter Tag plus Commit-Hash, der Hash steht immer in Klammern dabei. Die Kennung steht im Startbild, auf der Display-Seite **Einrichten**, in der Weboberfläche unter **Info → Gerät → Firmware** und **Einstellungen → Wartung → Firmware installiert**, in `/api/info` (Feld `fw`) und im seriellen Monitor. Im Monitor erscheint sie nur einmal direkt nach dem Start; beim ESP32-C6 verbindet sich der Monitor nach einem Upload meist erst danach, die Zeile fehlt dann. Am einfachsten auf dem Display oder in der Weboberfläche nachsehen.

| Kennung | Bedeutung |
|---|---|
| `V1.0.0 (1a2b3c4)` | genau auf dem Tag `V1.0.0` gebaut, Commit `1a2b3c4` |
| `Prototyp_001-3 (1a2b3c4)` | 3 Commits nach dem Tag, Commit `1a2b3c4` |
| `… (1a2b3c4+)` | mit Änderungen gebaut, die noch nicht committet sind |
| `1a2b3c4` | noch kein Tag vorhanden, nur der Hash |

Einen neuen Stand markieren: in Fork Rechtsklick auf den Commit → **New Tag…**, Namen eingeben (z. B. `v1.0.0`) und den Tag pushen. Oder auf GitHub unter **Releases → Draft a new release** einen Tag anlegen und danach in Fork **Fetch** klicken, damit der Tag auch lokal da ist. Danach einmal neu bauen.

## Erste Einrichtung (WLAN)

Die WLAN-Zugangsdaten stehen nicht im Code.

1. Beim ersten Start öffnet der Controller das WLAN **`LED-Kopfhoerer-Setup`** (ohne Passwort). Das Display zeigt das an.
2. Mit dem Handy verbinden. Die Einrichtungsseite öffnet sich meist von selbst, sonst `http://192.168.4.1` aufrufen.
3. Heim-WLAN wählen, Passwort eingeben, **Speichern und verbinden**. Der Controller startet neu.
4. Danach erreichst du die Steuerung unter **http://led-kopfhoerer.local** oder der IP-Adresse auf dem Display.

Findet der Controller das gespeicherte WLAN nach dem Einschalten 20 Sekunden lang nicht, öffnet er zusätzlich wieder das Einrichtungs-WLAN.

### Gerätepasswort

Beim ersten Start erzeugt der Ständer ein eigenes, zufälliges Passwort aus 8 Zeichen (ohne verwechselbare Zeichen wie 0/O oder 1/I). Es steht am Display unter **Zahnrad → Einrichten → Web-Passwort** (altes 1,3-Zoll-Board: auf der Startanzeige) und im seriellen Monitor beim Start.

- Die Weboberfläche fragt beim ersten Öffnen danach und merkt es sich im Browser. Mit **Nur ansehen** geht es ohne Passwort weiter; sobald man etwas ändert, fragt sie erneut.
- Geschützt sind alle Änderungen: Zustand, Presets, WLAN, Matter, Firmware-Update, Passwort und Werkseinstellungen. Nur wer direkt mit dem Einrichtungs-WLAN verbunden ist, wählt das WLAN ohne Passwort.
- Nach 5 falschen Versuchen sperrt der Ständer dieses Gerät für 30 s.
- Ändern unter **Einstellungen → Zugang → Gerätepasswort ändern** (8 bis 32 Zeichen). **In diesem Browser abmelden** vergisst es im Browser.
- Home Assistant und die WLED-App kennen kein Passwort. Damit sie steuern dürfen, unter **Einstellungen → Zugang** den Schalter **Home Assistant und WLED-App** einschalten. Anzeigen und PC-Sync (UDP) gehen auch ohne.
- Für Skripte das Passwort im Kopf `X-Key` mitschicken (siehe API).

## Bedienung

- **Weboberfläche:** Live-Vorschau des Streifens, Ein/Aus, Helligkeit, Presets, Farbrad für zwei Farben, Paletten, Effekte mit animierter Vorschau, Tempo, Intensität, Aura und PC-Sync, Stromgrenze, Anzeige drehen, Auswahl der Effekte für das Wischen am Gerät, Zugang (Gerätepasswort, Home Assistant/WLED-App), Wartung (Firmware-Update, Selbsttest, WLAN neu einrichten, Werkseinstellungen). Hell- und Dunkelmodus folgen dem Gerät. Auf dem iPhone lässt sich die Seite über *Teilen → Zum Home-Bildschirm* wie eine App ablegen.
- **Presets:** Tippen lädt ein Preset, „Speichern“ legt die aktuelle Einstellung als neues an (bis zu 12). Gedrückt halten bzw. Rechtsklick löscht eins. Presets liegen im Flash des Controllers und gelten für alle Geräte im Heimnetz.
- **BOOT-Taster kurz drücken, in die obere Displayhälfte tippen oder nach rechts wischen:** nächster Effekt. **Nach links wischen:** vorheriger Effekt. Es kommen nur die Effekte dran, die in der Weboberfläche (Einstellungen → Effekte beim Wischen) angeschaltet sind, ab Werk alle. Weboberfläche, WLED-App und Matter können weiter jeden Effekt direkt wählen. **In die untere Hälfte tippen:** nächste Farbe bei Farbeffekten (Einfarbig, Atmen, Komet, Kerze ...), sonst nächste Palette. Oben, unten, links und rechts gelten im angezeigten Bild, also passend zur Drehung.
- **Zahnrad oben rechts** (nur 1,9-Zoll-Board mit Touch) öffnet die Seite **Einrichten**: Schieberegler für Helligkeit, Tempo und die Effekt-Stärke (Beschriftung je Effekt, z. B. „Anzahl Punkte“ bei Jonglieren; ausgegraut, wenn der Effekt sie nicht nutzt), dazu IP-Adresse, Hostname, WLAN, das Passwort für die Weboberfläche und die Firmware-Version. Das X an derselben Stelle schließt sie, nach 20 s ohne Berührung geht es von selbst zurück. Mit verbundenem WLAN ist die Startseite dafür aufgeräumt: nur Effekt, Helligkeit/Tempo und LED-Vorschau. Ohne WLAN oder bei der Einrichtung stehen die Netzhinweise weiter auf der Startseite.
- **Ausgeschaltet** (über Weboberfläche, Matter oder Apple Home) zeigt das Display das Logo statt der Statusseite. Die erste Berührung oder ein kurzer Druck auf den BOOT-Taster schaltet nur wieder ein, Effekt und Farbe bleiben wie zuvor, und die Statusseite erscheint wieder. Ausnahme: Während der WLAN-Einrichtung oder des Koppelns bleiben deren Hinweise zu sehen.
- **BOOT-Taster 5 s halten:** Das Display zeigt „Loslassen: WLAN-Reset“. Jetzt loslassen löscht die WLAN-Daten, Neustart ins Einrichtungs-WLAN.
- **BOOT-Taster 10 s halten:** Werkseinstellungen. Löscht alles (WLAN, Einstellungen, Presets, Gerätepasswort, Matter-Kopplung; die Seriennummer bleibt) und startet ins Einrichtungs-WLAN; danach gibt es ein neues Passwort. Geht auch in der Weboberfläche unter **Einstellungen → Wartung → Werkseinstellungen**.
- **Nachtmodus** (Einstellungen → Nachtmodus): Im Zeitfenster *Von*–*Bis* (z. B. 22:00–07:00, auch über Mitternacht) leuchtet der Ständer höchstens mit der gewählten Nacht-Helligkeit (Aus, 5 %, 15 % oder 30 %) und dimmt beim Beginn langsam herunter (ca. 10 s). Nach dem Zeitfenster gilt wieder die normale Helligkeit. Sind *Von* und *Bis* gleich, ist der Nachtmodus wirkungslos. Solange der Ständer nach dem Einschalten die Uhrzeit noch nicht kennt (höchstens 30 s), leuchtet er bei eingeschaltetem Nachtmodus vorsichtshalber nur mit der Nacht-Helligkeit. Die Uhrzeit holt sich der Ständer per NTP aus dem Internet (Zeitzone in `config.h`, `TIMEZONE`); ohne Internet bleibt der Nachtmodus wirkungslos. Die Weboberfläche zeigt die Uhrzeit des Ständers zur Kontrolle.
- **Kopfhörer-Erkennung** (Einstellungen → Kopfhörer, nur mit [Platine v2](docs/hardware/platine-v2/) und FSR-Drucksensor in der Auflage): Mit „Ohne Kopfhörer dimmen“ dimmt der Ständer 2 s nach dem Abnehmen langsam auf die gewählte Helligkeit (Aus, 10 %, 30 % oder 50 %) und leuchtet normal, sobald der Kopfhörer wieder aufliegt. Ab Werk aus, weil ein Ständer ohne Sensor sonst immer gedimmt wäre. Die Weboberfläche zeigt den Messwert des Sensors (mV) zum Prüfen; die Schwellen (`HP_ON_MV`, `HP_OFF_MV`) stehen in `config.h`. Drückt die Abdeckung schon ohne Kopfhörer auf den Sensor (Verspannung), Kopfhörer abnehmen und **„Ohne Kopfhörer nullen“** tippen: Der jetzige Messwert wird als Nullpunkt gespeichert und immer abgezogen (höchstens `HP_ZERO_MAX_MV` = 1500 mV). „Nullpunkt löschen“ setzt ihn auf 0 zurück.
- **Raumklima** (Einstellungen → Raumklima, nur mit optionalem SHT31-D-Sensor am 1,9-Zoll-Board): zeigt Temperatur und Luftfeuchte, klein auch auf der Startseite des Displays über der LED-Vorschau. Die Firmware sucht den Sensor selbst (I²C-Adresse 0x44 oder 0x45, alle 30 s) und misst alle 5 s. Ohne Sensor sind Gruppe und Displayzeile ausgeblendet und alles läuft wie bisher. Weicht die Temperatur von einem Vergleichsthermometer ab, stellt man sie mit **Abgleich** in Schritten von 0,5 °C (höchstens ±10 °C) nach, die Luftfeuchte wird passend umgerechnet. Anschluss nur an **3,3 V**: [Schaltplan](docs/hardware/schaltung.html), Einbau: [Ständer v2](docs/hardware/gehaeuse/staender-v2/README.md#5-optional-raumklima-sensor-sht31).
  - **Verlauf:** Die Weboberfläche zeigt Temperatur und Luftfeuchte als zwei Kurven, umschaltbar zwischen 1 h (ein Wert je Minute) und 24 h (ein Wert je 5 Minuten). Zeigen oder Tippen auf eine Kurve nennt Uhrzeit und Wert. „Verlauf als CSV exportieren“ lädt den gewählten Zeitraum als Datei für Excel herunter (Semikolon, Dezimalkomma). Am Display öffnet Tippen auf die Klimazeile die Verlaufsseite, dort wählt Tippen links 1 h und rechts 24 h, das X schließt sie (sonst von selbst nach 60 s).
  - Die Werte liegen nur im Arbeitsspeicher (rund 1,4 KB) und sind nach einem Neustart oder Update weg. Lücken in der Kurve bedeuten, dass der Sensor in dieser Zeit nicht geantwortet hat oder ein Selbsttest lief.
- **Anzeige drehen** (Einstellungen): 0° und 180° ergeben Hochformat, 90° und 270° Querformat, passend zur Gehäusevariante. Die Anzeige ordnet sich selbst neu an.

Alle Einstellungen werden etwa 3 Sekunden nach der letzten Änderung gespeichert und nach einem Neustart wiederhergestellt.

### Effekte

| Effekt | Farben | Intensität bedeutet |
|---|---|---|
| Einfarbig | Farbe 1 | – |
| Regenbogen | – | Anzahl Regenbögen |
| Farbverlauf | Farbe 1 → 2 | Anzahl Wiederholungen |
| Palette | Palette | Dichte |
| Atmen | Farbe 1 | – |
| Farbwischer | Farbe 1 und 2 | – |
| Theater-Jagd | Palette | Abstand |
| Komet | Farbe 1 | Schweiflänge |
| Scanner | Farbe 1 und 2 | Schweiflänge |
| Funkeln | Palette | Häufigkeit |
| Konfetti | Palette | Menge |
| Feuer | Glut-Farben | Flammenhöhe |
| Jonglieren | Palette | Anzahl Punkte |
| Wellen | Palette | Wellengröße |
| Sinus | Farbe 1 und 2 | Frequenz |
| Farbwechsel | Palette | – |
| Nordlicht | eigene Grün-Violett-Töne | Kontrast |
| Plasma | Palette | Feinheit |
| Meteorregen | Palette | Anzahl Meteore |
| Regentropfen | Palette | Häufigkeit |
| Herzschlag | Farbe 1 | Ausbreitung |
| Kerze | Farbe 1 (warm wählen) | Flackern |
| Lichtwelle | Palette | Dichte |
| Ozean | eigene Blautöne | Schaum |
| Musik | Palette | Empfindlichkeit (Tempo = wie schnell die Spitze fällt) |

Tempo 0 hält bewegte Effekte an. Die Palette „Eigene Farben“ nutzt Farbe 1 und 2.

**Musik** braucht das I2S-Mikrofon INMP441 der [Platine v2](docs/hardware/platine-v2/) (GPIO19/20/21). Der Pegel läuft als Balken von der Mitte nach außen, mit einer fallenden Spitze. Die Empfindlichkeit passt sich dem Grundrauschen im Raum an. Das Mikrofon ist nur eingeschaltet, solange dieser Effekt läuft. Dann zeigt das Display unten statt der LED-Vorschau das Spektrum als 8 farbige Balken (Bass links, Höhen rechts), und die Weboberfläche auf der Seite **Licht** unter „Mikrofon“ ebenfalls ein Spektrum mit 8 Frequenzpunkten (63, 125, 250, 500 Hz, 1, 2,5, 6,3 und 15 kHz; das Mikrofon wird dafür mit 40 kHz abgetastet, sein Filter lässt bis ca. 17 kHz durch) und den Pegel, damit man sieht, ob die Musik ankommt. Die Firmware rechnet dafür je Frequenz einen Goertzel-Filter, aber nur, solange das Display oder die Weboberfläche das Spektrum zeigt. Die Punkte sind schmal, hohe Töne erscheinen deshalb oft nur kurz.

## ASUS Aura über das Mainboard-Kabel

Der Ständer kann direkt von Armoury Crate/Aura gesteuert werden, ohne Zusatzsoftware. Dafür liest der ESP das Signal eines ARGB-Headers auf dem Mainboard mit. Für Aura ist der Ständer dann ein ganz normaler ARGB-Streifen.

**Anschluss** (siehe `docs/hardware/schaltung.html`):
- Header-Pin **D** → R3 1 kΩ → **GPIO23**, von GPIO23 → R4 2 kΩ → GND (beim alten 1.3er GPIO2). Der Spannungsteiler macht aus 5 V etwa 3,3 V.
- Header-Pin **G** → GND des Aufbaus.
- Header-Pin **5V** bleibt frei. Die LEDs bekommen ihren Strom weiter vom eigenen Netzteil.

**In Armoury Crate:** Im Aura-Bereich die LED-Anzahl für den ARGB-Anschluss einstellen oder erkennen lassen. Die Firmware erkennt die Anzahl, die das Mainboard sendet (bis 300), und streckt sie auf 144 LEDs. Erlaubt Aura 144 LEDs, entspricht jede Aura-LED genau einer LED am Ständer. Viele Boards begrenzen auf weniger, dann übernimmt eine Aura-LED mehrere Ständer-LEDs.

**Verhalten:** Sendet das Mainboard, zeigt der Ständer die Aura-Farben. Display und Weboberfläche zeigen dann „Aura (… LEDs)“. Kommt 2 Sekunden lang kein gültiges Signal, etwa weil der PC aus ist, laufen wieder die eigenen Effekte. Der Eingang ist ab Werk **aus**. Erst wenn das Kabel angeschlossen ist, in der Weboberfläche den Schalter **Mainboard-ARGB übernehmen** einschalten.

Stürzt der ESP ab, während der ARGB-Empfang läuft, bleibt der Eingang beim nächsten Start gesperrt. WLAN und eigene Effekte laufen dann normal weiter, und die Weboberfläche zeigt einen Hinweis. Nach einem Aus- und Einschalten wird es erneut versucht.

Vorrang: Mainboard-Kabel vor PC-Sync per WLAN vor eigenen Effekten.

## Home Assistant und WLED-App

Der Controller verhält sich nach außen wie ein WLED-Gerät. Deshalb funktionieren die **WLED-Integration von Home Assistant** und die **WLED-App** (iOS/Android) ohne Zusatzsoftware.

Zum Steuern vorher in der Weboberfläche unter **Einstellungen → Zugang** den Schalter **Home Assistant und WLED-App** einschalten. Beide kennen kein Passwort, ohne den Schalter können sie nur anzeigen (siehe Gerätepasswort).

**Home Assistant:** Meist taucht der Ständer unter *Einstellungen → Geräte & Dienste* von selbst als „Entdeckt: WLED“ auf. Sonst *Integration hinzufügen → WLED* und `led-kopfhoerer.local` oder die IP-Adresse eintragen.

| In Home Assistant | Am Ständer |
|---|---|
| Licht ein/aus, Helligkeit, Farbe | Ein/Aus, Helligkeit, Farbe 1 |
| Effekt | alle 25 Effekte mit ihren Namen |
| Auswahl „Farbpalette“ | Palette |
| Zahlen „Geschwindigkeit“ und „Intensität“ | Tempo und Intensität |
| Auswahl „Preset“ | Presets aus der Weboberfläche |
| Schalter „Sync Receive“ | PC-Sync per WLAN |

Damit lassen sich Automationen bauen, z. B. „Ständer auf Kerze, wenn abends das Wohnzimmerlicht gedimmt wird“. Nicht nachgebildet sind mehrere Segmente, Playlists, Nachtlicht-Timer und Firmware-Updates über Home Assistant.

## Apple Home, Google Home und Alexa (Matter)

Der Ständer kann sich per Matter über WLAN in Apple Home einbinden, ebenso in Google Home, Alexa oder SmartThings. Das ist ein **Prototyp** und ab Werk aus.

0. Die Standard-Umgebung `esp32-c6-lcd` enthält Matter. Nur das alte 1.3er-Board (`esp32-c6-lcd-13`) hat keinen Matter-Abschnitt in der Weboberfläche.
1. Weboberfläche → *Einstellungen* → *Apple Home · Matter* einschalten. Der Ständer startet neu.
2. Das Display zeigt jetzt einen QR-Code und den Koppel-Code `3497-011-2332`. Beides steht auch in der Weboberfläche.
3. In der Home-App *Gerät hinzufügen* wählen und den QR-Code scannen, oder unter *Weitere Optionen* den Code eingeben. iPhone und Ständer müssen im selben WLAN sein.
4. Die Home-App warnt vor einem nicht zertifizierten Gerät. Mit *Trotzdem hinzufügen* geht es weiter.

In der Home-App lassen sich Ein/Aus, Helligkeit, Farbe und Weißton steuern, also auch per Siri und in Automationen. Wählt man dort eine Farbe, wechselt der Ständer auf den Effekt *Einfarbig*. Effekte und Presets kennt Matter nicht, die bleiben in der Weboberfläche. Änderungen aus der Weboberfläche zeigt die Home-App sofort an, nach einem Neustart des Ständers aber erst, wenn sie sich wieder verbunden hat. Das kann einige Minuten dauern (`matterSubs` in `/api/state`: 0 = noch nicht verbunden). Mit dem optionalen Klimasensor meldet der Ständer auch Temperatur und Luftfeuchte als eigene Sensoren, mit dem eingestellten Abgleich, höchstens einmal pro Minute und nur ab 0,1 °C bzw. 1 % Änderung (Ausfall und Wiederkehr des Sensors sofort). Der Sensor muss dafür beim Einschalten stecken: Nach dem Einstecken den Ständer neu starten. Einen Verlauf über Matter gibt es nicht, den zeigt die Weboberfläche. Tauchen die Sensoren bei einem schon gekoppelten Ständer nicht auf, die Kopplung entfernen und neu koppeln. *Kopplung entfernen* in der Weboberfläche löscht die Matter-Daten, danach lässt sich neu koppeln.

**Grenzen des Prototyps:** Er nutzt die Test-Zugangsdaten aus dem Arduino-Core: Hersteller-ID `0xFFF1` und auf jedem Gerät derselbe Koppel-Code. Für den Verkauf braucht es:
- eine Mitgliedschaft in der Connectivity Standards Alliance (CSA) mit eigener Hersteller-ID,
- pro Gerät ein eigenes Zertifikat (DAC) und einen eigenen Koppel-Code, die ab Werk im Flash stehen (dafür ist die Partition `fctry` vorgesehen),
- eine Zertifizierung im Testlabor.

Dafür würde die Firmware auf ESP-IDF mit esp-matter umziehen. Auf echter Hardware noch zu prüfen: ob das Matter-mDNS und das mDNS für `led-kopfhoerer.local`/WLED sauber nebeneinander laufen.

## PC-Sync mit SignalRGB oder OpenRGB

Der Controller nimmt Farben vom PC entgegen und leuchtet dann synchron mit Mainboard, Lüftern und Co. (z. B. ASUS ARGB). Sendet der PC nichts mehr, laufen nach 2,5 Sekunden wieder die eigenen Effekte. Der Schalter **PC-Sync** in der Weboberfläche schaltet den Empfang ab.

| Protokoll | Port | Typische Quelle |
|---|---|---|
| DDP | UDP 4048 | SignalRGB, xLights, Hyperion |
| E1.31 / sACN | UDP 5568, Universum 1 | OpenRGB, xLights, Jinx |
| WLED-UDP (DRGB, DNRGB, WARLS) | UDP 21324 | SignalRGB (WLED-Integration), LedFx |

Damit Sync-Programme den Controller als WLED-Gerät erkennen, meldet er sich per mDNS als `_wled._tcp` und beantwortet die WLED-Schnittstelle (siehe Home Assistant).

**SignalRGB:** Unter *Geräte* die WLED-Integration öffnen und den Controller hinzufügen. Wenn er nicht automatisch auftaucht, die IP-Adresse vom Display von Hand eintragen. Danach als Streifen mit 144 LEDs im Layout platzieren.

**OpenRGB:** Unter *Settings → E1.31 Devices* ein Gerät anlegen: IP-Adresse des Controllers, Universum 1, Startkanal 1, 144 LEDs, Typ „Linear“. Danach OpenRGB neu starten.

Die Helligkeit aus der Weboberfläche und die Stromgrenze gelten auch im PC-Sync. Für die vollen Farben vom PC stellst du die Helligkeit auf 100 %.

### PC-Sync über USB-C (ohne WLAN)

Statt per WLAN kann der PC die Farben auch über ein USB-C-Kabel schicken, das zugleich den Ständer versorgt. Der Controller versteht dafür das **Adalight**-Protokoll über die USB-Schnittstelle des ESP32-C6.

- **Hardware:** Auf der Sockel-Platine sitzen zwei 1×2-Stiftleisten (2,54 mm): eine für VBUS/GND, eine für D−/D+. Dazu führen Dupont-Kabel bzw. Litzen von der USB-C-Buchsenplatine (Pins 1–2 und 5–6 der 8er-Leiste; dort wegen der Höhe direkt angelötet). Das Datenkabel ist der Schalter: gesteckt gehen D+/D− der Sockel-Buchse an den ESP (J3 Pin 12 = GPIO13 = D+, J3 Pin 11 = GPIO12 = D−), abgezogen läuft nur der Strom. Zum ESP führt eine dritte 1×2-Stiftleiste an der Zungenspitze (ESP D+/D−). Details zu Platine, Anschlüssen und Bestellung: [docs/hardware/platine/README.md](docs/hardware/platine/README.md). Mit Netzteil ist es egal, ob es steckt. Zum Flashen über die Buchse am ESP-Board das Datenkabel abziehen, damit nicht zwei USB-Hosts an denselben Leitungen hängen.
- **OpenRGB:** Unter *Settings → Serial Devices* (je nach Version *LED Strip*) ein Gerät anlegen: COM-Port des Controllers, Protokoll **Adalight**, 144 LEDs, Baudrate beliebig (z. B. 115200). Danach OpenRGB neu starten. Prismatik und Hyperion funktionieren mit Adalight genauso.
- **Strom:** Ein PC-Anschluss liefert weniger als ein Netzteil (USB-C meist 1,5 A, mit PD auch 3 A). Die **Stromgrenze** in der Weboberfläche passend einstellen, z. B. 1200 mA an einem 1,5-A-Anschluss.

Der Schalter **PC-Sync** gilt auch für USB, auf dem Display steht dann „PC-Sync Adalight USB“.

## Stromgrenze

Die Firmware begrenzt die Helligkeit so, dass der berechnete Strom die eingestellte Grenze nicht überschreitet. Startwert ist 2400 mA (`include/config.h`), passend zum USB-C-Netzteil 5 V / 3 A. Farbige Effekte laufen damit in voller Helligkeit, nur Vollweiß auf allen LEDs wird gedimmt. War schon ein anderer Wert gespeichert, stellst du ihn in der Weboberfläche auf 2400 mA. Mit einem stärkeren Netzteil (z. B. USB-C PD 12 V und Step-down auf 5 V / 6 A) kannst du auf etwa 85 % von dessen Strom erhöhen.

Nach dem Einstecken bleiben die LEDs dunkel, bis das WLAN verbunden ist (ohne WLAN höchstens 10 Sekunden), und werden dann langsam heller. So fallen der WLAN-Start und der Strom der LEDs normalerweise nicht zusammen. Auch die WLAN-Sendeleistung ist etwas gesenkt (15 statt rund 20 dBm, `WIFI_TX_POWER` in `include/config.h`), das macht die Stromspitzen kleiner. Reicht der Empfang nicht, dort wieder erhöhen. An einem PC-Anschluss kann der Ständer beim Einstecken trotzdem zweimal starten, danach läuft er normal.

## Selbsttest und Seriennummer (Fertigung)

**Selbsttest** starten: in der Weboberfläche **Einstellungen → Wartung → Selbsttest starten** oder im seriellen Monitor (115200 Baud) mit dem Befehl `selftest`. Ablauf, jeweils mit Anzeige am Display:

1. Alle LEDs leuchten je 1,5 s rot, grün, blau und weiß, danach läuft ein weißer Lichtpunkt einmal über den Streifen. Das prüft man mit dem Auge: Fehlt eine Farbe, sind Datenleitung oder LEDs defekt. Bleibt der Punkt stehen, ist der Streifen ab dort unterbrochen.
2. **Touch:** Display antippen (15 s Zeit, das alte 1,3-Zoll-Board hat keinen Touch und überspringt das).
3. **Taste:** BOOT-Taste drücken und loslassen (15 s Zeit).
4. **Drucksensor und Mikrofon** (nur 1,9-Zoll-Board): 10 s lang den Drucksensor drücken und sprechen oder klatschen. Das Display zeigt beide Werte wie ein Multimeter als Zahl (Druck in mV nach Nullpunkt, Mikrofon-Lautstärke 0–255) und darunter als Kurve wie ein Oszilloskop: orange der Druck mit gestrichelter Schaltschwelle (`HP_ON_MV`), blau das Mikrofon. „ok“ heißt: Der Druck lag einmal über der Schaltschwelle, und das Mikrofon war mindestens `MIC_TEST_LEVEL` (60) laut. Liefert das Mikrofon keine Daten, steht dort „fehler“. Der Schritt prüft also den fertigen Ständer mit Sockel-Platine: Ein 1,9-Zoll-Board ohne angeschlossenen Drucksensor und Mikrofon besteht den Test nicht.
5. **Lagesensor:** wird selbst gemessen und muss in Ruhe etwa 1 g ergeben (0,8–1,2 g).

Das Ergebnis steht 30 s am Display (Tippen oder BOOT-Taste beendet früher), in der Weboberfläche und im seriellen Monitor als eine Zeile, z. B. `SELBSTTEST BESTANDEN touch=ok taste=ok lage=ok g=1.01 druck=ok/3150 mikro=ok/142 sn=KS-2026-0001 fw=…` (hinter dem Schrägstrich die Höchstwerte). Der Streifen leuchtet dabei schwach grün (bestanden) oder rot (Fehler). Das letzte Ergebnis speichert der Ständer mit Datum (wenn die Uhrzeit aus dem Internet schon bekannt ist) im Bereich `fctry`; es steht unter **Info → Gerät → Letzter Selbsttest** und bleibt auch bei Werkseinstellungen erhalten. „Bestanden“ heißt: Touch, Taste, Drucksensor und Mikrofon haben reagiert, und der Lagesensor misst etwa 1 g. Die LEDs bewertet der Prüfer selbst. Während des Tests laufen WLAN und Weboberfläche weiter, die LEDs zeigen nur die Testbilder.

**Seriennummer:** wird einmal in der Fertigung über USB vergeben, im seriellen Monitor mit `sn KS-2026-0001` (1–20 Zeichen: Buchstaben, Ziffern, `-`, `_`, `.`). Sie liegt in einem eigenen Flash-Bereich (`fctry`) und bleibt auch bei Werkseinstellungen erhalten. Ein zweites `sn …` wird abgelehnt; korrigieren nur mit `sn! <neue Nummer>`. Die Folge „Ada“ ist nicht erlaubt (Kennung des PC-Sync über USB). Die Befehle brauchen kein Passwort, wer am USB-Anschluss ist, hat ohnehin Zugriff auf das Gerät. Anzeigen: `sn` im Monitor, **Info → Gerät → Seriennummer** in der Weboberfläche, `/api/info` (Feld `sn`) und das Selbsttest-Ergebnis. Weitere Befehle: `info` (Firmware, Board, Seriennummer, MAC-Adresse) und `hilfe`.

Für die Fertigung den Flash vor dem ersten Aufspielen ganz löschen (PlatformIO: *Platform → Erase Flash*, oder `esptool.py erase_flash`). Ältere Prototypen hatten an der Stelle des Bereichs `fctry` früher ihre Einstellungen; ohne Löschen bleiben dort alte Daten liegen.

## Firmware-Update über die Weboberfläche

1. Nur für getaggte Stände: Den Commit in Fork taggen (Rechtsklick auf den Commit → „New Tag…“, z. B. `V1.0.0`) und den Tag pushen. Dann in VS Code unter *PlatformIO → Project Tasks → env → Custom* **Update-Datei erzeugen** ausführen. Danach liegt im Projektordner unter `update/` die Datei `LED-Kopfhoerer_LCD19_V1.0.0.bin` (altes 1,3-Zoll-Board: `_LCD13_`). Das ist die normale `firmware.bin` mit sprechendem Namen (`tools/update_file.py`). Hat der Commit keinen Tag oder gibt es nicht eingecheckte Änderungen, bricht die Aufgabe mit einer Meldung ab und erzeugt keine Datei. So ist jede Update-Datei einem Tag zugeordnet. Prototypen flasht man weiter wie gewohnt mit Build/Upload per USB oder WLAN.
2. In der Weboberfläche **Einstellungen → Wartung → Datei wählen**, die Datei auswählen und **Update installieren**. Der Ständer fragt dann am Display **„Update?“**: dort **Erlauben** tippen (altes 1,3-Zoll-Board: BOOT-Taste kurz drücken). Ohne Antwort innerhalb von 60 s oder mit **Ablehnen** wird nichts hochgeladen. Erst nach der Bestätigung beginnt der Upload; so kann niemand im WLAN ohne Zugriff auf den Ständer eine Firmware aufspielen.
3. Ein Balken zeigt den Upload in Prozent, das Display den Fortschritt mit Balken, Prozentzahl und dem kreisenden Warte-Symbol in der Kopfhörer-Grafik. Danach prüft der Ständer die Datei, startet neu, und die Seite lädt sich neu. Die neue Version steht unter **Info → Gerät → Firmware**.

Geprüft wird vorher: die Datei passt in den freien Firmware-Speicher (sonst Meldung mit beiden Größen, noch bevor das Display fragt), der Name enthält die Board-Kennung (`_LCD19_` bzw. `_LCD13_`, deshalb die Datei nicht umbenennen), es ist eine Firmware für den ESP32-C6, und die Prüfsumme stimmt. Bei einem Fehler bleibt die alte Firmware aktiv. Die Partitionstabelle ändert ein Update nicht; dafür bleibt USB nötig.


## Update über WLAN aus VS Code (nur Testbetrieb)

Die normale Firmware nimmt kein Update direkt aus VS Code an (dafür gibt es die Weboberfläche). Für den Testbetrieb gibt es zwei zusätzliche Umgebungen, die nur lokal existieren:

1. `test_ota.example.ini` nach `test_ota.ini` kopieren (wird nicht eingecheckt) und dort ein eigenes Passwort eintragen.
2. VS Code neu laden. Unten in der Statusleiste gibt es jetzt `env:test-usb` und `env:test-ota`.
3. Einmal `env:test-usb` wählen und per USB hochladen. Diese Firmware nimmt Updates per WLAN an.
4. Ab dann `env:test-ota` wählen und **Upload** klicken. Die Firmware geht per WLAN auf den Ständer, das Display zeigt „Update…“.

Findet der PC `led-kopfhoerer.local` nicht, in `test_ota.ini` bei `host` die IP-Adresse vom Display eintragen. Fragt die Windows-Firewall beim ersten Mal nach Python, für private Netzwerke zulassen. Ohne `test_ota.ini` gibt es die Test-Umgebungen nicht, und die Firmware bleibt ohne Update per WLAN.

## API

Alle Anfragen, die etwas ändern (POST), brauchen das Gerätepasswort im Kopf `X-Key`, sonst kommt 401. Ausnahmen: `/api/wifi` und `/api/scan` über das Einrichtungs-WLAN, `/json/state` bei eingeschaltetem Schalter für Home Assistant/WLED-App.

| Methode | Pfad | Zweck |
|---|---|---|
| GET | `/api/state` | aktueller Zustand als JSON (dazu `nActive` = Nachtmodus gerade aktiv, `time` = Uhrzeit am Ständer, `hpAvail` = Board hat den Sensoreingang, `hpOn` = Kopfhörer liegt auf, `hpMv` = Messwert des Sensors minus Nullpunkt, `hpZero` = Nullpunkt in mV, `micOk` = Mikrofon liefert Daten, `clim` = Klimasensor gefunden, `climOff` = Abgleich in Zehntelgrad, nur mit Sensor `temp` in °C und `hum` in %) |
| POST | `/api/state` | Felder `on`, `bri`, `fx`, `pal`, `spd`, `int`, `c1`, `c2` (`#rrggbb`), `ma`, `sync`, `argb`, `rot` (0–3, 4 = Auto), `matter` (0/1, startet neu), `wled` (0/1, WLED-Schnittstelle ohne Passwort), `night` (0/1), `nFrom`/`nTo` (Minuten ab Mitternacht), `nBri` (0–255, 0 = aus), `hp` (0/1, ohne Kopfhörer dimmen), `hpBri` (0–255), `hpTare` (1 = jetzigen Messwert als Nullpunkt, 0 = Nullpunkt löschen), `climOff` (−100 bis 100, Abgleich des Klimasensors in Zehntelgrad) |
| GET | `/api/info` | Firmware-Version (`fw`), Seriennummer (`sn`, leer = keine), letzter Selbsttest (`stLast`: -1 keiner, 0 nicht bestanden, 1 bestanden; `stTime` Unixzeit, 0 = ohne Datum), Platz für Updates in Byte (`fwMax`), Effekt- und Palettennamen, Netzwerkdaten |
| POST | `/api/matter/unpair` | Matter-Kopplung löschen, danach Neustart |
| POST | `/api/login` | prüft nur das Passwort (200 oder 401) |
| POST | `/api/password` | neues Gerätepasswort, Feld `new` (8–32 Zeichen) |
| POST | `/api/factory-reset` | Werkseinstellungen, danach Neustart (Seriennummer bleibt) |
| POST | `/api/selftest` | Selbsttest starten (409, wenn er schon läuft) |
| GET | `/api/selftest` | Stand des Selbsttests: `running`, `step` (`idle`, `leds`, `touch`, `button`, `hpmic`, `result`), `done` (ein Ergebnis liegt vor), `passed`, je Prüfung `touch`/`button`/`hp`/`mic`/`sensor` (`ok`, `fehlt`, `fehler`, `-`), `g`, Höchstwerte `hpMax` (mV) und `micMax` |
| POST | `/api/update/ask?size=` | prüft die Dateigröße (413, wenn zu groß), fragt dann am Display „Update?“, liefert `token` (409, wenn schon eine Frage läuft) |
| GET | `/api/update/answer?t=` | Antwort für dieses Token: 1 erlaubt, -1 abgelehnt/abgelaufen, 0 offen |
| POST | `/api/update?t=&size=` | Firmware-Update: Formular-Upload einer `.bin` (Name mit `_LCD19_`/`_LCD13_`), nur nach Erlauben, danach Neustart |
| GET | `/api/live` | aktuelle LED-Farben als Hex-Text, 6 Zeichen je LED |
| GET | `/api/mic` | Mikrofon: `ok` (liefert Daten), `lvl` (Pegel 0–255), `b` (8 Bänder 63 Hz…15 kHz, je 0–255); nur aktiv, solange der Effekt „Musik“ läuft |
| GET | `/api/climate?h=1` | Verlauf des Klimasensors, `h=1` oder `h=24`: `step` (Sekunden je Wert), `max` (Plätze), `age` (Sekunden seit dem Ende des neuesten Werts), `t` und `h` (Zehntelgrad und Zehntelprozent, ältester Wert zuerst, `null` = Lücke) |
| GET/POST | `/api/presets` | Presets als JSON (POST-Feld `data`) |
| GET | `/json`, `/json/si`, `/json/info`, `/json/state`, `/json/eff`, `/json/pal`, `/presets.json` | WLED-kompatible Abfrage |
| POST | `/json/state` | WLED-kompatibel setzen: `on`, `bri`, `ps`, `udpn.recv`, `seg` mit `col`, `fx`, `sx`, `ix`, `pal` |

Beispiel: `curl -X POST -H "X-Key: K7QM3RXA" -d "fx=11&bri=200" http://led-kopfhoerer.local/api/state`

## 3D-Vorschau in Blender und Effekt-Simulation

Der Ständer lässt sich in Blender als 3D-Modell anzeigen, mit jeder der 144 LEDs als eigenem Leuchtpunkt und dem Startbild auf dem Display. Die Farben kommen live vom echten Ständer (`/api/live`) oder aus einer Simulation auf dem PC, die dieselbe `src/effects.cpp` wie die Firmware rechnet. So sieht man neue Effekte am Modell, ohne zu flashen. Start per Klick in VS Code (unten `env:sim` wählen, dann PlatformIO → Project Tasks → Custom → „Simulation in Blender starten“). Schritt-für-Schritt-Anleitung mit Bildern: [`docs/simulation.md`](docs/simulation.md). Technik: [`tools/blender/README.md`](tools/blender/README.md) und [`tools/sim/README.md`](tools/sim/README.md). Aus derselben Szene entstehen auch zwei kurze Videos (360°-Drehung und Montage), siehe [Videos rendern](tools/blender/README.md#videos-rendern-linkedin-serie-ki-als-projektpartner).

## Aufbau des Codes

| Datei | Inhalt |
|---|---|
| `include/config.h` | Pins, LED-Anzahl, Stromgrenze, Hostname |
| `tools/version.py` | schreibt beim Bauen die Versionskennung nach `include/fw_version.h` (nicht eingecheckt) |
| `tools/update_file.py` | Aufgabe „Update-Datei erzeugen“: legt für getaggte Stände die Update-Datei in `update/` an (nicht eingecheckt) |
| `src/main.cpp` | Ablauf, Bildrate, Ein-/Ausblenden, BOOT-Taster |
| `src/effects.cpp` | alle Effekte und Paletten |
| `src/net.cpp` | WLAN, Einrichtungs-WLAN, Webserver, mDNS, OTA, Firmware-Update per Weboberfläche |
| `src/realtime.cpp` | PC-Sync: Empfang von DDP, E1.31 und WLED-UDP, Adalight über USB, Textbefehle über USB |
| `src/wled_api.cpp` | WLED-kompatible JSON-Schnittstelle für Home Assistant und WLED-App |
| `src/matter_dev.cpp` | Matter-Lampe und Klimawerte für Apple Home & Co., Koppel-Code und QR-Inhalt |
| `src/sensors.cpp` | Platine v2: Kopfhörer-Erkennung (FSR an GPIO0) und I2S-Mikrofon für den Effekt „Musik“ mit Spektrum für die Weboberfläche |
| `src/argb_in.cpp` | ARGB-Eingang: liest das Mainboard-Signal per RMT an GPIO23 mit |
| `web/index.html` | Weboberfläche (Quelle) |
| `src/webui_index.h` | daraus erzeugt mit `python tools/web2h.py`, nicht von Hand ändern |
| `src/webui.h` | Einrichtungsseite |
| `src/display.cpp` | Anzeige auf dem LCD, passt sich an Hoch- und Querformat an |
| `src/logo.cpp` | Startbild (Kopfhörer mit Regenbogen-Bügel), auch für die PC-Simulation |
| `src/touch.cpp` | Touch: Tippen (oben/unten) und Wischen erkennen |
| `src/imu.cpp` | Lagesensor: Displaydrehung „Auto“ nach der Schwerkraft |
| `src/climate.cpp` | Optionaler Raumklima-Sensor SHT31-D am I²C-Bus |
| `src/settings.cpp` | Speichern der Einstellungen und WLAN-Daten im Flash, Seriennummer im Bereich `fctry` |
| `src/selftest.cpp` | Selbsttest für die Fertigung (LEDs, Touch, Taste, Lagesensor) |
| `tools/sim/` | PC-Simulation der Effekte (`env:sim`), rechnet mit derselben `src/effects.cpp` |
| `tools/blender/` | Ständer als 3D-Szene in Blender, LEDs live vom Ständer oder aus der Simulation, Video-Skripte |
| `CLAUDE.md` | Regeln und Kurzüberblick für KI-Sitzungen (Claude Code): Zusammenarbeit, harte Regeln, Aufbau, Bauen |

## Lizenz

© 2026 Matthias Steis. Lizenz: [CC BY-NC-SA 4.0](LICENSE.md). Nachbau und Änderungen sind mit Namensnennung für nicht kommerzielle Zwecke erlaubt, Verkauf nur mit Erlaubnis. Fremde Bestandteile und ihre Lizenzen stehen in [LICENSE.md](LICENSE.md).
