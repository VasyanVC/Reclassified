# Testverlauf

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) **[<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](CHANGELOG.md)** [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CHANGELOG.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CHANGELOG.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CHANGELOG.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CHANGELOG.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CHANGELOG.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#erste-schritte) › [Alle Anleitungen](docs/README.md) › [📊 Tests](docs/README.md#tests)</sub>

[Aktuelle Kompatibilität](README.md#kompatibilität) · [Vor dem Wechsel der Versionen](docs/Installation.md#aktualisierungen) · [Was jede Überprüfung bedeutet](docs/Editions.md#ergebnisse-richtig-einordnen)

[Offene Regressionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Hinzufügen eines Follow-ups zu einem Problem](docs/Reports.md#kommentar-zur-nachverfolgung-kopieren) · [Wie man die letzten Änderungen überprüft](docs/Feedback.md#letzte-verbesserungen-überprüfen) · [Was noch getestet werden muss](docs/Feedback.md#bekannte-einschränkungen-und-testlücken)

## Testergebnisse

29. Dezember 2026 · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher · Interne Version 0.0.1

| Fläche | Lokal verifiziert | Verbleibende Kontrollen |
| --- | --- | --- |
| [Game Startup](docs/Editions.md#startprüfungen) | Alle 30 Starts in vier Editionen erreichten Frame 489 und kehrten zum Launcher-Programm zurück. Jeder Durchlauf verwendete die passenden Datendateien für 1.00 oder 1.02. | Spielbare Missionen und vollständige Playthroughs für jede Version |
| [Archivauswahl](docs/Installation.md#3-spiel-importieren) | Die gleichen 40 Metadatenbeispiele ergaben konsistente Ergebnisse in Ordnern, ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Die 44 <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Archivauswahlen umfassten kyrillische und japanische Pfade. | Andere Komprimierungsmethoden und Archivierungswerkzeuge |
| [Spiel-Updates](docs/Installation.md#3-spiel-importieren) | Installiert das japanische Basisspiel von ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und Einzelvolumen <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5. Wendete das passende 1.02-Update im gleichen Format an. Überprüfen Sie die Installation nach jedem Neustart. | Installation aus anderen Editionen und eigenständigen PKG-Dateien |
| [Erster Start nach einem Update](docs/Editions.md#startprüfungen) | In einem separaten ZIP-Test bereitete der installierte Launcher Shader vor, führte 1.02 aus den aktualisierten Dateien aus und zeichnete eine Sitzung bei der Rückkehr auf. | Eine komplette Mission nach dem Upgrade |
| [Profile](docs/Profiles.md#profileinrichtung-fortsetzen) | Ein Profilschalter blockierte veraltete Reset-, Lösch- und Editionsänderungen. Die unterbrochene Einrichtung wurde nach einem Neustart wieder aufgenommen. | Breitere Migrationstests mit älteren Profilen |
| [Farbvoreinstellungen](docs/PLAYER.md#farbvoreinstellungen) | Checked Undo, Cancel, Reset und Slot Wiederverwendung nach dem Neustart Simuliert verpasste Antworten und widersprüchliche Bearbeitungen. | Mehr Profile aus älteren Versionen importiert |
| [Benutzeroberfläche](docs/PLAYER.md) | Zwölf Bildschirme in acht Sprachen und fünf Fenstergrößen. Alle 120 QR Checks in Information stimmten mit ihren Zielen überein. | Zusätzliche Displays, physische Controller und Sprachüberprüfung |
| [Führersuche](docs/PLAYER.md#im-launcher-leitfaden-suchen) | Suchte nach allen 113 Überschriften in acht Sprachen bei zwei Fenstergrößen. Überprüfen Sie die sichtbare Überschrift, die Tastenkombinationen und die offenen Themen nach dem Löschen der Suche. | Mehr Eingabemethoden und Screenreader |
| [Unterstützerliste](docs/Projects.md#unterstützerliste) | Überprüfen Sie die öffentliche Liste und testeten Sie die Suche, das Scrollen und die Verbindung mit simulierten Einträgen. | Zukünftige Live-Änderungen an der Unterstützerliste |
| [Versionsprüfung](docs/Installation.md#aktualisierungen) | Nach einer simulierten verlorenen Antwort wurde die nächste Anfrage abgeschlossen und das Launcher-Programm meldete den Status der lokalen Version. Wir haben Remote-Reaktionen simuliert. Diese Version hat keine Update-Quelle. | Ende-zu-Ende-Update-Check gegen ein echtes Release |
| [Ressourcen](docs/Performance.md#ressourcenverbrauch-des-launchers) | Vergleichte CPU und privaten Speicher auf dem gleichen PC und wiederholte den Minimierungs- und Wiederherstellungstest. | Eine 8 GB PC und längere Sitzungen |

Die 30 Startprüfungen verwendeten vorbereitete lokale Dateien und separate Testprofile. Die Importprüfungen verwendeten eine separate Kopie der japanischen Ausgabe und zuvor verifizierte Systemkomponenten. ZIP und <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 speicherten die Dateien ohne Komprimierung. Die <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z-Archive verwendeten Komprimierung. Das Repository enthält nur Dokumentations- und Projektressourcen.

- **Firmware-Prüfungen** · Der Launcher überprüft eine ausgewählte Datei vor der Installation erneut. Die [Überprüfung der Systemsoftware](docs/Installation.md#4-systemsoftware-einrichten) erfordert eine unveränderte offizielle <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Das Ziel ist 3.74 oder höher. Diese Version akzeptiert nur 3.74.
- <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon Leistung · Plugged-in-Retests zeigten gemischte Ergebnisse. Ein [separater Mission 7-Test](docs/Performance.md#reproduzierbarkeit-der-tests-in-mission-7) durchschnittlich 15.53 FPS über die beiden letzten Läufe. Keines von beiden hat 60 FPS aufrechterhalten. · [Wiederholungstests im Netzbetrieb](docs/Performance.md#wiederholungstests-im-netzbetrieb)

Private Entwicklungsversion · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Test-Schnappschuss vom 15. Dezember 2026

| Fläche | Beobachtet in der Testversion | Was bleibt offen |
| --- | --- | --- |
| Kampagne | Operation 1 lief am PCSB00232 mit Update 1.02. Ein separater <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon-Test beprobt zehn Missionseingänge. · [Radeon-Prüfung](docs/Performance.md#radeon-testreihe) | Abschluss der vollständigen Kampagne |
| Editionen | Verifizierte die Paketdateien, die von allen acht Editions- und Versionskombinationen verwendet wurden | Vollständige Playthroughs über Regionen hinweg |
| Input | Tastatur und Maus in einer Mission, <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Erkennung | Physikalische Vibration, Motion Input und ein Full Controller Playthrough |
| Einstellungen | Lautstärke, Sichtfeld und Anzeigemodus blieben nach dem Neustart zwischen Spiel und Launcher bestehen | Abdeckung über mehr Displays und PCs |
| Overlay | Bestätigt, dass eine In-Game-Bindungsänderung im Launcher-Programm aufgetreten ist | Andere physische Controller und benutzerdefinierte Layouts |
| Leistung | Umgeschaltet zwischen fünf Monitoransichten und Aus | Leistung über verschiedene PCs hinweg |
| Lokale Trophäen | Erhielt eine Bronzetrophäe und bestätigte sie nach dem Neustart | Jede Trophäenbedingung |
| Audio | Unabhängige Mute-Checks für Stimmen, Effekte und Menümusik | Hörqualität während des gesamten Spiels |

[Messwerte vergleichen](docs/Comparison.md) · [Wie man Paketprüfungen liest](docs/Editions.md#die-tabelle-lesen)

## 2026-12-29

- Das Spiel-Setup unterscheidet nun ein fehlendes Spiel, fehlende Systemsoftware, Shader-Vorbereitung und ein startbereites Spiel. Eine unvollständige Firmware-Installation zählt nicht mehr als fertig. · [Spieleinrichtung](docs/Installation.md)
- Die [Dateiauswahl](docs/Installation.md#3-spiel-importieren) überprüft nun jedes Basisspiel und aktualisiert in einem Archiv, bevor die Auswahl akzeptiert wird. Zurück und Nächster Aufenthalt nach einem unterbrochenen Schritt im Setup-Assistenten verfügbar.
- Profil- und Archiv-Wiederherstellung hält unfertige Einrichtung getrennt von abgeschlossenen Profilen. Durch das Auffrischen des aktiven Spielers wird eine vorherige Bestätigung für einen anderen Spieler ungültig. Bestehende Exporte sind vor versehentlichem Ersatz geschützt. · [Profil- und Archivwiederherstellung](docs/Profiles.md)
- Der Startbildschirm hält das Supporter Board und den Multiplayer-Hinweis sichtbar, wenn sich das Kontomenü öffnet. Eine fehlgeschlagene Aktualisierung hat eine eigene Nachricht, getrennt von einer leeren Liste. · [Home Bildschirm](docs/Projects.md#unterstützerliste)
- [Menümusik](docs/PLAYER.md#menümusik) aktualisiert den Fortschrittsindikator seltener, während sie stummgeschaltet ist. Wenn das Laden nach einer Zeit der Stille fehlschlägt, behält das Wiederholen jetzt Ihren Platz in der Strecke. Wenn Sie mit Berührung suchen, steuert nur der erste Finger die Vorschau. Das Abbrechen eines Drags behält Ihre ursprüngliche Position bei.
- [Einstellungen](docs/PLAYER.md#speichern-abbrechen-und-zurücksetzen) warten auf eine ausstehende Speicherung oder Stornierung, bevor Sie weitere Änderungen vornehmen können. Das Wechseln der Sprachen, wenn Sie zum Menü zurückkehren, speichert nun Ihre Auswahl.
- Mit der [Anzeige](docs/PLAYER.md#farbvoreinstellungen) können Sie nun einen Umnamen rückgängig machen, ohne eine vorherige Farbanpassung zu verlieren. Stornierung bei Exit Frees Slots, die nur von nicht gespeicherten Presets verwendet werden.
- Benutzerdefinierte Namen bleiben beim Sprachenwechsel so, wie Sie sie eingegeben haben, auch wenn ein Spitzname oder ein voreingestellter Name mit einem Menübefehl übereinstimmt. · [Zollrechtliche Bezeichnungen](docs/Profiles.md#profileinrichtung-fortsetzen)
- HUD-Layouts prüfen nun auf die gespeicherte Voreinstellung, wenn das Launcher-Programm die Speicherbestätigung verliert. Der Vibrationstest blockiert auch doppelte Klicks, während er auf eine Antwort wartet. · [HUD Layouts](docs/PLAYER.md#hud-editor)
- Zu den [Informationen](docs/Projects.md#entwickler) gehören das Entwicklerprofil, die [AI-Tools und ihre Rollen](docs/AI.md#werkzeuge-und-verantwortlichkeiten), Supportoptionen und aktuelle Funktionsbeschränkungen in allen acht Launcher-Sprachen. Die [Suchergebnisse](docs/PLAYER.md#im-launcher-leitfaden-suchen) halten nun die ausgewählte Überschrift sichtbar, wenn eine lange Lizenz geladen wird. Versionsnotizen behalten ihren ursprünglichen Wortlaut bei.
- Diese Version unterstützt nur lokales Spielen, siehe den aktuellen Multiplayer-Plan. · [Aktueller Multiplayer-Plan](docs/ROADMAP.md#mehrspielermodus)

## 2026-12-15

### Reproduzierbare Vergleiche

- Titel-Screen-Test mit zwei Fenstern pro Staat und einer separaten Launcher-Handoff-Prüfung. Siehe die Vergleichsanleitung, um die Überprüfungen zu wiederholen. · [Titelscreen-Test](docs/Performance.md#leistungseinbußen-durch-das-overlay) · [Prüfung der Übergabe durch den Launcher](docs/Performance.md#messungen-am-launcher) · [Leitfaden zum Vergleich](docs/Comparison.md)

### Messungen am Launcher und am Overlay

- Der Launcher lädt bei Bedarf vier Hilfebilder. Die Desktop- und Kompaktprüfungen beinhalteten Lizenztext, Navigation und Start.
- Vorher und nachher Messungen umfassen CPU und Resident-Speicher auf dem Titelbildschirm. Der Szene-Benchmark weiter oben auf dieser Seite verwendete eine andere Version. · [Vor und nach den Messungen](docs/Performance.md#leistungseinbußen-durch-das-overlay)

### Bedienelemente für Overlay und Profile

- Der Launcher spiegelte eine Änderung der im Spiel vorgenommenen Overlay-Bindung wider.
- Tastatur- und Controller-Eingabeaufforderungen spiegeln die gespeicherte Verknüpfung wider. Das Standard-Master-Volume ist jetzt 100% für neue Einstellungen. Bestehende explizite Volumenauswahlen bleiben erhalten.
- Der Kompaktstarter-Test umfasste Shortcut-Erfassung und -Wiederherstellung, Trophäendarstellung und Navigation. Software-Eingabetests überprüften 26 Controller-Button-Slots und Trigger. Sie messen keine physische Vibration oder Bewegungserfassung.
- Alle sechs Laufzeitversionen stimmten mit ihren verpackten Pendants überein. Diese Prüfungen erweitern die Missionsabdeckung nicht auf andere Editionen.

## 2026-12-14

- Paketintegrität - sechs ausführbare <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Dateien stimmten mit den entsprechenden Versionsa<picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;usgaben überein. Vier dedizierte ausführbare Dateien decken 1.00 ab. Zwei ausführbare Dateien decken 1.02 für alle vier Editionen ab, eine für die US und eine, die von den verbleibenden drei geteilt wird.
- **Operation 1** — PCSB00232 1.02 mit einem isolierten Profil getestet. Angepasste Tastatur und Maus, die Overlay-Verknüpfung und Anzeige ändert sich.
- **Profil-Persistenz** - verifiziertes Sichtfeld, Lautstärke und Anzeigemodus im Launcher-Programm und im Spiel nach einem Neustart.
- **Sound** — erfasst <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Audio-Ausgabe, während stummschalten Dialog, Effekte und Menü-Musik separat. Die subjektive Hörqualität bleibt unbewertet.
- Überwachung — geprüft FPS, Detailliert, Frame Pacing, System, Compact und Off. Vergewissert, dass der Shortcut-Hinweis gelöscht wurde, während der Monitor sichtbar blieb.
- **Trophäen** - bestätigt, dass eine Bronzetrophäe, die während des Offline-Spiels verdient wurde, nach dem Neustart erhalten blieb.
- **Praxis** - 14 Skript-Sitzungen lieferten Beweise für sieben von acht getesteten Effekten. Der Schutzeffekt der Verbündeten wurde nicht bestätigt.

Dieses Protokoll zeichnet Änderungen an internen Versionen auf. Noch ist keine öffentliche Version verfügbar.
