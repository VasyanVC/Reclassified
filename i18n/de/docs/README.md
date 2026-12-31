# 🧭 Anleitungen zu Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Leitfäden</sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Dateien und Build-Schritte</summary>

Der Quellcode für Launcher, Rekompilierer und Laufzeitumgebung steht unter src. Ein vollständiger Build benötigt weitere Abhängigkeiten und lokale Dateien. Spiel, Firmware und Schlüssel sind nicht enthalten.

Für die lokale Vorschau von 0.0.2 wird auch das ursprüngliche Windows-ZIP-Archiv von 0.0.1 benötigt. Es enthält Ressourcen und vorkompilierte Programme.

Öffne in [RecompLauncher](https://recomplauncher.com/sdk) die Funktion **Easy Setup** für Reclassified 0.0.2 und wähle den Ordner des Hauptspiels. Optional kannst du den separaten Ordner des Updates 1.02 für dieselbe Region und die offizielle PS Vita-Systemsoftware 3.74 als Original-PUP oder geprüften Systemordner angeben.

Warte auf die Bestätigung des Imports. RecompLauncher importiert die ausgewählten Dateien einmalig bei der Vorbereitung. Mit **Play** öffnest du Reclassified. Falls du die Systemsoftware übersprungen hast, füge sie dort hinzu. Bereite die Shader vor und starte das Spiel.

Du kannst Reclassified.exe direkt starten, ohne RecompLauncher zu installieren. Beim direkten Start oder nach Auswahl von **Skip Easy Setup** importierst du die Dateien manuell in der Spieleinrichtung. Den Installationsordner von RecompLauncher musst du in Reclassified nicht auswählen.

Nach bestätigtem Import ist das Spiel in der Bibliothek gespeichert. Zum Spielen brauchst du die Originalkopie nicht mehr. Die Quelldateien oder das Spielabbild außerhalb der Installation kannst du löschen. Behalte eine Sicherung für die Neuinstallation.

Behalte die gesamte Reclassified-Installation samt Daten. Beim direkten Start liegen sie in `Data`, beim Start über [RecompLauncher](https://recomplauncher.com/sdk) in `recompdata`. Profile werden nicht automatisch zwischen den Ordnern übertragen.

Ein Eintrag im Katalog von [RecompLauncher](https://recomplauncher.com/sdk) ist noch nicht bestätigt.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **Am 31. Dezember 2026 erschien mit <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1 die erste Version für <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64.** Ein Profil kannst du ohne das Spiel einrichten. Spielen ist erst möglich, wenn dein eigenes Spiel, die Systemsoftware und die Shader vorbereitet sind. · [Versionen](https://github.com/VasyanVC/Reclassified/releases) · [Erste Schritte](Installation.md)<br>Das Repository-Archiv enthält Quellcode und Dokumentation. Den fertigen Launcher findest du unter [Releases](https://github.com/VasyanVC/Reclassified/releases).

| Wo möchtest du anfangen? | Nächster Schritt |
| --- | --- |
| 🗺️ Ich möchte wissen, wann ich spielen kann | [Stand der Plattformen](Installation.md#plattformen) · [Reihenfolge der Portierungen](ROADMAP.md#reihenfolge-der-plattformen) · [Testverlauf](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Systemanforderungen prüfen](Installation.md#anforderungen) · [Edition bestimmen](Editions.md#eine-spielsprache-finden) · [Eigene Checkliste öffnen](Setup.md#eigene-spielkopie-auswählen) |
| 🐞 Ich habe ein Problem | [Symptom finden](../SUPPORT.md#fehler-nach-symptom-suchen) · [Vorhandene Meldungen prüfen](Reports.md#eine-vorhandene-meldung-finden) · [Ein Formular auswählen](../SUPPORT.md#meldeformular-auswählen) |

[📖 Launcher-Hilfe](Information.md) · [🎮 Einrichtung](#erster-start) · [🎛️ Spielen](#spielereinstellungen) · [🛟 Hilfe](#fehlerbehebung) · [📊 Tests](#tests) · [🧩 Projekt](#projektreferenz)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

| Bereich im Launcher | Anleitungen |
| --- | --- |
| 🚀 <a href="../../../docs/guide/de.md#01-überblick-und-einstieg">01 Überblick und Einstieg</a> | <a href="Installation.md">Vom eigenen <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Spiel bis zum ersten Start</a> · <a href="../SUPPORT.md">Support</a> |
| 🖥️ <a href="../../../docs/guide/de.md#02-kompatibilität-und-leistung">02 Kompatibilität und Leistung</a> | <a href="Performance.md">Leistung und Ressourcennutzung</a> · <a href="ROADMAP.md">Entwicklungsplan</a> |
| 📦 <a href="../../../docs/guide/de.md#03-einrichtung-und-start">03 Einrichtung und Start</a> | <a href="Editions.md">Leitfaden zu den Editionen</a> · <a href="Setup.md">Erster Start nach Edition</a> |
| 🎮 <a href="../../../docs/guide/de.md#04-spieleinstellungen-auf-dem-pc">04 Spieleinstellungen auf dem PC</a> | <a href="PLAYER.md">Spielhandbuch</a> · <a href="Comparison.md">Leistungs- und Regressionstests</a> |
| 🎛️ <a href="../../../docs/guide/de.md#05-overlay-und-einstellungen-im-spiel">05 Overlay und Einstellungen im Spiel</a> | <a href="PLAYER.md">Spielhandbuch</a> · <a href="../SUPPORT.md">Support</a> |
| 👤 <a href="../../../docs/guide/de.md#06-profil-und-spielfortschritt">06 Profil und Spielfortschritt</a> | <a href="Profiles.md">Profile, Spielstände und Trophäen</a> · <a href="Reports.md">Ein Problem melden</a> |
| 🛠️ <a href="../../../docs/guide/de.md#07-meine-arbeit-am-projekt">07 Meine Arbeit am Projekt</a> | <a href="Projects.md">Projektleitfaden</a> · <a href="AI.md">KI-Einsatz</a> |
| ⚙️ <a href="../../../docs/guide/de.md#08-technologie-und-daten">08 Technologie und Daten</a> | <a href="TECHNOLOGY.md">Von der <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita zu <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Sicherheitsrichtlinie</a> |
| ⚖️ <a href="../../../docs/guide/de.md#09-rechte-und-bedingungen">09 Rechte und Bedingungen</a> | <a href="Rights.md">Rechte und Weitergabe</a> · <a href="../CONTRIBUTING.md">Feedback zur Dokumentation</a> |
| 📜 <a href="../../../docs/guide/de.md#10-lizenztexte-und-hinweise">10 Lizenztexte und Hinweise</a> | <a href="Notices.md">Rechtliche Hinweise zu den Komponenten</a> · <a href="Rights.md">Rechte und Weitergabe</a> |

</details>

## Erster Start

**Portable Version 0.0.1** · Entpacke das gesamte Archiv in einen Ordner mit Schreibzugriff. Starte <code>Reclassified.exe</code> neben dem Ordner <code>App</code>. Die ZIP-Datei mit dem Quellcode auf <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> enthält den Launcher nicht.

📦 [Installation](Installation.md) · 👤 [Profil übertragen](Profiles.md) · 🛟 [Starthilfe](../SUPPORT.md) · [Anforderungen](Installation.md#anforderungen) · [Spielen gesperrt?](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt)

| Ich habe … | Erste Schritte | Nächster Schritt |
| --- | --- | --- |
| **Eine Ausgabe für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Anforderungen](Installation.md#anforderungen) · [Titel-ID ermitteln](Installation.md#1-eigene-spielkopie-identifizieren) | [Spielsprachen](Editions.md#eine-spielsprache-finden) |
| **Einen Ordner, eine PKG-Datei oder ein Archiv** | [Importmethode wählen](Setup.md#importmethoden) | [Checkliste nach Edition und Version](Setup.md#eigene-spielkopie-auswählen) |
| **Eine Update-Datei** | [Spiel-Patch oder Systemsoftware?](Installation.md#aktualisierungen) | [Systemsoftware](Installation.md#4-systemsoftware-einrichten) |
| **Ein bestehendes Profil** | [Auf einen anderen PC umziehen](Profiles.md#auf-einen-anderen-pc-umziehen) | [ZIP-Dateien vergleichen](Profiles.md#zip-archiv-vor-dem-import-prüfen) · [Spielfortschritt prüfen](Profiles.md#übertragung-prüfen) |

<sub>Du möchtest offline arbeiten? [Erstelle eine persönliche Checkliste](Setup.md#einzelne-checkliste-erstellen), solange du noch online bist. Der Workflow verwendet deine Auswahl und benötigt keine Spieldateien.</sub>

## Spielereinstellungen

**Eine Steuerungsoption finden** · [Durchsuche das Einstellungsverzeichnis](Settings.csv) oder öffne die [Anleitung für Spieler](PLAYER.md). [Im Launcher kannst du in der gewählten Sprache nach Hilfe suchen](PLAYER.md#im-launcher-leitfaden-suchen).

🔎 [Suche im Launcher](PLAYER.md#im-launcher-leitfaden-suchen) · [Anzeige](PLAYER.md#anzeige-bildrate-und-sichtfeld) · [Ton](PLAYER.md#audio-samples-und-synchronisation) · [Eingabe](PLAYER.md#steuerung)

| Bereich | Anpassen | Wenn etwas nicht stimmt |
| --- | --- | --- |
| 🎮 Eingabe | [Steuerung](PLAYER.md#steuerung) · [Overlay-Taste](PLAYER.md#overlay-im-spiel) | [Doppelte Eingaben oder falsche Symbole](../SUPPORT.md#doppelte-eingaben-und-wechselnde-tastenhinweise) |
| 🖥️ Bild | [Grafik](PLAYER.md#grafik-und-leistung) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [HUD-Editor](PLAYER.md#hud-editor) | [Unscharfes Bild oder abgeschnittene Ränder](../SUPPORT.md#bilddarstellung-prüfen) |
| 🔊 Ton | [Lautstärke](PLAYER.md#ton-und-synchronisation) · [Menümusik](PLAYER.md#menümusik) · [Tonversatz](PLAYER.md#tonversatz) | [Dialoge, Videos und Tonaussetzer](../SUPPORT.md#ton-und-videos) |
| 🏆 Fortschritt | [Lokale Trophäen](Profiles.md#lokale-trophäen) · [Statistiken](PLAYER.md#fehlende-statistiken-verstehen) | [Fehlender Spielfortschritt](Profiles.md#fehlender-spielfortschritt) |

## Fehlerbehebung

> [!IMPORTANT]
> **Fehlt ein Spielstand?** Lass die letzte funktionierende Sicherung unverändert. [Prüfe Spieler und Edition](Profiles.md#fehlender-spielfortschritt), bevor du etwas importierst, zurücksetzt oder ein neues Spiel startest.

- **„Spielen“ ist gesperrt** → [Beide Vorbereitungsschritte prüfen](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt).
- **Leerer Launcher oder schwarzer Bildschirm?** → [Zuletzt sichtbares Fenster auswählen](../SUPPORT.md#startprobleme-und-schwarze-bildschirme).
- **Etwas ist schiefgegangen** → [Symptom auswählen](../SUPPORT.md#fehler-nach-symptom-suchen) · [Bekannte Einschränkungen](Feedback.md#bekannte-einschränkungen-und-testlücken) · [Eine vorhandene Meldung finden](Reports.md#eine-vorhandene-meldung-finden).
- **Du möchtest das Problem melden?** → [Meldeformular auswählen](../SUPPORT.md#meldeformular-auswählen) · [Rückmeldung zu einer Fehlerbehebung geben](Reports.md#eine-gemeldete-fehlerbehebung-überprüfen).
- **Du hast eine Frage oder Idee?** → [Diskussion auswählen](Community.md#einen-kanal-auswählen) · [Änderung vorschlagen](Feedback.md#verbesserung-vorschlagen).

## Tests

*Paketprüfungen, [Starttests](Editions.md#startprüfungen), kurze Missionsabschnitte und vollständige Spieldurchläufe beantworten unterschiedliche Fragen.*

| Frage | Nachweise | Selbst ausprobieren |
| --- | --- | --- |
| **Welche Editionen wurden überprüft?** | [Kompatibilitätsberichte](Compatibility.csv) · [So liest du die Ergebnisse](Editions.md#ergebnisse-richtig-einordnen) | [Ein Testergebnis teilen](Community.md#ein-kompatibilitätsergebnis-teilen) |
| **Wie schnell lief das Spiel?** | [Testergebnisse nach Szenario](Performance.md#einen-test-auswählen) · [Messdaten zu Einzelbildern](Campaign.csv) · [Diagramm der Bildzeiten](Campaign.svg) | [Zwei Testläufe auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub vergleichen](Comparison.md#auf-github-berechnen) |
| **Was hat sich geändert?** | [Testverlauf](../CHANGELOG.md) · [Zu überprüfende Änderungen](Feedback.md#letzte-verbesserungen-überprüfen) | [Auf eine Regression prüfen](Comparison.md#bei-einer-regression-in-einer-neuen-version) |

## Projektreferenz

- **Entwicklung** · [Entwicklungsplan](ROADMAP.md) · [Mitwirken](../CONTRIBUTING.md) · [Sicherheitsrichtlinie](../SECURITY.md)
- **Technologie** · [Ablaufdiagramm zum Spielstart](TECHNOLOGY.md#ablaufdiagramm-zum-spielstart) · [Laufzeitumgebung und Grafik](TECHNOLOGY.md#während-des-spiels) · [Glossar](TECHNOLOGY.md#glossar)
- **Mitwirkende und Werkzeuge** · [Entwickler](Projects.md#entwickler) · [Mitwirkende](Projects.md#mitwirkende) · [Ehrentafel](Projects.md#ehrentafel) · [Verwandte Projekte](Projects.md#wie-andere-projekte-das-problem-angehen) · [KI-Einsatz](AI.md)
- **Veröffentlichung** · [Rechte und Lizenzen](Rights.md) · [Rechtliche Hinweise zu den Komponenten](Notices.md) · [Lokale Daten und Netzwerkzugriff](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)
- **Datenschutz und Updates** · [Konten und lokale Daten](../SUPPORT.md#konten-datenschutz-und-lokale-daten) · [Externe Anfragen](../SUPPORT.md#updates-downloads-und-externe-websites) · [Datei prüfen](../SUPPORT.md#zertifikate-digitale-signaturen-und-dateiprüfung)

<sub>[↑ Zurück zum ersten Start](#erster-start) · [Fehler in der Dokumentation melden](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Repository-Übersicht](../README.md#erste-schritte)</sub>
