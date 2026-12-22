[🇬🇧 English](README.en.md) | 🇩🇪 Deutsch

# WordClock

<a href="https://wiki.noahprojects.de"><picture>
  <source media="(prefers-color-scheme: dark)" srcset="pics/noahprojects-logo-dark.png">
  <img src="pics/noahprojects-logo-light.png" alt="noahprojects" height="40">
</picture></a>

**WordClock by noahprojects**

<img src="pics/wordclock-webpage-light.png" alt="Weboberfläche im hellen Modus, links am Desktop, rechts am Smartphone"/>
<img src="pics/wordclock-webpage-dark.png" alt="Weboberfläche im dunklen Modus, links am Desktop, rechts am Smartphone"/>

Firmware für eine WordClock mit Wemos D1 Mini und WS2812B-LED-Streifen. Voreingestellt ist eine 11 × 11-Front ohne separate Minuten-LEDs (121 LEDs, LED 0 unten links, Reihen im Mäander), Datenpin GPIO2 (D4).

## Funktionen

- **Weboberfläche** schlicht und übersichtlich, mit Live-Vorschau der Front, hellem und dunklem Modus (folgt dem System, per Sonne/Mond umschaltbar), in sieben Sprachen
- **Eigener Access Point** `Wordclock` neben dem Heim-WLAN: immer an, 10 Minuten nach dem Start, nur ohne Heim-WLAN oder aus. Wer sich verbindet, landet direkt in der Weboberfläche
- **Farben:** Farbrad mit Helligkeit, Farbtemperatur und Favoriten. Farbmodi einfarbig, „Polychrom“ (Verlauf von Haupt- zu Zweitfarbe) und „Zufällig pro Wort“. RGB- und RGBW-LEDs
- **Modi:** WordClock, Digitaluhr, Laufschrift, Symbole, Farbe, Regenbogen, Feuer, Sekundenanzeige und Sekundenrahmen
- **Übergänge** zwischen den Minuten, z. B. Rollen, Überblenden, Laser, Matrix-Regen oder Feuerwerk
- **Helligkeit** nach Uhrzeit, in acht Zeitfenstern
- **WLAN-Setup:** Beim ersten Start öffnet die Uhr das WLAN `WordClock-Setup` mit einer Einrichtungsseite im Design der Weboberfläche
- **Offline einstellen:** Über das Einrichtungsportal lassen sich Uhrzeit (vom Smartphone), Farbe, Frontlayout und Bauart ganz ohne Heimnetz einstellen, eine RTC hält die Zeit bei Stromausfall
- **15 Sprachen und Dialekte** mit über 30 Frontlayouts
- **Home Assistant** über MQTT mit Auto-Discovery
- **Updates** über die Flash-Seite oder die Weboberfläche

<p align="center">
<img src="pics/ModeWordclock.png" alt="Wordclock" width="300"/> <img src="pics/ModeDigitalClock.gif" alt="DigitalClock" width="300"/>
<img src="pics/ModeColors.gif" alt="Colors" width="300"/> <img src="pics/ModeRainbow.gif" alt="Rainbow" width="300"/>
<img src="pics/ModeSymbol.gif" alt="Symbol" width="300"/> <img src="pics/ModeSeconds.gif" alt="Seconds" width="300"/>
<img src="pics/ModeScrollingText.gif" alt="ScrollingText" width="300"/> <img src="pics/Animation.gif" alt="Animation" width="300"/>
<img src="pics/SecondsInFrame.gif" alt="FrameSeconds" width="300"/>
</p>

## Installation

Die Firmware wird über die **[Flash-Seite](https://noahprojectsde.github.io/wordclock-flasher/)** direkt aus dem Browser aufgespielt, ohne Software zu installieren:

1. Wemos D1 Mini per USB-Datenkabel anschließen.
2. [Flash-Seite](https://noahprojectsde.github.io/wordclock-flasher/) in Chrome oder Edge öffnen und **Neu installieren** wählen.
3. Für spätere Updates dort **Update** wählen, die Einstellungen bleiben erhalten.

Details: [Installation](docs/Installation.md)

## WLAN-Setup

<img src="pics/wordclock-setup-portal-light.png" alt="WLAN-Setup am Smartphone: Startseite, WLAN-Auswahl und Uhr ohne WLAN einstellen"/>

1. Mit dem WLAN `WordClock-Setup` verbinden, die Einrichtungsseite öffnet sich automatisch.
2. **WLAN einrichten** wählen und das Heim-WLAN eintragen. Alternativ mit **Uhr ohne WLAN einstellen** Uhrzeit, Farbe und Front direkt setzen.
3. Danach ist die Weboberfläche unter http://wordclock.local oder der angezeigten IP-Adresse erreichbar.
4. Zusätzlich hat die Uhr ihr eigenes WLAN `Wordclock` (Passwort `word1234clock!`, unter *Einstellungen → Eigener Access Point* änderbar), dann unter http://4.3.2.1.

Details: [Einrichtung](docs/Einrichtung.md)

## Fernwartung

Die Uhren verschenke ich und warte sie aus der Ferne. Dafür baut jede Uhr ab Werk eine verschlüsselte MQTT-Verbindung zu `mqtt.noahprojects.de:8883` auf (eigene CA, fest in der Firmware). Beim ersten Kontakt meldet sie sich mit einer Geräte-ID (`wc-` + Chip-ID) und einem zufälligen Passwort an, das nur im EEPROM der Uhr liegt.

- Die Uhr sendet: Firmware-Version, IP, WLAN-Name, Signalstärke, Laufzeit, freien RAM, Farbe, Helligkeit nach Tageszeit, Modus des eigenen Access Points.
- Ich kann: Farbe, Helligkeit und Access-Point-Modus setzen, neu starten, ein Firmware-Update aus den Releases dieses Repos auslösen und die Uhr zum Finden dreimal weiß blinken lassen.
- Status steht in der Weboberfläche unter *Einstellungen → Eigener Access Point*.
- Home Assistant über MQTT ist davon getrennt und bleibt unverändert.

## Dokumentation

| Seite | Inhalt |
|---|---|
| [Installation](docs/Installation.md) | Firmware aufspielen und aktualisieren |
| [Einrichtung](docs/Einrichtung.md) | WLAN-Setup, eigenes WLAN der Uhr, Zurücksetzen |
| [Weboberfläche](docs/Weboberflaeche.md) | Alle Tabs und Einstellungen |
| [Hardware](docs/Hardware.md) | Bauteile, Verdrahtung, Pins |
| [Smart Home](docs/SmartHome.md) | Home Assistant über MQTT |
| [Fehlersuche](docs/Fehlersuche.md) | Häufige Probleme und Lösungen |
| [Anleitung (PDF)](docs/Anleitung.pdf) | Alles zusammen zum Ausdrucken |
| [Changelog](CHANGELOG.md) | Änderungen je Version |

## Credits und Lizenz

Dieses Projekt basiert auf [Multilayout-ESP-Wordclock](https://github.com/ESPWortuhr/Multilayout-ESP-Wordclock) von ESPWortuhr und allen Mitwirkenden. Die Weboberfläche, das WLAN-Setup, der Access Point und die Voreinstellungen wurden für diese Version überarbeitet.

BSD-3: Die Software darf frei verwendet, verändert und weitergegeben werden, solange der Copyright-Hinweis erhalten bleibt. Details in [LICENSE](LICENSE).

---

WordClock by noahprojects · [wiki.noahprojects.de](https://wiki.noahprojects.de)
