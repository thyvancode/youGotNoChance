# youGotNoChance · Focus 8.2

Eine lokale Lern-App für Windows 11 x64. Mit einem Klick startest du eine Lerneinheit, die ausgewählte Websites und Programme sperrt. Die optionale Browser-Erweiterung kann auch bereits geladene Videos anhalten.

![Vorschau der App im dunklen Design](docs/youGotNoChance-Focus-8.2-Dark.png)

| Modus | Lernzeit | Pause |
| --- | --- | --- |
| Lock In | Ohne Zeitlimit | Ende mit Passwort |
| No Mercy | 50 Minuten | 10 Minuten mit aktiven Lernregeln |
| Pit Stop | 50 Minuten | 10 Minuten freier Zugriff |
| Turn off | Beendet die Sitzung mit Passwort | Hebt die eigenen Sperren auf und lässt das Fenster offen |

[Helle Ansicht](docs/youGotNoChance-Focus-8.2-Light.png) · [Anleitung auf Deutsch und Englisch](Guide.txt)

## Einstieg in den Code

| Datei | Aufgabe |
| --- | --- |
| [app.c](Source/app.c) | Fenster, Passwortdialog und Ereignisse |
| [rhythm.h](Source/rhythm.h) | Timer und Wechsel zwischen Lernen und Pause |
| [web.h](Source/web.h) und [catalog.h](Source/catalog.h) | Eigene Einträge in der hosts-Datei und 2.675 integrierte Domains |
| [gaming.h](Source/gaming.h) | Erkennung von Spielen und Launchern |
| [layout.h](Source/layout.h) und [theme.h](Source/theme.h) | Anordnung und Darstellung der Oberfläche |
| [setup.c](Source/setup.c) und [bridge.c](Source/bridge.c) | Installer und lokale Browser-Verbindung |
| [Browser](Browser/) | Chromium-Erweiterung für Chrome, Edge und Brave |

## Lokal testen und bauen

In einer Linux-Umgebung auf x86-64 mit Bash, GCC, GNU Binutils mit i386pep, Python 3, Node.js und Inkscape im Projektverzeichnis ausführen.

```bash
bash project.sh test
bash project.sh build
```

Der erste Befehl testet die App mit simulierten Windows-Funktionen und die Browserlogik in Node.js. Der zweite baut die Windows-Dateien und prüft das Installationspaket. Die Ergebnisse liegen unter `dist/`. Für einen zusätzlichen Test mit lokalem Chromium und dem Python-Paket Playwright gibt es `bash project.sh browser`.

## Vor dem Ausprobieren

- Die App benötigt Administratorrechte, verändert die systemweite hosts-Datei und kann laufende Programme beenden. Speichere offene Arbeiten vor einer Sitzung.
- Die Windows-Dateien sind unsigniert. Für einen ersten Test empfiehlt sich eine separate Windows-Testumgebung. Die automatisierten Tests decken die Bedienung unter Windows nur teilweise ab.
- Die Browser-Erweiterung ist optional. Sie bezieht ergänzende Domainlisten für Glücksspiel und Erwachseneninhalte vom [Block List Project](https://github.com/blocklistproject/Lists). Die eingebauten PC-Regeln funktionieren unabhängig davon.
- Mit **Turn off** zuerst die Sperren aufheben, dann das entsperrte Fenster mit **X** schließen. Das gilt auch vor Updates und der Deinstallation.
