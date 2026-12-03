# Smart Home

[Übersicht](../README.md) · [Installation](Installation.md) · [Einrichtung](Einrichtung.md) · [Weboberfläche](Weboberflaeche.md) · [Hardware](Hardware.md) · **Smart Home** · [Fehlersuche](Fehlersuche.md)

Die Uhr spricht MQTT und meldet sich in Home Assistant per Auto-Discovery an.

1. Weboberfläche → *Smart Home*: MQTT aktivieren, Server, Port, Benutzer, Passwort, Client-ID und Topic (Standard `wordclock`) eintragen und speichern.
2. **Sende HA Discovery** drücken. Die Uhr erscheint in Home Assistant als MQTT-Gerät mit Licht-Entität und weiteren Steuerelementen.

Voraussetzung ist ein erreichbarer MQTT-Broker und aktivierte MQTT-Discovery in Home Assistant.

## Was sich steuern lässt

- Ein / Aus, Helligkeit, Farbe
- Effekt: `Wordclock`, `Seconds`, `Digitalclock`, `Scrollingtext`, `Rainbowcycle`, `Rainbow`, `Fire`, `Color`, `Symbol`
- Laufschrift und Übergänge

Ein Helligkeitsbefehl setzt Primär- und Sekundärfarbe gemeinsam. Ein Farbbefehl ändert nur die Primärfarbe. Beim Einschalten kommt die vorherige Helligkeit zurück.
