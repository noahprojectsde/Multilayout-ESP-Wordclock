# Einrichtung

[Übersicht](../README.md) · [Installation](Installation.md) · **Einrichtung** · [Weboberfläche](Weboberflaeche.md) · [Hardware](Hardware.md) · [Smart Home](SmartHome.md) · [Fehlersuche](Fehlersuche.md)

<img src="../pics/wordclock-setup-portal-light.png" alt="WLAN-Setup: Startseite, WLAN-Auswahl und Einstellungen ohne WLAN"/>

## WLAN-Setup

Beim ersten Start öffnet die Uhr das offene WLAN **`WordClock-Setup`**. Nach dem Verbinden öffnet sich die Einrichtungsseite von selbst. Falls nicht, im Browser `http://192.168.4.1` aufrufen.

1. **WLAN einrichten** wählen und das Heim-WLAN in der Liste antippen.
2. Passwort eingeben und **Speichern und verbinden**.
3. Die Uhr verbindet sich und zeigt ihre IP-Adresse als Laufschrift.
4. Die Weboberfläche ist jetzt unter **http://wordclock.local** oder der angezeigten IP-Adresse erreichbar.

Klappt die Verbindung nicht, zum Beispiel wegen eines Tippfehlers im Passwort, erscheint `WordClock-Setup` nach kurzer Zeit wieder.

## Ohne WLAN

Unter **Uhr ohne WLAN einstellen** lassen sich Uhrzeit (wird vom Smartphone übernommen), Farbe, Frontlayout und Bauart setzen. **Ohne WLAN weiter** beendet das Setup, die Uhr läuft dann ohne Netzwerk. Eine DS3231-Echtzeituhr hält die Zeit bei Stromausfall.

## Eigenes WLAN der Uhr

Zusätzlich zum Heim-WLAN öffnet die Uhr das WLAN **`Wordclock`**:

| | |
| :--- | :--- |
| Passwort | `word1234clock!` |
| Adresse | http://4.3.2.1 (öffnet sich nach dem Verbinden meist von selbst) |
| Einstellungen | Weboberfläche → *Einstellungen* → *Eigener Access Point* |

Der Access Point kann immer an sein, nur in den ersten 10 Minuten nach dem Start, nur ohne Heim-WLAN oder aus. Das Passwort wird dort über **Passwort ändern** gesetzt (8 bis 29 Zeichen). Der Name `Wordclock` ist fest.

## Anderes WLAN oder Zurücksetzen

- **Anderes WLAN:** *Einstellungen* → *Wi-Fi / WLAN* → **Konfigurieren**. Die Uhr öffnet wieder `WordClock-Setup`.
- **Neustart / Werkseinstellungen:** *Einstellungen* → *Neu starten / Zurücksetzen*.
- **Komplett neu:** Über die [Flash-Seite](https://noahprojectsde.github.io/wordclock-flasher/) mit **Neu installieren**, dabei werden auch die WLAN-Daten gelöscht.
