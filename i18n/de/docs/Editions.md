# Leitfaden zu den Editionen

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#erster-start">🎮 Erster Start</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 📦 **<a href="../../../docs/guide/de.md#03-einrichtung-und-start">03 Einrichtung und Start</a>** — <a href="../../../docs/guide/de.md#dein-spiel-und-die-systemsoftware">Dein Spiel und die Systemsoftware</a> · <a href="../../../docs/guide/de.md#spieleinrichtung-und-versionsprüfung">Spieleinrichtung und Versionsprüfung</a> · <a href="../../../docs/guide/de.md#launcher-sprache-spielsprache-und-region">Launcher-Sprache, Spielsprache und Region</a>

</details>

Die Titel-ID findest du auf der Spielkarte oder in den Metadaten der Anwendung. Verwende deine eigene, legal erworbene Kopie des ursprünglichen Spiels in Version 1.00. Für Version 1.02 brauchst du das Update mit derselben Titel-ID. Dieses Update ist für das [Offline-Training](Profiles.md#offline-training-und-lokale-ergebnisse) erforderlich. Beide Versionen setzen [die offizielle, unveränderte Systemsoftware für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita](Installation.md#4-systemsoftware-einrichten) voraus. Geplant ist die Unterstützung ab 3.74. Diese Version von Reclassified akzeptiert nur 3.74.

> 💡 **Version 1.02 ist schon installiert?** Beim erneuten Import von `app0` bleibt das Update für diese Titel-ID erhalten. Um 1.00 separat zu testen, entpacke die ZIP-Datei in einen neuen, leeren Ordner und importiere dort nur `app0`. Lass deine bisherige Bibliothek unverändert.

> 📂 Wähle in Version 0.0.2 bei der Spieleinrichtung die Option „Ordner“ und gib den übergeordneten Ordner einer Ausgabe an. Der Launcher erkennt Spiel, Update, Region und Versionen anhand von `sce_sys/param.sfo` in den Unterordnern. Für 1.00 reicht das Hauptspiel.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Mit der Checkliste für die genaue Version beginnen](Setup.md) · [Warum die Laufzeitumgebung wechselt](TECHNOLOGY.md#ablaufdiagramm-zum-spielstart)

## Eine Spielsprache finden

Wähle eine Sprache, prüfe die Titel-ID deiner Spielkopie und öffne die Checkliste für deine Version. Auch wenn zwei Editionen dieselbe Sprache anbieten, muss der Patch zum Basisspiel passen.

| Spielsprachen | Titel-ID | Einrichtung nach Version |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Französisch</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Deutsch</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italienisch</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spanisch</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanisch</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polnisch</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russisch</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### Welche Spracheinstellung soll ich ändern?

| Was du ändern möchtest | Menüpfad | Was zu erwarten ist |
| --- | --- | --- |
| 🌐 Menüs und Meldungen des Launchers | Sprachauswahl im Profilmenü | Der Hinweis zum Überspringen und lokale Trophäenbenachrichtigungen richten sich nach dieser Einstellung. Die [Sprachprobe](PLAYER.md#ton-und-synchronisation) ist bei russischer Benutzeroberfläche auf Russisch, sonst auf Englisch. |
| 🎮 Spielmenüs, Dialoge oder Videos | **Spiel einrichten** → Edition und Spielsprache → Prüfen und anwenden | Welche Sprachen verfügbar sind, hängt von den Dateien deiner Spielkopie ab. Die gewählte Spielsprache wird auch für den Launcher und das Overlay übernommen. Die Sprache der Benutzeroberfläche kannst du anschließend ändern. |

<details><summary>🌐 Meine Kopie enthält Englisch. Welches Update benötige ich?</summary>

Das Update muss zur Titel-ID deiner Spielkopie passen. [PCSE00097](#pcse00097) und [PCSB00213](#pcsb00213) enthalten beide Englisch, ihre Updates sind jedoch nicht austauschbar. [Sichere dein Profil](Profiles.md#auf-dem-ursprünglichen-pc) vor dem Editionswechsel.

*Beispiel* · Wähle unter „Spiel einrichten“ eine <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Edition aus, übernimm Englisch als Spielsprache und stelle den Launcher auf Deutsch um. Die Menüs erscheinen auf Deutsch, die Sprachprobe und die Dialoge in den Missionen bleiben auf Englisch. Falls die Dialoge stumm bleiben, [prüfe die Audioeinstellungen](../SUPPORT.md#ton-und-videos).

</details>

**Launcher-Sprachen** · Englisch, Russisch, Deutsch, Französisch, Spanisch, Italienisch, Polnisch und Japanisch.

[Ein Sprachproblem melden](Feedback.md#ein-sprachproblem-melden) · [Eine weitere Sprache vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Testprotokolle durchsuchen

Öffne [Compatibility.csv](Compatibility.csv). Suche nach „Englisch“, um beide Editionen mit englischer Sprache zu finden, nach „1.02“ für die aktualisierten Editionen oder nach „Operation 1“ für die dokumentierte Mission. Die Gruppe der Laufzeitumgebung kennzeichnet die vom Paket verwendete ausführbare Datei. Auch Editionen mit der Kennzeichnung „Gemeinsames Update“ benötigen einen Patch für ihre eigene Region. Der Launcher ermittelt anhand der Titel-ID und Spielversion den benötigten Build.

Wähle in der [Checkliste für deine Edition](Setup.md#eigene-spielkopie-auswählen) eine Version, um die passenden Meldelinks zu sehen. Wenn du auf eine Tabellenzeile verweisen möchtest, wähle auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub die Zeilennummer aus und kopiere die Adresse. Nenne zusätzlich die Titel-ID und die Version, weil sich Zeilen verschieben können.

## Ergebnisse richtig einordnen

✅ **Der Entwickler bestätigt, dass die Kampagne in allen vier Editionen mit Version 1.00 und 1.02 durchspielbar ist.** Der Entwickler hat alle Missionen abgeschlossen und erneut gespielt. Dabei traten keine Fehler auf, die den Spielfortschritt blockierten.

Diese Prüfungen beziehen sich auf die <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. Die Titel-ID bezeichnet die Edition des Spiels und gibt keine Auskunft über unterstützte Zielplattformen. [Plattformstatus prüfen](Installation.md#plattformen).

[Alle Editionen und Versionen vergleichen](Setup.md#eigene-spielkopie-auswählen) · [Meldungen nach Testphase suchen](Community.md#welche-testphase-sollte-ich-wählen)

| Eintrag im Testprotokoll | Was ein Tester bestätigt hat |
| --- | --- |
| 📦 **Paket geprüft** | Das Paket enthielt die für diese Titel-ID und Version vorgesehene ausführbare Datei. |
| 🚀 **Start und Rückkehr geprüft** | Der Launcher startete die erwartete Laufzeitumgebung, erfasste eine Sitzung und kehrte zum selben Testprofil zurück. |
| 🎮 **Operation 1 erreicht** | In einem separaten Test der angegebenen Edition wurde der spielbare Abschnitt der ersten Operation erreicht. |

### Startprüfungen

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 29. Dezember 2026. Das Spiel startete in 30 Sitzungen und kehrte jeweils zum selben Spielerprofil zurück.

- **18** mit gezielter Sprachwahl, sodass jede aufgeführte Sprache in 1.00 und 1.02 vertreten war
- **8** mit der Erstauswahl, einmal pro Edition und Version
- **4** im Offline-Training mit 1.02, einmal je Edition

| Titel-ID | Ausgewählte Spielsprachen in 1.00 und 1.02 | Erstauswahl | Training mit 1.02 | Starts |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russisch</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polnisch</kbd> | Beide Versionen | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russisch</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch (US)</kbd> | Beide Versionen | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch (US)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch (UK)</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Deutsch</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Französisch</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italienisch</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spanisch</kbd> | Beide Versionen | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Englisch (UK)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanisch</kbd> | Beide Versionen | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanisch</kbd> | 5 |

<details>
<summary>🔍 Wie wir jeden Start überprüft haben</summary>

<sub>Ergebnisse eines früheren Builds. Starttests für diesen Build werden separat erfasst.</sub>

Für jeden Test kamen ein temporäres Spielerprofil, eine vorbereitete Kopie der ausgewählten Edition und die offizielle Systemsoftware 3.74 für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita zum Einsatz. Der Launcher erkannte die Titel-ID, lud den zugehörigen Trophäenkatalog, bereitete die Shader vor und wurde vor der Auswahl von „Spielen“ neu geladen. Die Tests bestätigten, dass die vorgesehene Laufzeitumgebung die richtige Edition einband, Frame 489 erreichte und eine neue Sitzung erfasste. Der Launcher kehrte zum selben Profil zurück, ohne erneut zur Shader-Vorbereitung aufzufordern.

Jeder Durchlauf verwendete einen eigenen Arbeitsordner, Tastatur und Maus, stummgeschalteten Ton und ein ausgeblendetes Spielfenster. Wir prüften die im Launcher ausgewählte Sprache und den Spielstart. Die Tests belegen weder die tatsächlich hörbare Sprache noch die Richtigkeit der Untertitel, die Bildqualität, den Missionsfortschritt oder den Abschluss der Kampagne. Da für alle acht Kombinationen vorbereitete Dateien verwendet wurden, decken die Ergebnisse nicht jedes Importformat ab.

</details>

[Ergebnisse aus dem Spiel melden](Community.md#welche-testphase-sollte-ich-wählen)

[Einen anderen Build dieser Edition testen](Comparison.md) · [Dokumentierten Testverlauf ansehen](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russland und <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polen · Russisch, Polnisch

| Spielversion | Erforderliche Spieldateien | Testabdeckung |
| --- | --- | --- |
| 1.00 | Basisspiel PCSB00232 | Paket geprüft. Start und Rückkehr geprüft |
| 1.02 | Basisspiel PCSB00232 und Patch PCSB00232 | Paket geprüft. Start und Rückkehr geprüft. Operation 1 erreicht |

Wähle diese Edition für Russisch oder Polnisch. Der [Test von Operation 1](../CHANGELOG.md#testergebnisse) bezieht sich auf Version 1.02.

[Diese Spielkopie vorbereiten](Installation.md) · [Speicherplatzbedarf](Performance.md#lokaler-speicher) · [Testergebnis melden](Community.md#berichtsvorlage)

## PCSE00097

Vereinigte Staaten · Englisch

| Spielversion | Erforderliche Spieldateien | Testabdeckung |
| --- | --- | --- |
| 1.00 | Basisspiel PCSE00097 | Paket geprüft. Start und Rückkehr geprüft |
| 1.02 | Basisspiel PCSE00097 und Patch PCSE00097 | Paket geprüft. Start und Rückkehr geprüft |

Das <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Update verwendet eine eigene Laufzeitumgebung. Der europäische Patch kann es nicht ersetzen.

[Diese Spielkopie vorbereiten](Installation.md) · [Speicherplatzbedarf](Performance.md#lokaler-speicher) · [Testergebnis melden](Community.md#berichtsvorlage)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Englisch, Deutsch, Französisch, Italienisch, Spanisch

| Spielversion | Erforderliche Spieldateien | Testabdeckung |
| --- | --- | --- |
| 1.00 | Basisspiel PCSB00213 | Paket geprüft. Start und Rückkehr geprüft |
| 1.02 | Basisspiel PCSB00213 und Patch PCSB00213 | Paket geprüft. Start und Rückkehr geprüft |

Die andere europäische Edition, [PCSB00232](#pcsb00232), verwendet andere Sprachdateien. Halte die beiden Installationen getrennt.

[Diese Spielkopie vorbereiten](Installation.md) · [Speicherplatzbedarf](Performance.md#lokaler-speicher) · [Testergebnis melden](Community.md#berichtsvorlage)

## PCSG00135

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Japan** · Japanisch

| Spielversion | Erforderliche Spieldateien | Testabdeckung |
| --- | --- | --- |
| 1.00 | Basisspiel PCSG00135 | Paket geprüft. Start und Rückkehr geprüft |
| 1.02 | Basisspiel PCSG00135 und Patch PCSG00135 | Paket geprüft. Start und Rückkehr geprüft |

Der Launcher kann auf Englisch laufen, während das Spiel auf Japanisch bleibt. Die Sprache der Benutzeroberfläche ändert weder Dialoge noch Videos.

[Diese Spielkopie vorbereiten](Installation.md) · [Speicherplatzbedarf](Performance.md#lokaler-speicher) · [Testergebnis melden](Community.md#berichtsvorlage)

## Edition wechseln

> [!TIP]
> [Sichere vor dem Editionswechsel das aktive Profil](Profiles.md#auf-dem-ursprünglichen-pc). Auch bei gemeinsamer Sprache sind die Updates nicht austauschbar.

Sichere vor dem Wechsel das aktive Profil. Wähle die neue Titel-ID aus, prüfe die Dateien und kontrolliere anschließend, ob die Shader bereit sind. Nutze für getrennte Spielstände eigene Profile. Gib weder die Originalpakete noch die Profilsicherungen weiter.

[Erste Schritte](../README.md#erste-schritte) · [Warum es sechs ausführbare Dateien gibt](#die-tabelle-lesen)

## Die Tabelle lesen

Der Launcher ermittelt die Region und Version deiner Kopie und wählt automatisch die passende vorab erstellte <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>-Datei aus. Dein PC muss den Spielcode nicht kompilieren.

**Warum sechs ausführbare Dateien acht Kombinationen abdecken.** Jede Edition hat für 1.00 einen eigenen Build. Bei 1.02 verwendet die <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Edition eine eigene ausführbare Datei. Die übrigen drei teilen sich eine zweite und verwenden jeweils ihre regionalen Daten. Beide Versionen bestanden die Paketprüfungen für alle vier Titel-IDs. Verwende nur das Update für deine genaue Titel-ID. Prüfe nach einem Wechsel der Grafikkarte oder einem Treiberupdate, ob die Shader bereit sind.

[Beispiel für die Auswahl der Laufzeitumgebung ansehen](TECHNOLOGY.md#was-wird-auf-meinem-pc-kompiliert) · [Zurück zur Kompatibilität](../README.md#kompatibilität)

---

<sub>[↑ Zurück zum ersten Start](README.md#erster-start) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
