# Erster Start nach Edition

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Setup.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Setup.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Setup.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Setup.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Setup.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Setup.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🎮 Erster Start](README.md#erster-start)</sub>

**Interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version.** Es ist keine Public Game Executable verfügbar. Verwenden Sie Ihr eigenes legal gekauftes Spiel und ein unverändertes <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Ziel 3.74 oder höher. Diese Version akzeptiert nur 3.74. Halten Sie alle Dateien auf Ihrem PC.

[📦 Importmethoden](#importmethoden) · [📋 Offline-Checkliste](#eine-einzige-checkliste-erstellen) · [🛟 Einrichtungshilfe](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

## Eigene Spielkopie auswählen

Normales Spiel funktioniert auf 1.00. Die Offline-Praxis erfordert das passende 1.02-Update. Passen Sie Ihren Titel ID an und wählen Sie die Zelle unter Ihrer Spielversion aus, um die Checkliste zu öffnen. Wählen Sie den ID für [Spielsprachen](Editions.md#eine-spielsprache-finden) und Dateianforderungen.

| Titel-ID | Edition | Basis 1.00 | Aktualisiert 1.02 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russland und Polen | [🚀 Start](#pcsb00232-100) | [🎮 Mission](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Vereinigte Staaten | [🚀 Start](#pcse00097-100) | [🚀 Start](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa | [🚀 Start](#pcsb00213-100) | [🚀 Start](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japan | [🚀 Start](#pcsg00135-100) | [🚀 Start](#pcsg00135-102) |

🚀 **Start** · Das Spiel begann und kehrte zum Launcher-Programm zurück.<br>
🎮 **Mission** · Ein Tester hat das Gameplay erreicht. Vollständige Playthroughs bleiben ungeprüft.

<sub>[Testprotokolle ansehen](Compatibility.csv) · [Nachweise lesen](Editions.md#ergebnisse-richtig-einordnen) · [Ergebnis teilen](Community.md#ein-kompatibilitätsergebnis-teilen)</sub>

## Importmethoden

- **Ordner** — wählen Sie den Spielordner aus, der `sce_sys` direkt enthält. Behalten Sie die Ordnerstruktur bei und speichern Sie das Update separat.
- **PKG** - Wählen Sie Paket aus, um eine unterstützte PKG-Datei zu importieren. Sie können die Basis und das passende Update in beiden Reihenfolgen auswählen. Der Launcher installiert die Basis vor dem Update. Es besteht keine Notwendigkeit, den PKG in einen ZIP zu wickeln.
- **Archiv** — für ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR verwendet dieser Build <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip unter `C:/Program Files/7-Zip/7z.exe`. Jedes Archiv darf nur eine Edition mit höchstens 50.000 Einträgen und insgesamt 8 GiB entpackten Daten enthalten. Zusätzlich zum Platz für die Bibliothek benötigen Sie auf dem temporären Laufwerk die entpackte Größe plus 256 MiB. Entpacken Sie verschachtelte Archive vor dem Import separat. Das Zeitlimit für das Entpacken beträgt fünf Minuten.

Ein Content Manager-Backup dient der Wiederherstellung. Ein Standalone-Patch kann das Basisspiel nicht ersetzen. · [Überprüfen Sie die unterstützten Layouts](Installation.md#2-privatkopie-anfertigen)

## Eine einzige Checkliste erstellen

Mit Schreibzugriff öffnen Sie eine Setup-Checkliste vorbereiten und wählen Sie Workflow auf dem Standardzweig ausführen aus. Wählen Sie den Titel ID, Version und Importformat. Die unten stehenden Checklisten funktionieren auch ohne Zugriff auf Aktionen. · [Erstellen Sie eine Setup-Checkliste](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml)

**Nur Archivieren** · Optional geben Sie die [unkomprimierte Größe in Bytes](Installation.md#speicherplatz-für-das-archiv-prüfen) ein. Geben Sie eine positive ganze Zahl mit bis zu 19 Ziffern, keine führenden Nullen und keine Trennzeichen ein. Geben Sie beispielsweise `3221225472` für 3 GiB ein. Wenn die Größe 8 GiB übersteigt, zeigen die Zusammenfassung und die Offline-Checkliste eine Warnung anstelle einer Platzschätzung an. Lassen Sie das Feld für Ordner und PKG leer. Der Wert ist im Lauf sichtbar. Geben Sie niemals Pfade ein oder laden Sie Dateien hoch.

**Ein Ergebnis melden?** Suchen Sie zuerst. Die folgenden Links schlagen einen Titel mit Ihrer Edition und Version vor. Bestätigen Sie beides im Formular und fügen Sie das Symptom oder die Testszene hinzu. Halten Sie Dateien und Protokolle privat. Wie zu berichten. · [Wie man berichtet](Reports.md)

<details><summary>Offline-Dateien herunterladen und prüfen</summary>

Wenn ein Lauf erfolgreich ist, können angemeldete Leser mit Repository-Zugriff Aktionen öffnen → Eine Setup-Checkliste vorbereiten, den Lauf für ihren Titel ID, Version und Format auswählen und den ZIP unter Artefakte herunterladen, bevor er abläuft. Der Artefaktname enthält alle drei Optionen. Es ist keine spielbare Version enthalten.

Extrahieren Sie den ZIP. Öffnen Sie Checklist.md in einem Texteditor, suchen Sie Settings.csv nach einer Einstellung und behalten Sie Bug-report.txt für Ihre eigenen Notizen. Überprüfen Sie die Dateien, bevor Sie sie bearbeiten. Führen Sie in <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell aus dem extrahierten Verzeichnis den folgenden Befehl aus.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

Vergleichen Sie jeden Wert mit dem gleichen Dateinamen in der Zusammenfassung. Letter Case spielt keine Rolle. Die lokale SHA256SUMS.txt ist eine Convenience-Kopie. Ein Match prüft nur die Integrität der Dateien. Wenn die Werte vor dem Bearbeiten abweichen, bestätigen Sie den Ablauf und laden Sie ihn erneut herunter. Laden Sie niemals Spieldateien, Firmware, Protokolle oder Profilarchive in diesen Workflow hoch.

</details>

## PCSB00232 1.00

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russland und Polen · Russisch, Polnisch

**Erforderliche Spieldateien** · Basisspiel PCSB00232

Das normale Spielen funktioniert mit 1.00. Offline-Übungen erfordern das passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSB00232 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Um Version 1.00 auszuführen, lassen Sie das Update nicht ausgewählt.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSB00232 1.00. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[Editionen](Editions.md#pcsb00232) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSB00232 1.00 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSB00232 1.02

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russland und Polen · Russisch, Polnisch

**Erforderliche Spieldateien** · Basisspiel PCSB00232 und Patch PCSB00232

Die Offline-Praxis erfordert dieses passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Der Test erreichte Operation 1. Es wurde nicht die vollständige Kampagne verifiziert.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSB00232 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Fügen Sie das PCSB00232 1.02-Update hinzu: Auch wenn sich zwei Editionen eine ausführbare Datei teilen, verwenden Sie das Update, das Ihrem Titel ID entspricht.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSB00232 1.02. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[Editionen](Editions.md#pcsb00232) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSB00232 1.02 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Vereinigte Staaten · Englisch

**Erforderliche Spieldateien** · Basisspiel PCSE00097

Das normale Spielen funktioniert mit 1.00. Offline-Übungen erfordern das passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSE00097 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Um Version 1.00 auszuführen, lassen Sie das Update nicht ausgewählt.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSE00097 1.00. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[Editionen](Editions.md#pcse00097) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSE00097 1.00 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Vereinigte Staaten · Englisch

**Erforderliche Spieldateien** · Basisspiel PCSE00097 und Patch PCSE00097

Die Offline-Praxis erfordert dieses passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSE00097 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Fügen Sie das PCSE00097 1.02-Update hinzu und verwenden Sie das <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Update für diese Edition.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSE00097 1.02. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[Editionen](Editions.md#pcse00097) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSE00097 1.02 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Englisch, Deutsch, Französisch, Italienisch, Spanisch

**Erforderliche Spieldateien** · Basisspiel PCSB00213

Das normale Spielen funktioniert mit 1.00. Offline-Übungen erfordern das passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSB00213 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Um Version 1.00 auszuführen, lassen Sie das Update nicht ausgewählt.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSB00213 1.00. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[Editionen](Editions.md#pcsb00213) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSB00213 1.00 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Englisch, Deutsch, Französisch, Italienisch, Spanisch

**Erforderliche Spieldateien** · Basisspiel PCSB00213 und Patch PCSB00213

Die Offline-Praxis erfordert dieses passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSB00213 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Fügen Sie das PCSB00213 1.02-Update hinzu: Auch wenn sich zwei Editionen eine ausführbare Datei teilen, verwenden Sie das Update, das Ihrem Titel ID entspricht.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSB00213 1.02. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[Editionen](Editions.md#pcsb00213) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSB00213 1.02 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Japan** · Japanisch

**Erforderliche Spieldateien** · Basisspiel PCSG00135

Das normale Spielen funktioniert mit 1.00. Offline-Übungen erfordern das passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSG00135 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Um Version 1.00 auszuführen, lassen Sie das Update nicht ausgewählt.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSG00135 1.00. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[Editionen](Editions.md#pcsg00135) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSG00135 1.00 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Japan** · Japanisch

**Erforderliche Spieldateien** · Basisspiel PCSG00135 und Patch PCSG00135

Die Offline-Praxis erfordert dieses passende 1.02-Update.

**Nachweise** · Paket verifiziert. Start und Rückgabe verifiziert. Gameplay für diese Kombination bleibt unbestätigt.

1. Erstellen oder wählen Sie im internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher ein lokales Profil und öffnen Sie die Spieleinrichtung.
2. Importieren Sie Ihr eigenes, legal gekauftes PCSG00135 1.00-Basisspiel. Wählen Sie eine Importmethode. · [Importmethode wählen](#importmethoden)
3. Fügen Sie das PCSG00135 1.02-Update hinzu: Auch wenn sich zwei Editionen eine ausführbare Datei teilen, verwenden Sie das Update, das Ihrem Titel ID entspricht.
4. Verwenden Sie Download oder wählen Sie eine unveränderte offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm ihn zuerst. Das Projekt zielt auf 3.74 oder höher ab, aber diese Version akzeptiert nur 3.74.
5. Überprüfen Sie den erkannten PCSG00135 1.02. Wählen Sie eine Spielsprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Änderungen an. Wenn sich nichts geändert hat, wählen Sie Check. Bereiten Sie Shader vor, wenn Sie dazu aufgefordert werden, und überprüfen Sie alle Schritte unter Play.

Meldungen suchen · [Diese Version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [Alle Versionen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[Editionen](Editions.md#pcsg00135) · [PUP-Datei prüfen](Installation.md#4-systemsoftware-einrichten) · [Version wechseln](#eigene-spielkopie-auswählen) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

<details><summary>Fehlermeldung für diese Version kopieren</summary>

```text
[Bug] PCSG00135 1.02 — Problem kurz beschreiben

Build oder ungefähres Datum:
Szene oder Menü und letzte Aktion:
Erwartetes Ergebnis:
Tatsächliches Ergebnis:
Häufigkeit oder Anzahl der Versuche:
Windows-Version, Gerät und Treiber (falls relevant):
Früherer funktionierender Build, falls bekannt:

Ein einziges Auftreten genügt. Wiederhole niemals einen Schritt, der deine Spielstände gefährdet.
Lass Kontonamen, private Dateipfade, Profile, Protokolle, Spieldateien und Firmware weg.
Prüfe deine Notizen, bevor du sie in das Meldeformular kopierst.
```

</details>

<sub>[↑ Zurück zu den Editionen](#eigene-spielkopie-auswählen) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
