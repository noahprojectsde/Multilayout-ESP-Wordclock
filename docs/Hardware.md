# Hardware

[Übersicht](../README.md) · [Installation](Installation.md) · [Einrichtung](Einrichtung.md) · [Weboberfläche](Weboberflaeche.md) · **Hardware** · [Smart Home](SmartHome.md) · [Fehlersuche](Fehlersuche.md)

## Teile

- Wemos D1 Mini (ESP8266)
- WS2812B-LED-Streifen, 121 LEDs für die 11 × 11-Front
- Netzteil 5 V, mindestens 2 A
- Optional: DS3231-Echtzeituhr für den Betrieb ohne WLAN
- Optional: Taster für Power, Modus und Geschwindigkeit

## Anschluss

| Signal | D1 Mini |
| :--- | :--- |
| LED-Daten | **D4** (GPIO2) |
| LED 5 V / GND | 5 V / GND des Netzteils |
| DS3231 SDA / SCL | D2 / D1 |

<img src="../pics/Schematic.png" alt="Anschlussbeispiel" width="600"/>

Der D1 Mini liefert 3,3 V, die LEDs erwarten 5 V-Pegel. Meist funktioniert es direkt. Für ein sicheres Signal wird die erste LED über eine Diode in der 5 V-Leitung versorgt (Details in der [Anleitung](Anleitung.pdf), Kapitel *Pegelanpassung*).

## Front

Voreingestellt ist die 11 × 11-Front ohne separate Minuten-LEDs:

```
ESKISTLFÜNF
ZEHNZWANZIG
DREIVIERTEL
TGNACHVORJM
HALBXZWÖLFP
ZWEINSIEBEN
KDREIRHFÜNF
ELFNEUNVIER
WACHTZEHNRS
BSECHSFMUHR
EVFXRNZSLPI
```

Die unterste Zeile gehört zu keinem Wort und bleibt dunkel. Einzelminuten werden nicht angezeigt.

LED 0 sitzt **unten links**, die Reihen laufen im Mäander (Schlangenlinie) nach oben. Andere Fronten und Verdrahtungen werden in der Weboberfläche unter *Anzeige* eingestellt.

## Taster

Taster werden gegen GND geschaltet und unter *Einstellungen* → *Hardware-Pins* einer GPIO-Nummer zugeordnet (255 = aus).

| Taster | kurz | lang |
| :--- | :--- | :--- |
| Power | an / aus | |
| Modus | nächster Modus | nächster Übergang |
| Speed | Helligkeit | Farbton |
