# Fehler und Verbesserungen

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Feedback.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Feedback.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Feedback.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Feedback.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Feedback.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Feedback.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🛟 Fehlerbehebung](README.md#fehlerbehebung)</sub>

Etwas ist kaputt? Melden Sie einen Bug · [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Offene Fehler prüfen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Passendes Fachformular suchen](../SUPPORT.md#meldeformular-auswählen)

Etwas könnte besser funktionieren? Schlägt eine Verbesserung vor · [Verbesserung vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Offene Vorschläge](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Meistdiskutierte Vorschläge](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Bekannte Einschränkungen und Testlücken

[Kompatibilität mit Systemsoftware](Installation.md#4-systemsoftware-einrichten) · Verwenden Sie den unveränderten offiziellen <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Das Ziel ist 3.74 oder höher. Diese Version akzeptiert nur 3.74.

Diese Tabelle behandelt aktuelle Einschränkungen, geplante Funktionen und Lücken im Testen. Die Testhistorie unterscheidet die Gameplay-Ergebnisse vom 15. Dezember von den Launcher-Checks vom 29. Dezember. Einige Einträge haben kein entsprechendes Problem. Siehe den [Issue Tracker](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) für Berichte. · [Prüfprotokoll](../CHANGELOG.md#testergebnisse)

| Fläche | Was bekannt ist | Was helfen würde |
| --- | --- | --- |
| 🖥️ Verfügbarkeit der Plattform | Nur <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 befindet sich im internen Test. Geplante Ports haben keine Veröffentlichungsdaten. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U ist vorläufig. · [Geplante Portierungen](ROADMAP.md#reihenfolge-der-plattformen) | Beschreiben Sie für Plattformvorschläge Ihren Anwendungsfall. · [Beschreiben Sie Ihren Use Case](#verbesserung-vorschlagen) |
| 📊 Framesatz | Der integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon verfehlte das 60 FPS-Ziel im Mission 7-Retest und im Mission 1-Beleuchtungstest. · [Wiederholung der Mission 7](Performance.md#reproduzierbarkeit-der-tests-in-mission-7) · [Beleuchtungstest in Mission 1](Performance.md#beleuchtungstest-in-mission-1) | Fügen Sie Ihre GPU, Stromquelle, Renderskala und Szene in einen [Vergleich](Comparison.md) ein. |
| Spielsprachen | Ihre Edition bestimmt, welche Sprachen und Filme verfügbar sind. Die von Ihnen gewählte Spielsprache beeinflusst auch den Dialog. Die Launcher-Sprache steuert ihre eigene Schnittstelle, Trophäenbenachrichtigungen und die Übersprungaufforderung. | Überprüfen Sie Ihren Titel ID. Melden Sie falschen Text, wenn eine unterstützte Auswahl die falsche Sprache anzeigt. · [Titel-ID prüfen](Editions.md) · [Fehlerhaften Text melden](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |
| Überlagerungsabkürzung | Der Schalter nimmt eine Tastaturtaste oder einen Controller-Knopf auf. Maustasten und Strichäxte können ihn nicht umschalten. | Melden Sie eine Bindung, die fehlschlägt, oder fordern Sie einen anderen Eingabetyp an. · [Nicht funktionierende Tastenbelegung melden](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [einen anderen Eingabetyp anfordern](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| Statistik | Ein fehlender Zeitstempel oder ein altes Speichern ohne aufgezeichneten Zähler kann einen leeren Wert hinterlassen. | [Fehlende Statistiken überprüfen](PLAYER.md#fehlende-statistiken-verstehen): Wenn ein zuvor aufgezeichneter Wert verschwindet, bewahren Sie das Original speichern auf. |
| Kampagne | Alle acht Kombinationen bestanden Start- und Rückgabeprüfungen. Der separate Gameplay-Rekord deckt Operation 1 auf PCSB00232 1.02 ab. · [Start- und Rückführungskontrollen](Editions.md#startprüfungen) | Teilen Sie ein Testergebnis mit der Edition, Mission und dem letzten erreichten Checkpoint. · [Ein Testergebnis teilen](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Mehrspielermodus | Zwei mögliche Startphasen, kein Datum festgelegt. | Siehe [Roadmap](ROADMAP.md#mehrspielermodus). Die aktuelle Version unterstützt lokales Spielen. |
| Physikalische Kontrolleure | Die <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense-Detektion wurde verifiziert. Die Software-Eingabetests stellen keine Vibrations- oder Bewegungsunterstützung auf einem physischen Gerät her. | Beschreiben Sie das Gerät, die Verbindung und die Aktion, die Feedback erzeugen sollen. · [Beschreiben des Geräts](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Offline-Training | Sieben von acht getesteten Effekten hatten unterstützende Beobachtungen. Der Ally-Schutz bleibt unbestätigt. | Notieren Sie die Szene und das beobachtete Ergebnis in einem Testbericht. · [Prüfbericht](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Leistung | Die veröffentlichten Laptop-Ergebnisse verwenden 16 GB von RAM. Es werden keine äquivalenten 8 GB-Messungen aufgezeichnet. | Vergleichen Sie zwei Läufe mit der gleichen Route, Fahrer, Skala und Kappe. · [Zwei Testläufe vergleichen](Comparison.md) |

### Zwei Auffälligkeiten, auf die es zu achten gilt

Jeder trat einmal während der internen Tests auf und trat bei den Follow-up-Kontrollen nicht wieder auf. Sie können beides melden, auch wenn Sie es nicht reproduzieren können.

| Was Sie bemerken | Welche Angaben gehören in die Meldung? |
| --- | --- |
| Die Fokusumrisse verschwinden, wenn Sie die Registerkarte im [Spiel-Setup → Datenbank](Profiles.md#dateien-in-der-datenbank-finden) drücken. | Der deutsche Test erreichte die beabsichtigte Ausgabe, aber der Browser zeigte keinen Tastaturfokus an. Melden Sie die letzte sichtbare Schaltfläche, die Benutzeroberflächensprache, die Anzeigeskala und ob Sie gerade die Größe des Fensters geändert oder Apps gewechselt haben. · [Melden Sie den letzten sichtbaren Button](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Die Menü-Musikposition springt oder steht still, während sie stummgeschaltet ist. · [Menümusik](PLAYER.md#menümusik) | Eine Timing-Prüfung fiel außerhalb der Toleranz von 160 ms vor jeder Berührungseingabe. Wir konnten nicht sagen, warum. Melden Sie die angezeigten Zeiten, ob das Fenster sichtbar war und ob die Spur gerade gereift war. · [Die angezeigten Zeiten angeben](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |

## Letzte Verbesserungen überprüfen

[Vergleichen Sie Ihr Ergebnis mit dem Originalbericht](Reports.md#eine-gemeldete-fehlerbehebung-überprüfen).

| Interne Veränderung | Wie man es überprüft | Wenn es sich unterscheidet |
| --- | --- | --- |
| Eingabehinweise folgen einer neuen Overlay-Bindung | Weisen Sie im Overlay einen anderen Schlüssel zu, öffnen Sie das Launcher-Programm erneut und überprüfen Sie dasselbe Profil. | [Eingabebericht](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Neue Profile starten bei vollem Mastervolumen | Wenn die Wiedergabe stummgeschaltet ist, prüfen Sie den Slider auf einem neuen Profil. Wechseln Sie zurück und überprüfen Sie den gespeicherten Wert in Ihrem ursprünglichen Profil. | [Audiobericht](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Der Menüspieler hält die Zeit, während er stumm ist · [Musikplayer im Menü](PLAYER.md#menümusik) | Starten Sie die Strecke, stummschalten Sie sie für 20 Sekunden, dann überprüfen Sie die Position vor und nach dem Entmutigen. Die Track Loops, also verwenden Sie einen Punkt in der Nähe des Anfangs. | [Wiedergabeproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Touchsuche im Menüplayer · [Musikplayer im Menü](PLAYER.md#menümusik) | Halten Sie die Strecke an. Ziehen Sie die Wellenform mit einem Finger und halten Sie sie still. Berühren Sie einen anderen Punkt mit einem zweiten Finger. Die Vorschau sollte unter dem ersten Finger bleiben. Wenn die Geste abgebrochen wird, sollte die vorherige Position wiederhergestellt werden. | [Melden Sie das Gerät, die Fenstergröße und die angezeigte Zeit](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Launcher veröffentlicht Browserprozesse während des Spiels | Vergleichen Sie den sichtbaren Launcher mit einer laufenden Sitzung. Zählen Sie das Spiel und den Launcher separat. | [Prozessumfang und Messungen](Performance.md#messungen-am-launcher) |
| Auswählen eines Spielarchivs | Wählen Sie eine unterstützte Edition in einem Ordner aus, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z oder <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Überprüfen Sie den erkannten Titel ID und die Version, bevor Sie etwas anwenden. Abbrechen und Verifizieren, dass sich das installierte Spiel nicht geändert hat. | [Archivanforderungen](Installation.md#3-spiel-importieren) · [Einrichtungsbericht](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Ein Profil kann die Einrichtung nach einem Neustart wieder aufnehmen | Führen Sie bei einem neuen Testprofil einen Schritt aus, schließen Sie das Launcher-Programm und öffnen Sie es erneut. Der Wizard sollte zum letzten gespeicherten Schritt zurückkehren. Wenn eine Dateiauswahl fehlschlägt, überprüfen Sie, ob der Wizard diesen Schritt offen hält. | [Profilwiederherstellung](Profiles.md#profileinrichtung-fortsetzen) |
| Namen nach einem Sprachwechsel | Nennen Sie in einem Testprofil ein voreingestelltes Farb`Display`. Sprachen wechseln. Die Menübeschriftung sollte sich ändern, während der voreingestellte Name gleich bleibt. Überprüfen Sie auch die [Profilliste](Profiles.md#profileinrichtung-fortsetzen) und [Datenbank](Profiles.md#dateien-in-der-datenbank-finden). | [Schnittstellen- oder Profilfehler](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Rückgängigmachen einer voreingestellten Änderung | Speichern Sie eine Voreinstellung in einem Testprofil. Ändern Sie den Farbton, benennen Sie das Preset um und wählen Sie Undo. Der vorherige Name sollte mit der neuen Tönung zurückkehren. Wählen Sie Abbrechen, wenn Sie gehen. Öffnen Sie die Anzeige im gleichen Profil erneut und überprüfen Sie, ob der ursprünglich gespeicherte Farbton zurückgegeben wurde. | [Farbvoreinstellungen](PLAYER.md#farbvoreinstellungen) · [Ein Problem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Sprachänderungen bei der Rückkehr zum Startbildschirm | Verlassen Sie Grafiken und wechseln Sie sofort die Sprachen im Profilmenü. Das Menü und das gleiche Profil sollten diese Sprache nach einem Neustart verwenden. | [Ein Sprachproblem melden](#ein-sprachproblem-melden) |
| Eine Lizenz in einem kleinen Fenster finden | Suchen Sie in Informationen nach `zlib`, dann nach `vgmstream`. Prüfen Sie, ob die ausgewählte Überschrift unter der Suchleiste bleibt. Löschen Sie die Abfrage und überprüfen Sie, ob zuvor offene Themen noch geöffnet sind. | [Guide Search und Shortcuts](PLAYER.md#im-launcher-leitfaden-suchen) |
| Zurück zum Audio Delay Feld | Geben Sie in einem Testprofil eine neue Audioverzögerung in Sound ein. Während der Cursor noch im Feld ist, versuchen Sie, das Launcher-Programm zu schließen. Drücken Sie Esc bei der Speicheraufforderung. Sie sollten in der Lage sein, den gleichen Wert zu bearbeiten, ohne erneut auf das Feld zu klicken. Schließen Sie das Launcher-Programm und wählen Sie Abbrechen bei der nächsten Aufforderung. Starten und überprüfen Sie die ursprüngliche Verzögerung und Lautstärke. | [Speichern, Abbrechen und Zurücksetzen](PLAYER.md#speichern-abbrechen-und-zurücksetzen) |
| Zurückgehen während des Setups | Wenn sie ein profil erstellen, drücken sie esc, wenn das spiel-setup geöffnet wird. Wenn Sie wieder auf Interface (HUD) landen, wählen Sie erneut Weiter. Sobald die Spieleinrichtung geöffnet ist, überprüfen Sie, ob Back und Next sichtbar sind und Back Sie zum HUD zurückgibt. | [Setup fortsetzen](Profiles.md#profileinrichtung-fortsetzen) |
| Eine bestätigte Spielsprache bleibt beim Profil | Wählen Sie in der Spieleinrichtung die hervorgehobene Sprache aus und wenden Sie sie an. Starten Sie das Launcher-Programm mit einer zweiten Ausgabe neu. Die [gespeicherte Edition](Installation.md#5-prüfen-und-spielen) sollte ausgewählt bleiben. | [Einrichtungsbericht](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Ein HUD-Preset überlebt einen Neustart | Speichern Sie in einem Testprofil ein benanntes Layout, markieren Sie einen Favoriten und verschieben Sie das Floating Panel. Öffnen Sie das Launcher-Programm erneut und überprüfen Sie alle drei im selben Profil. | [Gespeichertes Layout prüfen](PLAYER.md#hud-editor-favoriten-und-voreinstellungen) |
| Dateiprüfungen und Shader-Vorbereitung sind getrennt | Wenn das Spiel und die Systemsoftware bereit sind und Shader noch ausstehen, überprüfen Sie die Nachricht im Spiel-Setup. Es sollte auf Shader Compilation hinweisen. Das Spiel wird freigeschaltet, wenn die Vorbereitung beendet ist. | [Startbereitschaft prüfen](Installation.md#5-prüfen-und-spielen) |
| Datenbanknavigation bleibt in einem kurzen Fenster sichtbar | Im Spiel-Setup → Datenbank drücken Sie die Registerkarte, um den letzten Abschnittslink zu fokussieren. Schränken Sie das Fenster ein und gehen Sie dann durch die Ordner. Der ausgewählte Link sollte im Blick bleiben und die Überschrift sollte niemals die fokussierte Zeile abdecken. | [Datenbanknavigation](Profiles.md#dateien-in-der-datenbank-finden) |
| Der Controller öffnet den ausgewählten Menüpunkt | Auf dem Startbildschirm fokussieren Sie die Einstellungen mit geschlossenem Untermenü und bewegen sich über das Profil, ohne zu klicken. Drücken Sie nach unten, um Trophäen auszuwählen. Bestätigen Sie mit dem Controller und gehen Sie dann zurück. Trophäen sollten noch ausgewählt werden. | [Home Menü und Kontrollen](PLAYER.md) |
| Das Supporter Board erholt sich nach einem Ausfall | Mit offenem Board, Reconnect. War die letzte gültige Liste leer, sollten die ersten verfügbaren Namen erscheinen, ohne das Board erneut zu öffnen. Eine zwischengespeicherte Liste kann während eines Ausfalls sichtbar bleiben. | [Fehlerbehebung im Board](../SUPPORT.md#unterstützerliste) |
| Geräteänderungen erreichen die Sound-Seite | Schließen Sie ein Headset an, während eine andere Seite geöffnet ist, kehren Sie zu Sound zurück und überprüfen Sie die Ausgabeliste. | [Ein Audioproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Ein Controller verbindet sich während eines Tests wieder | Versuchen Sie in Controls einmal die Vibration zu testen. Wenn sich die Verbindung ändert, prüfen Sie, ob der Test für das aktuelle Gerät verfügbar ist. Notieren Sie das Testergebnis separat von jeglichem Feedback im Spiel. | [Controller überprüfen](../SUPPORT.md#controller-überprüfen) |
| Native Picker Titel folgen der Interface-Sprache | Wählen sie eine andere schnittstellensprache aus, öffnen sie ein spiel oder einen profilwähler und stornieren sie. Überprüfen Sie den Titel, getrennt von den Standard-<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Tasten. | [Übersetzungsfehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Eine Änderung, die in einer Entwicklungsversion sichtbar ist, existiert möglicherweise nicht in der Version, die Sie haben. Wenn ein früheres Arbeitsverhalten fehlschlägt, melden Sie eine Regression. Geben Sie beide Kennungen an, wenn sie bekannt sind. · [eine Regression melden](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Verbesserung vorschlagen

1. Überprüfen Sie den [Einstellungsindex](Settings.csv), die [Roadmap](ROADMAP.md) und frühere Vorschläge; eine Einstellung kann bereits unter einem anderen Namen existieren. · [Vorherige Vorschläge](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement)
2. Wenn ein passender Vorschlag existiert, fügen Sie eine Reaktion hinzu oder erklären Sie einen Anwendungsfall, den der Thread nicht abgedeckt hat. Abonnieren Sie Updates. Kommentarzählen misst Diskussion, nicht Priorität.
3. Andernfalls öffnen Sie eine Feature Request. Beschreiben Sie die Aufgabe, wo es schwierig wird und eine Möglichkeit, eine Lösung zu überprüfen. Es werden keine Krankengeschichte oder persönliche Daten benötigt. · [Open One Feature Request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ Verbesserung der Barrierefreiheit vorschlagen</summary>

Beschreiben Sie die Aufgabe in Bezug auf das, was der Spieler sehen, hören oder tun muss.

| Statt... | Geben Sie ein testbares Beispiel |
| --- | --- |
| "Erweiterter Text hinzufügen." | "Lassen Sie mich die Dialoguntertitel vergrößern, ohne die Minimap zu skalieren." |
| "Knopfaufforderungen verbessern." | "Zeigen Sie die zugewiesene Schaltfläche neben der Halteanzeige, auch wenn ich den Controller wechsele." |

Ein öffentliches Beispiel aus einem anderen Projekt ist optional. Verknüpfen Sie direkt mit dem entsprechenden Abschnitt, erklären Sie, welches Verhalten hilft, und sagen Sie, was unverändert bleiben soll. Es werden keine Screenshots oder kopierte Assets benötigt.

Wählen Sie Zugänglichkeit im Feld Area. In dem Formular ist diese Wahl im Ausgabeorgan zu vermerken. Ein Maintainer kann auch das Accessibility Label hinzufügen.

[Anfragen nach Bereich durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Issues mit Labels durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Änderung vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Beispielvorschlag · Vorschau auf längere HUD-Etiketten vor dem Speichern

- **Aufgabe** - Ordnen Sie ein HUD-Layout an, das in zwei Schnittstellensprachen funktioniert.
- **Barriere** — Ein kurzes Label passt. Wenn Sie die längere Version überprüfen, müssen Sie die Sprachen wechseln und dasselbe Layout erneut aufrufen.
- **Erfolgskontrolle** - Der Spieler kann eine Vorschau des längeren Labels anzeigen und abbrechen, ohne das gespeicherte Layout oder die aktive Sprache zu ändern.

Dieses Beispiel illustriert eine Forderung, die keine Roadmap-Verpflichtung ist.

## Ein Sprachproblem melden

🌐 Vergleichen Sie die Launcher- und Spielsprachen · [Launcher- und Spielsprache vergleichen](Editions.md#welche-spracheinstellung-soll-ich-ändern) · [Frühere Meldungen zu Sprachproblemen finden](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Verwenden Sie Sprach- oder Textprobleme für falsche Formulierungen, einen unerwarteten Fallback oder fehlende Zeichen. Schreiben Sie den Bericht auf Englisch. Eine kurze Beschreibung der betroffenen Aktion genügt. Niemals Dialoge einfügen, Sprachdateien hochladen oder ein Profil anhängen. · [Sprach- oder Textausgabe](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- **Korrekter Wortlaut, aber beschnittener Text** - Verwenden Sie das Grafikformular mit Auflösung, UI-Skala und dem betroffenen Bildschirm. · [Formblatt für Grafiken](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)
- **Sprache fehlt in Ihrer Spiel-Edition** - Überprüfen Sie die [Sprachtabelle](Editions.md#eine-spielsprache-finden), bevor Sie einen Defekt einreichen.
- Neue Sprachanforderung - Verwenden Sie Feature-Anfrage und geben Sie Launcher, Overlay oder Spielinhalt an. · [Funktionswunsch](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Verfolgen Sie meine Berichte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Leitfaden für Fehlermeldungen](Reports.md) · [Sicherheitsrichtlinie](../SECURITY.md)

---

<sub>[↑ Zurück zur Fehlerbehebung](README.md#fehlerbehebung) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
