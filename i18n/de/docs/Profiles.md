# Profile, Spielstände und Trophäen

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Profiles.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Profiles.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Profiles.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Profiles.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Profiles.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Profiles.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Profiles.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Profiles.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🎛️ Spielereinstellungen](README.md#spielereinstellungen)</sub>

<sub>Diese Schritte beschreiben die Übertragung von Profilen unter <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Aus den Plänen für weitere Plattformen lässt sich keine plattformübergreifende Übertragung von Spielständen ableiten. · [Künftige Plattformpläne](ROADMAP.md#reihenfolge-der-plattformen)</sub>

> [!WARNING]
> **Fehlende Fortschritte?** Überprüfen Sie den ausgewählten Player und den Titel ID, bevor Sie etwas zurücksetzen, löschen oder importieren. Halten Sie Ihr letztes funktionierendes Backup getrennt. Überschreiben Sie es niemals, um einen Fehler zu reproduzieren.

[Setup fortsetzen](#profileinrichtung-fortsetzen) · [Switch-Version](Installation.md#aktualisierungen) · [Auf einen anderen PC umziehen](#auf-einen-anderen-pc-umziehen) · [Übertragung prüfen](#übertragung-prüfen) · [Optionen zum Zurücksetzen vergleichen](#vor-dem-zurücksetzen) · [Fehlenden Spielfortschritt melden](#fehlender-spielfortschritt)

[Offline-Training](#offline-training-und-lokale-ergebnisse) · [Lokale Trophäen](#lokale-trophäen) · [Statistik](PLAYER.md#fehlende-statistiken-verstehen)

## Profileinrichtung fortsetzen

Geben Sie beim ersten Start einen Spitznamen ein und wählen Sie Weiter. Nachdem das Launcher-Programm den Namen gespeichert hat, kann es die Einrichtung ab dem letzten gespeicherten Schritt fortsetzen. Überprüfen Sie, welches Profil aktiv ist, bevor Sie fortfahren. · [Erster Start](Installation.md#erster-start)

**Sehen Sie einen generischen Profilnamen?** Ein älterer Spieler kann den Fortschritt ohne einen Spitznamen gespeichert haben. Der Launcher zeigt das vorhandene Online-ID an, wenn eines verfügbar ist. Ansonsten zeigt es Profil in der ausgewählten Sprache an. Das Ändern der Sprache oder des Porträts lässt den gespeicherten Namen in Ruhe. Überprüfen sie ihre spielzeit und trophäen, bevor sie einen spitznamen auswählen.

| Lage | Vorgehen |
| --- | --- |
| Erstellen Sie Ihren ersten Spieler | Führen Sie die Schritte für dieses Profil aus. Es gibt keinen vorherigen Spieler, zu dem Sie zurückkehren können. |
| Einen anderen Spieler erschaffen | Das Eingeben eines Namens allein erzeugt kein Profil. Wählen Sie Weiter, um es zu speichern. Um das Setup zu verlassen, wählen Sie Cancel. Continue bringt Sie zurück zum Setup. Nach zwei Sekunden ist Stop verfügbar. Es verwirft das unfertige Profil. Überprüfen Sie, welcher Spieler aktiv ist, wenn Sie zurückkehren. |
| Zurück zum HUD vom Spiel-Setup | Schließen Sie zuerst die Sprachliste oder Datenbank. Sobald der Schritt fertig ist, wählen Sie Zurück, um zum HUD zurückzukehren. Wenn eine Änderung noch gespeichert wird, warten Sie auf das Ergebnis, bevor Sie zurückgehen. |
| Unsicher, ob ein Import beendet ist | Überprüfen Sie den ausgewählten Player und die Liste der Profile, bevor Sie erneut importieren. Wenn Sie denselben ZIP zweimal importieren, kann eine zweite Kopie erstellt werden. |
| Der Launcher konnte eine Dateiauswahl nicht bestätigen | Bleiben Sie auf dem gleichen Schritt. Überprüfen Sie die Edition, die Sprache und den Status nach den Aktualisierungen des Setups. Wenn die Dateien fehlen, schließen Sie das Laufwerk erneut an oder wählen Sie es erneut aus. Wenn die richtigen Einstellungen bereits vorhanden sind, fahren Sie fort. · [Ausgabe, Sprache und Status](Installation.md#5-prüfen-und-spielen) |
| Ein Setting hat nicht gespart | Überprüfen Sie das ausgewählte Profil, versuchen Sie erneut Speichern und überprüfen Sie den Wert nach dem erneuten Öffnen des Launcher-Programms. Wenn der Fehler zurückkehrt, melden Sie ihn, ohne Ihr Profil anzuhängen. · [Melden Sie es](../SUPPORT.md#fehler-nach-symptom-suchen) |
| Mein Spitzname hat nicht gerettet | Behalten Sie das aktuelle Profil. Wenn der Editor einen Fehler anzeigt, überprüfen Sie den ausgewählten Player und den Namen, der nach dem erneuten Öffnen des Launcher-Programms angezeigt wird. Wenn auch andere Profiländerungen fehlschlagen, vergewissern Sie sich, dass die interne Installation den <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python-Interpreter und die unterstützenden Skripte enthält. Setzen Sie das Profil nicht zurück, um einen fehlgeschlagenen Umnamen zu beheben. · [Innenausstattung](Installation.md#erster-start) |

## Welche Dateien benötige ich?

| Position | Wie man es bewegt | Was zu erwarten ist |
| --- | --- | --- |
| Lokaler Spieler | Exportieren Sie das ausgewählte Profil als privates ZIP | Der Export kann Speicher, Einstellungen, HUD Presets, Spielzeit, Statistiken und lokale Trophäen umfassen. |
| Spiel und optionales Update | Bereiten Sie [Ihre Edition](Setup.md) separat vor | Passen Sie den Titel ID und die Version des Originals PC an. Ein Spiel ZIP und ein Profil ZIP haben unterschiedliche Zwecke. |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita Systemsoftware | Verwenden Sie das Spiel-Setup am Zielort · [Spieleinrichtung](Installation.md#4-systemsoftware-einrichten) | Das Profil enthält nicht das Firmware-Installationsprogramm. |
| Grafische Vorbereitung | Shader-Vorbereitung auf dem Ziel-PC prüfen | Ein geänderter Grafiktreiber oder eine geänderte Edition kann eine Cache-Aktualisierung erfordern. |

<details><summary>💾 Wird das importieren eines profils genau in dem moment fortgesetzt, in dem ich es exportiert habe?.</summary>

Ein Profil ZIP ist ein Backup von gespeicherten Daten. Es erfasst nicht das laufende Spiel. Vergleichen Sie den zuletzt gespeicherten Checkpoint mit dem Checkpoint am Zielort PC. Die letzte Szene, die du gesehen hast, könnte später gewesen sein.

| Was du erinnerst | Was zu vergleichen ist |
| --- | --- |
| Eine Szene, die du erreicht hast | Der letzte Checkpoint, den Sie kennen, wurde gespeichert |
| Eine Trophäenmeldung | Der Eintrag in der lokalen Trophäenliste des gleichen Spielers · [Lokale Trophäenliste](#lokale-trophäen) |
| HUD-Änderung | Die gespeicherte Voreinstellung für denselben Modus und dieselbe Szene |

Wenn ein zuvor gespeicherter Checkpoint fehlt, schützen Sie das ursprüngliche Profil, bevor Sie fortfahren. Wiederholen Sie keine Mission, um den Verlust zu beweisen. · [Schützen Sie das Originalprofil](#fehlender-spielfortschritt)

</details>

## Auf einen anderen PC umziehen

**Was wir getestet haben.** Auf einem PC exportierte das Launcher-Programm ein Testprofil, weigerte sich, den ZIP zu überschreiben, importierte ihn als separaten Player und hielt diesen Player nach einem Neustart ausgewählt. Wenn Sie zu einem anderen PC wechseln, vergleichen Sie Ihre Speicher und Trophäen, bevor Sie das ursprüngliche Profil entfernen. · [Vergleichen Sie Ihre Saves und Trophäen](#übertragung-prüfen)

### Auf dem ursprünglichen PC

1. Beenden Sie die aktuelle Sitzung und kehren Sie zum Launcher-Programm zurück.Bestätigen Sie den ausgewählten Spieler, Titel ID und Spielversion.
2. Beachten Sie einen Speicher, den Sie erkennen können, eine HUD-Voreinstellung und die verdiente Trophäenzahl. Halten Sie die Notizen privat.
3. Exportieren Sie das aktive Profil in ein neues ZIP. Der Launcher schlägt einen zeitgestempelten Dateinamen vor. Wenn dieser Dateiname bereits verwendet wird, wählen Sie einen anderen aus. Halten Sie die Exporte jedes Spielers getrennt. Halten Sie eine Kopie von der Zielbibliothek fern.
4. Behandeln Sie das Archiv als persönliche Daten. Es ist unverschlüsselt und kann den spielernamen enthalten. Übertragen Sie es privat. Laden Sie es nicht in <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Diskussionen oder Aktionen hoch.

### Auf dem Ziel-PC

1. Bestätigen Sie die [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#anforderungen) Anforderungen. Bereiten Sie die passende Spiel-Edition, Patch, falls verwendet und System-Software. Wenn das Ziel bereits Fortschritte hat, sichern Sie diese Profile zuerst.
2. Überprüfen Sie den übertragenen ZIP, wenn Sie das Original haben. Importieren Sie Ihr eigenes unmodifiziertes Profil ZIP über die Profilsteuerelemente. Das Spiel-Setup behandelt Spielpakete separat. · [Übertragenes ZIP-Archiv prüfen](#zip-archiv-vor-dem-import-prüfen)
3. Überprüfen Sie, ob das importierte Profil ausgewählt ist.Bestätigen Sie die Edition, bevor Sie Play drücken, und schließen Sie alle ausstehenden Vorbereitungen ab.

**Eine Zahl nach dem Namen ist normal.** Importe schaffen einen separaten Player. Beispielsweise wird ein älteres Profil ohne gespeicherten Nickname im Archiv als Standard aufgeführt und kann nach dem Import als Standard (2) angezeigt werden. Ihr ursprüngliches Profil behält seinen Namen und Fortschritt. · `Default`

### ZIP-Archiv vor dem Import prüfen

<details>
<summary>Hat sich die Datei zwischen den PCs geändert? Vergleichen Sie die beiden Kopien, ohne sie zu öffnen.</summary>

Vergleichen Sie den Originalexport mit der von Ihnen übertragenen Kopie. Zwei separate Exporte können sich unterscheiden, auch wenn der Spieler keine Fortschritte gemacht hat.

1. Öffnen Sie auf dem ursprünglichen PC <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell im Ordner, der den Export enthält. Ersetzen Sie `Profile.zip` durch den tatsächlichen Dateinamen.
2. Führen Sie den gleichen Befehl auf dem Ziel PC in dem Ordner aus, der die übertragene Kopie enthält.
3. Vergleichen Sie die vollständigen Ergebnisse privat. Der Befehl liest die Datei, ohne sie zu extrahieren oder irgendwohin zu senden.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Ergebnis | Nächster Schritt |
| --- | --- |
| Beide Werte stimmen überein | Der Dateiinhalt stimmt überein. Bestätigen Sie, dass Sie den Export des richtigen Spielers ausgewählt haben, und überprüfen Sie dann den importierten Fortschritt. · [Überprüfung der eingeführten Fortschritte](#übertragung-prüfen) |
| Werte unterscheiden sich | Halten Sie das Original und kopieren Sie es erneut unter einem neuen Namen. Vergleichen Sie die neue Kopie mit dem Original. |
| Kein Ergebnis oder Fehler | Überprüfen Sie den Dateinamen und den Ordner und warten Sie, bis die Übertragung abgeschlossen ist. |

Eine Übereinstimmung kann Ihnen nicht sagen, ob der ursprüngliche Export vollständig war oder von einer vertrauenswürdigen Quelle kam. Wenn das Launcher-Programm eine übereinstimmende Kopie ablehnt, [überprüfen Sie die Archivanforderungen](#wenn-das-archiv-abgelehnt-wird). In einem Bericht, teilen nur abgestimmt, unterschieden oder nicht überprüft. Halten Sie ZIP, Dateinamen, Pfade und Hashes privat.

</details>

## Übertragung prüfen

Verwenden Sie das Original PC als Referenz und halten Sie es intakt, bis alle relevanten Prüfungen bestanden sind.

| Überprüfung | Vergleichen | Wenn sich etwas unterscheidet |
| --- | --- | --- |
| Identität | Aktiver Spieler und Titel ID | Wählen Sie das erwartete Profil aus, bevor Sie Dateien ändern. |
| Fortschritt | Ein vertrauter Save oder Checkpoint | Stoppen Sie, bevor Sie einen Ersatzspeicher erstellen. Überprüfen Sie die Originaledition und -version. |
| Layout | Ihre gespeicherte HUD-Voreinstellung im gleichen Modus | Vergleichen Sie denselben Modus und dieselbe Szene im [HUD-Editor](PLAYER.md#hud-editor). |
| Trophäen | Verdiente Zählung und ein bekannter Eintrag | Überprüfen Sie die Grad- und Statusfilter. Lokale Datensätze gehören dem ausgewählten Spieler. |
| Präferenzen | Lautstärke, Anzeigemodus und eine Eingabebindung | Überprüfen Sie das ausgewählte Gerät und ob die Änderung gespeichert wurde. |

### Wenn das Archiv abgelehnt wird

Das Manifest zeichnet die Formatversion, den Titel ID, den Profilnamen, die Größen und <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Hashes auf. Der Importeur prüft die erforderlichen Dateien und lehnt doppelte oder unerwartete Einträge ab. Checksums kann nicht feststellen, wer ein Archiv erstellt hat.

Halten Sie die abgelehnte Kopie getrennt. Vergleichen Sie es mit dem ursprünglichen ZIP, bevor Sie es erneut exportieren. Wenn beide Kopien übereinstimmen und der ursprüngliche Spieler immer noch den erwarteten Fortschritt hat, führen Sie einen neuen Export unter einem anderen Namen durch. Lassen Sie das Manifest intakt. Notieren Sie den ersten Fehler in Ihren eigenen Worten, wenn der Fehler fortbesteht. · [Mit dem ursprünglichen ZIP-Archiv vergleichen](#zip-archiv-vor-dem-import-prüfen)

## Vor dem Zurücksetzen

| Aktion | Anwendungsbereich | Was zuerst zu tun ist |
| --- | --- | --- |
| Wiederherstellen einer Einstellung | Das ausgewählte Setting Panel | Verwenden Sie dies für Grafik-, Audio- oder Eingabeänderungen und notieren Sie den aktuellen Wert. |
| Fortschritte zurücksetzen | Speicher, lokale Trophäen, Spielzeit, Zähler und Modifikator-Snapshots | Exportieren Sie zuerst den aktiven Player. Launcher-Präferenzen und HUD-Layouts bleiben getrennt. |
| Löschen eines Profils | Der gesamte ausgewählte lokale Spieler | Überprüfen Sie ein unabhängiges Backup: Der Launcher benötigt ein anderes Profil, bevor der letzte entfernt werden kann. |

Frühere Exporte sind separate Dateien. Ein Fortschritts-Reset aktualisiert sie nicht. Behalten Sie die Kopie vor dem Reset.

## Fehlender Spielfortschritt

**Pause vor dem nächsten Schreiben.** Wenn das Spiel immer noch spart, lass es beenden. Halten Sie das Original PC und alle früheren Exporte intakt. Überspringen Sie jede Überprüfung, die Daten ersetzen könnte.

| Was falsch aussieht | Prüfen, ohne einen neuen Spielstand anzulegen |
| --- | --- |
| Ein Checkpoint sieht älter aus | Vergleichen Sie den ausgewählten Spieler, den Titel ID und die Spielversion mit Ihrer letzten Sitzung. |
| Ein Transfer wurde gestoppt | Halten Sie den abgelehnten ZIP unverändert. Beachten Sie, ob der Fehler vor oder nach der Spielerauswahl aufgetreten ist. Überprüfen Sie die Transfer-Checkliste. · [Checkliste für die Übertragung prüfen](#übertragung-prüfen) |
| Die Trophäenzahl unterscheidet sich | Stellen Sie die Grade- und Statusfilter frei, vergleichen Sie die Gesamtsumme mit der in der Liste sichtbaren Zahl, überprüfen Sie die lokalen Trophäen. · [Lokale Trophäen überprüfen](#lokale-trophäen) |
| HUD-Layout geändert | Überprüfen Sie das Profil mit dem Namen Preset und Spielmodus. Wenn ein Speicher unterbrochen wurde, öffnen Sie den Editor erneut und überprüfen Sie den voreingestellten Namen, die Favoriten und den Panel-Standort, bevor Sie etwas überschreiben. · [Name Preset](PLAYER.md#hud-editor-favoriten-und-voreinstellungen) |

[Offene Meldungen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Problem mit Spielstand oder Profil melden](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Beispiel für einen Bericht, der keine Anhänge benötigt</summary>

> Nach dem Importieren eines Profils auf einem zweiten PC erscheint derselbe Checkpoint auf beiden Maschinen. Das original zeigt 12 verdiente trophäen und der importierte spieler zeigt 9 mit beiden filtern gelöscht. Ich habe aufgehört, bevor ich eine weitere Sitzung begonnen habe. Der ursprüngliche Export ist intakt.

Fügen Sie nur das hinzu, was Sie bereits beobachtet haben.

</details>

Ein leerer Zeitstempel kann bedeuten, dass keine Zeit aufgezeichnet wurde. Ältere Saves können einem Counter vorausgehen. [Lesen Sie über fehlende Statistiken](PLAYER.md#fehlende-statistiken-verstehen), bevor Sie zu dem Schluss kommen, dass ein Datensatz verschwunden ist.

Verwenden Sie für eine Frage [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a), wenn verfügbar.

Fügen Sie die Launcher-Programmversion, den Titel ID, die Spielversion, den letzten erfolgreichen Schritt und die Art des betroffenen Datensatzes hinzu. Lassen Sie Spielernamen, private Pfade, Exporte, Speicher, Schlüssel und vollständige Protokolle aus.

[Community-Leitfaden](Community.md) · [Leitfaden für Meldungen](Reports.md) · [Zurück zur README](../README.md#erste-schritte)

## Dateien in der Datenbank finden

Open Game setup → Datenbank zum Suchen von Dateien für eine installierte Edition. Wählen Sie Zeigen für eine Datei oder Öffnen für einen Ordner.

In einem kleinen Fenster blättern die Editionsschaltflächen und Abschnittslinks jeweils horizontal. Verwenden Sie die Scrollleisten oder drücken Sie Tab und Shift + Tab, um zwischen den Steuerelementen zu wechseln. Der hervorgehobene Abschnitt folgt dem fokussierten Ordner oder der fokussierten Datei.

## Spielfortschritt und Trophäen

### Offline-Training und lokale Ergebnisse

**Übung erfordert Spiel-Update 1.02.** Aktivieren Sie in Cheats mindestens einen Kampfmodifikator und wählen Sie Play. Praxis verwendet einen temporären Spielstand und separate Trophäenaufzeichnungen. Schalten Sie jeden Kampfmodifikator aus, bevor Sie zum normalen Spiel zurückkehren. Das Überspringen von Zwischensequenzen allein lässt das normale Spiel aktiv.

Direkte Bearbeitungen Ihres Levels, Missionszugangs, Sterne, Partituren, Zeiten oder Trophäen bleiben im ausgewählten Profil bestehen. Exportieren Sie Ihr Profil, bevor Sie Datensätze bearbeiten. Eine lokale trophäe spiegelt das aktuelle profil wider und stellt nicht fest, dass ein playthrough unverändert war.

### Lokale Trophäen

Eine Trophäenkarte, die 3/5 zeigt, benötigt zwei weitere Schritte. Überprüfen Sie das Schloss, um zu sehen, ob es verdient wurde. Platinum verfolgt die anderen 33 Trophäen. Der Pfeil unter einer verschlossenen Trophäe öffnet seine Führung.

Der Launcher liest den Trophäenkatalog für die im Spiel-Setup gezeigte Edition. Der Fortschritt gehört zum aktiven Profil. Wenn die liste falsch aussieht, bestätigen sie die edition und sprache und überprüfen sie das profil, bevor sie eine fehlende trophäe melden. · [Bestätigen Sie Edition und Sprache](Installation.md#5-prüfen-und-spielen)

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Die 34 <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Trophäen umfassen 18 Bronze, 11 Silber, vier Gold und ein Platin. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified führt einen separaten Rekord für jeden lokalen Spieler. Öffnen Sie Trophäen, filtern Sie nach Grad oder Earned Status und wählen Sie dann einen Eintrag für seine Anforderungen aus. Eine Benachrichtigung erscheint in der Schnittstellensprache. Wenn ein Zeitstempel verfügbar ist, zeigt das Launcher-Programm ihn in Ihrer <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Zeitzone an.

Um den Fortschritt nach einer Übertragung zu überprüfen, wechseln Sie zum importierten Profil und löschen Sie beide Filter. Ein fehlendes Datum bleibt leer. Manuell bearbeitete Datensätze können die Liste beeinflussen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified übermittelt diese Aufzeichnungen nicht an <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Launcher-Referenz

<details open><summary><strong>🏆 Trophäenfortschritt lesen und Sitzungen vergleichen</strong></summary>

#### Trophäenfortschritt und Leitfäden

<p>Unter „Trophäen“ findest du 34 Auszeichnungen. Öffne den Zähler, um einen Rang auszuwählen. Mit den Statusfiltern kannst du gesperrte oder freigeschaltete Trophäen anzeigen, ohne Einträge zu löschen.</p>

<p>Auf der Karte siehst du deinen Fortschritt. Bei 3 / 5 fehlen zum Beispiel noch zwei Schritte. Das Schloss zeigt an, ob die Trophäe bereits freigeschaltet ist. Für Platin zählen die übrigen 33 Trophäen.</p>

<p>Der Pfeil unter dem Pokal öffnet den Leitfaden für eine gesperrte Trophäe. Nach dem Freischalten verschwindet er. Unter „Leitfäden“ findest du die vollständige Liste. Das Overlay nutzt <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Vermissen Sie eine Auszeichnung?</strong> Scrollen Sie über die Karten. Bewegen Sie den Mauszeiger und wählen Sie die erste Zeile aus, um alle Noten anzuzeigen. Klicken Sie erneut auf den aktiven Statusfilter, um ihn zu löschen. Das Ändern eines Filters gibt die Liste an die Spitze zurück.</p>

#### Wenn Ergebnisse voneinander abweichen

<p>Fehlen Belegungen oder Trophäen? Prüfe Profil, Region und Layout. Erstelle vor dem Import oder Zurücksetzen eine Sicherung. Beim Zurücksetzen können sich Daten ändern, die für die Fehlersuche wichtig sind.</p>

<p>Wenn das Spiel stottert, wiederholen Sie die gleiche Szene nach der Vorbereitung Shader. Beachten Sie die Auflösung, FPS Kappe und wenn das Stottern auftritt. Prüfen Sie, ob es nur beim ersten Mal oder bei jedem Pass passiert. Wenn sicher, überprüfen Sie, ob das Problem nach dem Neustart erneut auftritt. Fügen Sie in Ihrem Fehlerbericht die Version des Launcher-Programms, den Titel ID, die Spielversion, die Schritte, das erwartete Ergebnis und das Geschehene hinzu. Lassen Sie Speicher, Profilarchive und Spieldateien aus. · <a href="Reports.md#welche-angaben-gehören-in-die-meldung">Bug-Bericht</a></p>
</details>

<details open><summary><strong>💾 Exporte, Resets und Statistiken</strong></summary>

#### Profile, Archive und Zurücksetzen

<p><strong>Aktives Profil.</strong> Wählen Sie aus 27 Avataren. Überprüfen Sie den Spielernamen und das Porträt im Launcher-Programm und im Overlay. Beenden Sie das Spiel, bevor Sie Profile wechseln. Steuerelemente, Bild, Audio, HUD-Layouts, Ergebnisse und Speicher gehören zum ausgewählten Profil. Profile auf dem gleichen PC können gemeinsam vorbereitete Spieldateien verwenden.</p>

<p><a href="#profileinrichtung-fortsetzen">Setup fortsetzen</a>. Wenn Sie ein anderes Profil hinzufügen, wählen Sie Weiter, um den Namen zu speichern. Wird das Setup danach unterbrochen, wird das Launcher-Programm beim letzten gespeicherten Schritt wieder aufgenommen. Wählen Sie Cancel, dann Continue, um die Einrichtung fortzusetzen, oder Stop, um das unfertige Profil zu verwerfen. Überprüfen Sie nach dem Importieren eines Profils die Spielerliste, bevor Sie dasselbe Archiv erneut öffnen.</p>

<p><strong>Export und Import.</strong> Export erstellt ein Profil ZIP. Wählen Sie einen neuen Dateinamen. Bestehende Archive bleiben unberührt. Es kann persönliche Vorlieben, Namen und Fortschritt enthalten. Behalten Sie es als privates Backup. Überprüfen Sie die Quelle eines Archivs vor dem Import und überprüfen Sie, ob Ihre Speicher und Presets danach noch verfügbar sind.</p>

<p><strong>Zurücksetzen und Löschen.</strong> Das Zurücksetzen des Fortschritts betrifft Spielergebnisse und Trophäen. Einzelne Einstellungen setzt du im jeweiligen Menü zurück. Beim Löschen wird das gesamte ausgewählte Profil entfernt. Lege vor dem Löschen des letzten Profils ein neues an.</p>

#### Inhalt eines Profilarchivs

<p><strong>Dateiauswahl.</strong> Beim Export werden die im Profilformat vorgesehenen übertragbaren Dateien zusammengestellt. Dazu können Spielstände, lokale Trophäen, Einstellungen, HUD-Voreinstellungen und Statistiken gehören. Das Archiv enthält weder die Spielbibliothek noch das Installationsprogramm der Systemsoftware.</p>

<p><strong>Prüfungen beim Import.</strong> Die ZIP-Datei enthält ein Manifest mit Formatversion, Titel-ID, Profilname, Dateigrößen und <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>-Hashwerten. Beim Import werden Struktur, erforderliche Einträge und Übereinstimmung mit dem Manifest geprüft. Doppelte und unerwartete Einträge werden abgelehnt.</p>

<p><strong>Datenschutz bei Archiven.</strong> Hashwerte zeigen Abweichungen vom Manifest an. Sie bestätigen weder die Identität des Erstellers noch verbergen sie die Inhalte. Die exportierte ZIP-Datei ist unverschlüsselt. Prüfe vor dem Übertragen eines Profils, wer auf den Zielordner und dessen Sicherungen zugreifen kann.</p>

#### Was beim Zurücksetzen des Spielfortschritts passiert

<p><strong>Betroffene Daten.</strong> Ein Reset betrifft Speicher, Trophäenaufzeichnungen, lokale Cheat-Snapshots, Spielzeit und Kampfzähler für das aktive Profil. Bestätigen Sie zuerst den ausgewählten Spieler.</p>

<p><strong>Aufbewahrte Daten.</strong> Die Launcher-Konfiguration und die Dateien für das HUD-Layout bleiben beim Zurücksetzen des Spielfortschritts erhalten. Grafik, Ton und Steuerung kannst du in den jeweiligen Einstellungen zurücksetzen.</p>

<p><strong>Verbleibende Daten.</strong> Beim Zurücksetzen können bisherige Daten in einen internen Sicherungsordner des Profils verschoben werden. Die Daten werden dabei nicht sicher vom Datenträger gelöscht. Separat exportierte Archive bleiben an den gewählten Speicherorten erhalten.</p>

#### Spielzeit und Statistiken

<p><strong>Startverlauf.</strong> Der Launcher zeigt die Gesamtspielzeit sowie den ersten und den letzten erfassten Spielstart an. Spielzeiten auf einem anderen Gerät oder vor Beginn der Erfassung können fehlen.</p>

<p><strong>Gesamtwerte.</strong> Die Kampfstatistik fasst aufgezeichnete Ereignisse aus allen Modi zusammen, etwa Abschüsse, Kopftreffer, den Einsatz von Ausrüstung und Bewegungen. Einzelwerte und Gesamtsumme können dieselben Ereignisse erfassen. Addiere sie daher nicht.</p>

<p><strong>Grenzen.</strong> Einige Werte setzen neue Ereignisse im Spiel voraus. In älteren Spielständen fehlen möglicherweise Zähler für einen vollständigen Verlauf. Zurückgesetzte oder bearbeitete Ergebnisse können Vergleiche beeinflussen.</p>
</details>

<details open><summary><strong>📅 Trophäentermine und externe Guides</strong></summary>

#### Trophäensammlung und Freischaltstatus

<p>Die Benachrichtigung zeigt Ihre aktuelle Overlay-Verknüpfung rechts. Verwenden Sie es, um das Panel zu öffnen, und wählen Sie dann Trophäen aus, um die Auszeichnung zu überprüfen.</p>

<p><strong>Sammlung.</strong> Öffne „Trophäen“ im aktiven Profil. Filtere nach Status und Rang. Wenn ein Eintrag zu fehlen scheint, prüfe zuerst die Filter und das Profil.</p>

<p><strong>Lokale Einträge.</strong> Freischaltstatus und Zeitstempel gelten für das aktive Profil. Cheats können die Liste verändern. Lokale Trophäen belegen keinen unveränderten Spieldurchlauf und werden nicht mit einem offiziellen Konto synchronisiert.</p>

<p>Klappe im Profil „Trophäen“ auf und wähle unter den Rängen „Alle Trophäen“ aus. Die orange Zahl rechts zeigt das Ziel. Sobald du es erreichst, wird auch die Zahl links orange.</p>

#### Datumsangaben bei Trophäen und Spielzeit verstehen

<p><strong>Wenn du eine Trophäe verdient hast.</strong> Datum und Uhrzeit verwenden Ihre <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Zeitzone und die Sprache, die Sie im Launcher-Programm ausgewählt haben. Wenn Sie die Zeitzonen ändern, kann eine gegen Mitternacht verdiente Trophäe ein anderes Datum anzeigen.</p>

<p><strong>Fehlende Datumsangaben.</strong> Fehlt der Zeitstempel oder ist er ungültig, bleibt das Datumsfeld leer. Der Launcher trägt weder das heutige Datum noch das Importdatum des Profils oder das Veröffentlichungsdatum eines Leitfadens ein. Eine Trophäe kann auch ohne genaues Datum als freigeschaltet gelten.</p>

<p><strong>Dauer.</strong> Unter einer Minute zeigt der Zähler Sekunden an, danach Minuten und Sekunden. Ab einer Stunde zeigt er Stunden und volle Minuten an. Ein Strich steht für einen fehlenden oder ungültigen Wert. Der Zeitraum zwischen erstem und letztem Start umfasst auch Pausen und entspricht nicht der Spielzeit.</p>

<p><strong>Leitfaden verwenden.</strong> Vergleiche den Namen der Trophäe und die Voraussetzung für ihre Freischaltung mit dem Eintrag im Launcher. Suche bei Konsolenleitfäden die jeweilige Aktion unter „Steuerung“ und sieh dort nach, welche Taste ihr zugewiesen ist. Ein defekter Link ändert den lokalen Trophäenstatus nicht.</p>

#### Trophäenlinks und Leitfäden von Drittanbietern

<p><strong>Trophäenführer.</strong> Im Launcher-Programm öffnen russische Links <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Die anderen sieben Sprachen öffnen den englischen Guide zu <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Wenn sich der Guide oben öffnet, suchen Sie nach dem englischen Trophäennamen. Das In-Game-Overlay ist in allen Sprachen mit <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege verknüpft.</p>

<p><strong>Bedingungen für die Verlinkung.</strong> Diese Links dienen der Information. Der Autor von <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> hat keine Werbevereinbarungen mit diesen Websites, erhält keine Vermittlungsprovisionen und vertritt deren Betreiber nicht.</p>

<p><strong>Was der Link beinhaltet.</strong> Der Launcher öffnet die Adresse nur auf deinen Wunsch im Standardbrowser. Der Link kann eine bestimmte Trophäe bezeichnen. Er enthält weder deinen Spitznamen noch Freischaltstatus, Zeitstempel, Spielstände oder Spielerstatistiken. Lokale Trophäen kannst du ohne Besuch einer externen Website ansehen.</p>

<p><strong>Richtlinien externer Websites.</strong> Wenn du den Link öffnest, verbindet sich dein Browser mit der gewählten Website. Deren Betreiber legt die Nutzungsbedingungen, die Verarbeitung von Anfragen und die Cookie-Richtlinien fest. Die Rechte an den Inhalten verbleiben bei den Autoren der Leitfäden und anderen Rechteinhabern. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified hat keinen Einfluss auf Veröffentlichungen, Werbung, Verfügbarkeit oder die Richtigkeit der Tipps.</p>
</details>

<details open><summary><strong>🎯 Praxis, Fortschritt und geplante Mods</strong></summary>

#### Cheats, Training und Änderungen am Spielfortschritt

<p><strong>Gameplay.</strong> Aktivieren Sie auf 1.02 einen Kampfmodifikator in Cheats und wählen Sie Play, um mit einem temporären Spielstand und separaten Trophäen zu üben. Der Fortschritt aus dieser Sitzung wird nicht auf Ihren Hauptspielstand übertragen. Das Überspringen von Zwischensequenzen allein beginnt keine Übungssitzung.</p>

<p><strong>Ergebnisse.</strong> Stufe, freigeschaltete Missionen, Sterne, Punktzahlen, Zeiten und Trophäen werden im ausgewählten Profil gespeichert. Prüfe vor dem Bestätigen, welches Profil aktiv ist. Verwende für Experimente ein eigenes Profil.</p>

<p><strong>Zurücksetzen eines Ergebnisses.</strong> Wenn vor der Aktivierung frühere Werte gespeichert wurden, werden sie beim Zurücksetzen wiederhergestellt. Ohne Snapshot kann das ausgewählte Ergebnis auf den Standardwert zurückfallen. Das Wiederherstellen eines Snapshots kann ein neueres Ergebnis ersetzen. Exportiere zuerst eine Sicherung.</p>

<p><strong>Training.</strong> Mit „Training immer anbieten“ erhältst du jedes Mal ein Trainingsangebot, wenn du das entsprechende Menü öffnest. Deaktiviere die Option, um das ursprüngliche Verhalten wiederherzustellen. Du kannst das Training wiederholen, ohne dein Profil zurückzusetzen.</p>

#### Wie lokale Modifikatoren angewendet werden

<p>Kein Rückstoß und keine Streuung. Beim Offline-Training können Sie im Overlay Rückstoß und Streuung für das Schießen aus der Hüfte und das Zielen über die Visierung ein- oder ausschalten.</p>

<p><strong>Operationen.</strong> Unverwundbare Verbündete sollen Verbündete vor gewöhnlichen Schäden schützen. Seine Wirkung im Kampf muss noch überprüft werden. Scripted Events können Charaktere entfernen. Skip Videos gelten für die zehn Operations Videos. In-Game-Sequenzen und Missionsergebnisse bleiben sichtbar.</p>

<p><strong>Schalter.</strong> Der Launcher speichert die Werte der Spielmodifikatoren in den Profileinstellungen. Beim Start wendet die Laufzeitumgebung diese Einstellungen auf das Spiel an. Die Wirkung kann vom Modus und davon abhängen, ob die jeweilige Spielmechanik in der Szene zum Einsatz kommt.</p>

<p><strong>Zurück zum normalen Spiel.</strong> Beende das Üben und deaktiviere alle Kampfmodifikatoren, einschließlich unverwundbarer Verbündeter, bevor du erneut Play auswählst. Direkte Bearbeitungen von Profildatensätzen bleiben bestehen. Überprüfen Sie die Ergebnisse und stellen Sie einzelne Datensätze wieder her oder verwenden Sie bei Bedarf einen früheren Export. Profiloperationen sind nicht dazu gedacht, offizielle Online-Dienstaufzeichnungen zu ändern.</p>

#### Modifikationen und Optimierungen

<p><strong>Derzeit verfügbar.</strong> Grafikeinstellungen, HUD-Editor und integrierte Spielmodifikatoren funktionieren unabhängig vom geplanten Menü „Modifikationen“. Wähle ein Profil und öffne die entsprechenden Einstellungen. Über dieses Menü lassen sich noch keine Erweiterungen Dritter installieren.</p>

<p><strong>Auswirkungen der Einstellungen.</strong> Die Profileinstellungen legen fest, wie die Laufzeitumgebung Bilder verarbeitet und das HUD positioniert. Bei der Shader-Vorbereitung entsteht ein lokaler Cache. Für Änderungen an Gammawert, HUD-Skalierung oder Kantenglättung muss der Launcher deine Spieldateien nicht überschreiben.</p>

<p><strong>Geplante Mods des Autors.</strong> Meine Mods sollen kostenlos und ohne verpflichtenden Beitrag erhältlich sein. Ich plane, Erweiterungen getrennt zu speichern und Änderungen beim Start anzuwenden. Die bereitgestellten Originaldateien bleiben dabei erhalten. Vor der Veröffentlichung dokumentiere ich Paketformate, Aktivierung und kompatible Versionen.</p>

<p>Ideen für Mods beinhalten neue Kampagnenmodi und verbesserte Zwischensequenzen. Die endgültige Auswahl ist noch offen. Wir planen, Mods neben den <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux- und <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android-Ports zu entwickeln. <a href="ROADMAP.md#reihenfolge-der-plattformen">Entwicklungsphasen</a></p>

<p><strong>Kompatibilität und Spielfortschritt.</strong> Leistungsgewinne hängen von Szene, Hardware und Treiber ab. Sichere dein Profil, bevor du experimentierst. Das Deaktivieren einer Option macht weder aufgezeichnete Ergebnisse noch Änderungen an Spielständen oder bereits freigeschaltete Trophäen rückgängig.</p>

<p>Die Beteiligung an Entwicklung und Tests ist freiwillig. Für meine Erweiterungen plane ich weder Verkauf noch kostenpflichtige Aktivierung, Abonnements oder Vorteile für Spender. Wer eine Erweiterung von Dritten im Namen des Projekts veröffentlichen möchte, braucht dafür die gesonderte Zustimmung des Projektautors.</p>
</details>

---

<sub>[↑ Zurück zu den Spielereinstellungen](README.md#spielereinstellungen) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
