# Feedback zur Dokumentation

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CONTRIBUTING.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CONTRIBUTING.md) **[<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](CONTRIBUTING.md)** [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CONTRIBUTING.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#erste-schritte) › [Alle Anleitungen](docs/README.md) › [🛠️ Beitrag](docs/README.md#projektreferenz)</sub>

[Übersicht](README.md) · [Testverlauf](CHANGELOG.md)

Verwenden Sie Probleme → Neues Problem für eine fehlende Erklärung, einen falschen Kompatibilitätseintrag oder einen defekten Link. Bitte schreiben Sie auf Englisch. Suchen Sie zuerst nach vorhandenen Berichten.

Verknüpfen Sie den betroffenen Abschnitt, erklären Sie das Problem und schlagen Sie eine Korrektur vor. Bei Kompatibilitätsfragen geben Sie nur den Titel ID und die Version an. Laden Sie keine Spieldateien, Schlüssel, Firmware, Profile, Screenshots mit persönlichen Informationen oder unredigierte Protokolle hoch.

Verwenden Sie für eine Dokumentations-Pull-Anfrage relative Links, halten Sie die Zusammenfassung und die Roadmap synchron und überprüfen Sie den README auf einem Telefon und Desktop. Halten Sie die beobachteten Ergebnisse von der geplanten Unterstützung getrennt.

## Einen Fehler bestätigen, ohne Code zu schreiben

Beginnen Sie mit offenen Bugs. Wenn Sie autorisierten Zugriff auf eine Version haben, überprüfen Sie den Originalbericht auf die genaue Edition, Version und Szene. Überspringen Sie jeden Schritt, der Datenverlust riskiert. Antworten Sie auf den ursprünglichen Thread mit einem dieser Ergebnisse. · [Offene Bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug)

| Ergebnis | Was hinzuzufügen ist |
| --- | --- |
| Beobachtet | Build, Titel ID, Spielversion, Versuche und erster sichtbarer Unterschied |
| Nicht beobachtet | Gleiche Details plus alle Unterschiede in den Einstellungen oder der Hardware |
| Prüfung nicht möglich | Erwähnen Sie einen Blocker nur, wenn Sie den Bericht klären können |

Ein erfolgloser Versuch führt nicht zu einem Fix. Bei Änderungen an der Dokumentation oder einem zukünftigen Patch verweisen Sie auf die Ausgabenummer in der Pull-Anfrage. Meldeleitfaden. · [Leitfaden für Meldungen](docs/Reports.md)

## Fehlermeldungen und Vorschläge einordnen

Verwenden Sie Fehler für unerwartetes Verhalten, Erweiterung für neue Funktionen und Dokumentation für Guides. Überprüfen Sie alle Probleme, bevor Sie Duplikate zusammenführen. Ein Vorschlag mit vielen Kommentaren wird nicht automatisch geplant. Wenn ein Fix landet, notieren Sie die betroffene Version und die Testbedingungen im Testverlauf. · [alle Issues](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Prüfprotokoll](CHANGELOG.md)

Für die automatisch erstellten Versionshinweise gruppiert <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub zusammengeführte Pull Requests nach ihren eigenen Labels. Vergeben Sie das passende Label sowohl für den Pull Request als auch für das Issue. Betrifft eine Änderung mehrere Kategorien, wählen Sie die mit der größten Auswirkung auf die Nutzer. Trennen Sie private Testergebnisse von öffentlichen Aussagen zur Version.

## Filter für Issues vorbereiten

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub wendet nur bereits vorhandene Labels an. Auf dem Standardzweig kann ein Maintainer Aktionen öffnen → Problembeschriftungen vorbereiten → Workflow ausführen und die Vorschau auswählen lassen. Die Zusammenfassung listet vorhandene und fehlende Etiketten auf. Preview hat nur Lesezugriff.

Wählen Sie Create missing in einer separaten manuellen Ausführung aus, um fehlende Labels hinzuzufügen. Dieser Modus benötigt die Berechtigung zum Schreiben von Problemen. Es benennt, färbt oder entfernt niemals bestehende Etiketten und ändert keine älteren Probleme. Wenn ein Lauf teilweise aufhört, sehen Sie sich die Vorschau erneut an, bevor Sie es erneut versuchen. Kein Workflow läuft auf einer Spielereingabe.

Wenn Aktionen nicht verfügbar sind, erstellen Sie die fehlenden Namen manuell aus der Beschriftungsliste. Ohne diese Etiketten können die Spieler den Tracker immer noch nach Titel oder Symptom durchsuchen. · [Etikettenliste](../../.github/labels.py) · [Tracker nach Titel oder Symptom](docs/Reports.md#eine-vorhandene-meldung-finden)

## Eine Änderung an der Dokumentation prüfen

| Auf <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub prüfen | Was zu überprüfen ist |
| --- | --- |
| 📝 **Dateien geändert** | Für eine generierte Checkliste überprüfen Sie den [Generator](../../.github/setup_cards.py) neben dem Ausgang. |
| 👁️ **Rendered Markdown** | Öffnen Sie die Datei in der vorgeschlagenen Zweigstelle. Erweitern Sie jeden bearbeiteten Abschnitt und überprüfen Sie, ob Tabellen, Listen und Codeblöcke dort enden, wo sie vorgesehen sind. |
| 🔗 **Lesenavigation** | Beginnen Sie bei [Alle Anleitungen](docs/README.md), folgen Sie dem bearbeiteten Link und kehren Sie dann mit der Seitenfußzeile zurück. Überprüfen Sie für ein Ausgabeformular den verknüpften Leitfaden und die genauen Optionsnamen. |
| 🌐 **Launcher Übersetzungen** | Passen Sie das [Informationsthema](docs/Information.md#abschnitte) nach Abschnitt und Zweck an. Überprüfen Sie alle acht Sprachen auf die gleichen Voraussetzungen, Warnungen, Versionsnummern und Schritte. Aktualisieren Sie alle acht Anleitungen und verwenden Sie die Menübeschriftungen in jeder Sprache. |

Für einen Fix, der von einer bestimmten Ansicht abhängt, beschreiben Sie die Seite, den Abschnitt und die Bildschirmbreite, die Sie überprüft haben. Vermeiden Sie private Screenshots.

Öffnen Sie die Registerkarte Checks der Pull-Anfrage und prüfen Sie die Dokumentationsprüfungen. Der Job überprüft relative Pfade, Überschriften und Komponentenmitteilungsziele. Es überprüft auch die angegebenen Firmware-Anforderungen, gibt Formularlinks und alle 24 Offline-Setup-Kits mit ihren <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Manifesten aus. Maintainer können es auch von Aktionen im Standardzweig ausführen. Ein Pass-Check kann das Gameplay, externe Websites oder Lizenzbedingungen nicht bestätigen.

## Durchsuchbare Tabellen pflegen

Halten Sie [Compatibility.csv](docs/Compatibility.csv) in der README-Editionsreihenfolge mit der Basisversion zuerst. Aktualisieren Sie den [Edition Guide](docs/Editions.md) neben jeder Evidenzänderung. Halten Sie die Paket-, Launcher-Test- und Gameplay-Beweisspalten unabhängig. Nehmen Sie einen Start erst auf, nachdem Sie die ausgewählte ausführbare Datei, die Spielsitzung und die Rückkehr zum gleichen Profil überprüft haben. Nimm eine Mission erst auf, nachdem du das Gameplay beobachtet hast. Der Dokumentationsworkflow vergleicht die acht Zeilen mit den Guides und überprüft die sechs Laufzeitgruppen.

Verwenden Sie für [Settings.csv](docs/Settings.csv) eine Aufgabe pro Zeile. Fügen sie die begriffe hinzu, nach denen ein spieler suchen könnte, das menü und eine konkrete aktion. Anführungsfelder mit Kommas. Der Workflow lehnt doppelte Schlüssel, unvollständige Zeilen und Tabellenkalkulationsformelpräfixe ab. Überprüfen Sie die tatsächliche Einstellung im Launcher-Programm, bevor Sie seine Beschreibung ändern.

## Anleitungen zur Einrichtung aufeinander abstimmen

Die [acht Checklisten](docs/Setup.md) stammen aus der Kompatibilitätstabelle und dem [Checklistengenerator](../../.github/setup_cards.py). Nachdem Sie eine Änderung an den Quelldatensätzen überprüft haben, führen Sie das Folgende aus der Repository-Root aus und fügen Sie das aktualisierte Handbuch in die gleiche Pull-Anforderung ein.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Der Dokumentationsjob lehnt einen veralteten Leitfaden ab. Der manuelle Workflow nimmt einen Titel ID, Version und Importformat an. Für Archive fügt eine optionale ungepackte Bytezahl der Zusammenfassung und Checkliste eine temporäre Speicherplatzschätzung hinzu. Halten Sie das 8-Gib-Limit und die 256-Mib-Reserve synchron mit dem Importeur. Das Artefakt enthält genau vier Dateien und fordert sieben Tage Aufbewahrung. Seine <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Werte gelten für die unbearbeiteten Dateien innerhalb des ZIP. Kein Job benötigt ein Spiel, Firmware oder Benutzerprofil. · [manueller Workflow](../../.github/workflows/setup.yml) · [Temporäre Raumschätzung](docs/Installation.md#speicherplatz-für-das-archiv-prüfen)

## Diskussionsformulare

Der [Community Guide](docs/Community.md) verlinkt auf drei <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions Kategorien. Um die Formulare zu aktivieren, aktivieren Sie Diskussionen mit Q&A im Frage- und Antwortformat und Ideen und Zeigen und Erzählen als offene Diskussionen. Ihre URL-Slugs müssen mit den Template-Dateinamen im Standardzweig übereinstimmen. Die Templates erstellen keine Kategorien.

Wenn sich der Repository-Name oder die Kategorie-Slugs ändern, aktualisieren Sie die Links und die Problemauswahl zusammen. Die Dokumentationsprüfung überprüft lokale Ziele. Bestätigen Sie die Live-Formulare in <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub nach Veröffentlichung.

## Community

[Berichtsformate](docs/Community.md) · [Benchmark-Methodik](docs/Performance.md)

Verwenden Sie das Dokumentationsformular für Text- und Linkänderungen. Das Testformular ist für reproduzierbare Beobachtungen durch Tester mit Zugriff auf die benannte Version. Öffentliche Binärdateien sind nicht verfügbar. Halten Sie alle persönlichen und Spieldaten aus Berichten heraus.

## Quellen und Unterstützung durch KI

Kreditieren Sie jedes Material, das Sie wiederverwendet haben, und verlinken Sie auf die Quelle und die Bedingungen. Wenn AI geholfen hat, benennen Sie das Tool, identifizieren Sie die betroffenen Dateien und beschreiben Sie, was Sie selbst überprüft haben. Fügen Sie alle nicht getesteten Schritte hinzu. Lassen Sie private Eingabeaufforderungen, Anmeldeinformationen und Spieldaten weg. Siehe Beitragsleitfaden. · [Beitragsleitlinien](docs/AI.md#mit-ki-zum-projekt-beitragen)
