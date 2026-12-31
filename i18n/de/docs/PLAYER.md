# Spielhandbuch

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/PLAYER.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/PLAYER.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/PLAYER.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/PLAYER.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/PLAYER.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/PLAYER.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/PLAYER.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#spielereinstellungen">🎛️ Spielereinstellungen</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 🎮 **<a href="../../../docs/guide/de.md#04-spieleinstellungen-auf-dem-pc">04 Spieleinstellungen auf dem PC</a>** — <a href="../../../docs/guide/de.md#spieleinstellungen-auf-dem-pc">Spieleinstellungen auf dem PC</a> · <a href="../../../docs/guide/de.md#tastatur-maus-und-tastenhinweise">Tastatur, Maus und Tastenhinweise</a> · <a href="../../../docs/guide/de.md#controller-sticks-bewegungssensoren-und-vibration">Controller, Sticks, Bewegungssensoren und Vibration</a> · <a href="../../../docs/guide/de.md#hud-editor-favoriten-und-voreinstellungen">HUD-Editor, Favoriten und Voreinstellungen</a>
- 🎛️ **<a href="../../../docs/guide/de.md#05-overlay-und-einstellungen-im-spiel">05 Overlay und Einstellungen im Spiel</a>** — <a href="../../../docs/guide/de.md#overlay-öffnen-und-skalieren">Overlay öffnen und skalieren</a>

</details>

