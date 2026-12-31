# Profile, Spielstände und Trophäen

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Profiles.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Profiles.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Profiles.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Profiles.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Profiles.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Profiles.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Profiles.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#spielereinstellungen">🎛️ Spielereinstellungen</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Behalte die gesamte Reclassified-Installation samt Daten. Beim direkten Start liegen sie in `Data`, beim Start über [RecompLauncher](https://recomplauncher.com/sdk) in `recompdata`. Profile werden nicht automatisch zwischen den Ordnern übertragen.

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 👤 **<a href="../../../docs/guide/de.md#06-profil-und-spielfortschritt">06 Profil und Spielfortschritt</a>** — <a href="../../../docs/guide/de.md#profile-archive-und-zurücksetzen">Profile, Archive und Zurücksetzen</a> · <a href="../../../docs/guide/de.md#inhalt-eines-profilarchivs">Inhalt eines Profilarchivs</a> · <a href="../../../docs/guide/de.md#was-beim-zurücksetzen-des-spielfortschritts-passiert">Was beim Zurücksetzen des Spielfortschritts passiert</a> · <a href="../../../docs/guide/de.md#trophäensammlung-und-freischaltstatus">Trophäensammlung und Freischaltstatus</a> · <a href="../../../docs/guide/de.md#cheats-training-und-änderungen-am-spielfortschritt">Cheats, Training und Änderungen am Spielfortschritt</a>

</details>

