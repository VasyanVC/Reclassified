# 🧭 Anleitungen zu Reclassified

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Leitfäden</sub>

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/README.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/README.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](README.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/README.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/README.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/README.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/README.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/README.md)

> [!NOTE]
> **Es ist keine öffentliche Version verfügbar.** Der ZIP enthält Dokumentations- und Projektressourcen. Diese Anweisungen beziehen sich auf die interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 Version. [Downloads und ZIP Dateien](../SUPPORT.md#häufige-fragen)

| Wo fangen Sie an? | Nächster Schritt |
| --- | --- |
| 🗺️ Ich will wissen, wann ich spielen kann | [Bahnsteigstatus](Installation.md#plattformen) · [Portsequenz](ROADMAP.md#reihenfolge-der-plattformen) · [Testverlauf](../CHANGELOG.md) |
| 🎮 Ich habe Zugriff auf die <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Version | [Systemanforderungen prüfen](Installation.md#anforderungen) · [Identifizieren Sie Ihre Edition](Editions.md#eine-spielsprache-finden) · [Eigene Checkliste öffnen](Setup.md#eigene-spielkopie-auswählen) |
| 🐞 Ich stieß auf ein Problem | [Symptom finden](../SUPPORT.md#fehler-nach-symptom-suchen) · [Vorhandene Meldungen prüfen](Reports.md#eine-vorhandene-meldung-finden) · [Ein Formular auswählen](../SUPPORT.md#meldeformular-auswählen) |

[📖 Launcher-Hilfe](Information.md) · [🎮 Einrichtung](#erster-start) · [🎛️ Spielen](#spielereinstellungen) · [🛟 Hilfe](#fehlerbehebung) · [📊 Tests](#tests) · [🧩 Projekt](#projektreferenz)

## Erster Start

| Ich habe... | Erste Schritte | Dann Kontrolle |
| --- | --- | --- |
| **Eine <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita Kopie** | [Anforderungen](Installation.md#anforderungen) · [Titel-ID ermitteln](Installation.md#1-eigene-spielkopie-identifizieren) | [Spielsprachen](Editions.md#eine-spielsprache-finden) |
| **Ein Ordner, PKG oder Archiv** | [Importmethode wählen](Setup.md#importmethoden) | [Checkliste nach Edition und Version](Setup.md#eigene-spielkopie-auswählen) |
| **Eine Aktualisierungsdatei** | [Spiel-Patch oder Systemsoftware?](Installation.md#aktualisierungen) | [Überprüfen Sie den offiziellen PUP](Installation.md#4-systemsoftware-einrichten) |
| **Ein bestehendes Profil** | [Auf einen anderen PC umziehen](Profiles.md#auf-einen-anderen-pc-umziehen) | [ZIP-Dateien vergleichen](Profiles.md#zip-archiv-vor-dem-import-prüfen) · [Überprüfung der Fortschritte](Profiles.md#übertragung-prüfen) |

<sub>Offline arbeiten? Bereiten Sie eine persönliche Checkliste vor, während Sie verbunden sind. Der Workflow verwendet Ihre Auswahl und benötigt niemals Ihre Spieldateien. · [Erstellen Sie eine persönliche Checkliste](Setup.md#eine-einzige-checkliste-erstellen)</sub>

## Spielereinstellungen

**Eine Steuerungsoption finden** · Suchen Sie im Einstellungsindex oder öffnen Sie den Spielerführer, suchen Sie im Launcher-Programm nach Hilfe in Ihrer ausgewählten Sprache. · [Einstellungsverzeichnis durchsuchen](Settings.csv) · [Spielerhandbuch](PLAYER.md) · [Im Launcher suchen](PLAYER.md#im-launcher-leitfaden-suchen)

| Fläche | Anpassen | Wenn etwas falsch aussieht |
| --- | --- | --- |
| 🎮 Input | [Steuerung](PLAYER.md#steuerung) · [Überlagerungsabkürzung](PLAYER.md#overlay-im-spiel) | [Doppelte Eingaben oder falsche Symbole](../SUPPORT.md#doppelte-eingaben-und-wechselnde-tastenhinweise) |
| 🖥️ Bild | [Grafik](PLAYER.md#grafik-und-leistung) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [HUD-Editor](PLAYER.md#hud-editor) | [Abgeschnittene oder abgeschnittene Kanten](../SUPPORT.md#bilddarstellung-prüfen) |
| 🔊 Ton | [Volumen](PLAYER.md#ton-und-synchronisation) · [Menümusik](PLAYER.md#menümusik) · [Verzögerungskorrektur](PLAYER.md#audioverzögerung-korrigieren) | [Dialoge, Filme und Dropouts](../SUPPORT.md#ton-und-videos) |
| 🏆 Fortschritt | [Lokale Trophäen](Profiles.md#lokale-trophäen) · [Statistik](PLAYER.md#fehlende-statistiken-verstehen) | [Fehlender Spielfortschritt](Profiles.md#fehlender-spielfortschritt) |

## Fehlerbehebung

> [!IMPORTANT]
> **Fehlt ein Save?** Halten Sie das letzte funktionierende Backup intakt. Überprüfen Sie den Player und die Edition, bevor Sie ein neues Spiel importieren, zurücksetzen oder starten. · [Spieler und Edition prüfen](Profiles.md#fehlender-spielfortschritt)

- Spiel ist gesperrt → Überprüfen Sie die beiden Vorbereitungsschritte. · [Beide Vorbereitungsschritte prüfen](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt)
- Blank Launcher oder schwarzer Bildschirm? → [Wählen Sie das letzte Fenster, das Sie gesehen haben](../SUPPORT.md#startprobleme-und-schwarze-bildschirme).
- Etwas ist schief gelaufen → Wählen Sie ein Symptom · [Symptom auswählen](../SUPPORT.md#fehler-nach-symptom-suchen) · [Bekannte Einschränkungen](Feedback.md#bekannte-einschränkungen-und-testlücken) · [Eine vorhandene Meldung finden](Reports.md#eine-vorhandene-meldung-finden).
- **Bereit, es zu melden?** → Wählen Sie ein Problemformular · [Meldeformular auswählen](../SUPPORT.md#meldeformular-auswählen) · [Rückmeldung zu einer Fehlerbehebung geben](Reports.md#eine-gemeldete-fehlerbehebung-überprüfen).
- **Haben Sie eine Frage oder Idee?** → Wählen Sie eine Diskussion · [Diskussion auswählen](Community.md#einen-kanal-auswählen) · Schlagen Sie eine Änderung vor. · [Änderung vorschlagen](Feedback.md#verbesserung-vorschlagen)

## Tests

*Paket-Checks, Starttests, kurze Missions-Samples und vollständige Playthroughs beantworten verschiedene Fragen.* · [Startprüfungen](Editions.md#startprüfungen)

| Fragestellung | Nachweise | Probieren Sie es selbst |
| --- | --- | --- |
| **Welche Editionen wurden überprüft?** | [Kompatibilitätsaufzeichnungen](Compatibility.csv) · [Wie man sie liest](Editions.md#ergebnisse-richtig-einordnen) | [Ein Testergebnis teilen](Community.md#ein-kompatibilitätsergebnis-teilen) |
| **Wie schnell ist es gelaufen?** | [Testergebnisse nach Szenario](Performance.md#einen-test-auswählen) · [Rahmendaten](Campaign.csv) · [Rahmenzeit-Chart](Campaign.svg) | [Zwei Testläufe auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub vergleichen](Comparison.md#auf-github-berechnen) |
| **Was hat sich geändert?** | [Testverlauf](../CHANGELOG.md) · [Zu überprüfende Änderungen](Feedback.md#letzte-verbesserungen-überprüfen) | [Auf eine Regression prüfen](Comparison.md#bei-einer-regression-in-einer-neuen-version) |

## Projektreferenz

- **Entwicklung** · [Entwicklungsplan](ROADMAP.md) · [Beitrag](../CONTRIBUTING.md) · [Sicherheitsrichtlinie](../SECURITY.md)
- **Technologie** · [Ablaufdiagramm zum Spielstart](TECHNOLOGY.md#ablaufdiagramm-zum-spielstart) · [Laufzeit und Grafik](TECHNOLOGY.md#während-des-spiels) · [Glossar](TECHNOLOGY.md#glossar)
- **Menschen und Werkzeuge** · [Entwickler](Projects.md#entwickler) · [Mitwirkende](Projects.md#mitwirkende) · [Unterstützerliste](Projects.md#unterstützerliste) · [Verwandte Projekte](Projects.md#wie-andere-projekte-das-problem-angehen) · [KI-Einsatz](AI.md)
- **Veröffentlichung** · [Rechte und Lizenzen](Rights.md) · [Rechtliche Hinweise zu den Komponenten](Notices.md) · [Lokale Daten und Netzwerkzugriff](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)
- **Datenschutz und Updates** · [Konten und lokale Daten](../SUPPORT.md#konten-datenschutz-und-lokale-daten) · [Externe Ersuchen](../SUPPORT.md#updates-downloads-und-externe-websites) · [Überprüfen einer Datei](../SUPPORT.md#zertifikate-digitale-signaturen-und-dateiprüfung)

<sub>[↑ Zurück zum ersten Start](#erster-start) · [Fehler in der Dokumentation melden](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Repository-Übersicht](../README.md#erste-schritte)</sub>
