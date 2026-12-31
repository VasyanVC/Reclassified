# Testverlauf

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#erste-schritte"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="docs/README.md#tests">📊 Tests</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Dateien und Build-Schritte

- 📂 Wähle in Version 0.0.2 bei der Spieleinrichtung die Option „Ordner“ und gib den übergeordneten Ordner einer Ausgabe an. Der Launcher erkennt Spiel, Update, Region und Versionen anhand von `sce_sys/param.sfo` in den Unterordnern. Für 1.00 reicht das Hauptspiel.
- 📦 ZIP-, 7z- und RAR-Archive können bis zu zwei Ebenen ineinander verschachtelt sein. Pro Import gelten insgesamt 16 Archive, 50.000 Einträge und 8 GiB entpackte Daten als Obergrenzen.
- 🌐 Der Mehrspielermodus ist noch nicht verfügbar. Der Start ist für 2027 geplant.

Lokal wurden mit SDK-Parametern die Auswahl aller vier Regionen, ungültige Eingaben, getrennte Profile und der Start von PCSB00232 mit Update 1.02 getestet. Die Installation über den Katalog wurde noch nicht getestet.

Öffne in [RecompLauncher](https://recomplauncher.com/sdk) die Funktion **Easy Setup** für Reclassified 0.0.2 und wähle den Ordner des Hauptspiels. Optional kannst du den separaten Ordner des Updates 1.02 für dieselbe Region und die offizielle PS Vita-Systemsoftware 3.74 als Original-PUP oder geprüften Systemordner angeben.

Warte auf die Bestätigung des Imports. RecompLauncher importiert die ausgewählten Dateien einmalig bei der Vorbereitung. Mit **Play** öffnest du Reclassified. Falls du die Systemsoftware übersprungen hast, füge sie dort hinzu. Bereite die Shader vor und starte das Spiel.

Du kannst Reclassified.exe direkt starten, ohne RecompLauncher zu installieren. Beim direkten Start oder nach Auswahl von **Skip Easy Setup** importierst du die Dateien manuell in der Spieleinrichtung. Den Installationsordner von RecompLauncher musst du in Reclassified nicht auswählen.

Nach bestätigtem Import ist das Spiel in der Bibliothek gespeichert. Zum Spielen brauchst du die Originalkopie nicht mehr. Die Quelldateien oder das Spielabbild außerhalb der Installation kannst du löschen. Behalte eine Sicherung für die Neuinstallation.

Behalte die gesamte Reclassified-Installation samt Daten. Beim direkten Start liegen sie in `Data`, beim Start über [RecompLauncher](https://recomplauncher.com/sdk) in `recompdata`. Profile werden nicht automatisch zwischen den Ordnern übertragen.

Ein Eintrag im Katalog von [RecompLauncher](https://recomplauncher.com/sdk) ist noch nicht bestätigt.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**Neuerungen · 0.0.1** · [Versionen](https://github.com/VasyanVC/Reclassified/releases)

Am 31. Dezember 2026 erschien mit <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 die erste Version für <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64. Erstelle ein Profil mit Voreinstellungen für Anzeige, Grafik, Ton, Steuerung und HUD. Prüfe sie einzeln oder gehe direkt zur Spieleinrichtung. Bereite die Dateien und Shader vor und spiele offline. Der Launcher unterstützt acht Sprachen und speichert Profile und Spielstände standardmäßig im Ordner Data.

**Version 0.0.1** · [PC-Funktionen](../../docs/guide/de.md#so-unterscheidet-sich-die-pc-version-vom-original-für-ps-vita) · [Die richtige ZIP-Datei](../../docs/guide/de.md#veröffentlichungen-quellcode-und-launcher-von-drittanbietern) · [SHA-256 prüfen](../../docs/guide/de.md#zertifikate-digitale-signaturen-und-dateiprüfung)

🛠️ **Schnellstart**

- Der Launcher ermittelt die Region und Version deiner Kopie und wählt automatisch die passende vorab erstellte <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>-Datei aus. Dein PC muss den Spielcode nicht kompilieren.
- Wähle für <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 den Download zur automatischen Installation von <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a>, eine unveränderte PUP-Datei oder einen vorbereiteten Systemordner für 3.74. Der Launcher prüft Größe und SHA-256-Prüfsumme der PUP-Datei oder drei erforderliche Dateien im Ordner. Andere Versionen werden noch nicht unterstützt.
- Wähle für den gemeinsamen Import von Spiel und Update den Ordner mit <code>app0</code> und <code>patch0</code>. Beide müssen dieselbe Titel-ID haben. Für Version 1.00 genügt <code>app0</code>. Für das Training brauchst du Update 1.02.
- Warte, bis der Import abgeschlossen ist. Bereite die Shader für deine Grafikkarte vor, wenn du dazu aufgefordert wirst, und wähle dann „Spielen“.

<sub>Ergebnisse eines früheren Builds. Starttests für diesen Build werden separat erfasst.</sub>

Auf dem Windows-Test-PC wurden Entpacken, Dateiintegrität, Profilerstellung, beide Einrichtungswege und der Offline-Start geprüft. Der Test auf einem frisch eingerichteten PC mit 8 GB RAM steht noch aus.

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 🖥️ **<a href="../../docs/guide/de.md#02-kompatibilität-und-leistung">02 Kompatibilität und Leistung</a>** — <a href="../../docs/guide/de.md#leistung-und-framezeit">Leistung und Framezeit</a>
- 📦 **<a href="../../docs/guide/de.md#03-einrichtung-und-start">03 Einrichtung und Start</a>** — <a href="../../docs/guide/de.md#shader-cache-und-startbereitschaft">Shader, Cache und Startbereitschaft</a>
- 🎮 **<a href="../../docs/guide/de.md#04-spieleinstellungen-auf-dem-pc">04 Spieleinstellungen auf dem PC</a>** — <a href="../../docs/guide/de.md#leistungswerte-anzeigen-und-verstehen">Leistungswerte anzeigen und verstehen</a>
- 👤 **<a href="../../docs/guide/de.md#06-profil-und-spielfortschritt">06 Profil und Spielfortschritt</a>** — <a href="../../docs/guide/de.md#spielzeit-und-statistiken">Spielzeit und Statistiken</a>

</details>

[Aktuelle Kompatibilität](README.md#kompatibilität) · [Vor dem Versionswechsel](docs/Installation.md#aktualisierungen) · [Aussagekraft der einzelnen Prüfungen](docs/Editions.md#ergebnisse-richtig-einordnen)

[Offene Regressionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Eine Meldung auf GitHub ergänzen](docs/Reports.md#vorlage-für-eine-rückmeldung-kopieren) · [Letzte Änderungen überprüfen](docs/Feedback.md#letzte-verbesserungen-überprüfen) · [Was noch getestet werden muss](docs/Feedback.md#bekannte-einschränkungen-und-testlücken)

## Testergebnisse

> **Vom Entwickler bestätigt** · Der Entwickler hat alle Missionen abgeschlossen und erneut gespielt. Dabei traten keine Fehler auf, die den Spielfortschritt blockierten. Auf den vom Entwickler getesteten Controllern funktionierte die Vibration. Das Spiel lief auf allen vom Entwickler getesteten PC-Konfigurationen. Die Spieltests des Entwicklers und die Leistungsmessungen wurden getrennt durchgeführt.

[Vibration](docs/ROADMAP.md#5-vibration-an-einem-echten-controller-testen) · [Erneute Spieldurchläufe je Edition](docs/ROADMAP.md#6-spiel-für-jede-region-vollständig-durchspielen)

**Ergebnisse zum Testzeitpunkt** · 29. Dezember 2026 · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher · Interne Version 0.0.1

| Bereich | Lokal geprüft | Ausstehende Prüfungen |
| --- | --- | --- |
| [Spielstart](docs/Editions.md#startprüfungen) | Bei allen 30 Starts mit vier Editionen erreichte das Spiel Frame 489 und kehrte zum Launcher zurück. Jeder Durchlauf verwendete die passenden Dateien für 1.00 oder 1.02. | Spielbare Missionen und vollständige Spieldurchläufe je Version |
| [Archivauswahl](docs/Installation.md#3-spiel-importieren) | Dieselben 40 Metadatenbeispiele lieferten in Ordnern und in ZIP-, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z- und <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR-Archiven übereinstimmende Ergebnisse. Unter <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows wurden 44 Archive ausgewählt, darunter auch solche mit kyrillischen oder japanischen Zeichen im Pfad. | Andere Komprimierungsmethoden und Archivierungswerkzeuge |
| [Spiel-Updates](docs/Installation.md#3-spiel-importieren) | Das japanische Basisspiel wurde aus ZIP-, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z- und einteiligen <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5-Archiven installiert. Das passende Update auf 1.02 wurde jeweils im selben Format eingespielt. Nach jedem Neustart wurde die Installation geprüft. | Installation anderer Editionen und einzelner PKG-Dateien |
| [Erster Start nach einem Update](docs/Editions.md#startprüfungen) | In einem separaten ZIP-Test bereitete der installierte Launcher die Shader vor, startete Version 1.02 mit den aktualisierten Dateien und erfasste bei der Rückkehr eine Sitzung. | Eine vollständige Mission nach dem Update |
| [Profile](docs/Profiles.md#profileinrichtung-fortsetzen) | Nach einem Profilwechsel wurden frühere Anfragen zum Zurücksetzen, Löschen oder Wechseln der Edition blockiert. Eine unterbrochene Einrichtung ließ sich nach dem Neustart fortsetzen. | Umfangreichere Migrationstests mit älteren Profilen |
| [Farbvoreinstellungen](docs/PLAYER.md#farbvoreinstellungen) | Geprüft wurden „Rückgängig“, „Abbrechen“, „Zurücksetzen“ und die Wiederverwendung von Speicherplätzen nach dem Neustart. Ausbleibende Antworten und widersprüchliche Änderungen wurden simuliert. | Weitere Importe von Profilen aus älteren Versionen |
| [Benutzeroberfläche](docs/PLAYER.md) | Zwölf Ansichten in acht Sprachen und fünf Fenstergrößen. Alle 120 geprüften QR-Codes unter „Informationen“ führten zum vorgesehenen Ziel. | Weitere Bildschirme, echte Controller und sprachliche Prüfung |
| [Suche im Leitfaden](docs/PLAYER.md#im-launcher-leitfaden-suchen) | Die Suche nach allen 113 Überschriften wurde in acht Sprachen bei zwei Fenstergrößen getestet. Nach dem Leeren des Suchfelds wurden die sichtbare Überschrift, Tastenkürzel und geöffneten Themen geprüft. | Mehr Eingabemethoden und Screenreader |
| [Ehrentafel](docs/Projects.md#ehrentafel) | Die öffentliche Liste wurde geprüft. Mit simulierten Einträgen wurden Suche, Scrollen und das Wiederherstellen der Verbindung getestet. | Künftige Änderungen an der öffentlichen Unterstützerliste |
| [Versionsprüfung](docs/Installation.md#aktualisierungen) | Nach einem simulierten Antwortverlust war die nächste Anfrage erfolgreich und der Launcher meldete den lokalen Versionsstand. Die Serverantworten wurden simuliert. Für diese Version ist keine Updatequelle eingerichtet. | Vollständige Updateprüfung mit einer tatsächlich veröffentlichten Version |
| [Ressourcen](docs/Performance.md#ressourcenverbrauch-des-launchers) | Auf demselben PC wurden CPU-Auslastung und privater Speicherverbrauch verglichen. Der Test zum Minimieren und Wiederherstellen des Fensters wurde wiederholt. | Ein PC mit 8 GB RAM und längere Sitzungen |

Für die 30 Startprüfungen wurden vorbereitete lokale Dateien und separate Testprofile verwendet. Die Importtests liefen mit einer eigenen Kopie der japanischen Edition und zuvor geprüften Systemkomponenten. In ZIP und <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 lagen die Dateien unkomprimiert vor, in <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z komprimiert.

- **Firmware-Prüfungen** · Vor der Installation prüft der Launcher die ausgewählte Datei erneut. Die [Systemsoftware](docs/Installation.md#4-systemsoftware-einrichten) lässt sich nur mit einer unveränderten offiziellen PUP-Datei von <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony verifizieren. Geplant ist die Unterstützung ab 3.74. Diese Version akzeptiert nur 3.74.
- <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon-Leistung · Die [Wiederholungstests im Netzbetrieb](docs/Performance.md#wiederholungstests-im-netzbetrieb) ergaben ein gemischtes Bild. Ein [separater Test in Mission 7](docs/Performance.md#reproduzierbarkeit-der-tests-in-mission-7) erreichte über die letzten beiden Durchläufe hinweg im Mittel 15,53 FPS. Keiner der beiden Durchläufe hielt durchgehend 60 FPS.

**Ergebnisse zum Testzeitpunkt** · Private Entwicklungsversion · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Teststand vom 15. Dezember 2026

| Bereich | Beobachtungen in der Testversion | Offene Fragen |
| --- | --- | --- |
| Kampagne | Operation 1 lief in der Edition PCSB00232 mit Update 1.02. Ein separater [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon-Test](docs/Performance.md#radeon-testreihe) erfasste den Beginn von zehn Missionen. | Abschluss der vollständigen Kampagne |
| Editionen | Paketdateien aller acht Kombinationen aus Edition und Version geprüft | Vollständige Spieldurchläufe in den verschiedenen Regionen |
| Eingabe | Tastatur und Maus in einer Mission, Erkennung des <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Spürbare Vibration, Bewegungssteuerung und ein vollständiger Spieldurchlauf mit Controller |
| Einstellungen | Lautstärke, Sichtfeld und Anzeigemodus blieben nach dem Neustart im Spiel und im Launcher erhalten | Tests auf weiteren Bildschirmen und PCs |
| Overlay | Eine im Spiel geänderte Tastenbelegung war anschließend im Launcher sichtbar | Andere physische Controller und benutzerdefinierte Layouts |
| Leistung | Wechsel zwischen fünf Ansichten der Leistungsanzeige und „Aus“ geprüft | Leistung auf verschiedenen PCs |
| Lokale Trophäen | Bronzetrophäe freigeschaltet und nach dem Neustart erneut geprüft | Alle Freischaltbedingungen für Trophäen |
| Audio | Stimmen, Effekte und Menümusik einzeln stummgeschaltet und geprüft | Hörqualität während des gesamten Spiels |

[Messwerte vergleichen](docs/Comparison.md) · [Paketprüfungen einordnen](docs/Editions.md#die-tabelle-lesen)

## 2026-12-29

- Die [Spieleinrichtung](docs/Installation.md) unterscheidet nun vier Fälle. Das Spiel fehlt, die Systemsoftware fehlt, die Shader werden vorbereitet oder das Spiel ist startbereit. Eine unvollständige Firmware-Installation gilt nicht mehr als startbereit.
- Die [Dateiauswahl](docs/Installation.md#3-spiel-importieren) prüft nun jedes Basisspiel und jedes Update im Archiv, bevor sie die Auswahl übernimmt. Auch nach einem unterbrochenen Schritt im Einrichtungsassistenten bleiben „Zurück“ und „Weiter“ verfügbar.
- Bei der [Wiederherstellung von Profilen und Archiven](docs/Profiles.md) bleiben unvollständige Einrichtungen von fertigen Profilen getrennt. Wird der aktive Spieler aktualisiert, verfällt eine frühere Bestätigung für einen anderen Spieler. Bestehende Exporte sind vor versehentlichem Überschreiben geschützt.
- Auf dem [Startbildschirm](docs/Projects.md#ehrentafel) bleiben die Ehrentafel und der Hinweis zum Mehrspielermodus auch bei geöffnetem Kontomenü sichtbar. Schlägt die Aktualisierung fehl, erscheint eine andere Meldung als bei einer leeren Liste.
- Bei stummgeschalteter [Menümusik](docs/PLAYER.md#menümusik) wird die Fortschrittsanzeige seltener aktualisiert. Scheitert das Laden nach einer stillen Phase, bleibt die Position im Titel beim erneuten Versuch erhalten. Beim Spulen per Touch steuert nur der erste Finger die Vorschau. Brichst du das Ziehen ab, bleibt die ursprüngliche Position erhalten.
- Weitere Änderungen an den [Einstellungen](docs/PLAYER.md#speichern-abbrechen-und-zurücksetzen) sind erst möglich, wenn das Speichern oder Abbrechen abgeschlossen ist. Ein Sprachwechsel bei der Rückkehr ins Menü wird jetzt gespeichert.
- Unter „[Anzeige](docs/PLAYER.md#farbvoreinstellungen)“ lässt sich eine Umbenennung nun rückgängig machen, ohne eine vorherige Farbanpassung zu verlieren. „Abbrechen“ beim Verlassen gibt Plätze frei, die nur von ungespeicherten Voreinstellungen belegt waren.
- [Eigene Namen](docs/Profiles.md#profileinrichtung-fortsetzen) bleiben bei einem Sprachwechsel unverändert, auch wenn ein Spitzname oder der Name einer Voreinstellung mit einem Menübefehl übereinstimmt.
- Bei [HUD-Layouts](docs/PLAYER.md#hud-editor) wird jetzt geprüft, ob die Voreinstellung gespeichert wurde, falls der Launcher keine Speicherbestätigung erhält. Der Vibrationstest blockiert weitere Klicks, solange er auf eine Antwort wartet.
- Unter „[Informationen](docs/Projects.md#entwickler)“ findest du in allen acht Launcher-Sprachen das Entwicklerprofil, die [KI-Werkzeuge und ihre Aufgaben](docs/AI.md#werkzeuge-und-verantwortlichkeiten), Möglichkeiten zur Unterstützung und aktuelle Funktionseinschränkungen. Beim Laden eines langen Lizenztexts bleibt die gewählte Überschrift in den [Suchergebnissen](docs/PLAYER.md#im-launcher-leitfaden-suchen) sichtbar. Versionshinweise behalten ihren ursprünglichen Wortlaut.
- Diese Version unterstützte ausschließlich lokales Spielen. Siehe die [aktuellen Pläne für den Mehrspielermodus](docs/ROADMAP.md#mehrspielermodus).

## 2026-12-15

### Reproduzierbare Vergleiche

- [Test am Titelbildschirm](docs/Performance.md#leistungseinbußen-durch-das-overlay) mit zwei Messfenstern pro Zustand und einer separaten [Prüfung der Übergabe durch den Launcher](docs/Performance.md#messungen-am-launcher). Der [Leitfaden zum Vergleich](docs/Comparison.md) erklärt, wie sich die Prüfungen wiederholen lassen.

### Messungen am Launcher und am Overlay

- Der Launcher lädt vier Bilder der Hilfe bei Bedarf. In der Desktop- und der Kompaktansicht wurden Lizenztexte, Navigation und Start geprüft.
- [Vorher-Nachher-Messungen](docs/Performance.md#leistungseinbußen-durch-das-overlay) am Titelbildschirm erfassen CPU-Auslastung und residenten Speicher. Der Szenentest weiter oben auf der Seite lief mit einer anderen Version.

### Bedienelemente für Overlay und Profile

- Die im Spiel geänderte Overlay-Taste wurde im Launcher korrekt angezeigt.
- Die Tastenhinweise für Tastatur und Controller entsprechen der gespeicherten Belegung. Bei neuen Einstellungen beträgt die Gesamtlautstärke standardmäßig 100%. Bereits gewählte Lautstärkewerte bleiben erhalten.
- Der Test der Kompaktansicht des Launchers umfasste das Erfassen und Wiederherstellen von Tastenkürzeln, die Trophäenanzeige und die Navigation. Softwaretests prüften 26 Belegungsplätze für Controller-Tasten sowie die Trigger. Sie messen weder die tatsächliche Vibration noch die Bewegungserkennung.
- Ergebnisse eines früheren Builds. Starttests für diesen Build werden separat erfasst. Alle sechs erstellten Laufzeitversionen stimmten mit den entsprechenden Dateien im Paket überein. Damit sind keine Missionstests für weitere Editionen belegt.

## 2026-12-14

- Der Launcher ermittelt anhand der Titel-ID und Spielversion den benötigten Build.
- **Operation 1** — PCSB00232 1.02 wurde mit einem isolierten Profil getestet. Geprüft wurden Tastatur, Maus, die Overlay-Taste und Änderungen an den Anzeigeeinstellungen.
- **Gespeicherte Profileinstellungen** — nach dem Neustart wurden Sichtfeld, Lautstärke und Anzeigemodus im Launcher und im Spiel geprüft.
- **Ton** — die <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Audioausgabe wurde aufgezeichnet, während Dialoge, Effekte und Menümusik einzeln stummgeschaltet wurden. Die subjektive Hörqualität wurde nicht beurteilt.
- **Leistungsanzeige** — geprüft wurden „FPS“, „Detailliert“, „Bildabstände“, „System“, „Kompakt“ und „Aus“. Der Tastenhinweis verschwand wie vorgesehen, während die Leistungsanzeige sichtbar blieb.
- **Trophäen** — eine offline freigeschaltete Bronzetrophäe blieb nach dem Neustart erhalten.
- **Training** — in 14 skriptgesteuerten Sitzungen gab es Hinweise auf sieben der acht getesteten Effekte. Der Schutz von Verbündeten ließ sich nicht bestätigen.

Das Repository-Archiv enthält Quellcode und Dokumentation. Den fertigen Launcher findest du unter [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Versionen](https://github.com/VasyanVC/Reclassified/releases)