<sub>Diese Schritte beschreiben die Übertragung von Profilen unter <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Aus den [Plänen für weitere Plattformen](ROADMAP.md#reihenfolge-der-plattformen) lässt sich keine plattformübergreifende Übertragung von Spielständen ableiten.</sub>

> [!WARNING]
> **Fehlt Spielfortschritt?** Prüfe den ausgewählten Spieler und die Titel-ID, bevor du etwas zurücksetzt, löschst oder importierst. Bewahre die letzte funktionierende Sicherung separat auf. Überschreibe sie niemals, um einen Fehler nachzustellen.

[Einrichtung fortsetzen](#profileinrichtung-fortsetzen) · [Version wechseln](Installation.md#aktualisierungen) · [Auf einen anderen PC umziehen](#auf-einen-anderen-pc-umziehen) · [Übertragung prüfen](#übertragung-prüfen) · [Optionen zum Zurücksetzen vergleichen](#vor-dem-zurücksetzen) · [Fehlenden Spielfortschritt melden](#fehlender-spielfortschritt)

[Offline-Training](#offline-training-und-lokale-ergebnisse) · [Lokale Trophäen](#lokale-trophäen) · [Statistiken](PLAYER.md#fehlende-statistiken-verstehen)

## Profileinrichtung fortsetzen

Gib beim [ersten Start](Installation.md#erster-start) einen Spitznamen ein und wähle „Weiter“. Sobald der Launcher den Namen gespeichert hat, kann er die Einrichtung beim letzten gespeicherten Schritt fortsetzen. Prüfe vor dem Fortfahren, welches Profil aktiv ist.

**Wird ein allgemeiner Profilname angezeigt?** Bei einem älteren Profil kann auch ohne Spitznamen Spielfortschritt gespeichert sein. Ist eine Online-ID vorhanden, zeigt der Launcher sie an. Andernfalls erscheint „Profil“ in der gewählten Sprache. Ein Wechsel der Sprache oder des Porträts ändert den gespeicherten Namen nicht. Prüfe Spielzeit und Trophäen, bevor du einen Spitznamen wählst.

| Situation | Vorgehen |
| --- | --- |
| Ersten Spieler anlegen | Schließe alle Schritte für dieses Profil ab. Es gibt noch keinen anderen Spieler, zu dem du zurückkehren kannst. Beim ersten Profil sind Bildschirm, Grafik, Ton, Steuerung und HUD bereits eingerichtet. Nur beim ersten Profil gibt es das Kästchen „<strong>Direkt zur Spieleinrichtung</strong>“. Es ist zunächst nicht angekreuzt. Wähle „Weiter“, um die Einstellungen in den Schritten 2–6 zu prüfen oder anzupassen. Setze vorher das Häkchen, um mit denselben Einstellungen zu Schritt 7 zu springen. |
| Weiteren Spieler anlegen | Die Eingabe eines Namens allein legt noch kein Profil an. Wähle zum Speichern „Weiter“. Um die Einrichtung zu verlassen, wähle „Abbrechen“. Mit „Fortfahren“ kehrst du zur Einrichtung zurück. Nach zwei Sekunden wird „Beenden“ verfügbar. Damit verwirfst du das unfertige Profil. Prüfe nach der Rückkehr, welcher Spieler aktiv ist. |
| Von „Spiel einrichten“ zum HUD zurückkehren | Schließe zuerst die Sprachliste oder die Datenbank. Sobald der Schritt bereit ist, wähle „Zurück“, um zum HUD zurückzukehren. Wird eine Änderung noch gespeichert, warte vor der Rückkehr das Ergebnis ab. |
| Unklar, ob der Import abgeschlossen ist | Prüfe vor einem erneuten Import den ausgewählten Spieler und die Profilliste. Importierst du dasselbe ZIP-Archiv zweimal, kann eine zweite Kopie entstehen. |
| Der Launcher konnte eine Dateiauswahl nicht bestätigen | Bleib beim aktuellen Schritt. Prüfe nach dem Aktualisieren der Einrichtungsansicht [Edition, Sprache und Status](Installation.md#5-prüfen-und-spielen). Fehlen die Dateien, schließe das Laufwerk wieder an oder wähle die Dateien erneut aus. Stimmen die Einstellungen bereits, fahre fort. |
| Eine Einstellung wurde nicht gespeichert | Prüfe das ausgewählte Profil, wähle erneut „Speichern“ und kontrolliere den Wert nach dem erneuten Öffnen des Launchers. Tritt der Fehler wieder auf, [melde ihn](../SUPPORT.md#fehler-nach-symptom-suchen), ohne dein Profil anzuhängen. |
| Mein Spitzname wurde nicht gespeichert | Behalte das aktuelle Profil. Zeigt der Editor einen Fehler an, prüfe nach dem erneuten Öffnen des Launchers den ausgewählten Spieler und den angezeigten Namen. Scheitern auch andere Profiländerungen, prüfe, ob die [interne Installation](Installation.md#erster-start) den <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python-Interpreter und die Hilfsskripte enthält. Setze das Profil nicht zurück, wenn das Umbenennen fehlgeschlagen ist. |

## Welche Dateien benötige ich?

| Komponente | So funktioniert die Übertragung | Was zu erwarten ist |
| --- | --- | --- |
| Lokaler Spieler | Exportiere das ausgewählte Profil als privates ZIP-Archiv | Der Export kann Spielstände, Einstellungen, HUD-Vorlagen, Spielzeit, Statistiken und lokale Trophäen enthalten. |
| Spiel und optionales Update | Bereite [deine Edition](Setup.md) separat vor | Titel-ID und Version müssen mit denen auf dem ursprünglichen PC übereinstimmen. ZIP-Archive für das Spiel und für Profile haben unterschiedliche Zwecke. |
| Systemsoftware für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Verwende auf dem Ziel-PC „[Spiel einrichten](Installation.md#4-systemsoftware-einrichten)“ | Das Installationsprogramm für die Firmware ist im Profil nicht enthalten. |
| Grafik vorbereiten | Shader-Vorbereitung auf dem Ziel-PC prüfen | Nach einem Wechsel des Grafiktreibers oder der Edition musst du den Cache eventuell aktualisieren. |

<details><summary>💾 Kann ich nach dem Import genau an der Stelle weiterspielen, an der ich das Profil exportiert habe?</summary>

Ein Profilarchiv im ZIP-Format sichert die gespeicherten Daten. Es hält den Zustand des laufenden Spiels nicht fest. Vergleiche den letzten gespeicherten Kontrollpunkt mit dem auf dem Ziel-PC. Die letzte Szene, die du gesehen hast, kann danach liegen.

| Woran du dich erinnerst | Was du vergleichen solltest |
| --- | --- |
| Eine Szene, die du erreicht hast | Der letzte Kontrollpunkt, von dem du weißt, dass er gespeichert wurde |
| Eine Trophäenmeldung | Der Eintrag in der [lokalen Trophäenliste](#lokale-trophäen) desselben Spielers |
| HUD-Änderung | Die gespeicherte Vorlage für denselben Modus und dieselbe Szene |

Fehlt ein zuvor gespeicherter Kontrollpunkt, [sichere das ursprüngliche Profil](#fehlender-spielfortschritt), bevor du fortfährst. Spiele keine Mission erneut, um den Verlust nachzuweisen.

</details>

## Auf einen anderen PC umziehen

**Portable Version 0.0.1 · 31. Dezember 2026** · Profile, Spielstände, Einstellungen, Spielbibliothek und Shader-Cache liegen standardmäßig im Ordner <code>Data</code>. Schließe vor dem Umzug das Spiel und den Launcher. Kopiere den gesamten Ordner Reclassified und behalte das Original, bis du deinen Spielstand am neuen Ort überprüft hast.

📦 [Installation](Installation.md) · 🛟 [Starthilfe](../SUPPORT.md)

**Was wir getestet haben.** Auf einem PC exportierte der Launcher ein Testprofil, verhinderte das Überschreiben des ZIP-Archivs und importierte es als separaten Spieler. Dieser Spieler blieb nach einem Neustart ausgewählt. Wenn du auf einen anderen PC umziehst, [vergleiche deine Spielstände und Trophäen](#übertragung-prüfen), bevor du das ursprüngliche Profil entfernst.

### Auf dem ursprünglichen PC

1. Beende die aktuelle Sitzung und kehre zum Launcher zurück. Prüfe den ausgewählten Spieler, die Titel-ID und die Spielversion.
2. Notiere einen Spielstand, den du wiedererkennst, eine HUD-Vorlage und die Anzahl der verdienten Trophäen. Behalte diese Notizen für dich.
3. Exportiere das aktive Profil in ein neues ZIP-Archiv. Der Launcher schlägt einen Dateinamen mit Zeitstempel vor. Ist der Name bereits vergeben, wähle einen anderen. Bewahre die Exporte der einzelnen Spieler getrennt voneinander auf. Behalte eine Kopie außerhalb der Zielbibliothek.
4. Behandle das Archiv wie personenbezogene Daten. Es ist unverschlüsselt und kann den Spielernamen enthalten. Übertrage es auf privatem Weg. Lade es nicht bei <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions oder Actions hoch.

### Auf dem Ziel-PC

1. Prüfe die [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Anforderungen](Installation.md#anforderungen). Bereite die passende Spieledition, gegebenenfalls den verwendeten Patch und die Systemsoftware vor. Gibt es auf dem Ziel-PC bereits Spielfortschritt, sichere zuerst die betreffenden Profile.
2. [Prüfe das übertragene ZIP-Archiv](#zip-archiv-vor-dem-import-prüfen), wenn du das Original hast. Importiere dein eigenes unverändertes Profilarchiv über die Profilverwaltung. Spielpakete werden separat unter „Spiel einrichten“ verarbeitet.
3. Prüfe, ob das importierte Profil ausgewählt ist. Kontrolliere vor der Auswahl von „Spielen“ die Edition und schließe alle ausstehenden Vorbereitungen ab.

**Eine Zahl hinter dem Namen ist normal.** Beim Import wird ein separater Spieler angelegt. Ein altes Profil ohne gespeicherten Spitznamen heißt im Archiv beispielsweise `Default` und kann nach dem Import als `Default (2)` erscheinen. Name und Fortschritt des ursprünglichen Profils bleiben erhalten.

### ZIP-Archiv vor dem Import prüfen

<details>
<summary>Hat sich die Datei bei der Übertragung geändert? Vergleiche beide Kopien, ohne sie zu öffnen.</summary>

Vergleiche den ursprünglichen Export mit der übertragenen Kopie. Zwei separate Exporte können sich auch dann unterscheiden, wenn der Spieler keinen Fortschritt gemacht hat.

1. Öffne auf dem ursprünglichen PC <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell im Ordner mit dem Export. Ersetze `Profile.zip` durch den tatsächlichen Dateinamen.
2. Führe auf dem Ziel-PC denselben Befehl im Ordner mit der übertragenen Kopie aus.
3. Vergleiche die vollständigen Ergebnisse, ohne sie weiterzugeben. Der Befehl liest die Datei, ohne sie zu entpacken oder zu versenden.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Ergebnis | Nächster Schritt |
| --- | --- |
| Beide Werte stimmen überein | Die Dateiinhalte stimmen überein. Vergewissere dich, dass du den Export des richtigen Spielers gewählt hast, und [prüfe den importierten Spielfortschritt](#übertragung-prüfen). |
| Werte unterscheiden sich | Importiere die Datei noch nicht. Behalte das Original und kopiere es erneut unter einem neuen Namen. Vergleiche die neue Kopie mit dem Original. |
| Kein Ergebnis oder Fehler | Prüfe Dateinamen und Ordner und warte, bis die Übertragung abgeschlossen ist. Ein fehlendes Ergebnis sagt nichts über die Unversehrtheit der Datei aus. |

Übereinstimmende Werte belegen weder die Vollständigkeit des ursprünglichen Exports noch seine Herkunft aus einer vertrauenswürdigen Quelle. Lehnt der Launcher eine übereinstimmende Kopie ab, [prüfe die Anforderungen an das Archiv](#wenn-das-archiv-abgelehnt-wird). Gib in einer Meldung nur „stimmt überein“, „weicht ab“ oder „nicht geprüft“ an. Behalte ZIP-Archiv, Dateinamen, Pfade und Hashwerte für dich.

</details>

## Übertragung prüfen

Nutze den ursprünglichen PC als Referenz. Lass ihn unverändert, bis alle relevanten Prüfungen erfolgreich waren.

| Prüfen | Vergleichen | Wenn sich etwas unterscheidet |
| --- | --- | --- |
| Identität | Aktiver Spieler und Titel-ID | Wähle vor Dateiänderungen das richtige Profil aus. |
| Fortschritt | Ein bekannter Spielstand oder Kontrollpunkt | Lege noch keinen Ersatzspielstand an. Prüfe die ursprüngliche Edition und Version. |
| Layout | Deine gespeicherte HUD-Vorlage im selben Modus | Vergleiche im [HUD-Editor](PLAYER.md#hud-editor) denselben Modus und dieselbe Szene. |
| Trophäen | Zahl der verdienten Trophäen und ein bekannter Eintrag | Prüfe die Filter für Rang und Status. Lokale Einträge gehören zum ausgewählten Spieler. |
| Einstellungen | Lautstärke, Anzeigemodus und eine Tastenbelegung | Prüfe, welches Gerät ausgewählt ist und ob die Änderung gespeichert wurde. |

### Wenn das Archiv abgelehnt wird

Das Manifest enthält Formatversion, Titel-ID, Profilnamen, Dateigrößen und <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Hashwerte. Beim Import werden die erforderlichen Dateien geprüft und doppelte oder unerwartete Einträge abgelehnt. Prüfsummen belegen nicht, wer ein Archiv erstellt hat.

Bewahre die abgelehnte Kopie separat auf. [Vergleiche sie vor einem erneuten Export mit dem ursprünglichen ZIP-Archiv](#zip-archiv-vor-dem-import-prüfen). Stimmen beide Kopien überein und hat der ursprüngliche Spieler noch den erwarteten Fortschritt, erstelle einen neuen Export unter einem anderen Namen. Lass das Manifest unverändert. Bleibt das Problem bestehen, notiere den ersten Fehler in eigenen Worten.

## Vor dem Zurücksetzen

| Aktion | Testumfang | Was du zuerst tun solltest |
| --- | --- | --- |
| Einstellung wiederherstellen | Der ausgewählte Einstellungsbereich | Verwende diese Option für Änderungen an Grafik, Ton oder Eingabe. Notiere den aktuellen Wert. |
| Spielfortschritt zurücksetzen | Spielstände, lokale Trophäen, Spielzeit, Zähler und Momentaufnahmen der Modifikatoren | Exportiere zuerst das aktive Spielerprofil. Launcher-Einstellungen und HUD-Layouts bleiben davon getrennt. |
| Profil löschen | Das gesamte ausgewählte lokale Spielerprofil | Prüfe eine unabhängig aufbewahrte Sicherung. Zum Entfernen des letzten Profils musst du im Launcher zuerst ein weiteres anlegen. |

Frühere Exporte sind separate Dateien. Beim Zurücksetzen des Fortschritts bleiben sie unverändert. Behalte die vor dem Zurücksetzen erstellte Kopie.

## Fehlender Spielfortschritt

**Halte vor dem nächsten Schreibvorgang inne.** Speichert das Spiel noch, warte den Abschluss ab. Lass den ursprünglichen PC und frühere Exporte unverändert. Überspringe alle Prüfungen, die Daten überschreiben könnten.

| Auffälligkeit | Prüfen, ohne einen neuen Spielstand anzulegen |
| --- | --- |
| Ein Kontrollpunkt scheint älter zu sein | Vergleiche den ausgewählten Spieler, die Titel-ID und die Spielversion mit der letzten Sitzung. Starte auf diesem Speicherplatz kein neues Spiel. |
| Eine Übertragung wurde unterbrochen | Lass das abgelehnte ZIP-Archiv unverändert. Notiere, ob der Fehler vor oder nach der Spielerauswahl auftrat. [Prüfe die Checkliste für die Übertragung](#übertragung-prüfen). |
| Die Trophäenzahl unterscheidet sich | Setze die Filter für Rang und Status zurück. Vergleiche die Gesamtzahl verdienter Trophäen mit der Anzahl in der Liste. [Prüfe die lokalen Trophäen](#lokale-trophäen). |
| Ein HUD-Layout hat sich geändert | Prüfe das Profil, die [benannte Vorlage](PLAYER.md#hud-editor-favoriten-und-voreinstellungen) und den Spielmodus. Wurde das Speichern unterbrochen, öffne den Editor erneut. Prüfe den Namen der Vorlage, die Favoriten und die Position des Bedienfelds, bevor du etwas überschreibst. |

[Offene Meldungen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Problem mit Spielstand oder Profil melden](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Beispiel für eine Meldung ohne Anhänge</summary>

> Nach dem Import eines Profils auf einem zweiten PC erscheint auf beiden Rechnern derselbe Kontrollpunkt. Bei zurückgesetzten Filtern zeigt das Original 12 verdiente Trophäen an, der importierte Spieler 9. Ich habe keine weitere Sitzung gestartet. Der ursprüngliche Export ist unverändert.

Beschreibe nur, was du bereits beobachtet hast. Eine Meldung kann keinen Spielstand wiederherstellen.

</details>

Ein leeres Zeitfeld kann bedeuten, dass keine Uhrzeit erfasst wurde. Ältere Spielstände können aus der Zeit vor Einführung eines Zählers stammen. [Lies die Hinweise zu fehlenden Statistiken](PLAYER.md#fehlende-statistiken-verstehen), bevor du auf einen verlorenen Eintrag schließt.

Nutze bei einer Frage nach Möglichkeit [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a).

Nenne Launcher-Build, Titel-ID, Spielversion, letzten erfolgreichen Schritt und Art des betroffenen Eintrags. Lass Spielernamen, private Pfade, Exporte, Spielstände, Schlüssel und vollständige Protokolle weg.

[Community-Leitfaden](Community.md) · [Leitfaden für Meldungen](Reports.md) · [Zurück zur README](../README.md#erste-schritte)

## Dateien in der Datenbank finden

Öffne „Spiel einrichten → Datenbank“, um die Dateien einer installierten Edition zu finden. Wähle bei einer Datei „Anzeigen“, bei einem Ordner „Öffnen“.

In einem kleinen Fenster lassen sich die Editionsschaltflächen und Abschnittslinks getrennt horizontal durchscrollen. Nutze die Bildlaufleisten oder wechsle mit Tab und Shift+Tab zwischen den Bedienelementen. Hervorgehoben wird der Abschnitt, zu dem der ausgewählte Ordner oder die ausgewählte Datei gehört.

## Spielfortschritt und Trophäen

### Offline-Training und lokale Ergebnisse

**Das Training erfordert Spielupdate 1.02.** Aktiviere unter „Cheats“ mindestens einen Kampfmodifikator und wähle „Spielen“. Im Training werden ein temporärer Spielstand und separate Trophäeneinträge verwendet. Schalte vor der Rückkehr zum normalen Spiel alle Kampfmodifikatoren aus. Wenn du nur Zwischensequenzen überspringst, bleibst du im normalen Spiel.

Direkte Änderungen an Stufe, freigeschalteten Missionen, Sternen, Punktzahlen, Zeiten oder Trophäen bleiben im ausgewählten Profil erhalten. Exportiere dein Profil, bevor du Einträge änderst. Eine lokale Trophäe gibt den Stand des aktuellen Profils wieder und belegt keinen unveränderten Spieldurchlauf.

### Lokale Trophäen

Zeigt eine Trophäenkarte 3 / 5 an, fehlen noch zwei Schritte. Am Schloss erkennst du, ob die Trophäe bereits freigeschaltet ist. Für Platin zählen die übrigen 33 Trophäen. Der Pfeil unter einer gesperrten Trophäe öffnet den zugehörigen Leitfaden.

Der Launcher liest den Trophäenkatalog der unter „Spiel einrichten“ angezeigten Edition. Der Fortschritt gehört zum aktiven Profil. Stimmt die Liste nicht, [kontrolliere Edition und Sprache](Installation.md#5-prüfen-und-spielen) und prüfe das Profil, bevor du eine fehlende Trophäe meldest.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Die 34 <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Trophäen verteilen sich auf 18 in Bronze, 11 in Silber, vier in Gold und eine in Platin. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified erfasst sie für jeden lokalen Spieler getrennt. Öffne „Trophäen“, filtere nach Rang oder Freischaltstatus und wähle einen Eintrag, um die Voraussetzungen zu sehen. Benachrichtigungen erscheinen in der Sprache des Launchers. Ist ein Zeitstempel vorhanden, zeigt der Launcher ihn in deiner <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Zeitzone an.

Wechsle nach einer Übertragung zum importierten Profil und setze beide Filter zurück, um deinen Fortschritt zu prüfen. Fehlt ein Datum, bleibt das Feld leer. Manuell geänderte Einträge können die Liste beeinflussen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified übermittelt diese Einträge nicht an <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Launcher-Referenz

<details open><summary><strong>🏆 Trophäenfortschritt ablesen und Sitzungen vergleichen</strong></summary>

#### Trophäenfortschritt und Leitfäden

<p>Unter „Trophäen“ findest du 34 Auszeichnungen. Öffne den Zähler, um einen Rang auszuwählen. Mit den Statusfiltern kannst du gesperrte oder freigeschaltete Trophäen anzeigen, ohne Einträge zu löschen.</p>

<p>Auf der Karte siehst du deinen Fortschritt. Bei 3 / 5 fehlen zum Beispiel noch zwei Schritte. Das Schloss zeigt an, ob die Trophäe bereits freigeschaltet ist. Für Platin zählen die übrigen 33 Trophäen.</p>

<p>Der Pfeil unter dem Pokal öffnet den Leitfaden für eine gesperrte Trophäe. Nach dem Freischalten verschwindet er. Unter „Leitfäden“ findest du die vollständige Liste. Das Overlay nutzt <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Fehlt eine Auszeichnung?</strong> Scrolle durch die Karten. Bewege den Zeiger über den Rangzähler und wähle die erste Zeile, um alle Ränge anzuzeigen. Klicke erneut auf den aktiven Statusfilter, um ihn zurückzusetzen. Bei jeder Filteränderung springt die Liste an den Anfang.</p>

#### Wenn Ergebnisse voneinander abweichen

<p>Fehlen Belegungen oder Trophäen? Prüfe deinen Spitznamen, die Spielregion und das aktive Layout. Sichere dein aktuelles Profil, bevor du ein Archiv importierst oder das Profil zurücksetzt. Beim Zurücksetzen können sich Daten ändern, die für die Fehlersuche wichtig sind.</p>

<p>Ruckelt das Spiel, wiederhole nach der Shader-Vorbereitung dieselbe Szene. Notiere Auflösung, FPS-Limit und Zeitpunkt des Ruckelns. Prüfe, ob es nur beim ersten Mal oder bei jedem Durchlauf auftritt. Ist es gefahrlos möglich, prüfe das Verhalten auch nach einem Neustart. Nenne in deiner <a href="Reports.md#welche-angaben-gehören-in-die-meldung">Fehlermeldung</a> Launcher-Version, Titel-ID, Spielversion, Schritte, erwartetes Ergebnis und tatsächliches Verhalten. Lass Spielstände, Profilarchive und Spieldateien weg.</p>
</details>

<details open><summary><strong>💾 Exporte, Zurücksetzen und Statistiken</strong></summary>

#### Profile, Archive und Zurücksetzen

<p><strong>Aktives Profil.</strong> Wähle aus 27 Avataren. Prüfe den Spielernamen und das Porträt im Launcher und im Overlay. Beende das Spiel, bevor du das Profil wechselst. Steuerung, Bild, Ton, HUD-Layouts, Ergebnisse und Spielstände gehören zum ausgewählten Profil. Profile auf demselben PC können die vorbereiteten Spieldateien gemeinsam nutzen. Die Voreinstellungen gelten nur beim Anlegen des ersten Profils. Gespeicherte Änderungen bleiben nach einem Neustart erhalten. Weitere und importierte Profile behalten ihre eigenen Einstellungen.</p>

<p>Öffne über das Zahnradsymbol die Profileinstellungen. Wähle „Bearbeiten“, ändere deinen Spitznamen oder Avatar und klicke auf „Speichern“. Hier kannst du auch deine Spielzeit und Spielstatistiken einsehen.</p>

<p><a href="#profileinrichtung-fortsetzen">Einrichtung fortsetzen</a>. Wenn du ein weiteres Profil anlegst, wähle „Weiter“, um den Namen zu speichern. Nach einer Unterbrechung setzt der Launcher die Einrichtung dann beim letzten gespeicherten Schritt fort. Wähle „Abbrechen“ und dann „Fortfahren“, um die Einrichtung fortzusetzen, oder „Beenden“, um das unfertige Profil zu verwerfen. Prüfe nach dem Import die Spielerliste, bevor du dasselbe Archiv erneut öffnest.</p>

<p><strong>Export und Import.</strong> Beim Export entsteht ein ZIP-Archiv des Profils. Wähle einen neuen Dateinamen. Vorhandene Archive bleiben unverändert. Das Archiv kann persönliche Einstellungen, Namen und Spielfortschritt enthalten. Bewahre es als private Sicherung auf. Prüfe vor dem Import die Herkunft des Archivs und danach, ob deine Spielstände und Vorlagen noch verfügbar sind.</p>

<p>Wenn du unter „Übertragung“ eine ZIP-Datei importierst, erstellt der Launcher ein separates Profil und aktiviert es. Ist der Spitzname bereits vergeben, hängt der Launcher eine Zahl an. Die Einstellungen bestehender Profile bleiben erhalten.</p>

<p><strong>Zurücksetzen und Löschen.</strong> Das Zurücksetzen des Fortschritts betrifft Spielergebnisse und Trophäen. Einzelne Einstellungen setzt du im jeweiligen Menü zurück. Beim Löschen wird das gesamte ausgewählte Profil entfernt. Lege vor dem Löschen des letzten Profils ein neues an.</p>

#### Inhalt eines Profilarchivs

<p><strong>Dateiauswahl.</strong> Beim Export werden die im Profilformat vorgesehenen übertragbaren Dateien zusammengestellt. Dazu können Spielstände, lokale Trophäen, Einstellungen, HUD-Voreinstellungen und Statistiken gehören. Das Archiv enthält weder die Spielbibliothek noch das Installationsprogramm der Systemsoftware.</p>

<p>Die ZIP-Datei enthält auch die Auswahl deines Avatars, deine Tastenbelegung, gespeicherte Grafikvoreinstellungen und deine Spielzeit, sofern diese Daten vorliegen. Prüfe nach dem Import, welcher Bildschirm, welches Audioausgabegerät und welcher Controller ausgewählt sind.</p>

<p><strong>Prüfungen beim Import.</strong> Die ZIP-Datei enthält ein Manifest mit Formatversion, Titel-ID, Profilname, Dateigrößen und <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>-Hashwerten. Beim Import werden Struktur, erforderliche Einträge und Übereinstimmung mit dem Manifest geprüft. Doppelte und unerwartete Einträge werden abgelehnt.</p>

<p><strong>Datenschutz bei Archiven.</strong> Hashwerte zeigen Abweichungen vom Manifest an. Sie bestätigen weder die Identität des Erstellers noch verbergen sie die Inhalte. Die exportierte ZIP-Datei ist unverschlüsselt. Prüfe vor dem Übertragen eines Profils, wer auf den Zielordner und dessen Sicherungen zugreifen kann.</p>

#### Was beim Zurücksetzen des Spielfortschritts passiert

<p><strong>Betroffene Daten.</strong> Das Zurücksetzen betrifft Spielstände, Trophäeneinträge, lokale Cheat-Snapshots, Spielzeit und Kampfzähler des aktiven Profils. Prüfe zuerst, welcher Spieler ausgewählt ist.</p>

<p><strong>Aufbewahrte Daten.</strong> Die Launcher-Konfiguration und die Dateien für das HUD-Layout bleiben beim Zurücksetzen des Spielfortschritts erhalten. Grafik, Ton und Steuerung kannst du in den jeweiligen Einstellungen zurücksetzen.</p>

<p><strong>Verbleibende Daten.</strong> Beim Zurücksetzen können bisherige Daten in einen internen Sicherungsordner des Profils verschoben werden. Die Daten werden dabei nicht sicher vom Datenträger gelöscht. Separat exportierte Archive bleiben an den gewählten Speicherorten erhalten.</p>

#### Spielzeit und Statistiken

<p><strong>Startverlauf.</strong> Der Launcher zeigt die Gesamtspielzeit sowie den ersten und den letzten erfassten Spielstart an. Spielzeiten auf einem anderen Gerät oder vor Beginn der Erfassung können fehlen.</p>

<p><strong>Gesamtwerte.</strong> Die Kampfstatistik fasst aufgezeichnete Ereignisse aus allen Modi zusammen, etwa Abschüsse, Kopftreffer, den Einsatz von Ausrüstung und Bewegungen. Einzelwerte und Gesamtsumme können dieselben Ereignisse erfassen. Addiere sie daher nicht.</p>

<p><strong>Grenzen.</strong> Einige Werte setzen neue Ereignisse im Spiel voraus. In älteren Spielständen fehlen möglicherweise Zähler für einen vollständigen Verlauf. Zurückgesetzte oder bearbeitete Ergebnisse können Vergleiche beeinflussen.</p>
</details>

<details open><summary><strong>📅 Freischaltdaten und externe Trophäenleitfäden</strong></summary>

#### Trophäensammlung und Freischaltstatus

<p>Rechts in der Benachrichtigung siehst du die aktuelle Overlay-Taste. Öffne damit das Overlay und wähle „Trophäen“, um die Auszeichnung zu prüfen.</p>

<p><strong>Sammlung.</strong> Öffne „Trophäen“ im aktiven Profil. Filtere nach Status und Rang. Wenn ein Eintrag zu fehlen scheint, prüfe zuerst die Filter und das Profil.</p>

<p><strong>Lokale Einträge.</strong> Freischaltstatus und Zeitstempel gelten für das aktive Profil. Cheats können die Liste verändern. Lokale Trophäen belegen keinen unveränderten Spieldurchlauf und werden nicht mit einem offiziellen Konto synchronisiert.</p>

<p>Klappe im Profil „Trophäen“ auf und wähle unter den Rängen „Alle Trophäen“ aus. Die orange Zahl rechts zeigt das Ziel. Sobald du es erreichst, wird auch die Zahl links orange.</p>

#### Datumsangaben bei Trophäen und Spielzeit verstehen

<p><strong>Zeitpunkt der Freischaltung.</strong> Datum und Uhrzeit richten sich nach deiner <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Zeitzone und der im Launcher gewählten Sprache. Wechselst du die Zeitzone, kann für eine um Mitternacht herum freigeschaltete Trophäe ein anderes Datum erscheinen.</p>

<p><strong>Fehlende Datumsangaben.</strong> Fehlt der Zeitstempel oder ist er ungültig, bleibt das Datumsfeld leer. Der Launcher trägt weder das heutige Datum noch das Importdatum des Profils noch das Veröffentlichungsdatum eines Leitfadens ein. Eine Trophäe kann auch ohne genaues Datum als freigeschaltet gelten.</p>

<p><strong>Dauer.</strong> Unter einer Minute zeigt der Zähler Sekunden an, danach Minuten und Sekunden. Ab einer Stunde zeigt er Stunden und volle Minuten an. Ein Strich steht für einen fehlenden oder ungültigen Wert. Der Zeitraum zwischen erstem und letztem Start umfasst auch Pausen und entspricht nicht der Spielzeit.</p>

<p><strong>Leitfaden verwenden.</strong> Vergleiche den Namen der Trophäe und die Voraussetzung für ihre Freischaltung mit dem Eintrag im Launcher. Suche bei Konsolenleitfäden die jeweilige Aktion unter „Steuerung“ und sieh dort nach, welche Taste ihr zugewiesen ist. Ein defekter Link ändert den lokalen Trophäenstatus nicht.</p>

#### Trophäenlinks und Leitfäden von Drittanbietern

<p><strong>Trophäenleitfäden.</strong> Bei russischer Benutzeroberfläche öffnen die Links im Launcher <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. In den übrigen sieben Sprachen öffnen sie den englischen Leitfaden auf <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Öffnet sich der Leitfaden am Seitenanfang, suche nach dem englischen Namen der Trophäe. Das Overlay im Spiel verlinkt in allen Sprachen auf <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege.</p>

<p><strong>Bedingungen für die Verlinkung.</strong> Diese Links dienen der Information. Der <a href="https://github.com/VasyanVC">Autor von <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> hat keine Werbevereinbarungen mit diesen Websites, erhält keine Vermittlungsprovisionen und vertritt deren Betreiber nicht.</p>

<p><strong>Was der Link beinhaltet.</strong> Der Launcher öffnet die Adresse nur auf deinen Wunsch im Standardbrowser. Der Link kann eine bestimmte Trophäe bezeichnen. Er enthält weder deinen Spitznamen noch Freischaltstatus, Zeitstempel, Spielstände oder Spielerstatistiken. Lokale Trophäen kannst du ohne Besuch einer externen Website ansehen.</p>

<p><strong>Richtlinien externer Websites.</strong> Wenn du den Link öffnest, verbindet sich dein Browser mit der gewählten Website. Deren Betreiber legt die Nutzungsbedingungen, die Verarbeitung von Anfragen und die Cookie-Richtlinien fest. Die Rechte an den Inhalten verbleiben bei den Autoren der Leitfäden und anderen Rechteinhabern. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified hat keinen Einfluss auf Veröffentlichungen, Werbung, Verfügbarkeit oder die Richtigkeit der Tipps.</p>
</details>

<details open><summary><strong>🎯 Training, Spielfortschritt und geplante Mods</strong></summary>

#### Cheats, Training und Änderungen am Spielfortschritt

<p><strong>Gameplay.</strong> Aktiviere in Version 1.02 unter „Cheats“ einen Kampfmodifikator und wähle „Spielen“, um das Training mit einem temporären Spielstand und separaten Trophäen zu starten. Der Fortschritt dieser Sitzung wird nicht in deinen Hauptspielstand übernommen. Das Überspringen von Zwischensequenzen allein startet keine Trainingssitzung.</p>

<p><strong>Ergebnisse.</strong> Stufe, freigeschaltete Missionen, Sterne, Punktzahlen, Zeiten und Trophäen werden im ausgewählten Profil gespeichert. Prüfe vor dem Bestätigen, welches Profil aktiv ist. Verwende für Experimente ein eigenes Profil.</p>

<p><strong>Zurücksetzen eines Ergebnisses.</strong> Wenn vor der Aktivierung frühere Werte gespeichert wurden, werden sie beim Zurücksetzen wiederhergestellt. Ohne Snapshot kann das ausgewählte Ergebnis auf den Standardwert zurückfallen. Das Wiederherstellen eines Snapshots kann ein neueres Ergebnis ersetzen. Exportiere zuerst eine Sicherung.</p>

<p><strong>Training.</strong> Mit „Training immer anbieten“ erhältst du jedes Mal ein Trainingsangebot, wenn du das entsprechende Menü öffnest. Deaktiviere die Option, um das ursprüngliche Verhalten wiederherzustellen. Du kannst das Training wiederholen, ohne dein Profil zurückzusetzen.</p>

#### Wie lokale Modifikatoren angewendet werden

<p><strong>Kein Rückstoß, keine Streuung.</strong> Beim Offline-Training kannst du im Overlay Rückstoß und Streuung für das Schießen aus der Hüfte und das Zielen über die Visierung ein- oder ausschalten.</p>

<p><strong>Operationen.</strong> „Unverwundbare Verbündete“ soll Verbündete vor gewöhnlichem Schaden schützen. Ob das im Kampf funktioniert, muss noch geprüft werden. Durch vorgegebene Ereignisse können Figuren trotzdem aus dem Spiel ausscheiden. Mit „Videos überspringen“ kannst du alle zehn Videos im Modus „Operationen“ überspringen. In der Spielengine erzeugte Szenen und Missionsergebnisse werden weiterhin angezeigt.</p>

<p><strong>Schalter.</strong> Der Launcher speichert die Werte der Spielmodifikatoren in den Profileinstellungen. Beim Start wendet die Laufzeitumgebung diese Einstellungen auf das Spiel an. Die Wirkung kann vom Modus und davon abhängen, ob die jeweilige Spielmechanik in der Szene zum Einsatz kommt.</p>

<p><strong>Zurück zum normalen Spiel.</strong> Beende das Training und schalte alle Kampfmodifikatoren einschließlich „Unverwundbare Verbündete“ aus, bevor du erneut „Spielen“ wählst. Direkte Änderungen an Profileinträgen bleiben bestehen. Prüfe die Ergebnisse und stelle bei Bedarf einzelne Einträge wieder her oder verwende einen früheren Export. Die Profilfunktionen sind nicht dafür vorgesehen, Einträge bei offiziellen Onlinediensten zu ändern.</p>

#### Modifikationen und Optimierungen

<p><strong>Derzeit verfügbar.</strong> Grafikeinstellungen, HUD-Editor und integrierte Spielmodifikatoren funktionieren unabhängig vom geplanten Menü „Modifikationen“. Wähle ein Profil und öffne die entsprechenden Einstellungen. Über dieses Menü lassen sich noch keine Erweiterungen Dritter installieren.</p>

<p><strong>Auswirkungen der Einstellungen.</strong> Die Profileinstellungen legen fest, wie die Laufzeitumgebung Bilder verarbeitet und das HUD positioniert. Bei der Shader-Vorbereitung entsteht ein lokaler Cache. Für Änderungen an Gammawert, HUD-Skalierung oder Kantenglättung muss der Launcher deine Spieldateien nicht überschreiben.</p>

<p><strong>Geplante Mods des Autors.</strong> Meine Mods sollen kostenlos und ohne verpflichtenden Beitrag erhältlich sein. Ich plane, Erweiterungen getrennt zu speichern und Änderungen beim Start anzuwenden. Die bereitgestellten Originaldateien bleiben dabei erhalten. Vor der Veröffentlichung dokumentiere ich Paketformate, Aktivierung und kompatible Versionen.</p>

<p>Im Gespräch sind unter anderem Mods mit neuen Kampagnenmodi und verbesserten Zwischensequenzen. Die endgültige Auswahl ist noch offen. Wir planen, die Mods parallel zu den Portierungen auf <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux und <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android zu entwickeln. <a href="ROADMAP.md#reihenfolge-der-plattformen">Entwicklungsphasen</a></p>

<p><strong>Kampagne.</strong> Eine Idee ist, Missionen gegen die Uhr oder mit einer eingeschränkten Waffenauswahl zu wiederholen. Vor der Wahl eines Modus müssen wir Missionsziele, Kontrollpunkte und das Speichern der Ergebnisse im jeweiligen Profil prüfen.</p>

<p><strong>Zwischensequenzen.</strong> Bei Videos in höherer Qualität sollen Sprache und Untertitel synchron bleiben. Spieler sollen Szenen weiterhin überspringen und zu den Originalvideos zurückkehren können. Beide Ideen stehen noch zur Diskussion.</p>

<p><strong>Kompatibilität und Spielfortschritt.</strong> Leistungsgewinne hängen von Szene, Hardware und Treiber ab. Sichere dein Profil, bevor du experimentierst. Wenn du eine Option deaktivierst, bleiben aufgezeichnete Ergebnisse, Änderungen an Spielständen und bereits freigeschaltete Trophäen erhalten.</p>

<p>Die Beteiligung an Entwicklung und Tests ist freiwillig. Für meine Erweiterungen plane ich weder Verkauf noch kostenpflichtige Aktivierung, Abonnements oder Vorteile für Spender. Wer eine Erweiterung von Dritten im Namen des Projekts veröffentlichen möchte, braucht dafür die gesonderte Zustimmung des Projektautors.</p>
</details>

---

<sub>[↑ Zurück zu den Spielereinstellungen](README.md#spielereinstellungen) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
