# Fehlersuche

[Übersicht](../README.md) · [Installation](Installation.md) · [Einrichtung](Einrichtung.md) · [Weboberfläche](Weboberflaeche.md) · [Hardware](Hardware.md) · [Smart Home](SmartHome.md) · **Fehlersuche**

| Problem | Lösung |
| :--- | :--- |
| Flash-Seite findet den D1 Mini nicht | Anderes USB-Kabel (Datenkabel) probieren, Chrome oder Edge verwenden. Unter Windows ggf. den CH340-Treiber installieren. |
| `WordClock-Setup` ist nicht sichtbar | Die Uhr ist schon eingerichtet. Weboberfläche über http://wordclock.local oder das WLAN `Wordclock` (http://4.3.2.1) öffnen, dort unter *Einstellungen* → *Wi-Fi / WLAN* neu konfigurieren. |
| http://wordclock.local öffnet nicht | Manche Geräte und Router unterstützen kein mDNS. Die beim Start angezeigte IP-Adresse verwenden. |
| LEDs bleiben dunkel | 5 V und GND prüfen, Datenleitung an D4, Pfeilrichtung des Streifens beachten. |
| Wörter leuchten an der falschen Stelle | Unter *Anzeige* Spiegeln, Drehen und Mäander zur Verdrahtung passend einstellen. |
| Farben stimmen nicht | Unter *Einstellungen* den LED-Typ (Farbreihenfolge) ändern. |
| Uhrzeit falsch | Zeitserver und Zeitzone unter *Einstellungen* prüfen. Ohne WLAN die Uhrzeit manuell setzen. |
| Uhr hängt nach einem Update | Über die [Flash-Seite](https://noahprojectsde.github.io/wordclock-flasher/) mit **Neu installieren** neu aufspielen. |
