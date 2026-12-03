[🇬🇧 English](README.en.md) | 🇩🇪 Deutsch

# WordClock

**WordClock by noahprojects**

<img src="pics/wordclock-webpage-light.png" alt="Weboberfläche im hellen Modus, links am Desktop, rechts am Smartphone"/>
<img src="pics/wordclock-webpage-dark.png" alt="Weboberfläche im dunklen Modus, links am Desktop, rechts am Smartphone"/>

Firmware für eine WordClock mit ESP8266, ESP32 oder ESP32-C3 und einem LED-Streifen (WS2812 oder SK6812). Voreingestellt ist eine 11 × 11-Front ohne separate Minuten-LEDs (121 LEDs, LED 0 unten links, Reihen im Mäander) an einem Wemos D1 Mini, Datenpin GPIO2 (D4).

## Funktionen

- **Weboberfläche** schlicht und übersichtlich, mit Live-Vorschau der Front, hellem und dunklem Modus (folgt dem System, per Sonne/Mond umschaltbar), in sieben Sprachen
- **Eigener Access Point** `Wordclock` neben dem Heim-WLAN: immer an, 10 Minuten nach dem Start, nur ohne Heim-WLAN oder aus. Wer sich verbindet, landet direkt in der Weboberfläche
- **Farben:** Farbrad mit Helligkeit, Farbtemperatur und Favoriten. Farbmodi einfarbig, „Polychrom“ (Verlauf von Haupt- zu Zweitfarbe) und „Zufällig pro Wort“. RGB- und RGBW-LEDs
- **Modi:** WordClock, Digitaluhr, Laufschrift, Symbole, Farbe, Regenbogen, Feuer, Sekundenanzeige und Sekundenrahmen
- **Übergänge** zwischen den Minuten, z. B. Rollen, Überblenden, Laser, Matrix-Regen oder Feuerwerk
- **Helligkeit** nach Uhrzeit, in acht Zeitfenstern
- **Offline einstellen:** Über das Einrichtungsportal lassen sich Uhrzeit (vom Smartphone), Farbe, Frontlayout und Bauart ganz ohne Heimnetz einstellen, eine RTC hält die Zeit bei Stromausfall
- **15 Sprachen und Dialekte** mit über 30 Frontlayouts
- **Home Assistant** über MQTT mit Auto-Discovery
- **Updates** über die Weboberfläche ohne Kabel

<p align="center">
<img src="pics/ModeWordclock.png" alt="Wordclock" width="300"/> <img src="pics/ModeDigitalClock.gif" alt="DigitalClock" width="300"/>
<img src="pics/ModeColors.gif" alt="Colors" width="300"/> <img src="pics/ModeRainbow.gif" alt="Rainbow" width="300"/>
<img src="pics/ModeSymbol.gif" alt="Symbol" width="300"/> <img src="pics/ModeSeconds.gif" alt="Seconds" width="300"/>
<img src="pics/ModeScrollingText.gif" alt="ScrollingText" width="300"/> <img src="pics/Animation.gif" alt="Animation" width="300"/>
<img src="pics/SecondsInFrame.gif" alt="FrameSeconds" width="300"/>
</p>

## Installation

Am einfachsten über den **[Web-Installer](https://noahprojectsde.github.io/wordclock-flasher/)**: Wemos D1 Mini per USB anschließen, in Chrome oder Edge öffnen, installieren. Die Firmware kommt aus dem neuesten [Release](https://github.com/noahprojectsde/Multilayout-ESP-Wordclock/releases).

Selbst bauen mit PlatformIO:

```sh
git clone https://github.com/noahprojectsde/Multilayout-ESP-Wordclock
cd Multilayout-ESP-Wordclock
pio run -e ESP8266 -t upload
```

## Einrichtung

1. Mit dem WLAN `WordClock-Setup` verbinden und im Portal das Heim-WLAN eintragen, oder dort ohne WLAN Uhrzeit, Farbe und Front einstellen.
2. Die Weboberfläche unter http://wordclock.local oder der angezeigten IP-Adresse öffnen.
3. Zusätzlich ist die Uhr über ihr eigenes WLAN `Wordclock` erreichbar (Passwort `word1234clock!`, unter *Einstellungen → Eigener Access Point* änderbar), dann unter http://4.3.2.1.

## Dokumentation

- **[Anleitung (PDF)](docs/Anleitung.pdf):** Installation, Hardware, Pins, Weboberfläche, Fehlersuche
- **[Changelog](CHANGELOG.md):** Änderungen je Version
- **[Wiki des Originalprojekts](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock/wiki):** ausführliche Beschreibung aller Frontlayouts, der Konfiguration und von MQTT

## Credits und Lizenz

Dieses Projekt basiert auf [Multilayout-ESP-Wordclock](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock) von ESPWortuhr und allen Mitwirkenden. Die Weboberfläche, der Access Point und die Voreinstellungen wurden für diese Version überarbeitet.

BSD-3: Die Software darf frei verwendet, verändert und weitergegeben werden, solange der Copyright-Hinweis erhalten bleibt. Details in [LICENSE](LICENSE).

---

WordClock by noahprojects · [noahprojects.de](https://noahprojects.de)