<sub>Diese Einstellungen gelten für die <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. [Plattformverfügbarkeit prüfen](Installation.md#plattformen) oder [eine Einstellung nach Schlüsselwort finden](Settings.csv).</sub>

[Overlay](#overlay-im-spiel) · [Grafik](#grafik-und-leistung) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#hud-editor) · [Ton](#ton-und-synchronisation) · [Menümusik](#menümusik) · [Steuerung](#steuerung) · [Profile und Trophäen](Profiles.md)

| Ziel | Anlaufstelle |
| --- | --- |
| 🎛️ Starteinstellungen | Das Spiel startet im Vollbildmodus mit VSync, einem Limit von 60 FPS, einem Sichtfeld von 90° und zweifacher Renderauflösung. Alle vier Lautstärkeregler stehen auf 100 %. Das Eingabegerät wird automatisch ausgewählt. Die Untertitel im HUD sind auf 65 % skaliert.<br>[Erster Start und Anpassung](Installation.md#erster-start-und-anpassung) |
| 🎛️ Overlay-Taste ändern | **Steuerung → Overlay-Taste → Öffnen / schließen** · [Tastenbelegung prüfen](#wenn-das-tastenkürzel-nicht-mehr-funktioniert) |
| 📈 Bildzeiten anzeigen | **Grafik → Leistungsanzeige** im Launcher oder Anzeige → Überwachung im Overlay · Wähle „Bildabstände“. |
| 🖥️ Zwei Bildvoreinstellungen vergleichen | **Grafik** · Wähle eine Szene und verschiebe die Trennlinie. Vergrößere das Bild, um auf beiden Seiten dasselbe Detail zu prüfen. |
| 🧩 Ein HUD-Element verschieben | [HUD-Editor](#hud-editor) · Wähle Modus und Szene, bevor du das Layout änderst. |
| ⌨️ Im Hauptmenü navigieren | Wähle mit den Pfeiltasten nach oben oder nach unten einen Menüpunkt aus. Wenn du den Mauszeiger über dein Profil bewegst, öffnet sich das Kontomenü. Die Bestätigungstaste des Controllers öffnet weiterhin den ausgewählten Menüpunkt. Zum Navigieren im Kontomenü verschiebe den Fokus dorthin. |
| 🌐 Sprache des Launchers ändern | Öffne auf dem Startbildschirm das Profilmenü. Wähle eine Sprache oder lass dir mit dem Pfeil alle acht anzeigen. Die Auswahl gilt für das aktive Profil. [Ändere die Spielsprache separat](Editions.md#welche-spracheinstellung-soll-ich-ändern). |

## Im Launcher-Leitfaden suchen

Öffne auf dem Startbildschirm „Informationen“. Der Leitfaden enthält 88 Hilfethemen und 25 Komponentenhinweise. [Die Reihenfolge entspricht der im Launcher](Information.md). Du kannst die Inhalte offline durchsuchen. Zum Öffnen externer Links ist eine Internetverbindung erforderlich.

🔎 [Anzeige](#anzeige-bildrate-und-sichtfeld) · [Ton](#audio-samples-und-synchronisation) · [Eingabe](#steuerung) · [Spielen gesperrt?](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt)

| Ziel | Im Suchfeld |
| --- | --- |
| Einstellung suchen | Gib einige Wörter aus der Überschrift oder Beschreibung ein. Jeder Treffer enthält alle Wörter in beliebiger Reihenfolge. Probiere in der englischen Oberfläche `audio delay` aus. |
| Mehrere Treffer durchgehen | Drücke <kbd>Enter</kbd> für den nächsten Treffer oder <kbd>Shift</kbd> + <kbd>Enter</kbd> für den vorherigen. Du kannst auch die Pfeile auf dem Bildschirm verwenden. Am Listenende geht es beim ersten Treffer weiter und umgekehrt. |
| Zu den zuvor geöffneten Themen zurückkehren | Leere das Suchfeld oder wähle „Inhalt“. Der Leitfaden öffnet wieder die Abschnitte, die vor der Suche geöffnet waren. |

Die Suche verwendet die gewählte Launcher-Sprache. [Lizenztexte](Notices.md) bleiben in ihrer Originalsprache. Findest du mit einem übersetzten Begriff keinen Treffer in einem Hinweis, suche nach dem Komponentennamen, etwa `zlib`.

## Spieleinstellungen

### Overlay im Spiel

**Das Overlay hält das Spiel nicht an.** Pausiere bei Bedarf zuerst. Ziehe am rechten Rand, um die Breite des Bedienfelds zwischen 70% und 140% einzustellen. Ein Doppelklick auf den Rand stellt 100% wieder her. Die Skalierung des HUD bleibt davon unabhängig.

**Steuerung → Overlay-Taste → Öffnen / schließen**

Wähle zum Öffnen und Schließen des Overlays eine Taste auf der Tastatur oder dem Controller. Für jedes Profil werden die Tastaturbelegung, die Standardbelegung des Controllers und die benutzerdefinierte Controller-Belegung getrennt gespeichert.

Mit Maustasten, Mausrad oder Stickachsen lässt sich das Overlay nicht ein- und ausblenden. Änderungen im Overlay werden sofort im aktiven Profil gespeichert. Wähle im Launcher „Speichern“, um normale Einstellungen zu behalten, oder „Abbrechen“, um ausstehende Änderungen zu verwerfen.

| Einstellungen im Overlay | Spiel 1.00 | Spiel 1.02 |
| --- | :---: | :---: |
| Bild- und Tonausgabe, Farbe, Gesamtlautstärke und Tonversatz | ✓ | ✓ |
| Sichtfeld und Lautstärke der einzelnen Audiokanäle | — | ✓ |

Wähle die GPU für die Bildberechnung vor dem Spielstart im Launcher aus.

| Ansicht der Leistungsanzeige | Einsatzbereich |
| --- | --- |
| FPS | Während des Spiels einen kleinen Zähler einblenden. |
| Kompakt | Gleichmäßigkeit der Bildausgabe prüfen, ohne große Teile des HUD zu verdecken. |
| Bildabstände | Bei ungleichmäßigen Bewegungen nach Spitzen in den Bildzeiten suchen. |
| System | Ressourcennutzung beim Ändern der Grafikeinstellungen vergleichen. |
| Detailliert | Zeitmessungen und Leistung in einer wiederholbaren Szene gemeinsam untersuchen. |

Wähle „Aus“, um die Leistungsanzeige auszublenden. Position und Skalierung werden im Profil gespeichert.

### Grafik und Leistung

| Geänderte Einstellung | Unverändert lassen | Darauf achten |
| --- | --- | --- |
| 🖥️ Fenstergröße | Renderskalierung | Abgeschnittene Menüs oder ein HUD, dessen Abstand zu den Rändern sich ändert |
| 🔍 Renderauflösung | Fenstergröße und Kameraposition | Detailgrad der 3D-Szene und Änderungen der Bildzeit |
| 🎛️ Breite des Overlays | Fenstergröße und Renderskalierung | Zeilenumbrüche im Overlay |

Gib bei einer [Grafikmeldung](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) die Ausgabegröße in Pixeln und die Renderskalierung an. Aus den Abmessungen eines Screenshots allein lässt sich die interne Renderauflösung nicht ermitteln.

[Unscharfes Bild oder abgeschnittenes HUD prüfen](../SUPPORT.md#bilddarstellung-prüfen) · [Zwei Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen)

Passe die [Farbvoreinstellungen](#farbvoreinstellungen) unter „Anzeige“ an. Unter „Grafik“ kannst du die Renderqualität vergleichen und die Bildzeiten überwachen.

Stelle die Größe der Leistungsanzeige auf 75–150 % ein. Sie ist unabhängig von der Breite des Overlays. Lege zum Vergleich der Bildzeiten nach der Shader-Vorbereitung dieselbe Strecke zweimal mit demselben Energiemodus und derselben VSync-Einstellung zurück. Senke die Renderauflösung um eine Stufe und wiederhole den Test, bevor du die Kantenglättung änderst.

Nimm eine Szene als Referenz. Stelle zuerst die Zielbildrate und den Fenstermodus ein. Ändere Auflösung, Filterung und Kantenglättung einzeln. Bei 30 FPS stehen pro Bild etwa 33,3 ms zur Verfügung, bei 60 FPS etwa 16,7 ms. Im Launcher helfen Beispielwerte beim Positionieren der Leistungsanzeige. Miss die tatsächliche Leistung in einer Mission.

Unter „**Grafik**“ findest du fünf Qualitätsvoreinstellungen und die Option „Benutzerdefiniert“. Rahmen und Überschrift kennzeichnen die aktive Voreinstellung. Wähle über dem Bild eine Szene und zwei Optionen. Ziehe bei 2× oder 4× Vergrößerung die Trennlinie über dasselbe Detail. Die Vorschau lässt die aktiven Einstellungen unverändert. Speichere die Einstellungen, die du im Spiel nutzen möchtest.

| Einstellung | Worauf zu achten ist |
| --- | --- |
| Rendergerät | Die Einstellung „Automatisch“ bevorzugt die leistungsstärkere GPU. Du kannst auch die integrierte oder die dedizierte GPU auswählen. Falls <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader verfügbar ist, kannst du damit die CPU-Darstellung zu Diagnosezwecken testen. Den Monitor wählst du unter „Anzeige“ aus. |
| Schatten | „**Minimum**“ und „Niedrig“ verwenden Schattenkarten mit 1024 × 1024 Pixeln. „Niedrig“ glättet die Ränder. „Mittel“ verwendet 2048 × 2048, „Maximum“ 3072 × 3072 Pixel. |
| Texturen und Modelle | Version 1.02 bietet für jede dieser Optionen fünf Detailstufen. In Version 1.00 sind diese Einstellungen nicht verfügbar. |
| Anisotrope Filterung | Vergleiche entfernte Bodenflächen aus demselben Kamerawinkel. Die Filterung reicht bis 16× und lässt sich unabhängig von <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR einstellen. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Vergleiche bei deaktiviertem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA-Stufen 1–4 an feinen Kanten. Verringere die <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS-Nachschärfung, falls helle Säume erscheinen. Der Wert null deaktiviert die Nachschärfung. |

**Ein praktischer Vergleich.** Wähle eine gespeicherte Szene mit dunklen Ecken und hellem Himmel. Verschiebe beim Einstellen von Gamma, Schatten und hellen Bereichen die Trennlinie. Prüfe dann feine Kanten mit <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA und schärfe nur bei Bedarf nach. Prüfe Bewegungen in einer Mission mit VSync und der Bildzeitanzeige. Die Vorschau hilft bei der Farb- und Bildgestaltung, die Anzeige im Spiel liefert die tatsächlichen Zeitmessungen.

### Farbvoreinstellungen

Nutze unter „Anzeige“ die Option „Original“ als Referenz. Jedes Profil kann bis zu fünf benannte Voreinstellungen speichern. Die Namen bleiben beim Wechsel der Launcher-Sprache unverändert. Ein Name darf in UTF-8 bis zu 64 Byte belegen. Buchstaben mit Akzenten und einige andere Zeichen benötigen mehr als ein Byte.

| Ziel | Auswahl |
| --- | --- |
| Eine neue Voreinstellung oder eine Änderung an einer vorhandenen behalten | „**Speichern**“ in der Symbolleiste oder im [Dialog beim Verlassen](#speichern-abbrechen-und-zurücksetzen). |
| Eine Umbenennung rückgängig machen und die vorherige Farbtonänderung behalten | Einmal „**Rückgängig**“ wählen. Ein zweites Mal macht auch die Farbtonänderung rückgängig. |
| Den Bereich verlassen, ohne die neue Voreinstellung zu behalten | „**Abbrechen**“ im Dialog beim Verlassen. Ein Platz, den nur die verworfene Voreinstellung belegt hat, wird wieder frei. |
| Anzeigeeinstellungen auf Standardwerte zurücksetzen | „**Zurücksetzen**“ in der Symbolleiste. Bereits gespeicherte Voreinstellungen bleiben verfügbar. |

Kann der Launcher eine Änderung nicht rückgängig machen, prüfe das aktive Profil und öffne „Anzeige“ erneut, bevor du weiterarbeitest. Vergleiche den gespeicherten Namen und die Farben mit den erwarteten Werten. Möglicherweise wurde dieselbe Voreinstellung inzwischen erneut geändert.

### AMD FSR

**Grafik → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** ist standardmäßig deaktiviert. Beim Aktivieren wird „Native AA“ ausgewählt. Wähle [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) oder [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Beide Versionen rekonstruieren das Bild mithilfe früherer Bilder. Dieser Build erzeugt keine Zwischenbilder.

| Modus | Ungefährer Anteil der vor der Rekonstruktion gerenderten Szenenpixel |
| --- | ---: |
| Native AA | 100% |
| Qualität | 44% |
| Ausgewogen | 35% |
| Leistung | 25% |

Die Ausgabegröße bleibt gleich. Die Prozentangaben beziehen sich auf die Pixelzahl. Die Bildzeiten hängen von Szene, CPU und GPU ab. Ziehen bewegte Objekte Schlieren hinter sich her, probiere „Qualität“ oder „Native AA“ aus oder schalte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR aus.

- Schalte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR aus, um <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS separat einzustellen. Die anisotrope Filterung bleibt in beiden Fällen verfügbar. Beim Wechsel der Grafikvoreinstellung bleiben deine <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Einstellungen erhalten.
- Wenn der Launcher dich auffordert, eine <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Version auszuwählen, wähle auch bei deaktiviertem Effekt eine aus. Speichere die Einstellungen und prüfe dann, ob die Shader bereit sind.
- Prüfe nach einem Wechsel des Monitors oder Grafikgeräts, ob die Shader bereit sind. Wiederhole die Vorbereitung nur auf Aufforderung. Wenn du nur den Audioausgang wechselst, musst du die Shader nicht erneut vorbereiten.

[Grafikproblem prüfen](../SUPPORT.md#bilddarstellung-prüfen) · [Rechtliche Hinweise zu den Komponenten](Notices.md#benutzeroberfläche-audio-eingabe-und-rendering)

### HUD-Editor

Wähle „Operationen“, „Zeitprüfungen“ oder „Feinde“ und anschließend eine Szene. Ziehe ein Element in der Vorschau an die gewünschte Stelle und richte es am Raster aus. Vergleiche beide Layouts, bevor du eine Vorlage speicherst. Änderungen an der Vorschau schalten keine Mission frei.

Mit dem Stern fügst du ein Element zu den Favoriten hinzu, mit dem Auge steuerst du seine Sichtbarkeit. Auch ein aktivierter Hinweis erscheint erst beim passenden Ereignis im Spiel. Plane für den Sprach- oder Gerätewechsel genug Platz für längere Beschriftungen und Eingabesymbole ein. Der Launcher übersetzt die Namen der mitgelieferten Vorlagen. Die Namen deiner eigenen HUD-Vorlagen bleiben unverändert.

### Ton und Synchronisation

Mit der Gesamtlautstärke regelst du den gesamten Ton. Dialoge, Effekte und Musik lassen sich einzeln anpassen. Bei neuen Profilen ist die Gesamtlautstärke auf 100 % eingestellt. Bei vorhandenen Profilen behält der Launcher den gespeicherten Wert bei. Klingt nur eine Szene anders, prüfe, ob es sich um ein Video mit fertig abgemischter Tonspur handelt.

Bei russischer Benutzeroberfläche spielt der Launcher eine russische Sprachprobe ab, in den anderen sieben Sprachen eine englische. Im Spiel hörst du die Dialoge, die für deine Edition und die gewählte Spielsprache verfügbar sind.

#### Menümusik

Auf dem Startbildschirm gibt es einen eigenen Player für „Black Standard“ von <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Seine Lautstärke ist unabhängig von der Musiklautstärke im Spiel. Verschwindet der Player, kehre zum Startbildschirm zurück, schließe das Profilmenü und vergrößere das Fenster. Die Wiedergabe kann auch bei ausgeblendeten Bedienelementen weiterlaufen.

| Bedienelement | Aktion |
| --- | --- |
| Schallplatte | Pausiere die Wiedergabe oder setze sie fort. Schlägt das Laden fehl, wähle die Schallplatte erneut aus, um es ab der letzten Position noch einmal zu versuchen. |
| Wellenform | Klicke auf die Wellenform oder ziehe den Abspielkopf an die gewünschte Stelle. Ziehe auf einem Touchscreen mit einem Finger und hebe ihn zum Abschluss ab. Eine zweite Berührung sollte die Vorschauposition nicht verändern. |
| Tastatur oder Controller | Ist die Schallplatte ausgewählt, drücke <kbd>Tab</kbd>, um zur Wellenform zu wechseln. Mit ← oder → springst du jeweils eine Sekunde zurück oder vor. Wähle mit dem Controller die Wellenform aus und drücke „Bestätigen“. Spule mit dem Steuerkreuz nach links oder rechts und drücke zum Abschluss „Bestätigen“ oder „Zurück“. |
| Lautsprecher | Schalte den Ton aus oder wieder ein. Das Stück läuft auch bei ausgeschaltetem Ton weiter. |
| Lautstärke | Ziehe den Regler oder bewege das Mausrad, während der Zeiger über dem Regler steht. |

Die Menümusik wird ausgeblendet, wenn du „Ton“ öffnest, den Launcher minimierst oder das Spiel startest. Hörst du im Launcher nichts, in einer Mission aber schon, prüfe zuerst den Player und den <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Lautstärkemixer. Bei Problemen mit Dialogen oder Videos siehe „[Ton und Videos](../SUPPORT.md#ton-und-videos)“.

#### Tonversatz

Bei einem gleichbleibenden Versatz zwischen Bild und Ton wähle „Ton → Tonversatz“. Im Launcher kannst du −100 bis +100 ms in Schritten von 1 ms einstellen. Bei 0 ms passt das Spiel die Synchronisation weiterhin automatisch an.

| Was dir auffällt | Das kannst du versuchen |
| --- | --- |
| Du hörst den Ton vor der zugehörigen Bewegung | Erhöhe den Wert, um den Ton zu verzögern. |
| Du siehst die Bewegung, bevor du den Ton hörst | Senke den Wert, um die zusätzliche Verzögerung zu verringern. |
| Der Versatz nimmt zu oder der Ton setzt aus | Lass den Wert unverändert und [prüfe, ob Bild und Ton auseinanderlaufen oder der Ton aussetzt](../SUPPORT.md#ton-und-videos). |

Notiere den ursprünglichen Wert. Ändere ihn geringfügig, wähle im Launcher „Speichern“ und wiederhole dieselbe Stelle mit demselben Ausgabegerät. Hilft die Änderung nicht, stelle den ursprünglichen Wert wieder ein. Prüfe die Synchronisation nach einem Wechsel zwischen Lautsprechern und Kopfhörern erneut.

[Ton und Synchronisation prüfen](../SUPPORT.md#ton-und-videos) · [Wiedergabeproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Steuerung

[Erkennung, Belegung und Tastenhinweise prüfen](../SUPPORT.md#eingaben-prüfen) · [Doppelte Eingaben oder wechselnde Tastenhinweise](../SUPPORT.md#doppelte-eingaben-und-wechselnde-tastenhinweise) · [Was getestet wurde](#steuerung-in-version-001)

| Eingabe | Verhalten |
| --- | --- |
| Tastatur und Maus | Belege Tasten, Maustasten oder das Mausrad mit Aktionen. Beide Scrollrichtungen verwenden dieselbe Belegung. Ein Klick mit der mittleren Maustaste zählt separat. |
| Controller | Wähle die Symbole für <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box oder <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Prüfe vor dem Anpassen der Sticks oder der Vibration, welches Gerät erkannt wurde. |
| Auto | Die Tastenhinweise richten sich nach dem aktiven Eingabegerät. Bewegungen über Tastatur und Controller werden nicht addiert. |

Die Layoutnamen beziehen sich auf die Tastenhinweise. Sie erweitern das Gerät nicht um Sensoren oder Vibration. Halte beim Hinweis zum Überspringen die Taste gedrückt, bis der Ring gefüllt ist. Lässt du früher los, bricht der Countdown ab.

## Steuerung in Version 0.0.1

| Eingabe | Beobachtetes Verhalten |
| --- | --- |
| Tastatur und Maus | In der Testsitzung mit Operation 1 verwendet |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Bei einem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Test erkannt. [Eingabeproblem prüfen](../SUPPORT.md#controller-überprüfen) |

> ✅ **Vom Entwickler bestätigt** · Auf den vom Entwickler getesteten Controllern funktionierte die Vibration. Je nach Hersteller, Modell, Hardwareversion, Treiber und Verbindungsart kann die Vibration unterschiedlich ausfallen.

<details><summary>Welche <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense-Funktionen wurden getestet?</summary>

Bei einem Test im Fenstermodus am 12. Dezember 2026 meldete <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL für einen angeschlossenen <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense-Controller Unterstützung für Touchpad, Gyroskop und Vibration. Im Controller-Modus lief das Spiel mit skriptgesteuerten Ereignissen.

| Signal | Nachweise | In diesem Durchlauf noch ungeprüft |
| --- | --- | --- |
| Verbindung | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows meldete einen <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | Aus dem Namen allein geht nicht hervor, ob die Verbindung über USB oder <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth erfolgte |
| Vibration | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL akzeptierte zehn Ausgabebefehle | Ob, wie stark und wann die Vibration spürbar war |
| Sensoren | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL meldete ein Gyroskop und ein Touchpad | Genauigkeit der Bewegungserfassung und Touchgesten im Spiel |

Gib bei einer Rückmeldung an, welche Verbindung du verwendet und welche Reaktion du beobachtet hast. [Prüfe vorhandene Meldungen](../SUPPORT.md#controller-überprüfen).

</details>

Diese Angaben zur Steuerung beziehen sich auf die Version und können sich ändern. Der Controller-Test belegt keinen identischen Funktionsumfang.

## Profile und Ton

Für die Tests wurde ein separates lokales Profil verwendet. Sichtfeld, Lautstärke und Anzeigeeinstellungen wurden im Spiel geändert und im Launcher überprüft. Anschließend wurden neue Werte im Launcher eingestellt und nach einem Neustart kontrolliert. Anhand von Tonaufnahmen wurden Menümusik, Effekte und Dialoge getrennt geprüft.

## Wenn das Tastenkürzel nicht mehr funktioniert

1. Prüfe im Launcher den Avatar und den Namen des aktiven Profils.
2. Wähle unter „Steuerung“ die Taste auf der Tastatur oder dem Controller, mit der du das Overlay öffnest und schließt.
3. Starte das Spiel und prüfe den Hinweis. Er verschwindet von selbst. Ein eingeblendeter FPS-Zähler kann danach sichtbar bleiben.
4. Stimmt der Tastenhinweis nicht, vergleiche das gewählte Tastenlayout mit dem erkannten Gerät. Das Layout bestimmt die Symbole, die Belegung die tatsächliche Eingabe.

## Launcher-Referenz

<details open><summary><strong>🎛️ Overlay in einer Mission verwenden</strong></summary>

#### Overlay öffnen und skalieren

<p>Achte beim Spielstart auf den Overlay-Hinweis. Er zeigt die zugewiesene Taste für das aktuelle Eingabegerät. Drücke sie einmal, um das Overlay zu öffnen, und erneut, um es zu schließen. Die fünf Tabs heißen „Trophäen“, „Anzeige“, „Audio“, „Steuerung“ und „Cheats“.</p>

<p>Bei geöffnetem Overlay läuft das Spiel weiter. Pausiere es bei Bedarf vorher. In der Kopfzeile siehst du deinen Avatar, deinen Spitznamen, die Sprache und das aktive Eingabegerät.</p>

<p>Ziehe am rechten Rand, um die Größe des Overlays zwischen 70 und 140 % einzustellen. Ein Doppelklick auf den Rand stellt 100 % wieder her. Die Größe des HUD bleibt unverändert.</p>

<p>Mit „Fenstermodus“ und „Vollbild“ wechselst du den Anzeigemodus. „Spiel beenden“ erfordert eine Bestätigung. Nicht gespeicherter Fortschritt kann verloren gehen. Scrolle mit dem Mausrad über dem Inhalt eines Tabs. Klicke auf eine Überschrift mit Pfeil, um den Abschnitt ein- oder auszuklappen. Probiere das unter „Anzeige → Überwachung“ aus.</p>

#### Anzeige, Ton und Leistungsanzeige im Spiel

<p>Änderungen im Overlay gelten sofort und werden im aktiven Profil gespeichert. Öffne dieses Profil nach dem Beenden im Launcher. Du musst die Änderungen nicht gesondert speichern.</p>

<p>Unter „Anzeige“ findest du im Overlay die Kalibrierung und den Abschnitt „Überwachung“. In Version 1.02 kannst du hier auch das Sichtfeld einstellen. Im Launcher findest du die Leistungsanzeige unter „Grafik“. Wähle die GPU zum Rendern vor dem Spielstart im Launcher aus.</p>

<p>Unter „Audio“ stellst du im Overlay die Ausgabe, die Gesamtlautstärke und den Tonversatz ein. Ab Version 1.02 kannst du auch die Lautstärke der einzelnen Kanäle regeln. Öffne im Launcher „Ton“ und wähle das Lautsprechersymbol, um einen Kanal zu testen. „Zurücksetzen“ wirkt sich nur auf diese Einstellung aus. Die Gesamtlautstärke beträgt standardmäßig 100 %. Ist die Sprache schwer zu verstehen, stelle zuerst Musik oder Effekte leiser.</p>

<p><strong>Hast du während des Spiels einen Monitor oder Kopfhörer angeschlossen?</strong> Öffne „Anzeige“ oder „Audio“ und wähle die kreisförmigen Pfeile neben der Geräteliste. Bewege den Zeiger über eine Zeile, um den vollständigen Namen zu sehen, und wähle das Gerät aus. Die Auswahl wird in dem Profil gespeichert, mit dem du das Spiel gestartet hast.</p>

#### Änderungen im Spiel prüfen

<p>Wähle eine ruhige Szene. Das Overlay pausiert das Spiel nicht. Ändere einen Wert, schließe das Overlay mit der zugewiesenen Taste und vergleiche dieselbe Szene.</p>

<p>Wähle für den Tontest eine Szene mit Dialog und Musik. Prüfe zuerst die Gesamtlautstärke und passe dann die Kanäle einzeln an. Vergleiche bei unverändertem Sichtfeld die Bilddetails in den Schatten und hellen Bereichen.</p>

<p>Öffne im Launcher dasselbe Profil. Weichen die Werte ab, prüfe, ob du die Änderungen im Launcher-Menü gespeichert oder frühere Einstellungen aus einem Archiv wiederhergestellt hast.</p>

#### Speichern, Abbrechen und Zurücksetzen

<p>Mit „Rückgängig“ in der Symbolleiste des Launchers nimmst du die letzte Änderung zurück. „Zurücksetzen“ stellt die Standardwerte des Abschnitts wieder her. Einzelne Werte kannst du über das Symbol daneben zurücksetzen, sofern es vorhanden ist.</p>

<p>Für den Dialog „Änderungen speichern?“ gibt es kein Zeitlimit. Mit „Speichern“ behältst du die Änderungen bei. Mit „Abbrechen“ stellst du die vorherigen Einstellungen wieder her und verlässt die Seite. Drücke <kbd>Esc</kbd> oder wähle auf dem Controller „Zurück“, um auf der Seite zu bleiben. Hast du gerade eine Zahl eingegeben, kehrt der Fokus in das Feld zurück und du kannst die Eingabe fortsetzen.</p>

<p>Unterscheide unter „Cheats“ zwischen Schaltern für einzelne Effekte und Änderungen am Spielfortschritt. Prüfe vor dem Ändern eines Eintrags das aktive Profil und warte, bis die Schaltfläche zum Bestätigen verfügbar ist. Exportiere dein Profil, bevor du experimentierst.</p>
</details>

<details open><summary><strong>🖥️ Anzeige, Grafik und Bildzeiten</strong></summary>

#### Anzeige, Bildrate und Sichtfeld

<p><strong>Spielfenster.</strong> Mit „Vollbild“ änderst du die Darstellung des Spiels. „Auto“ richtet sich auch während des Spiels nach dem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Hauptbildschirm. Möchtest du immer denselben Bildschirm verwenden, wähle ihn nach Namen aus. Die Liste zeigt Seitenverhältnis, Auflösung und Bildwiederholrate. Die Bildwiederholrate in Hz gibt an, wie oft der Monitor das Bild aktualisiert. Die Bildrate in fps gibt an, wie viele Bilder das Spiel pro Sekunde erzeugt. Ein Bildschirm mit 144 Hz erhöht ein Limit von 60 fps nicht automatisch.</p>

<p><strong>Bildrate und Synchronisierung.</strong> 30 fps entsprechen der ursprünglichen Zielbildrate. Bei 60 fps muss das System häufiger neue Bilder berechnen. Die vertikale Synchronisierung stimmt die Bildausgabe auf die Bildwiederholrate des Monitors ab und kann die Eingabeverzögerung beeinflussen.</p>

<p><strong>Sichtfeld.</strong> Vergleiche den ursprünglichen und den gewählten Blickwinkel in derselben Szene. Ein größeres Sichtfeld zeigt mehr von der Umgebung und lässt Objekte in der Mitte kleiner erscheinen. Prüfe Szenen in Innenräumen und im Freien.</p>

<p><strong>Kalibrierung.</strong> Wähle ein Bild mit Schatten und hellen Bereichen. Verschiebe die Trennlinie, um zu sehen, wo Details verloren gehen. Die Vorschau hilft dir beim Einstellen des Bildes, führt aber keine Messungen an deinem Bildschirm durch.</p>

#### Grafik, Filterung und Schärfe

<p>Wähle <a href="#grafik-und-leistung">Grafikgerät und Qualitätsvoreinstellung</a> unabhängig vom Bildschirm aus. Beginne mit „Auto“. In Version 1.02 kommen jeweils fünf Detailstufen für Texturen und Modelle hinzu. Zur zeitlichen Bildrekonstruktion siehe <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Interne Auflösung.</strong> Das Spiel berechnet die Szene mit der gewählten Auflösung und zeigt sie im Fenster an. Eine höhere Auflösung kann feine Details besser darstellen und die GPU stärker belasten. Nach einem Wechsel der Skalierung musst du die Shader eventuell erneut vorbereiten.</p>

<p><strong>Filterung und Kantenglättung.</strong> Beurteile die anisotrope Filterung anhand entfernter Bodenmuster. Die <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>-Stufen ändern die Verarbeitung kontrastreicher Kanten im gerenderten Bild. Achte auf dünne Linien und Diagonalen. Die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA-Stufe ist kein Auflösungsmultiplikator.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Schärfe). Der Filter verwendet einen Algorithmus zur kontrastabhängigen Nachschärfung (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Vergleiche beide Hälften desselben Bildes. Verringere den Wert, wenn helle Säume oder Bildrauschen auftreten. Nachschärfen betont vorhandene Kanten, kann aber fehlende Texturdetails nicht wiederherstellen.</p>

<p>Die Filterung lässt sich ausschalten oder auf 2×, 4×, 8× oder 16× einstellen. Bei deaktiviertem <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> kannst du für <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA eine Stufe von 1 bis 4 wählen oder es ausschalten. Eine Schärfe von 0 % deaktiviert <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Die Schattenqualität lässt sich unabhängig davon einstellen.</p>

#### Bildeinstellungen wählen

<p><strong>Vorgeschlagene Reihenfolge.</strong> Prüfe zuerst die Fenstereinstellungen und die angestrebte Bildrate. Miss die Bildzeit in einer Szene. Passe interne Auflösung, Filterung und <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> einzeln an und stelle danach die Schärfe ein. So kannst du Änderungen am Detailgrad besser von Änderungen am Kantenkontrast unterscheiden.</p>

<p><strong>So funktioniert <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> Der Algorithmus erkennt Kanten anhand von Helligkeitsunterschieden. Aus benachbarten Kanten und Nachschlagetabellen ermittelt er die Gewichtung für das Mischen der Farben. Im letzten Durchgang werden die Farben benachbarter Pixel entsprechend gemischt. Starkes Nachschärfen kann die Kanten anschließend wieder hervorheben.</p>

<p><strong>Grenzen des Vergleichs.</strong> Im Vorschaubild erkennst du feine Details. Starte einen Level, um Bewegungen, Eingabeverzögerungen und gelegentliche Ruckler zu beurteilen. Die Werte in der Vorschau geben nicht die Leistung deines PCs wieder.</p>

#### Leistungswerte anzeigen und verstehen

<p><strong>Ansicht auswählen.</strong> „Nur FPS“ eignet sich für einen dauerhaft eingeblendeten Zähler. Die kompakte Ansicht zeigt zusätzlich die Gleichmäßigkeit der Bildausgabe. Die System- und Detailansichten helfen beim Vergleich von Auslastung und Zeitwerten. Das Diagramm „Bildabstände“ zeigt Schwankungen der Bildzeit.</p>

<p><strong>Werte interpretieren.</strong> Bei konstanten 60 fps stehen pro Bild etwa 16,7 ms zur Verfügung, bei 30 fps etwa 33,3 ms. Spitzen zeigen längere Bildzeiten an. Der Wert „1% low“ macht kurze Einbrüche sichtbar, die im Durchschnitt untergehen können.</p>

<p><strong>Vorschau und Messung.</strong> Der Launcher zeigt Beispielwerte, damit du Position und Größe einstellen kannst. Echte Messwerte siehst du im Spiel. Vergleiche dieselbe Szene unter ähnlichen Bedingungen und ändere jeweils nur eine Einstellung.</p>

<p>Verdeckt der Zähler die Minikarte? Öffne im Overlay „Anzeige“. Unter „Überwachung“ kannst du den Zähler horizontal oder vertikal verschieben und die Größe auf 75–150 % einstellen. Wähle „Aus“, um ihn auszublenden.</p>
</details>

<details open><summary><strong>🔊 Audiokanäle und Einstellungen je Profil</strong></summary>

#### Audio, Samples und Synchronisation

<p><strong>Ausgabe.</strong> „Auto“ verwendet während des Spiels den aktuellen Standardausgang von <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Ändert sich dieser beim Anschließen von Kopfhörern, wechselt die Tonausgabe ohne Neustart. Das Symbol zeigt den Gerätetyp an. Möchtest du immer denselben Ausgang verwenden, wähle ihn nach Namen aus. Mit den Pfeilen aktualisierst du die Liste.</p>

<p><strong>Lautstärkepegel.</strong> Die Gesamtlautstärke regelt den gesamten Ton. Für Effekte, Stimmen und Musik gibt es eigene Regler. Steht die Gesamtlautstärke auf null, bleibt der Ton auch beim Erhöhen einzelner Pegel aus. Prüfe nach dem Abziehen der Kopfhörer im Lautstärkemixer, welchen Ausgang das Spiel nutzt und ob es stummgeschaltet ist. Die Stummschaltung kann für jeden Ausgang anders eingestellt sein.</p>

<p><strong>Vorschau.</strong> Vergleiche die Kategorien mit den Lautsprecherschaltflächen. Bei russischer Benutzeroberfläche hörst du eine russische Sprachprobe, bei allen anderen Sprachen eine englische. Die Vorschau ändert die Spielsprache nicht. Bei Videos können Sprache, Musik und Effekte schon in einer Tonspur abgemischt sein.</p>

<p><strong>Synchronisation.</strong> Der Tonversatz verschiebt den Ton gegenüber dem Bild um die eingestellte Anzahl Millisekunden. Ändere den Wert in kleinen Schritten und vergleiche dasselbe Ereignis. Prüfe die Synchronisation nach einem Wechsel des Ausgabegeräts erneut. Die <a href="#menümusik">Menümusik</a> hat einen eigenen Lautstärkeregler. Schaltest du den Player stumm, läuft das Stück weiter.</p>

#### Spieleinstellungen auf dem PC

<p>Unter „<strong>Anzeige</strong>“ wählst du den Bildschirm für das Spielfenster aus. Das Grafikgerät berechnet die Bilder. Die Renderauflösung bestimmt die Bildgröße vor der Ausgabe auf dem Bildschirm.</p>

<p><strong>Anzeige und Grafik.</strong> Unter „Anzeige“ stellst du Fenstermodus, Bildrate, Sichtfeld und Farben ein. Unter „Grafik“ findest du Renderauflösung, Texturfilterung, Kantenglättung und Nachschärfung.</p>

<p><strong>Steuerung.</strong> Belege Tastaturtasten, Maustasten und das Mausrad mit Aktionen. Wähle ein Controller-Layout und passe Sticks und Vibration an. Die Tastenhinweise richten sich nach dem gewählten Gerät und der aktuellen Belegung. Die Vibration hängt von der Hardware und der Verbindungsart ab.</p>

<p><strong>HUD-Editor.</strong> Wähle einen Modus und eine Szene. Verschiebe Elemente in der Vorschau, ändere ihre Größe oder blende sie ein und aus. Markiere häufig verwendete Elemente mit einem Stern und vergleiche deine Anordnung mit dem Original.</p>

<p><strong>Audio und Leistungsanzeige.</strong> Stelle die Gesamtlautstärke und die Lautstärke der einzelnen Audiokategorien ein. Wähle zwischen einem einfachen FPS-Zähler und einer detaillierten Anzeige der Bildzeiten. In der Vorschau kannst du die Anzeige verschieben und ihre Größe ändern.</p>

<p><strong>Profile.</strong> Einstellungen, Spielstände, lokale Trophäen und Statistiken werden für jeden Spieler getrennt gespeichert. Exportiere dein Profil, um es zu übertragen. Spielmodifikatoren können den Fortschritt beeinflussen. Sichere daher vorher dein Profil.</p>
</details>

<details open><summary><strong>🎮 Tastenbelegung und gerätespezifische Hinweise</strong></summary>

#### Overlay-Taste und Eingabegerät

<p>Wähle unter „Steuerung“ dein Gerät aus. Öffne „Overlay-Taste“ und wähle „Öffnen / schließen“. Drücke die gewünschte Taste auf der Tastatur oder dem Controller.</p>

<p>Mit den Achsen der Analogsticks, dem Mausrad oder den Maustasten kannst du das Overlay nicht ein- oder ausblenden. Wähle eine freie Taste, damit du das Overlay beim Spielen nicht versehentlich öffnest.</p>

<p>Wenn die Taste nicht funktioniert, prüfe die Eingabequelle. Tastatur, Gamepad und benutzerdefiniertes Gerät haben jeweils eine eigene Belegung. Das Symbol neben der Taste stellt die Standardbelegung wieder her.</p>

#### Aktionen, Belegung und Symbole

<p>Suche die Aktion unter „Steuerung“ nach ihrem Namen. Die Belegung kann für Tastatur und Maus, Gamepad und benutzerdefiniertes Gerät unterschiedlich sein. Orientiere dich bei Anleitungen am Namen der Aktion.</p>

<p>Das Symbol neben „Pause“ zeigt die Belegung für die gewählte Eingabequelle. Wenn du den Symbolsatz wechselst, ändern sich die Tastenhinweise. Wähle die Aktion aus, um ihr eine andere Taste zuzuweisen.</p>

<p>Weicht ein Tastenhinweis ab, prüfe dein Profil und das zuletzt im Modus „Auto“ verwendete Gerät. Vergleiche die Belegung unter „Steuerung“ mit dem Hinweis im HUD. Das Overlay hat eine eigene Aktion „Öffnen / schließen“.</p>
</details>

<details open><summary><strong>🧩 Eingabegeräte, HUD und Tastenhinweise</strong></summary>

#### Tastatur, Maus und Tastenhinweise

<p><strong>Tasten neu belegen.</strong> Wähle das Eingabegerät und die Aktion aus und drücke die gewünschte Taste. Drehe das Mausrad, um das Scrollen zu belegen. Beide Richtungen verwenden dieselbe Belegung. Ein Klick mit der mittleren Maustaste zählt separat. Prüfe nach Änderungen, ob du verwandte Aktionen noch ausführen kannst.</p>

<p><strong>Kontext der Aktion.</strong> Kurzes Drücken und Gedrückthalten können verschiedene Aktionen auslösen. So hängen Nachladen und Interagieren von der Druckdauer ab. Auf der Tastatur lässt sich zum Hinlegen eine eigene Taste belegen.</p>

<p><strong>Beschriftungen.</strong> Die Tastenhinweise richten sich nach dem aktiven Layout. Bei einem unerwarteten Symbol prüfe Profil, Eingabegerät und gespeicherte Änderungen. Die Größe der HUD-Symbole ist unabhängig von der Tastenbelegung.</p>

<p>„Auto“ wechselt zum aktiven Eingabegerät. Drücke eine Taste oder bewege die Maus und betätige dann eine Gamepad-Taste oder einen Stick. Beobachte die Tastenhinweise. Bewegungen verschiedener Geräte werden nicht addiert. Wähle für Geräte, die vom Standard abweichen, „Benutzerdefiniertes Gerät“ und belege die Tasten sowie beide Richtungen jeder Achse.</p>

<p>Klappe im Overlay die Vorder- oder Rückansicht der Konsole auf und klicke auf einen hervorgehobenen Bereich, um zur zugehörigen Aktionsgruppe zu springen. Um nur eine Belegung zurückzusetzen, klicke mit der rechten Maustaste auf die geänderte Zeile und wähle „Belegung zurücksetzen“.</p>

#### Controller, Sticks, Bewegungssensoren und Vibration

<p><strong>Tastenlayout.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box und <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console ändern die Tastensymbole. Die gewählte Farbe zeigt den Verbindungsstatus und die verfügbaren Funktionen an. Drückst du eine Taste, werden die zugehörigen Aktionen hervorgehoben. Die Grafik zeigt die Bewegungen der Sticks.</p>

| Symbolsatz | Beispiele |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Geräteinformationen.</strong> Zur Auswahl des aktiven Controllers ermittelt der Launcher mit <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> die ID, die Gerätefamilie, die Verbindungsart und die Unterstützung für Vibration und Gyroskop. Die Diagnose verwendet Achsenwerte und Tastenzustände. Der Gyroskoptest misst die Winkelgeschwindigkeit um drei Achsen. Diese Daten werden auf deinem PC verarbeitet.</p>

<p><strong>Eingabetests.</strong> Wähle unter „Steuerung“ den angeschlossenen Controller. Öffne „Sticks testen“ bei ruhenden Sticks und bewege sie dann über ihren gesamten Bewegungsbereich. Ist „Gyroskop testen“ verfügbar, prüfe die Messwerte zunächst bei ruhendem Controller und neige ihn dann. Ein anderes Tastenlayout kann einen fehlenden Sensor nicht ersetzen.</p>

<p><strong>Vibration.</strong> Lass das Launcher-Fenster aktiv. Schalte die Vibration ein, wähle eine niedrige Stärke über null und drücke einmal auf „Vibration testen“. Warte, bis die Schaltfläche wieder verfügbar ist. Verschwindet sie beim Wechsel der Verbindungsart, prüfe, ob die neue Verbindung Unterstützung für Vibration meldet. Vergleiche den Test mit einem bestimmten Ereignis im Spiel und <a href="../SUPPORT.md#controller-überprüfen">melde die beiden Ergebnisse getrennt</a>. Die Stärke gilt für lokale Spielereignisse. Welche Motoren und Effekte unterstützt werden, hängt vom Controller und der Verbindung ab.</p>

<p>Die Namen bezeichnen Layoutfamilien. Welche Achsen, Tasten und Sensoren verfügbar sind, hängt von der Erkennung durch <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows und <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ab. Für den <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller ist ein passender Treiber oder Adapter nötig. Ein einzelner <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> hat nur einen Stick. Verwende ein Paar, das als ein Gamepad erkannt wird.</p>

#### HUD-Editor, Favoriten und Voreinstellungen

<p><strong>Szenenauswahl.</strong> Wähle „Operationen“, „Zeitprüfungen“ oder „Feinde“. Klicke auf ein Vorschaubild oder verwende die Pfeile. Im Vergleich siehst du das Originalbild neben deinem Entwurf. Ein Wechsel der Vorschau startet keine Mission und schaltet sie auch nicht im Profil frei.</p>

<p><strong>Katalog.</strong> Suche nach dem Namen des Elements. Mit dem Stern verwaltest du deine Favoriten, mit dem Auge die Sichtbarkeit im Spiel. Entfernst du einen Favoriten, bleibt er im Gesamtkatalog und seine Sichtbarkeit ändert sich nicht.</p>

<p>Du kannst den Eliminierungsmarker separat ein- und ausschalten. Verschiebe die Trefferanzeige, um beide Markierungen zu positionieren. Position und Größe der Haltungsanzeige kannst du unabhängig davon anpassen.</p>

<p><strong>Bearbeitung direkt im Bild.</strong> Wähle ein Element, verschiebe es und passe seine Größe an. Nutze das Raster und die Vollbildansicht für die genaue Platzierung. Klappe das schwebende Bedienfeld ein oder ziehe es an der Titelleiste aus dem Bearbeitungsbereich.</p>

<p><strong>Tasten und Hinweise zur Belegung.</strong> Prüfe Größe und Deckkraft der Tastensymbole, die Interaktionshinweise und den Hinweis zum Überspringen. Vergleiche kurze und lange Beschriftungen. Manche Hinweise erscheinen trotz aktivierter Anzeige erst beim entsprechenden Ereignis.</p>

<p><strong>Layout speichern.</strong> Gib dem Layout einen Namen und öffne den HUD-Editor erneut im selben Profil. Prüfe den Namen der Vorlage, die Favoriten und die Position des schwebenden Bedienfelds. Bestätigt der Launcher das Speichern nicht, prüfe vor einem erneuten Versuch das ausgewählte Profil. Behalte die vorherige Vorlage, bis du weißt, welches Layout aktiv ist. Prüfe vor dem Zurücksetzen, welche Vorlage ausgewählt ist.</p>

#### HUD-Ereignisse und Überspringen von Videos

<p><strong>Tastenhinweise.</strong> Das Aktionssymbol zeigt die aktuelle Tastenbelegung an. Verschiebe es über die zugehörige HUD-Gruppe. Lass beim Skalieren Platz für lange Namen, Zahlen und Tastensymbole. Prüfe die Anordnung in allen Spielmodi.</p>

<p><strong>Vorübergehend sichtbare Elemente.</strong> Ausrüstungswechsel, Warnungen und Interaktionen hängen vom Spielgeschehen ab. Aktivierte Elemente erscheinen, sobald das passende Ereignis eintritt. Im Editor kann ein Beispiel dauerhaft sichtbar bleiben, damit du es platzieren kannst.</p>

<p>In Version 1.02 leuchtet das Fadenkreuz oder die Trefferanzeige kurz rot auf, wenn dir das Spiel einen Abschuss anrechnet. Bei einem normalen Treffer bleibt dieses Signal aus.</p>

<p>Wenn du die Haltung wechselst, erscheinen etwa eine Sekunde lang eine Silhouette und das Symbol der zugewiesenen Taste. Die Silhouette zeigt deine neue Haltung und kann je nach Spielfigur unterschiedlich aussehen.</p>

<p>Beim Waffenwechsel werden beide Waffenplätze etwa zwei Sekunden lang eingeblendet. Die aktive Waffe ist hervorgehoben.</p>

<p><strong>Videos.</strong> Halte die angezeigte Taste gedrückt, bis der Ring gefüllt ist, um die aktuelle Sequenz zu überspringen. Lässt du früher los, bricht der Countdown ab. Halte die Taste erneut gedrückt, um einen ausgeblendeten Hinweis wieder anzuzeigen.</p>
</details>

## Fehlende Statistiken verstehen

Ein Strich kann bedeuten, dass kein Wert erfasst wurde. Ein älterer Spielstand kann aus der Zeit vor Einführung eines Zählers stammen. Ein fehlender Zeitstempel wird nicht durch das Importdatum ersetzt. Addiere die Einzelwerte einer Aufschlüsselung nicht noch einmal zum zugehörigen Gesamtwert.

[Informationen zu Daten und Netzwerk lesen](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff) · [Fehler in der Dokumentation melden](../CONTRIBUTING.md)

---

[Erste Schritte](../README.md#erste-schritte) · [Profile verwalten](Profiles.md) · [Trophäen verfolgen](Profiles.md#lokale-trophäen)

[Meldung zu Steuerung und Geräten](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Zurück zu den Spielereinstellungen](README.md#spielereinstellungen) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
