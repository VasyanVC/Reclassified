# Support

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../SUPPORT.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/SUPPORT.md) **[<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](SUPPORT.md)** [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/SUPPORT.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/SUPPORT.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/SUPPORT.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/SUPPORT.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/SUPPORT.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#erste-schritte) › [Alle Anleitungen](docs/README.md) › [🛟 Fehlerbehebung](docs/README.md#fehlerbehebung)</sub>

[Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Vorhandene Meldungen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Meine Meldungen verfolgen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Welche Angaben gehören in die Meldung?](docs/Reports.md#welche-angaben-gehören-in-die-meldung)

[Bekannte Einschränkungen und Testlücken](docs/Feedback.md#bekannte-einschränkungen-und-testlücken) · [Jüngste Verbesserungen](docs/Feedback.md#letzte-verbesserungen-überprüfen) · [Verbesserung vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Überprüfen Sie einen gemeldeten Fix](docs/Reports.md#eine-gemeldete-fehlerbehebung-überprüfen) · [Häufig gestellte Fragen](#häufige-fragen) · [Gemeinschaftsgespräche](docs/Community.md) · [Meldeformular auswählen](#meldeformular-auswählen) · [Sicherheit](SECURITY.md)

## Fehler nach Symptom suchen

| Was ist schief gelaufen? | Erste Schritte |
| --- | --- |
| Ich kann Play nicht auswählen | [Überprüfen Sie die Sperre](#warum-ist-die-schaltfläche-spielen-gesperrt) · [Import oder Firmware fehlgeschlagen](#probleme-bei-der-einrichtung-melden) |
| Der Launcher ist leer oder das Spiel wird nicht geöffnet | [Das erste Fenster prüfen](#startprobleme-und-schwarze-bildschirme) |
| Das Bild sieht falsch aus | [Blur, helle Umrisse oder Clipping](#bilddarstellung-prüfen) · [ungleichmäßige Bewegung](docs/PLAYER.md#grafik-und-leistung) |
| Ein Button verhält sich unerwartet | [Doppelte Eingaben oder wechselnde Eingabeaufforderungen](#doppelte-eingaben-und-wechselnde-tastenhinweise) · [Reglererkennung](#eingaben-prüfen) |
| Sound fehlt oder ist nicht synchron | [Dialoge, Filme und Dropouts](#ton-und-videos) · [Audioverzögerung korrigieren](docs/PLAYER.md#audioverzögerung-korrigieren) |
| Fortschritte scheinen zu fehlen | [Überprüfen Sie Ihr Profil, bevor Sie erneut speichern](docs/Profiles.md#fehlender-spielfortschritt) |

## Eine Antwort finden

| Fragestellung | Anleitung |
| --- | --- |
| Gibt es einen Download? | [Verfügbarkeit und FAQ](#häufige-fragen) |
| Welche Edition benötige ich? | [Sprache, Titel-ID und Version ermitteln](docs/Editions.md#eine-spielsprache-finden) |
| Warum verwenden das Launcher-Programm und das Spiel verschiedene Sprachen? | [Überprüfen Sie beide Spracheinstellungen](docs/Editions.md#welche-spracheinstellung-soll-ich-ändern) |
| Warum kompiliert das Launcher-Programm Shader? | [Vorbereitung von Spielcodes und Grafiken](docs/TECHNOLOGY.md#was-wird-auf-meinem-pc-kompiliert) |
| Wie importiere ich eine Kopie? | [Installations- und Systemsoftware](docs/Installation.md) |
| Setup gestoppt, während ich einen Spieler erstellen | [Profilaufbau fortsetzen oder abbrechen](docs/Profiles.md#profileinrichtung-fortsetzen) |
| Mein Nickname fehlt oder ein Umname ist fehlgeschlagen | [Gespeicherten Namen und Profilwerkzeuge prüfen](docs/Profiles.md#profileinrichtung-fortsetzen) · [Ein Profilproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| Benötige ich eine neue Version, einen Spiel-Patch oder eine Firmware? | [Identifizieren Sie das Update und schützen Sie Ihre Saves](docs/Installation.md#aktualisierungen) |
| Warum ist die Unterstützerliste leer oder veraltet? | [Unterstützerliste und Verbindung prüfen](#unterstützerliste) |
| Kann ich die Setup-Schritte offline halten? | [Checkliste und leeres Meldeformular abrufen](docs/Setup.md#eine-einzige-checkliste-erstellen) |
| Wie bewege ich mich zu einem anderen PC? | [Transfer eines Spielers](docs/Profiles.md#auf-einen-anderen-pc-umziehen) · [ZIP-Archiv prüfen](docs/Profiles.md#zip-archiv-vor-dem-import-prüfen) · [Überprüfung der Fortschritte](docs/Profiles.md#übertragung-prüfen) |
| Wird ein Reset mein HUD-Layout entfernen? | [Optionen zum Zurücksetzen vergleichen](docs/Profiles.md#vor-dem-zurücksetzen) |
| Wo sind meine Saves und Trophäen? | [Profile und Backups](docs/Profiles.md) |
| Wie ändere ich die Overlay-Bindung? | [Overlay im Spiel](docs/PLAYER.md#overlay-im-spiel) |
| Was bedeuten die Leistungszahlen? | [Benchmark-Methodik](docs/Performance.md) |
| Wo ist ein Setting? | [Filtern Sie den Settings Index](docs/Settings.csv) |
| Welche Features sind geplant? | [Entwicklungsplan](docs/ROADMAP.md) |

## Meldeformular auswählen

Suchen Sie zuerst nach Symptomen. Fügen Sie den Titel ID und die Spielversion hinzu, wenn Sie sie kennen. Wählen Sie Neues Problem und wählen Sie das passende Formular. Wenn Sie nicht auf Probleme zugreifen können, behalten Sie einen lokalen Entwurf. Lassen Sie persönliche Informationen aus.

| Was ist passiert? | Formblatt | Was am meisten hilft |
| --- | --- | --- |
| Ein Save, eine Trophäe oder ein Profil fehlt | [Speichern und Profile](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [Überprüfen Sie, bevor Sie neue Daten schreiben](docs/Profiles.md#fehlender-spielfortschritt) |
| Ein Absturz, Einfrieren oder ein anderer Fehler | [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [Erste Symptome und sichere Berichterstattung](docs/Reports.md) |
| Ein Guide ist falsch oder ein Link ist kaputt | [Feedback zur Dokumentation](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | Seite, Überschrift und vorgeschlagene Berichtigung |
| Import, Checks oder Launch können nicht abgeschlossen werden | [Spielaufbau und erster Start](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | [Erster erfolgloser Schritt](#probleme-bei-der-einrichtung-melden) und Quellformat |
| Falsche Sprache, Übersetzung oder fehlende Zeichen | [Sprach- oder Textausgabe](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [Sprache und Edition überprüfen](docs/Feedback.md#ein-sprachproblem-melden) |
| Sound fällt aus oder ein Film fällt aus der Synchronisation | [Audio- und Filmwiedergabe](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [Identifizieren Sie die Szene und Ausgabe](#ton-und-videos) |
| Ein Gerät, eine Bindung oder eine Aufforderung verhält sich falsch | [Kontroll- und Gerätebericht](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Überprüfen Sie Eingabestufen und beschreiben Sie den ersten Unterschied · [Schritte der Eingabeverarbeitung prüfen](#eingaben-prüfen) |
| Eine Szene, ein Icon oder ein Menü sieht falsch aus | [Grafik oder HUD Defekt](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | Visuelle Kontrollen und genaue Szene · [Bilddarstellung prüfen](#bilddarstellung-prüfen) |
| Sie haben zwei Konfigurationen gemessen | [Leistungsvergleich](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [Gleiche Szenen- und Probenahmebedingungen](docs/Comparison.md) |
| Ein Feature funktioniert nach einem Update nicht mehr | [Regression nach einem Update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [Letzte funktionierende und erste fehlgeschlagene Versionen](docs/Comparison.md#bei-einer-regression-in-einer-neuen-version) |
| Sie teilen ein strukturiertes Testergebnis | [Testbericht für die Privatversion](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Schritte und erwartetes Verhalten |
| Eine Aufgabe fehlt oder ist schwierig | [Funktionswunsch](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Spieler brauchen und ein testbares Ergebnis](#funktionswünsche) |

Wenn ein Grafikfehler auch eine Regression ist, reichen Sie einen Regressionsbericht ein und fügen Sie die visuellen Prüfungen hinzu. Jeder mit Repository-Zugriff kann Probleme, Kommentare und Anhänge lesen. Beschreiben Sie das Problem, ohne Dateien aus dieser Version zu teilen. Bei sensiblen Berichten befolgen Sie die [Sicherheitsrichtlinie](SECURITY.md).

## Probleme bei der Einrichtung melden

Verwenden Sie Ihr eigenes legal gekauftes Spiel und die offizielle, unmodifizierte <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Systemsoftware. Das Ziel ist 3.74 oder höher. Diese Version akzeptiert nur 3.74. Wenn eine PUP-Verifizierung fehlschlägt, melden Sie die Version und ob die Dateigröße und <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 übereinstimmen. Halten Sie die Datei privat. · [offizielle, unmodifizierte PS Vita Systemsoftware](docs/Installation.md#4-systemsoftware-einrichten)

Beginnen Sie mit der [Checkliste für Ihre Edition](docs/Setup.md). Melden Sie den ersten Schritt, der fehlgeschlagen ist, auch wenn das letzte Symptom ein nicht verfügbarer Play-Button ist.

### Warum ist die Schaltfläche „Spielen“ gesperrt?

Die Sperre wird freigegeben, wenn das Launcher-Programm sowohl das Spiel als auch die Systemsoftware erkennt und die Shader-Vorbereitung beendet. Überprüfen Sie die beiden Zeilen unter Play in der Reihenfolge.

| Was du siehst | Nächster Schritt | Wenn es immer noch scheitert |
| --- | --- | --- |
| Spielaufbau ist unvollständig | Überprüfen Sie das Basisspiel und den optionalen Patch und die [Systemsoftware](docs/Installation.md#4-systemsoftware-einrichten) separat. Nachdem Sie Dateien hinzugefügt oder eine Sprache ausgewählt haben, wählen Sie Überprüfen und Anwenden aus. Ohne anstehende Änderungen, verwenden Sie Check. · [Basisspiel und optionaler Patch](docs/Installation.md#3-spiel-importieren) | Geben Sie bei Importen Format, Titel-IDs und freien Speicherplatz auf den temporären und Bibliothekslaufwerken an. |
| Der Launcher kann das Ergebnis nicht bestätigen | Warten Sie, bis der Status aktualisiert wird. Überprüfen Sie das aktive Profil und die gespeicherte Auswahl, bevor Sie die Aktion wiederholen. · [Aktives Profil und gespeicherte Auswahl](docs/Profiles.md#profileinrichtung-fortsetzen) | Wenn derselbe Schritt Sie erneut blockiert, melden Sie die letzte Aktion und die Nachricht, die Sie gesehen haben. |
| Der Ordner der Systemsoftware existiert, aber das Setup fragt immer noch nach einem PUP | Neuinstallation aus [<picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony](docs/Installation.md#4-systemsoftware-einrichten) oder Auswahl des ursprünglichen 3.74 PUP. Der Launcher überprüft drei erforderliche Dateien innerhalb der Installation. | Bewahren Sie den vorhandenen Ordner auf. Melden Sie die Version des Launcher-Programms, welche Methode Sie verwendet haben und die Bildschirmnachricht. Lassen Sie lokale Pfade aus. |
| Das Setup ist abgeschlossen und Shader Vorbereitung ist verfügbar | Starten Sie Shader-Vorbereitung. Ein Fahrer- oder Editionswechsel kann einen weiteren Durchgang erfordern. · [Treiber oder Editionswechsel](docs/Installation.md#aktualisierungen) | Beachten Sie den GPU, den Treiber und den letzten sichtbaren Fortschritt. |
| Shader Vorbereitung läuft und sein Button ist deaktiviert | Lassen Sie den Strompass beenden. Der Knopf bleibt deaktiviert, während die Arbeit läuft. | Wenn der Fortschritt aufhört, geben Sie an, wie lange die Anzeige unverändert geblieben ist und ob das Launcher-Programm reagiert hat. |
| <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows meldet Fehler 183 während der Vorbereitung | Überprüfen Sie, ob eine kürzlich verschobene Bibliothek oder ein externes Laufwerk verfügbar ist. Bewahren Sie vorhandene Dateien und Ordnerlinks auf. Ein fehlendes Ziel für einen optionalen Erfassungsordner sollte Play nicht mehr blockieren. | Melden Sie das Setup-Problem unter Shader Vorbereitung. Fügen Sie den Fehlercode und den letzten Schritt hinzu, der funktioniert hat. Redact persönliche Wege. · [Problem bei der Einrichtung melden](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Beide Reihen sind vollständig, aber das Schloss bleibt | Überprüfen Sie die aktive Edition und Version, bevor Sie Einstellungen ändern. | Melden sie beide zeilenzustände und jede nachricht in der nähe von play. |
| Play ist freigeschaltet, aber das Spiel erscheint nie | Beachten Sie, ob sich ein Fenster öffnet und ob Sie Ton hören. | Finden Sie das passende Startup-Symptom. · [Passendes Symptom beim Start finden](#startprobleme-und-schwarze-bildschirme) |

Verwenden Sie Probleme → Neues Problem → Spieleinrichtung und erster Start, wenn Probleme verfügbar sind. Wenn der Import vor der Erkennung gestoppt wurde, wählen Sie Unbekannt. Senden Sie keine Dateien, vollständigen Pfade, Konten oder Protokolle. Für einen Fehler in der Checkliste selbst wählen Sie Dokumentations-Feedback.

### Startprobleme und schwarze Bildschirme

**Welches Fenster hast du zuletzt gesehen?** Ein schwarzer Bildschirm allein sagt uns nicht, ob das Spiel abgestürzt ist. Verwenden Sie die nächstgelegene Übereinstimmung unten. Wenn eine frühere Version unter den gleichen Bedingungen funktioniert hat, melden Sie eine Regression, anstatt zwei Probleme zu öffnen. · [eine Regression melden](docs/Reports.md#hat-es-vorher-funktioniert)

| Was du beobachtet hast | Was zu überprüfen oder einzuschließen ist | Wo es zu melden ist |
| --- | --- | --- |
| 🪟 Der Launcher öffnet sich, aber seine Menüs erscheinen nie | Prüfen Sie die [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Anforderung](docs/Installation.md#anforderungen) und erwähnen Sie, ob eine Startersteuerung aufgetreten ist. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Launcher-Fenster oder Menüs |
| 📂 <picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ meldet fehlende Dateien oder Profile stoppen das Laden nach einer Bewegung | Beginnen Sie mit der ursprünglichen, vollständigen Installation. Der Vorschau-Ordner allein kann einen Player nicht laden. Halten Sie Ihre Profile und Backups intakt. Erwähnen Sie, welchen Ordner Sie bewegt haben, ohne einen persönlichen Weg zu teilen. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Launcher-Fenster oder Menüs |
| ▶️ Spiel war verfügbar, aber kein Spielfenster erschien | Notieren Sie sich die letzte Nachricht unter Play und ob das Launcher-Programm geöffnet oder zurückgegeben blieb. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Spielen oder erstes Fenster |
| 🔊 Das Spielfenster bleibt schwarz, aber Sound- oder Menü-Feedback geht weiter | Beachten Sie, was Sie hören konnten, ob Sie jemals ein Bild gesehen haben, und den GPU und den Anzeigemodus im Einsatz. | [Grafik](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → Schwarzer Bildschirm mit Sound- oder Eingabe-Feedback |
| ⏳ Das erste Fenster bleibt leer ohne klare Anzeichen von Fortschritt | Geben Sie die ungefähre Zeit an, die Sie gewartet haben. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Spielen oder erstes Fenster |
| 🚪 Das Spielfenster wurde unerwartet geschlossen | Identifizieren Sie den letzten Bildschirm, den Sie gesehen haben, und ob das Launcher-Programm zurückgegeben wurde, und fügen Sie eine kurze, gekürzte Fehlermeldung hinzu. | [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) → Crash oder unerwarteter Exit |

<sub>[Frühere Meldungen zu schwarzen Bildschirmen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Probleme bei der Videowiedergabe prüfen](#ton-und-videos) · [Speichern Sie einen Bericht offline](docs/Community.md#berichtsvorlage)</sub>

*Beispiel* · „Ich habe Play ausgewählt. Das Spielfenster blieb etwa 30 Sekunden lang schwarz. Ich konnte Menümusik und ein Geräusch hören, als ich die Auswahl bewegte. Das Fenster blieb offen.

Eine Beobachtung reicht aus. Navigieren Sie nicht blind durch Menüs, setzen Sie Ihr Profil zurück oder löschen Sie Speicher, um das Problem zu reproduzieren.

## Eingaben prüfen

Verwenden Sie ein separates Testprofil, wenn Sie eine Arbeitseinstellung ändern müssen. Notieren Sie die Version und, falls bekannt, den Titel ID und die Spielversion. Wählen Sie Nicht zutreffend, wenn Sie kein Spiel ausgewählt haben, oder Unbekannt, wenn die Erkennung fehlgeschlagen ist. Wenn das Formular eine einzige Option für beide hat, wählen Sie es aus und erklären Sie, wo Sie aufgehört haben.

| Phase | Was zu überprüfen ist | Welche Angaben gehören in die Meldung? |
| --- | --- | --- |
| Detektion | Sieht das Launcher-Programm das Gerät vor dem Abspielen? | Modell, Verbindung und Eingabeabbildungsschicht; Gerätekennungen weglassen. |
| Zuweisung | Stimmt die gespeicherte Aktion mit Ihrem Input überein? | Aktiver Modus, zugewiesene Aktion und ob sie einen Neustart überlebt. |
| Prompt | Funktioniert die Aktion, während das falsche Symbol erscheint? | Ausgewähltes Symbollayout, Sprache und letztes aktives Gerät. |
| Overlay | Stimmt der Hinweis mit der zugewiesenen Abkürzung überein? | Prüfen Sie das aktive Profil und verwenden Sie eine Taste oder einen Controller. Maustasten und Strichäxte können das Overlay nicht umschalten. |
| Feedback | Funktioniert eine Aktion ohne ihre erwartete körperliche Reaktion? | Beschreiben Sie Vibration oder Bewegung separat, die Erkennung allein bestätigt keines von beiden. |

Für ein falsches Symbol mit einer Arbeitsaktion verwenden Sie Steuerelemente und Gerätebericht. Für ein richtig ausgewähltes Symbol, das an der falschen Stelle abgeschnitten oder gezeichnet wird, verwenden Sie Grafik oder HUD-Defekt. Wenn eine frühere Version funktioniert hat, verwenden Sie eine Regression nach einem Update-Bericht und geben Sie die Eingabedetails an.

[Kontrolleinstellungen](docs/PLAYER.md#steuerung) · [Geprüfte Geräte](docs/PLAYER.md#steuerung-in-der-testversion) · [Einstellungsindex](docs/Settings.csv)

### Doppelte Eingaben und wechselnde Tastenhinweise

Tippen Sie in einem Menü mit mehreren Zeilen einmal auf eine Richtung und geben Sie sie frei. Halten Sie das Fenster im Fokus und lassen Sie die Maus still. Sehen Sie sich die Auswahl und die Button-Symbole separat an.

| Was du siehst | Nächste Kontrolle |
| --- | --- |
| Die Auswahl bewegt sich zweimal | Wiederholen Sie dies mit einem einzigen Tastaturtipp im selben Menü. Beachten Sie, welches Gerät sich wiederholt und ob es im Launcher-Programm, im Spiel oder in beiden Fällen auftritt. |
| Eine Presse löst zwei verschiedene Aktionen aus | Vergleichen Sie in [Controls](docs/PLAYER.md#steuerung) die beiden Zuweisungen im aktiven Profil. Wenn Sie einen Remapper verwenden, prüfen Sie, ob er auch eine Tastaturtaste sendet. |
| Die Auswahl bewegt sich einmal, aber die Symbole wechseln | Versuchen Sie in Auto die Tastatur und den Controller der Reihe nach. Eine Änderung nach dem Schalten von Geräten wird erwartet. Beachten Sie, ob die Symbole zurückschalten, während das andere Gerät im Leerlauf ist. |
| Die Aktion funktioniert, aber das Symbol bleibt falsch | Vergleichen Sie das ausgewählte Symbollayout mit der Eingabeaufforderung, lassen Sie die Arbeitsbindung an Ort und Stelle. |

[Meldungen zu Eingabeproblemen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [Ein Eingabeproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>Kopieren Sie einen kurzen Vergleich in ein Problem oder Follow-up</summary>

```text
Build und Menü oder Szene:
Gerät, Verbindungsart und Software zur Tastenbelegung:
Einmaliger Tastendruck am Controller:
Einmaliger Tastendruck auf der Tastatur:
Symbole vorher und nachher:
```

Verwenden Sie "untested" für einen Vergleich, den Sie nicht durchführen konnten.

</details>

### Controller überprüfen

**Ein Knopf, drei Beobachtungen.** In einem Menü, das Sie sicher verwenden können, notieren Sie sich die physische Schaltfläche, die in [Controls](docs/PLAYER.md#steuerung) zugewiesene Aktion und was tatsächlich passiert ist. Wenn die Aktion korrekt ist, aber das Symbol unterschiedlich ist, notieren Sie das Symbollayout. Wenn sich eine einzelne Presse zweimal bewegt, überprüfen Sie zuerst die doppelten Eingaben. · [Doppeleingänge](#doppelte-eingaben-und-wechselnde-tastenhinweise)

**Nach früheren Berichten suchen** · [<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibration](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

Bei diesen Suchanfragen handelt es sich um abgeschlossene Fragen, und die Erwähnung eines Geräts in einem Bericht sagt nichts über die offizielle Unterstützung aus.

<details><summary>Mein Controller wird erkannt, aber ein Feature schlägt fehl</summary>

Beginnen Sie mit einem Button, den Sie bereits verwenden. Überprüfen Sie, ob es im Launcher-Programm und während des Spiels reagiert. Wenn nur eine Eingabeaufforderung falsch aussieht, notieren Sie das aktive Symbollayout, bevor Sie es ändern.

| Symptom | Ein nützlicher Vergleich |
| --- | --- |
| Eine einzelne Presse bewegt sich zweimal | Wenn Sie einen Remapper verwenden und ihn sicher anhalten können, vergleichen Sie die gleiche Menüaktion mit nur einem aktiven Eingabepfad. Stellen Sie das ursprüngliche Setup danach wieder her. |
| Keine Vibration | Wenn das Launcher-Programm im Fokus steht, versuchen Sie die Vibration einmal bei einer geringen Stärke über Null zu testen. War der Button fehlte, deaktiviert oder verfügbar? Melden Sie den Verbindungstyp und beschreiben Sie dann ein In-Game-Ereignis separat. Stoppen Sie, wenn der Effekt unangenehm ist. · [Prüfschwingung](docs/PLAYER.md#controller-sticks-bewegungssensoren-und-vibration) |
| Bewegung fehlt | Melden Sie Bewegung separat von normalen Tasten. Ein Controller kann Tasten durch eine Mapping-Schicht freilegen, ohne seine Sensoren freizulegen. |
| Nur eine Verbindung funktioniert | Wenn Sie bereits sowohl USB als auch <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth verwenden, vergleichen Sie die gleiche Aktion auf derselben Version und demselben Profil. Lassen Sie ungetestete Verbindungen leer in Ihren Notizen. |

**Beispiel** · <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense über USB. Der gleiche Button funktioniert im Launcher-Programm und im Spiel. Wenn das Fenster fokussiert ist, funktioniert die Aktion, aber ich fühle keine Vibration. Ich habe <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth nicht getestet.

</details>

[Ein Eingabeproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Erfolgreichen Test teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Ton und Videos

Stelle eine angenehme Lautstärke ein. Beschreibe die erste Veränderung, die du bemerkt hast. Eine Aufnahme ist nicht erforderlich.

<details><summary>🎧 Schall verschwand nach dem Schalten von Geräten</summary>

Überprüfen Sie, welche Ausgabe <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ausgewählt wurde. Beachten sie, ob andere anwendungen es noch durchspielen und ob die Änderung vor oder nach play stattgefunden hat. Wenn die Launcher-Programmvorschau und das Spiel unterschiedliche Ausgänge verwenden, beschreiben Sie diese separat.

Nach dem Anschließen oder Ausstecken der Kopfhörer öffnen Sie Audio im Overlay. Erfrischen Sie die Liste mit den kreisförmigen Pfeilen. Auto folgt der standardausgabe während des spiels. Wählen Sie ein Gerät nach Namen aus, um es weiterhin zu verwenden. Überprüfen Sie im Volume Mixer die Ausgabe, die Lautstärke und den Stummzustand des Spiels für dieses Gerät. Mehr über Output und Timing · [Mehr zur Audioausgabe und Synchronisation](docs/PLAYER.md#audio-samples-und-synchronisation)

*Beispiel* · "Ich wechselte während eines Films von Lautsprechern zu einem <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth-Headset." Andere Apps nutzten das Headset. Der Film verstummte, aber das nächste Menü hatte Sound.

[Ein Audioproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Audioeinstellungen prüfen](docs/PLAYER.md#ton-und-synchronisation)

</details>

| Beobachtung | Vor dem Melden prüfen |
| --- | --- |
| Dialog ist still, aber Musik spielt | Bestimmen Sie die ausgewählte Spielsprache und den Titel ID. |
| Ein Menübeispiel unterscheidet sich von einer Mission | Die Stimme Sample ist Russisch in der russischen Schnittstelle und Englisch sonst. Der Dialog im Spiel hängt von der Edition und der gewählten Spielsprache ab. Bei falschem Text verwenden Sie [Sprachfeedback](docs/Feedback.md#ein-sprachproblem-melden). |
| Home Screen Musik ist still | Überprüfen Sie den Datensatz, den Lautsprecher und die Lautstärke im Menüplayer. Wenn der Spieler versteckt ist, schließen Sie das Profilmenü und vergrößern Sie das Fenster. Wenn ein Dash den Volumenprozentsatz ersetzt, wählen Sie den Datensatz zum Wiederholen aus. · [Musikplayer im Menü](docs/PLAYER.md#menümusik) |
| Nur ein Film klingt anders | Ein Soundtrack kann vorgemischt werden. Beachten Sie, ob Gameplay-Audio vor und nach dem Film normal ist. |
| Sound ist konsequent früh oder spät | Probieren Sie die Audio-Verzögerungskorrektur aus. Wenn dies nach dem Umschalten der Ausgänge gestartet wurde, notieren Sie den Ausgabetyp und den ursprünglichen Wert in ms. · [Audioverzögerung korrigieren](docs/PLAYER.md#audioverzögerung-korrigieren) |
| Ein Film beginnt synchron und driftet | Vergleichen Sie Anfang und Ende des gleichen Films. Beachten Sie, wann die Lücke zuerst offensichtlich wird und ob sie fortbesteht, wenn das Gameplay wieder aufgenommen wird. |
| Schall knistert oder schneidet aus | Halten Sie die Verzögerung unverändert. Beachten Sie, ob Sprache, Musik und Effekte zusammenbrechen. Überprüfen Sie, ob das Bild in diesem Moment auch stottert, indem Sie die Frame-Pacing-Ansicht verwenden. · [Frame Pacing Ansicht](docs/PLAYER.md#grafik-und-leistung) |

[Offene Meldungen zur Wiedergabe finden](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [Audioeinstellungen](docs/PLAYER.md#ton-und-synchronisation) · [Datei eines Playback-Berichts](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

Wenn eine frühere Version funktioniert hat, verwenden Sie einmal das [Regressionsform](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)ular und fügen Sie dort die Audiodetails hinzu.

## Bilddarstellung prüfen

Besuchen Sie die gleiche Ansicht in einem Testprofil. Halten Sie die Kamera still und ändern Sie eine Einstellung nach der anderen. Notieren Sie den ursprünglichen Wert, damit Sie ihn wiederherstellen können.

| Was du siehst | Ein Vergleich zu machen |
| --- | --- |
| Die Szene sieht weich aus, aber das Overlay ist scharf | Halten Sie die Fenstergröße fest. Vergleichen Sie zwei benachbarte Render-Auflösungseinstellungen an einem entfernten Rand. Beachten Sie, ob sich Details ändern und überprüfen Sie die Frame-Zeiten. · [Bildzeiten](docs/PLAYER.md#grafik-und-leistung) |
| Helle Umrisse umgeben Objekte | Wenn <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR ausgeschaltet ist, setzen Sie die <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS-Schärfung auf Null und vergleichen Sie die gleiche Kante. |
| <picture><img src="../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA oder Schärfen ist verriegelt | Schalten Sie [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr) aus, um diese Steuerelemente anzupassen. |
| Bewegliche Objekte hinterlassen Spuren | Vergleichen Sie die gleiche Kamerabewegung in Quality, Native AA und mit <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR aus. |
| Der Launcher fragt nach einer <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Version | Wählen Sie 3.1.6 oder 2.3.4 in Grafiken, auch wenn <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR ausgeschaltet ist. |
| Ein HUD-Label läuft vom Bildschirm | Wählen Sie im [HUD-Editor](docs/PLAYER.md#hud-editor) den passenden Modus und die passende Szene. Vergleichen Sie die Vorschau mit dem gleichen Ereignis im Spiel. Beachten Sie den abgeschnittenen Rand, die Sprache und das Symbollayout. |
| Nur das Overlay wird abgeschnitten | Doppelklicken Sie auf den rechten Rand des Overlays, um seine Breite auf 100% wiederherzustellen. Der Leistungsmonitor hat seine eigene Größeneinstellung. · [rechte Kante der Auflage](docs/PLAYER.md#overlay-im-spiel) |
| Das ganze Bild ist beschnitten | Halten Sie die Renderauflösung fest und vergleichen Sie Fenster- und Vollbildansichten. Notieren Sie die Ausgabeauflösung und welche Kanten in jeder Ansicht fehlen. |

Melden Sie ein Grafik- oder HUD-Problem mit der Version, der Spielversion, dem GPU, dem Treiber und den beiden Werten, die Sie verglichen haben. Wenn ein Button funktioniert, aber das falsche Symbol anzeigt, folgen Sie den [Eingabeprüfungen](#eingaben-prüfen). · [Ein Grafik- oder HUD-Problem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)

## Unterstützerliste

Öffnen Sie das Supporter-Board auf dem Startbildschirm. In einem größeren Fenster ist das Board bereits sichtbar. Sie können ohne ein <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty-Konto oder einen Beitrag spielen.

| Was du siehst | Vorgehen |
| --- | --- |
| Unterstützer laden... | Der Launcher wartet immer noch auf die erste Liste. |
| Die Unterstützerliste ist leer | Eine leere Liste ist gültig. Sobald Namen erscheinen, erweitern Sie das Board, um eine Ebene zu suchen oder auszuwählen. |
| Die Liste ist nicht verfügbar | Überprüfen Sie die Verbindung und kehren Sie zum Startbildschirm zurück. Der Launcher wird [automatisch wiederholt](docs/TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff). Lokales Spielen funktioniert immer noch. |
| Eine ältere Liste ist sichtbar | Schließen Sie den vergrößerten QR-Code und schließen Sie dann das erweiterte Board, um ein ausstehendes Update zu sehen. Überprüfen Sie die [öffentliche Liste](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae), wenn Sie sie vergleichen müssen. |
| Ein Spitzname scheint zu fehlen | Löschen Sie die Suche und überprüfen Sie die richtige Gruppe. <picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC fügt Einträge manuell hinzu. Eine Zahlung allein aktualisiert das Board nicht. |

<sub>[Wie die Liste organisiert ist](docs/Projects.md#unterstützerliste) · [Was das Launcher Programm herunterlädt](docs/TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)</sub>

Belege, Zahlungsdetails und persönliche Kontaktinformationen aus <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub-Berichten heraushalten.

## Funktionswünsche

Lesen Sie zuerst die [Roadmap](docs/ROADMAP.md) und die aktuellen Kontrollen. Erklären Sie die Aufgabe und eine Möglichkeit, den Erfolg zu überprüfen. Eine nützliche Zugänglichkeitsanfrage kann eine Barriere beschreiben, ohne medizinische Informationen offenzulegen. · [Stromsteuerungen](docs/PLAYER.md#steuerung)

Beispielanfrage - Ein Player, der eine entfernte Anzeige verwendet, benötigt größeren Text in einem Menü. Ein nützlicher Test ist, ob das längste Etikett nach dem Anwenden der neuen Skala und dem erneuten Öffnen dieses Menüs sichtbar bleibt. Dieses Beispiel impliziert kein geplantes Feature.

## Einen Kanal auswählen

Verwenden Sie [Diskussionen](docs/Community.md#einen-kanal-auswählen) für Fragen und Ideen. Für einen Fehler in den Anleitungen, identifizieren Sie die Seite, Überschrift und vorgeschlagene Korrektur. Nur Tester mit Zugriff auf die benannte Version sollten einen Versionsbericht einreichen.

Schreiben Sie auf Englisch. Private Informationen, Spieldateien, Schlüssel und Firmware ausschließen. Befolgen Sie die [Sicherheitsrichtlinie](SECURITY.md) für sensible Berichte.

[Beitragsleitlinien](CONTRIBUTING.md) · [Zurück zur README](README.md#erste-schritte)

## Häufige Fragen

[Konten und Privatsphäre](#konten-datenschutz-und-lokale-daten) · [Updates und Dateiverifizierung](#updates-signaturen-und-release-dateien)

**Kann ich es oder die Version von der Quelle herunterladen?**
Dieses Repository enthält Dokumentations- und Projektressourcen. Es enthält keine spielbare Version, ein Installationsprogramm oder den vollständigen Quellcode. <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ist ein unabhängiges, nicht-kommerzielles Projekt. Es wurde kein Release-Datum bekannt gegeben.

<details><summary>📦 Ich habe eine ZIP-Datei. Was enthält sie?</summary>

| Woher es kommt | Was es enthält | Was damit zu tun ist |
| --- | --- | --- |
| **Code zum Download ZIP** | Ein Snapshot dieses Repositorys | Öffnen Sie den Guide-Index. Es gibt keinen Spiel-Installer. · [Richtindex](docs/README.md) |
| **Actions**-Artefakt mit dem Namen `Reclassified-setup-…` | Eine Offline-Checkliste, Einstellungsindex, Berichtsentwurf und Prüfsummenmanifest | [Überprüfen Sie die Checklistendateien](docs/Setup.md#eine-einzige-checkliste-erstellen), bevor Sie sie bearbeiten. |
| **Profilexport** im Launcher-Programm | Persönliche Spielerdaten | Halten Sie es privat. Sehen Sie, wie Sie ein Profil übertragen. · [Wie man ein Profil überträgt](docs/Profiles.md#auf-einen-anderen-pc-umziehen) |

Keines dieser Archive ist ein spielbares Release. Wenn Sie einen ZIP nicht identifizieren können, importieren Sie ihn nicht als Spiel oder Profil.

</details>

**Kann ich es auf meinem Gerät ausführen?**<br>
Die interne Version läuft auf <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Die geplanten Ports beginnen mit <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux und <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android neben Mods, gefolgt von <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS mit Vita Sync und dann dem ursprünglichen <picture><img src="../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Ein <picture><img src="../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U-Port bleibt vorläufig. Siehe die Entwicklungssequenz. Um Ihren PC mit den aufgezeichneten Tests zu vergleichen, beginnen Sie mit Hardware und Power-Modus. · [geplante Häfen](docs/Installation.md#plattformen) · [Reihenfolge der Entwicklungsphasen ansehen](docs/ROADMAP.md#reihenfolge-der-plattformen) · [Hardware und Power Mode](docs/Installation.md#den-eigenen-pc-vergleichen)

**Kann ich <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified mit einem anderen <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Spiel verwenden?**<br>
<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified läuft nur <picture><img src="../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified. Überprüfen Sie die unterstützten Editionen für dieses Spiel. Für andere Titel siehe [<picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). · [Unterstützte Editionen](docs/Editions.md)

**Benötigt es ein Konto oder eine ständige Verbindung?**
Der Launcher verwendet lokale Profile. Sobald die Einrichtung abgeschlossen ist, können Sie offline ohne Projektkonto spielen. Das [Supporter Board](#unterstützerliste), konfigurierte Release Checks, System Software Downloads und externe Seiten nutzen das Netzwerk.

**Kann ich die Menüsprache wechseln, ohne die Stimme zu wechseln?**
Ja. Die Sprachvorschau verwendet Russisch für das russische Interface und Englisch für die anderen sieben Sprachen. Die ausgewählte Spieledition und die Spielsprache bestimmen den Dialog, den Sie im Spiel hören. Durch das Anwenden einer Spielsprache im Spiel-Setup werden auch das Launcher-Programm und die Overlay-Sprachen festgelegt. Sie können dann die gemeinsame Launcher- und Overlay-Sprache im Profilmenü ändern, ohne die Spielsprache zu ändern.

**Warum gibt es sechs Versionen für acht Kombinationen?**
Die vier 1.00-Editionen verwenden jeweils eine separate a<picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;usführbare Datei. Bei 1.02 hat die US Edition eine eigene ausführbare Datei. Die anderen drei verwenden eine gemeinsame ausführbare Datei mit ihren jeweiligen regionalen Daten.

**Beeinflusst das Ändern des HUD meine Saves?**
Ein Preset ändert das Layout. Das Auswählen einer anderen Szene im Editor startet keine Mission oder ändert nicht, welche Missionen freigeschaltet sind.

**Können sich zwei Personen die gleiche Installation teilen?**
Ja. Geben Sie jedem Spieler ein eigenes Profil. Sie können ein Profil exportieren, ohne das Spiel oder die Einstellungen eines anderen Spielers zu exportieren.

**Warum ist mein Praxisfortschritt verschwunden?**

Offline-Praxis auf 1.02 verwendet einen temporären Spielstand und separate Trophäen. Beende die Sitzung, deaktiviere alle Kampfmodifikatoren und starte erneut, um zu deinem Hauptspielstand zurückzukehren. Direkte Bearbeitungen der Profilergebnisse bleiben bestehen. Wenn der normale Fortschritt fehlt, [überprüfen Sie das aktive Profil und die Filter](docs/Profiles.md#fehlender-spielfortschritt), bevor Sie ein Backup importieren. · [Offline-Training](docs/Profiles.md#offline-training-und-lokale-ergebnisse)

## Konten, Datenschutz und lokale Daten

[Konten](#internetzugang-registrierung-und-abonnements) · [Datenübermittlung](#daten-datenschutz-und-netzwerk) · [Lokaler Zugang](#wo-daten-verarbeitet-werden-und-wer-zugriff-hat)

### Internetzugang, Registrierung und Abonnements

**Lokale Nutzung.** Sobald das Spiel und die erforderlichen Komponenten eingerichtet sind, erfordern das Einzelspieler-Gameplay und das Anzeigen lokaler Daten keine kontinuierliche Verbindung. Das Herunterladen von Systemsoftware, das Aktualisieren des Supporter-Boards, das Überprüfen auf Veröffentlichungen und der Besuch externer Seiten nutzen Ihre Internetverbindung. Sie können vorbereitete Dateien während Site-Ausfällen weiterhin verwenden.

**Konten.** Für <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified brauchst du weder eine Registrierung noch eine E-Mail-Adresse, eine telefonische Bestätigung, ein Abo oder eine Zahlungskarte. Der Launcher führt keine Mailingliste und erfasst keine E-Mail-Adressen. Den Namen deines lokalen Profils wählst du selbst. Verwende keine Kontaktdaten, wenn du Screenshots teilen möchtest.

### Daten, Datenschutz und Netzwerk

**Auf deinem PC.** Der Launcher liest ausgewählte Dateien und Geräteinformationen. Er speichert Einstellungen, Spitznamen, Avatar, Spielfortschritt, Trophäen, Spielzeit und Zählerstände aus dem Spiel lokal. Die Leistungsanzeige verwendet Messwerte zur Spielleistung. Diagnoseprotokolle können Dateipfade, Versionen und Fehler enthalten.

**Datenübermittlungen.** Der Launcher sendet keine Spielstatistiken, speichert oder Profilarchive an den Autor. Lokales Spielen erfordert kein Hochladen des Spiels auf einen Projektserver. Siehe [Updates, Downloads und externe Websites](#updates-downloads-und-externe-websites) für Details zu externen Anfragen.

**Spieldienste.** Multiplayer ist derzeit nicht verfügbar. Es kann während der Arbeit an den <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux- und <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android-Ports und Mods oder während der <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS-Phase gestartet werden. Es wurde kein Datum festgelegt. [Mehrspieler-Plan](docs/ROADMAP.md#mehrspielermodus)

Die aktuelle Version stellt keine Verbindung zu offiziellen Spielservern her, meldet sich nicht bei einem Online-Konto an oder synchronisiert <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation-Trophäen. Profiltrophäen und Ergebnisse spiegeln das lokale Spiel wider.

Prüfe vor dem Teilen einer Aufnahme die Kopfzeile des Overlays und die Benachrichtigungen. Dein Spitzname, dein Avatar und deine Trophäen können dort sichtbar sein. Schneide Aufnahmen für Fehlerberichte auf den betroffenen Bereich zu.

### Wo Daten verarbeitet werden und wer Zugriff hat

**Metadaten.** Dateiprüfungen verwenden lokale Pfade, Editions-IDs, Dateigrößen, Änderungszeiten und Prüfsummen. Das Spiel verarbeitet Eingaben, Sensorwerte und Bildzeiten auf dem PC des Spielers.

**Zugriff und Aufbewahrung.** <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Berechtigungen regeln den Dateizugriff. Ein Spielerprofil trennt die Einstellungen der Anwendung, bietet aber weder Passwortschutz noch Verschlüsselung. Netzwerkordner und mit der Cloud synchronisierte Ordner können unabhängig vom Launcher über eigene Dienste Kopien übertragen.

## Updates, Signaturen und Release-Dateien

[Netzanfragen](#updates-downloads-und-externe-websites) · [Überprüfen einer Datei](#zertifikate-digitale-signaturen-und-dateiprüfung) · [Freigabedateien](#veröffentlichungen-quellcode-und-launcher-von-drittanbietern)

### Updates, Downloads und externe Websites

**Benutzeroberfläche.** [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) bildet die virtuelle Adresse `reclassified.local` dem lokalen `LauncherWeb`-Verzeichnis zu. Das Lesen von Hilfe, das Anzeigen von Logos und das Durchsuchen des Textes erfordern keinen Website-Download. Beim Scannen eines QR-Codes können Sie die entsprechende <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub- oder <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty-Seite auf Ihrem Gerät öffnen.

**Supporter Board.** Der Launcher überprüft eine öffentliche Liste auf <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist, wenn Sie den Startbildschirm erreichen. Während dieser Bildschirm sichtbar ist, überprüft das Launcher-Programm etwa einmal pro Stunde und wenn die Verbindung zurückkehrt. Wenn eine Überprüfung fehlschlägt, wiederholt sie nach einer Minute und erhöht die Verzögerung schrittweise auf 15 Minuten. Es speichert die letzte gültige Liste lokal zwischen und sendet keine Profil-, Speicher- oder Zahlungsdaten mit der Anfrage. Siehe [Board Troubleshooting](#unterstützerliste).

**<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Suche nach neuen Versionen.** Wenn im Paket ein Repository für Veröffentlichungen angegeben ist, kann der Launcher beim Start die neueste Version über [`api.github.com`](https://docs.github.com/en/rest) abfragen. Die Versionen werden lokal verglichen. Die Anfrage enthält weder Profildateien noch das Spielarchiv oder Spielstatistiken. Ohne konfiguriertes Repository verwendet der Launcher lokale Versionsinformationen.

**Download bei Bedarf.** Laden Sie die Website von <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony herunter und aktualisieren Sie den Server. Der Launcher überprüft die vollständige Größe und [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) des heruntergeladenen Updates 3.74 vor der Installation und lehnt eine Fehlanpassung ab. Sie können Ihren eigenen kompatiblen PUP offline überprüfen.

**Dienste von Drittanbietern.** Externe Leitfäden und Projektseiten öffnen sich auf deinen Wunsch im Browser. Die Website kann deine Netzwerkadresse und technische Kopfzeilen der Anfrage empfangen. Für diesen Datenverkehr gelten die Richtlinien der Website. Diese Daten sind von der lokalen Kampfstatistik getrennt.

Das Profilmenü zeigt die installierte Version an. Diese Version hat keine konfigurierte Update-Quelle. Das [Projekt-Repository](https://github.com/VasyanVC/Reclassified) enthält Dokumentations- und Supportressourcen. Um es zu öffnen, melden Sie sich bei einem <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub-Konto mit Zugriff auf dieses private Repository an. Der ZIP enthält keine spielbare Version. Wählen Sie in Versionen, die mit [GitHub Releases](https://github.com/VasyanVC/Reclassified/releases) verknüpft sind, nach Updates neben der Version suchen. Wenn eine neuere Version verfügbar ist, zeigt Was ist neu? seine Notizen und Download öffnet die Version auf GitHub. Nichts wird automatisch installiert.

### Zertifikate, digitale Signaturen und Dateiprüfung

**Digitale Signatur des Herausgebers.** `Launcher.exe`, `LauncherShell.exe` und `game_cascade.exe` hatten in der geprüften Version keine [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Authenticode](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode)-Signatur. <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows kann einen unbekannten Publisher anzeigen. Ein Dateiname, ein Logo oder eine Version allein kann die Herkunft nicht feststellen.

**Künftige Versionen.** Falls eine künftige Version signiert ist, öffne in <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows die Dateieigenschaften und prüfe unter „Digitale Signaturen“ den Unterzeichner und die Gültigkeit. Vergleiche einen veröffentlichten [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final)-Prüfwert mit dem der heruntergeladenen Datei genau dieser Version. Brich die Installation bei Abweichungen ab.

**Verbindungssicherheit.** Ein [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS)-Zertifikat bestätigt die Identität der Downloadseite, sagt aber nichts darüber aus, wer die Datei erstellt hat. Prüfe bei einer Zertifikatswarnung die <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Uhr und die Webadresse. Für den Launcher musst du weder ein persönliches Zertifikat des Autors installieren noch die Zertifikatsprüfung deaktivieren.

### Veröffentlichungen, Quellcode und Launcher von Drittanbietern

**Datei auswählen.** Wenn eine Version veröffentlicht wird, überprüfen Sie das Tag, die Notizen und Assets auf der [<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified/releases)-Veröffentlichungsseite. Die [Quellarchive](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases) entsprechen einem Repository-Tag. Eine <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version ist ein separater Download, wenn der Autor einen zur Verfügung gestellt hat. Eine <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub-Auflistung allein begründet keine Provenienz- oder Umverteilungsrechte.

**Überprüfen eines Downloads.** Vergleiche den [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final)-Prüfwert der heruntergeladenen Datei mit einer vertrauenswürdigen, vom Downloadspiegel unabhängigen Quelle, etwa den Versionshinweisen des Autors. Befolge bei unveränderlichen Releases, die [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity)s Versionsprüfung unterstützen, die verlinkte Anleitung. Gleiche Prüfwerte bestätigen die Übereinstimmung der Dateien, sagen aber nichts über Sicherheit oder Rechtslage aus.

**Softwareverzeichnisse und Launcher.** Ein anderer Launcher kann die Seite mit den veröffentlichten Versionen des Autors öffnen. Für die Weitergabe der Dateien gelten die jeweiligen Lizenzen. Gib an, wer Updates und Support anbietet. Beschreibe zusätzliche Komponenten, Netzwerkanfragen und den Umgang mit Daten gesondert. Die Datenschutzhinweise von <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified gelten für die Anwendung selbst.

**Modifizierte Versionen.** Prüfe vor der Wiederverwendung von Code die Lizenz des Repositorys und die Bedingungen der einzelnen Dateien. Halte Änderungen, Datum und Urheber fest. Beachte für Binärdateien unter der [<picture><img src="../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/) Abschnitt 3 zum zugehörigen Quellcode. Ein Archiv des Ursprungsprojekts ohne deine Änderungen reicht möglicherweise nicht aus. Gib eine Änderung nicht als Veröffentlichung von [<picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) aus. · [Repository-Lizenzvergabe](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)
