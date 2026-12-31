# An Reclassified mitwirken

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#erste-schritte"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="docs/README.md#projektreferenz">🛠️ Mitwirken</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Dateien und Build-Schritte

Lokal wurden mit SDK-Parametern die Auswahl aller vier Regionen, ungültige Eingaben, getrennte Profile und der Start von PCSB00232 mit Update 1.02 getestet. Die Installation über den Katalog wurde noch nicht getestet.

Beschreibe die Änderung, die betroffene Version, die Schritte zum Reproduzieren und die Testergebnisse. Lass generierte Dateien, Profile, Zugangsdaten und Spieldaten aus dem Patch heraus.

Der Quellcode für Launcher, Rekompilierer und Laufzeitumgebung steht unter src. Ein vollständiger Build benötigt weitere Abhängigkeiten und lokale Dateien. Spiel, Firmware und Schlüssel sind nicht enthalten.

Für die lokale Vorschau von 0.0.2 wird auch das ursprüngliche Windows-ZIP-Archiv von 0.0.1 benötigt. Es enthält Ressourcen und vorkompilierte Programme.

Öffne in [RecompLauncher](https://recomplauncher.com/sdk) die Funktion **Easy Setup** für Reclassified 0.0.2 und wähle den Ordner des Hauptspiels. Optional kannst du den separaten Ordner des Updates 1.02 für dieselbe Region und die offizielle PS Vita-Systemsoftware 3.74 als Original-PUP oder geprüften Systemordner angeben.

Warte auf die Bestätigung des Imports. RecompLauncher importiert die ausgewählten Dateien einmalig bei der Vorbereitung. Mit **Play** öffnest du Reclassified. Falls du die Systemsoftware übersprungen hast, füge sie dort hinzu. Bereite die Shader vor und starte das Spiel.

Du kannst Reclassified.exe direkt starten, ohne RecompLauncher zu installieren. Beim direkten Start oder nach Auswahl von **Skip Easy Setup** importierst du die Dateien manuell in der Spieleinrichtung. Den Installationsordner von RecompLauncher musst du in Reclassified nicht auswählen.

Nach bestätigtem Import ist das Spiel in der Bibliothek gespeichert. Zum Spielen brauchst du die Originalkopie nicht mehr. Die Quelldateien oder das Spielabbild außerhalb der Installation kannst du löschen. Behalte eine Sicherung für die Neuinstallation.

Behalte die gesamte Reclassified-Installation samt Daten. Beim direkten Start liegen sie in `Data`, beim Start über [RecompLauncher](https://recomplauncher.com/sdk) in `recompdata`. Profile werden nicht automatisch zwischen den Ordnern übertragen.

**Nur für Entwickler zum Testen einer lokalen Version.** Aktiviere in RecompLauncher unter Settings → Developers die Option Developer tools. Wähle mit Add a build den Ausgabeordner mit Reclassified.exe und recomplauncher.json.

Ein Eintrag im Katalog von [RecompLauncher](https://recomplauncher.com/sdk) ist noch nicht bestätigt.

Der eigene Code von Reclassified und die Automatisierung der Dokumentation stehen unter [GPL-3.0-only](../../LICENSE). Für Fremdkomponenten gelten eigene Lizenzen. Rechte am Spiel, an Firmware, Grafiken oder Marken werden nicht eingeräumt.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 🚀 **<a href="../../docs/guide/de.md#01-überblick-und-einstieg">01 Überblick und Einstieg</a>** — <a href="../../docs/guide/de.md#fehler-eingrenzen-und-melden">Fehler eingrenzen und melden</a>
- ⚖️ **<a href="../../docs/guide/de.md#09-rechte-und-bedingungen">09 Rechte und Bedingungen</a>** — <a href="../../docs/guide/de.md#freiwillige-hilfe">Freiwillige Hilfe</a> · <a href="../../docs/guide/de.md#berichte-videos-und-mods">Berichte, Videos und Mods</a>

</details>

[Übersicht](README.md) · [Testverlauf](CHANGELOG.md)

## So kannst du helfen

📝 [Feedback zur Dokumentation](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Sicherheitsrichtlinie](SECURITY.md) · 🗺️ [Entwicklungsplan](docs/ROADMAP.md)

Fehlt eine Erklärung, ist ein Kompatibilitätseintrag falsch oder funktioniert ein Link nicht? Suche zuerst nach vorhandenen Meldungen. Nutze dann Issues → New issue und schreibe bitte auf Englisch.

> [!CAUTION]
> 🔒 Bitte den Entwickler bei einem Sicherheitsproblem zuerst um einen vertraulichen Kontaktweg. Veröffentliche keine sensiblen Details in Issues oder Diskussionen. [Sicher bezahlen](SECURITY.md#sicher-bezahlen)

Verlinke den betroffenen Abschnitt, beschreibe das Problem und schlage eine Korrektur vor. Gib bei Kompatibilitätsfragen nur die Titel-ID und die Version an. Lade keine Spieldateien, Schlüssel, Firmware, Profile, Screenshots mit personenbezogenen Daten oder ungeschwärzte Protokolle hoch.

Verwende in Pull Requests zur Dokumentation relative Links. Stimme die Zusammenfassung mit dem Entwicklungsplan ab und prüfe die README auf dem Smartphone und am Desktop. Unterscheide beobachtete Ergebnisse von geplanter Unterstützung.

## Einen Fehler bestätigen, ohne Code zu schreiben

**Portable Version 0.0.1 · 31. Dezember 2026** · Vergleiche den ersten Start in einem neuen Ordner mit einem zweiten Start mit demselben Profil. Prüfe nach dem Verschieben, ob Sprache, Avatar und Spielstand erhalten geblieben sind.

📦 [Installation](docs/Installation.md) · 🛟 [Starthilfe](SUPPORT.md)

Sieh dir zuerst die [offenen Fehler](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) an. Wenn du zur Nutzung eines Builds berechtigt bist, entnimm der ursprünglichen Meldung die genaue Edition, Version und Szene. Überspringe jeden Schritt, bei dem Daten verloren gehen könnten. Antworte im ursprünglichen Thread mit einem der folgenden Ergebnisse.

| Ergebnis | Benötigte Angaben |
| --- | --- |
| Beobachtet | Build, Titel-ID, Spielversion, Anzahl der Versuche und erster sichtbarer Unterschied |
| Nicht beobachtet | Dieselben Angaben sowie Abweichungen bei Einstellungen oder Hardware |
| Prüfung nicht möglich | Nenne ein Hindernis nur, wenn es zum Verständnis der Meldung beiträgt. |

Wenn der Fehler bei einem Versuch ausbleibt, ist seine Behebung noch nicht belegt. Gib bei Änderungen an der Dokumentation oder einem künftigen Patch im Pull Request die Nummer des Issues an. [Leitfaden für Meldungen](docs/Reports.md).

## Fehlermeldungen und Vorschläge einordnen

Kennzeichne unerwartetes Verhalten mit „bug“, neue Funktionen mit „enhancement“ und Anleitungen mit „documentation“. Prüfe [alle Issues](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue), bevor du doppelte Meldungen zusammenführst. Auch viele Kommentare führen nicht automatisch dazu, dass ein Vorschlag eingeplant wird. Sobald eine Korrektur übernommen ist, halte die betroffene Version und die Testbedingungen im [Testverlauf](CHANGELOG.md) fest.

Für automatisch erstellte Versionshinweise gruppiert <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub zusammengeführte Pull Requests nach ihren eigenen Labels. Vergib das passende Label sowohl für den Pull Request als auch für das Issue. Betrifft eine Änderung mehrere Kategorien, wähle die mit der größten Auswirkung auf die Nutzer. Trenne private Testergebnisse von öffentlichen Aussagen zur Version.

## Filter für Issues vorbereiten

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub kann nur bestehende Labels zuweisen. Wer das Repository betreut, kann auf dem Standardbranch Actions → Prepare issue labels → Run workflow öffnen und „Preview“ ausgewählt lassen. Die Zusammenfassung nennt vorhandene und fehlende Labels. „Preview“ hat nur Lesezugriff.

Um fehlende Labels anzulegen, wähle „Create missing“ in einem separaten manuellen Durchlauf. Dieser Modus benötigt Schreibzugriff auf Issues. Er benennt vorhandene Labels weder um noch färbt er sie um oder löscht sie. Ältere Issues bleiben unverändert. Bricht ein Durchlauf ab, prüfe vor dem nächsten Versuch erneut die Vorschau. Meldungen von Spielern starten keinen Workflow.

Falls Actions nicht verfügbar ist, lege die fehlenden Namen anhand der [Label-Liste](../../.github/labels.py) von Hand an. Auch ohne diese Labels können Spieler den [Tracker nach Titel oder Symptom](docs/Reports.md#eine-vorhandene-meldung-finden) durchsuchen.

## Eine Änderung an der Dokumentation prüfen

| Auf <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub prüfen | Prüfpunkte |
| --- | --- |
| 📝 **Files changed** | Prüfe Wortlaut und Umfang der Änderung. Vergleiche bei einer automatisch erstellten Checkliste die Ausgabe mit dem [Generator](../../.github/setup_cards.py). |
| 👁️ **Gerendertes Markdown** | Öffne die Datei im vorgeschlagenen Branch. Klappe alle bearbeiteten Abschnitte auf und prüfe, ob Tabellen, Listen und Codeblöcke an der vorgesehenen Stelle enden. |
| 🔗 **Navigation für Leser** | Beginne bei „[Alle Anleitungen](docs/README.md)“, folge dem geänderten Link und kehre über den Link oben auf der Seite zurück. Prüfe bei einem Meldeformular die verlinkte Anleitung und den genauen Wortlaut der Auswahlmöglichkeiten. |
| 🌐 **Übersetzungen des Launchers** | Ordne das [Thema unter „Informationen“](docs/Information.md#abschnitte) anhand von Abschnitt und Zweck zu. Vergleiche in allen acht Sprachen die Voraussetzungen, Warnungen, Versionsnummern und Arbeitsschritte. Aktualisiere alle acht Anleitungen und verwende jeweils die Menübezeichnungen der betreffenden Sprache. |

Hängt eine Korrektur von einer bestimmten Ansicht ab, nenne die geprüfte Seite, den Abschnitt und die Bildschirmbreite. Füge keine privaten Screenshots bei.

Öffne im Pull Request den Tab „Checks“ und prüfe „Documentation checks“. Der Job kontrolliert relative Pfade, Überschriften und Linkziele der Komponentenhinweise. Er prüft auch die angegebenen Firmware-Anforderungen, die Links zu den Meldeformularen und alle 24 Offline-Pakete zur Einrichtung samt <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Manifesten. Maintainer können ihn auf dem Standardbranch auch über Actions starten. Ein erfolgreicher Durchlauf bestätigt weder die Spielbarkeit noch die Erreichbarkeit externer Websites oder die Lizenzbedingungen.

## Durchsuchbare Tabellen pflegen

Ordne die Editionen in [Compatibility.csv](docs/Compatibility.csv) wie in der README an, jeweils mit der Basisversion zuerst. Aktualisiere bei jeder Änderung der Nachweise auch den [Leitfaden zu den Editionen](docs/Editions.md). Führe die Spalten „Paket“, „Launcher-Test“ und „Dokumentierte Spieltests“ unabhängig voneinander. Erfasse einen Start erst, wenn du die ausgewählte ausführbare Datei, die Spielsitzung und die Rückkehr zum selben Profil geprüft hast. Erfasse eine Mission erst nach beobachtetem Spielgeschehen. Der Dokumentationsworkflow gleicht die acht Zeilen mit den Anleitungen ab und prüft die sechs Gruppen der Laufzeitumgebungen.

Trage in [Settings.csv](docs/Settings.csv) pro Zeile eine Aufgabe ein. Nenne mögliche Suchbegriffe, das Menü und einen konkreten Handlungsschritt. Setze Felder mit Kommas in Anführungszeichen. Der Workflow lehnt doppelte Schlüssel, unvollständige Zeilen und Präfixe für Tabellenformeln ab. Prüfe die Einstellung im Launcher, bevor du ihre Beschreibung änderst.

## Anleitungen zur Einrichtung aufeinander abstimmen

Der [Checklistengenerator](../../.github/setup_cards.py) erstellt die [acht Checklisten](docs/Setup.md) aus der Kompatibilitätstabelle. Prüfe Änderungen an den Quelldaten, führe dann im Stammverzeichnis des Repositorys den folgenden Befehl aus und nimm die aktualisierte Anleitung in denselben Pull Request auf.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Die Dokumentationsprüfung lehnt veraltete Anleitungen ab. Der [manuelle Workflow](../../.github/workflows/setup.yml) erwartet Titel-ID, Version und Importformat. Gibst du bei Archiven zusätzlich die entpackte Größe in Byte an, enthalten Zusammenfassung und Checkliste eine [Schätzung des temporären Speicherbedarfs](docs/Installation.md#speicherplatz-für-das-archiv-prüfen). Stimme die Obergrenze von 8 GiB und die Reserve von 256 MiB mit dem Importprogramm ab. Das Artefakt enthält genau vier Dateien. Für die Aufbewahrung sind sieben Tage beantragt. Die <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Werte gelten für die unveränderten Dateien im ZIP-Archiv. Keiner der beiden Jobs benötigt Spiel, Firmware oder Benutzerprofil.

## Diskussionsformulare

Der [Community-Leitfaden](docs/Community.md) verlinkt auf drei Kategorien in <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Aktiviere für die Formulare „Discussions“ und richte „Q&A“ im Frage-Antwort-Format sowie „Ideas“ und „Show and tell“ als offene Diskussionen ein. Die Kategoriekennungen in den URLs müssen mit den Dateinamen der Vorlagen auf dem Standardbranch übereinstimmen. Die Vorlagen erstellen keine Kategorien.

Wenn sich der Name des Repositorys oder die Kategoriekennungen in den URLs ändern, aktualisiere zugleich die Links und die Auswahl der Meldeformulare. Die Dokumentationsprüfung kontrolliert lokale Ziele. Prüfe die verfügbaren Formulare nach der Veröffentlichung direkt auf <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Community

[Formate für Meldungen](docs/Community.md) · [Benchmark-Methodik](docs/Performance.md)

Suche zuerst in <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a> nach ähnlichen Meldungen. Nenne die Versionen von Launcher und Spiel, die Titel-ID, die Schritte zum Nachstellen sowie das erwartete und das tatsächliche Ergebnis. Teile keine Spielstände, persönlichen Daten, Schlüssel oder Spieldateien.

### Unterstützung auf Boosty

Die Unterstützung ist freiwillig. [Abos](https://boosty.to/vasyanvc) und [einmalige Spenden](https://boosty.to/vasyanvc/donate) haben keinen Einfluss auf den Zugang zu Funktionen, Updates oder Builds. Die Liste ist öffentlich. Wähle einen Spitznamen, den andere sehen dürfen. Veröffentliche keine Belege oder Zahlungsdaten. Die aktuellen Preise findest du auf <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

🔐 **Wer die Liste aktualisiert** · Alle können die Liste ansehen und herunterladen. Nur der Inhaber des Entwicklerkontos kann das Original bearbeiten. [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Offizielle Liste · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Ehrentafel](docs/Projects.md#ehrentafel) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monatsabo ↗](https://boosty.to/vasyanvc) · [₽ Einmalige Spende ↗](https://boosty.to/vasyanvc/donate) · [Sicher bezahlen](SECURITY.md#sicher-bezahlen)

## Quellen und Unterstützung durch KI

Nenne die Urheber aller übernommenen Inhalte und verlinke die Quellen und Nutzungsbedingungen. Falls dich KI unterstützt hat, nenne das Werkzeug und die betroffenen Dateien und beschreibe, was du selbst geprüft hast. Führe auch ungetestete Schritte auf. Lass private Prompts, Zugangsdaten und Spieldaten weg. Siehe [Hinweise zur Mitarbeit](docs/AI.md#mit-ki-zum-projekt-beitragen).
