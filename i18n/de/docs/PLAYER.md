# Spielhandbuch

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/PLAYER.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/PLAYER.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](PLAYER.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/PLAYER.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🎛️ Spielereinstellungen](README.md#spielereinstellungen)</sub>

<sub>Diese Einstellungen gelten für die interne <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. Plattformverfügbarkeit prüfen oder eine Einstellung nach Schlüsselwort finden. · [Verfügbarkeit der Plattform prüfen](Installation.md#plattformen) · [Finde eine Einstellung nach Keyword](Settings.csv)</sub>

[Overlay](#overlay-im-spiel) · [Grafik](#grafik-und-leistung) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#hud-editor) · [Ton](#ton-und-synchronisation) · [Menümusik](#menümusik) · [Steuerung](#steuerung) · [Profile und Trophäen](Profiles.md)

| Ziel | Wohin zu gehen |
| --- | --- |
| 🎛️ Ändern Sie den Overlay Shortcut | **Bedienelemente → Overlay-Schaltknopf → Öffnen / Schließen** · [Tastenbelegung prüfen](#wenn-das-tastenkürzel-nicht-mehr-funktioniert) |
| 📈 Bildzeiten anzeigen | Grafik → Monitoring im Launcher-Programm oder Display → Monitoring im Overlay · Wählen Sie Frame Pacing. |
| 🖥️ Vergleichen Sie zwei Bildvoreinstellungen | **Grafik** · Wählen Sie eine Szene und ziehen Sie den Trenner. Zoomen Sie ein, um das gleiche Detail auf beiden Seiten zu untersuchen. |
| 🧩 Bewegen Sie ein HUD-Element | [HUD-Editor](#hud-editor) · Wählen Sie den Modus und die Szene, bevor Sie das Layout ändern. |
| ⌨️ Navigieren Sie im Home Menu | Verwenden Sie Up oder Down, um ein Menüelement auszuwählen. Wenn Sie über Ihr Profil schweben, wird das Account-Panel geöffnet. Die Bestätigungstaste des Controllers öffnet immer noch das ausgewählte Element. Um das Panel zu navigieren, bewegen Sie den Fokus darauf. |
| 🌐 Ändern der Interface-Sprache | Öffnen Sie das Profilmenü auf dem Startbildschirm. Wählen Sie eine Sprache oder verwenden Sie den Pfeil, um alle acht zu sehen. Die Auswahl gehört zum aktiven Profil. [Ändern Sie die Spielsprache separat](Editions.md#welche-spracheinstellung-soll-ich-ändern). |

## Im Launcher-Leitfaden suchen

Öffnen Sie Informationen auf dem Startbildschirm. Der Leitfaden enthält 88 Hilfethemen und 25 Komponentenhinweise. [Durchsuchen Sie sie in Launcher-Reihenfolge](Information.md). Sie können sie offline suchen. Nach einem Link zu einer Website ist eine Internetverbindung erforderlich.

| Bis... | Im Suchfeld |
| --- | --- |
| Einstellung suchen | Geben Sie einige Wörter aus der Überschrift oder Beschreibung ein. Jeder Treffer enthält alle Wörter in beliebiger Reihenfolge. Versuchen Sie in der englischen Oberfläche `audio delay`. |
| Überprüfen Sie mehrere Matches | Drücken Sie <kbd>Enter</kbd> für das nächste Ergebnis oder <kbd>Shift</kbd> + <kbd>Enter</kbd> für das vorherige. Sie können auch die On-Screen-Pfeile verwenden. Die Liste wickelt sich in beide Richtungen. |
| Zurück zu den Themen, die Sie geöffnet haben | Deaktivieren Sie das Suchfeld oder wählen Sie Inhalt. Das Handbuch stellt die Abschnitte wieder her, die vor der Suche geöffnet waren. |

Die Suche verwendet die ausgewählte Launcher-Sprache. [Lizenztexte](Notices.md) bleiben in ihren Originalsprachen. Wenn ein übersetzter Begriff nichts in einem Hinweis findet, versuchen Sie den Komponentennamen wie `zlib`.

## Spieleinstellungen

### Overlay im Spiel

**Das Overlay unterbricht das Gameplay nicht.** Pause zuerst, wenn nötig. Ziehen Sie die rechte Kante, um die Größe des Panels von 70% auf 140% zu ändern. Doppelklicken Sie auf den Rand, um 100% wiederherzustellen. Der HUD behält seine eigene Waage.

**Bedienelemente → Overlay-Schaltknopf → Öffnen / Schließen**

Wählen Sie eine Taste oder einen Controller, um das Overlay zu öffnen und zu schließen. Tastatur, Standard-Controller und benutzerdefinierte Controller-Bindungen werden für jedes Profil separat gespeichert.

Maustasten, das Scrollrad und die Stock-Äxte können es nicht umschalten. Überlagerungsänderungen speichern Sie sofort im aktiven Profil. Verwenden Sie im Launcher-Programm Speichern, um die normalen Einstellungen beizubehalten, oder Abbrechen, um ausstehende Änderungen rückgängig zu machen.

| Überlagerungskontrollen | Spiel 1.00 | Spiel 1.02 |
| --- | :---: | :---: |
| Anzeige- und Audioausgabe, Farbe, Master-Volume und Audio-Delay | ✓ | ✓ |
| Sichtfeld und individuelle Audioebenen | — | ✓ |

Wählen Sie das Rendering GPU im Launcher-Programm, bevor Sie das Spiel starten.

| Monitoransicht | Wann man es benutzt |
| --- | --- |
| FPS | Halten Sie einen kleinen Zähler während des Spiels sichtbar. |
| Kompakt | Überprüfen Sie das Tempo, ohne einen großen Teil des HUD abzudecken. |
| Frame Pacing | Suchen Sie nach Spikes, wenn sich Bewegung ungleichmäßig anfühlt. |
| System | Vergleichen Sie die Ressourcennutzung, während Sie die Grafikeinstellungen ändern. |
| Ausführlich | Überprüfen Sie Timing und Leistung zusammen in einer wiederholbaren Szene. |

Auswählen, um den Monitor auszublenden. Die Position und der Maßstab des Bildschirms gehören zum Profil.

### Grafik und Leistung

| Wenn du dich änderst... | Halten Sie diese Fix | Achten Sie auf... |
| --- | --- | --- |
| 🖥️ Fenstergröße | Renderskala | Geklappte Menüs oder ein HUD, das sich relativ zu den Rändern bewegt |
| 🔍 Rückgabebeschlüsse | Fenstergröße und Kameraposition | Detail in der 3D-Szene und Änderungen der Frame-Zeit |
| 🎛️ Breite der Überlagerung | Fenstergröße und Rendermaßstab | Text Wraping innerhalb des Overlays |

Geben Sie für einen [Grafikbericht](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) sowohl die Ausgabegröße in Pixeln als auch die Renderskala an. Die Dimensionen eines Screenshots allein können uns die interne Rendering-Auflösung nicht sagen.

[Unscharfes Bild oder abgeschnittenes HUD prüfen](../SUPPORT.md#bilddarstellung-prüfen) · [Zwei Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen)

Passen Sie die [Farbvoreinstellungen](#farbvoreinstellungen) unter Display an. Verwenden Sie Grafiken, um die Renderqualität zu vergleichen und die Bildzeiten zu überwachen.

Stellen Sie die Größe der Leistungsanzeige auf 75-150% ein. Diese Einstellung ist unabhängig von der Auflagebreite. Um die Frame-Zeiten zu vergleichen, wiederholen Sie eine Route zweimal nach der Shader-Vorbereitung mit dem gleichen Power-Modus und VSync. Reduzieren Sie die Renderauflösung einen Schritt und wiederholen Sie dies, bevor Sie das Anti-Aliasing ändern.

Verwenden Sie eine Szene als Referenz. Setzen Sie zuerst das Frame-Ziel und den Fenstermodus. Änderung der Auflösung, Filterung und Anti-Aliasing nacheinander. Bei 30 FPS hat ein Frame etwa 33.3 ms. Bei 60 FPS ist das Budget etwa 16.7 ms. Der Launcher zeigt Beispielzahlen für die Anordnung des Monitors an. Messen Sie die tatsächliche Leistung in einer Mission.

**Graphics** bietet fünf Qualitäts-Presets und Custom. Der Umriss und die Überschrift kennzeichnen die aktive Voreinstellung. Wählen Sie eine Szene und zwei Optionen über dem Bild, dann ziehen Sie den Teiler über das gleiche Detail bei 2 × oder 4 × Zoom. Die Vorschau lässt die aktiven Einstellungen unverändert. Speichern Sie die Einstellungen, die Sie im Spiel verwenden möchten.

| Einstellung | Worauf zu achten ist |
| --- | --- |
| Rendervorrichtung | Beginnen Sie mit Auto. Wählen Sie bei Bedarf einen integrierten oder diskreten GPU. <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader rendert auf dem CPU für die Diagnose. Wählen Sie den Monitor separat unter Display aus. |
| Schatten | Minimale und niedrige Nutzung 1024 × 1024 Schattenkarten. Niedrige erweicht die Kanten. Medium verwendet 2048 × 2048 und Maximum verwendet 3072 × 3072. |
| Texturen und Modelle | Version 1.02 bietet für jede dieser Optionen fünf Detailstufen. In Version 1.00 sind diese Einstellungen nicht verfügbar. |
| Anisotrope Filterung | Vergleichen Sie entfernte Stockwerke mit dem gleichen Kamerawinkel. Die Filterung geht bis zu 16x und kann unabhängig von <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR eingestellt werden. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Wenn <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR ausgeschaltet ist, vergleichen Sie die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA-Stufen 1-4 bei feinen Kanten. Reduzieren Sie die <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS-Schärfung, wenn helle Umrisse erscheinen. Stellen Sie es auf Null, um das Schärfen zu deaktivieren. |

**Ein praktischer Vergleich.** Wählen Sie eine gespeicherte Szene mit dunklen Ecken und einem hellen Himmel. Bewegen Sie den Vergleichsteiler, während Sie Gamma, Schatten und Highlights anpassen. Als nächstes prüfen Sie feine Kanten mit <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA und schärfen Sie nur bei Bedarf. Überprüfen Sie die Bewegung in einer Mission mit VSync und der Frame-Time-Ansicht. Die Vorschau hilft bei Farbe und Komposition, während das Live-Panel das tatsächliche Timing anzeigt.

### Farbvoreinstellungen

Verwenden Sie im Display Original als Referenz. Jedes Profil kann bis zu fünf benannte Presets speichern. Namen bleiben wie eingegeben, wenn sie die sprache der schnittstelle ändern. Ein Name kann bis zu 64 Bytes in UTF-8 verwenden. Accented Buchstaben und einige andere Zeichen verwenden mehr als ein Byte.

| Bis... | Wählen Sie... |
| --- | --- |
| Behalten Sie ein neues Preset oder eine Änderung an einem bestehenden Preset | **Speichern** Sie in der Symbolleiste oder im Ausstiegsdialog. · [Ausgangsdialog](#speichern-abbrechen-und-zurücksetzen) |
| Rückgabe eines Umbenennens, während die vorherige Farbanpassung beibehalten wird | **Undo** einmal. Ein anderes Undo kehrt die Farbtoneinstellung um. |
| Verlassen Sie, ohne ein neues Preset beizubehalten | Abbrechen im Ausstiegsdialog: Ein nur von der verworfenen Voreinstellung genutzter Slot steht wieder zur Verfügung. |
| Anzeigeeinstellungen auf Standardwerte zurücksetzen | **Zurücksetzen** in der Symbolleiste: Zuvor gespeicherte Presets bleiben verfügbar. |

Wenn das Launcher-Programm eine Änderung nicht rückgängig machen kann, überprüfen Sie das aktive Profil und öffnen Sie die Anzeige erneut, bevor Sie sie erneut bearbeiten. Vergleichen Sie den gespeicherten Namen und die Farben mit dem, was Sie erwartet haben. Eine neuere Bearbeitung hat möglicherweise das gleiche Preset geändert.

### AMD FSR

**Grafik → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** startet. Wenn Sie es aktivieren, wählen Sie Native AA aus. Wählen Sie [FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) oder [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Beide verwenden frühere Frames, um das Bild zu rekonstruieren. Diese Version erzeugt keine Zwischenrahmen.

| Modus | Ungefährer Anteil der vor der Rekonstruktion gerenderten Szenenpixel |
| --- | ---: |
| Native AA | 100% |
| Qualität | 44% |
| Ausgewogen | 35% |
| Leistung | 25% |

Die Ausgabegröße bleibt gleich. Diese Prozentsätze beschreiben die Pixelzahl. Die Frame-Zeiten hängen von der Szene, CPU und GPU ab. Wenn sich bewegende Objekte Spuren hinterlassen, versuchen Sie Quality, Native AA oder schalten Sie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR aus.

- <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR muss ausgeschaltet sein, um die separaten <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA- und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS-Steuerelemente anzupassen. Anisotrope Filterung bleibt in beiden Fällen verfügbar. Durch das Wechseln der Grafikvoreinstellungen bleiben Ihre <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Einstellungen erhalten.
- Wenn das Launcher-Programm Sie auffordert, eine <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Version auszuwählen, wählen Sie eine aus, auch wenn der Effekt ausgeschaltet ist.
- Nach dem Wechsel des Monitors oder des Wiedergabegeräts ist die Tarnbereitschaft zu überprüfen und die Vorbereitung nur auf Aufforderung zu wiederholen. Das Ändern des Audioausgangs allein erfordert keine Shader-Vorbereitung.

[Überprüfen Sie ein Grafikproblem](../SUPPORT.md#bilddarstellung-prüfen) · [Rechtliche Hinweise zu den Komponenten](Notices.md#benutzeroberfläche-audio-eingabe-und-rendering)

### HUD-Editor

Wählen Sie Operationen, Zeittests oder Feindseligkeiten und wählen Sie dann eine Szene aus. Ziehen Sie ein Element in die Vorschau und verwenden Sie das Raster, um die Platzierung zu verfeinern. Vergleichen Sie beide Layouts, bevor Sie ein Preset speichern. Das Ändern einer Vorschau entsperrt keine Mission.

Der Star fügt einen Favoriten hinzu. Das Auge kontrolliert die Sicht. Eine aktivierte Eingabeaufforderung benötigt immer noch ein passendes Gameplay-Event. Lassen Sie Platz für längere Beschriftungen und Eingabesymbole beim Wechsel von Sprachen oder Geräten. Der Launcher übersetzt eingebaute voreingestellte Namen. Ihre eigenen HUD-Preset-Namen bleiben, wie Sie sie eingegeben haben.

### Ton und Synchronisation

Verwenden Sie die Master-Ebene für den gesamten Mix. Passen Sie Dialoge, Effekte und Musik unabhängig an. Neue Profile beginnen bei 100% Mastervolumen. Der Launcher behält den gespeicherten Wert eines vorhandenen Profils bei. Wenn nur eine Szene anders klingt, prüfen Sie, ob es sich um einen Film mit einem vorgemischten Soundtrack handelt.

Der Launcher spielt ein russisches Voice-Sample in der russischen Benutzeroberfläche und ein englisches Sample in den anderen sieben Sprachen ab. Das Spiel verwendet den für Ihre Edition verfügbaren Dialog und die ausgewählte Spielsprache.

#### Menümusik

Der Startbildschirm hat einen separaten Player für Black Standard von <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Seine Lautstärke ist unabhängig von der Musikeinstellung des Spiels. Wenn der Player verschwindet, kehren Sie zum Startbildschirm zurück, schließen das Profilmenü und vergrößern das Fenster. Die Wiedergabe kann fortgesetzt werden, während die Steuerelemente verborgen sind.

| Kontrolle | Aktion |
| --- | --- |
| Aufzeichnung | Wenn das Laden fehlschlägt, wählen Sie den Datensatz erneut aus, um ihn von der letzten Position zu wiederholen. |
| Wellenform | Klicken oder ziehen, um zu suchen. Ziehen Sie auf einem Touchscreen mit einem Finger und heben Sie ihn bis zum Ende an. Eine zweite Berührung sollte die Vorschau an Ort und Stelle lassen. |
| Tastatur oder Controller | Von der Record-Taste drücken Sie <kbd>Tab</kbd>, um die Wellenform zu fokussieren. Verwenden Sie ← oder →, um sich eine Sekunde nach der anderen zu bewegen. Fokussieren Sie auf einem Controller die Wellenform und drücken Sie Bestätigen. Drücken Sie links oder rechts auf dem D-Pad, um zu suchen, und drücken Sie dann Bestätigen oder Zurück, um fertig zu werden. |
| Sprecher | Stumm oder unstumm. Die Spur schreitet weiter voran, während sie stumm ist. |
| Volumen | Ziehen Sie den Schieber oder scrollen Sie über die Steuerung. |

Menü-Musik verblasst, wenn Sie Sound öffnen, das Launcher-Programm minimieren oder das Spiel starten. Wenn das Launcher-Programm leise ist, aber Sie in einer Mission Audio hören, überprüfen Sie zuerst den Player und den <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Volume-Mixer. Für Dialog- oder Filmprobleme siehe Sound und Filme. · [Ton und Videos](../SUPPORT.md#ton-und-videos)

#### Audioverzögerung korrigieren

Verwenden Sie Sound → Audio-Verzögerungskorrektur für eine konsistente Zeitlücke. Der Launcher bietet -100 bis +100 ms in 1 ms Schritten. Bei 0 ms passt das Spiel das Timing immer noch automatisch an.

| Was Sie bemerken | Was zu versuchen |
| --- | --- |
| Sie hören das Geräusch vor der passenden Bewegung | Erhöhen Sie den Wert, um den Sound zu verzögern. |
| Sie sehen die Bewegung, bevor Sie das Geräusch hören | Verringern Sie den Wert, um die hinzugefügte Verzögerung zu reduzieren. |
| Die Lücke wächst oder der Ton bricht auf | Lassen Sie den Wert unverändert und prüfen Sie auf Drift oder Dropouts. · [Prüfung auf Drift oder Dropouts](../SUPPORT.md#ton-und-videos) |

Beachten Sie den ursprünglichen Wert. Versuchen Sie eine kleine Änderung, wählen Sie Speichern im Launcher-Programm und wiederholen Sie den gleichen Moment auf dem gleichen Ausgang. Stellen Sie den ursprünglichen Wert wieder her, wenn er nicht hilft. Überprüfen Sie erneut nach dem Wechsel zwischen Lautsprechern und Kopfhörern.

[Ton und Synchronisation prüfen](../SUPPORT.md#ton-und-videos) · [Wiedergabeproblem melden](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Steuerung

[Erkennung, Belegung und Tastenhinweise prüfen](../SUPPORT.md#eingaben-prüfen) · [Doppelte Eingaben oder wechselnde Eingabeaufforderungen](../SUPPORT.md#doppelte-eingaben-und-wechselnde-tastenhinweise) · [Was getestet wurde](#steuerung-in-der-testversion)

| Input | Verhalten |
| --- | --- |
| Tastatur und Maus | Weisen Sie Aktionen Tasten, Maustasten oder Raddrehung zu. Scrollen in beide Richtungen verwendet die gleiche Bindung. Middle-Click ist eine separate Eingabe. |
| Regler | Wählen Sie <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station-, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box- oder <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console-Symbole. Überprüfen Sie das erkannte Gerät, bevor Sie Sticks oder Vibrationen einstellen. |
| Auto | Eingabeaufforderungen folgen der aktiven Eingabe. Tastatur und Controller-Bewegung addieren sich nicht. |

Layoutnamen beschreiben die Eingabeaufforderungen. Sie können keine Sensoren oder Vibrationen zu einem Gerät hinzufügen. Halten Sie für die Überspringungsaufforderung den Knopf gedrückt, bis sich der Ring füllt. Wenn Sie die Taste zu früh loslassen, wird der Countdown abgebrochen.

## Steuerung in der Testversion

| Input | Beobachtetes Verhalten |
| --- | --- |
| Tastatur und Maus | Verwendet während der Operation 1 Sitzung |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Entdeckt in einem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Test. Überprüfen Sie ein Eingabeproblem · [Eingabeproblem prüfen](../SUPPORT.md#controller-überprüfen) |

<details><summary>Welche <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense-Features wurden getestet?</summary>

Während eines Tests im Fenstermodus am 12. Dezember 2026 meldete <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Unterstützung für Touchpad, Gyroskop und Vibration auf einem angeschlossenen <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense-Controller. Das Spiel verwendete Scripted Events im Controller-Modus.

| Signal | Nachweise | Immer noch unbestätigt durch diesen Lauf |
| --- | --- | --- |
| Anschluss | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows meldete einen <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | Der Name allein kann USB oder <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth nicht identifizieren |
| Vibration | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL akzeptierte zehn Ausgabebefehle | Was der Spieler fühlte, Intensität und Timing |
| Sensoren | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL meldete einen Gyro und Touchpad | Bewegungsgenauigkeit und Berührungsgesten während des Spiels |

Für ein nützliches Follow-up fügen Sie die von Ihnen verwendete Verbindung und die von Ihnen beobachtete Antwort hinzu. · [Vorhandene Meldungen prüfen](../SUPPORT.md#controller-überprüfen)

</details>

Diese Steuerelemente beschreiben die interne Version und können sich ändern.

## Profile und Ton

Tests verwendeten ein separates lokales Profil. Sichtfeld, Lautstärke und Anzeigeeinstellungen wurden im Spiel geändert und im Launcher-Programm überprüft. Neue Launcher-Werte wurden dann nach dem Neustart überprüft. Audioaufnahmen testeten Menümusik, Effekte und Dialoge unabhängig voneinander.

## Wenn das Tastenkürzel nicht mehr funktioniert

1. Überprüfen Sie den Avatar und den Namen des aktiven Profils im Launcher-Programm.
2. Wählen Sie in Controls den Schlüssel oder die Controller-Taste, die das Overlay öffnet und schließt.
3. Starten Sie das Spiel und überprüfen Sie den Hinweis. Der Hinweis verschwindet automatisch. Ein sichtbarer FPS-Zähler kann auf dem Bildschirm bleiben, nachdem er weg ist.
4. Wenn die Eingabeaufforderung falsch aussieht, vergleichen Sie das ausgewählte Tastenlayout mit dem erkannten Gerät. Ein Layout ändert Symbole, während die Bindung die Eingabe ändert.

## Launcher-Referenz

<details open><summary><strong>🎛️ Verwendung des Overlays in einer Mission</strong></summary>

#### Overlay öffnen und skalieren

<p>Wenn das Spiel beginnt, suchen Sie nach dem Overlay-Hinweis. Es zeigt die Taste oder Taste, die Ihrem aktuellen Eingabegerät zugewiesen ist. Verwenden Sie diese Steuerung, um das Overlay zu öffnen und drücken Sie es erneut, um es zu schließen. Die fünf Tabs sind Trophäen, Display, Audio, Kontrollen und Cheats.</p>

<p>Bei geöffnetem Overlay läuft das Spiel weiter. Pausiere es bei Bedarf vorher. In der Kopfzeile siehst du deinen Avatar, deinen Spitznamen, die Sprache und das aktive Eingabegerät.</p>

<p>Ziehe am rechten Rand, um die Größe des Overlays zwischen 70 und 140 % einzustellen. Ein Doppelklick auf den Rand stellt 100 % wieder her. Die Größe des HUD bleibt unverändert.</p>

<p>Fenster- und Vollbildschalter-Anzeigemodi. Exit Game bittet um Bestätigung. Unerretteter Fortschritt kann verloren gehen. Scrollen Sie mit dem Rad über den Inhalt der Registerkarte. Klicken Sie auf eine Überschrift mit einem Pfeil, um sie zu erweitern oder zusammenzufassen. Versuchen Sie Display → Monitoring.</p>

#### Anzeige, Ton und Leistungsanzeige im Spiel

<p>Overlay-Änderungen gelten sofort und werden im aktiven Profil gespeichert. Öffnen Sie nach dem Beenden dieses Profil im Launcher-Programm. Es ist kein separates Save erforderlich.</p>

<p>Verwenden Sie Display im Overlay zur Kalibrierung und Überwachung. Mit der Version 1.02 können Sie auch das Sichtfeld hier anpassen. Im Launcher-Programm steht Monitoring unter Grafik. Wählen Sie das Rendering GPU im Launcher-Programm, bevor Sie das Spiel starten.</p>

<p>Im Overlay steuert Audio die Ausgabe, das Mastervolumen und die Verzögerung. Version 1.02 fügt einzelne Kanalebenen hinzu. Öffnen Sie im Launcher-Programm Sound und wählen Sie den Lautsprecher aus, um einen Kanal zu testen. Reset wirkt sich nur auf diese Einstellung aus. Die Standard-Master-Ebene ist 100%. Wenn Sprache schwer zu hören ist, senken Sie zuerst Musik oder Effekte.</p>

<p><strong>Einen Monitor oder Kopfhörer während des Spiels angeschlossen?</strong> Öffnen Sie Display oder Audio und wählen Sie die kreisförmigen Pfeile neben der Geräteliste aus. Bewegen Sie über eine Zeile, um den vollständigen Namen zu sehen, und wählen Sie dann das Gerät aus. Die Auswahl wird in dem Profil gespeichert, mit dem Sie gestartet haben.</p>

#### Änderungen im Spiel prüfen

<p>Wähle eine ruhige Szene. Das Overlay pausiert das Spiel nicht. Ändere einen Wert, schließe das Overlay mit der zugewiesenen Taste und vergleiche dieselbe Szene.</p>

<p>Wähle für den Tontest eine Szene mit Dialog und Musik. Prüfe zuerst die Gesamtlautstärke und passe dann die Kanäle einzeln an. Vergleiche bei unverändertem Sichtfeld die Bilddetails in den Schatten und hellen Bereichen.</p>

<p>Öffne im Launcher dasselbe Profil. Weichen die Werte ab, prüfe, ob du die Änderungen im Launcher-Menü gespeichert oder frühere Einstellungen aus einem Archiv wiederhergestellt hast.</p>

#### Speichern, Abbrechen und Zurücksetzen

<p>Mit „Rückgängig“ in der Symbolleiste des Launchers nimmst du die letzte Änderung zurück. „Zurücksetzen“ stellt die Standardwerte des Abschnitts wieder her. Einzelne Werte kannst du über das Symbol daneben zurücksetzen, sofern es vorhanden ist.</p>

<p>Der Dialog Änderungen speichern hat keine zeitliche Begrenzung. Wählen Sie Speichern, um Ihre Änderungen beizubehalten, oder Abbrechen, um die vorherigen Einstellungen wiederherzustellen und die Seite zu verlassen. Drücken Sie <kbd>Esc</kbd> oder verwenden Sie die Zurück-Aktion des Controllers, um auf der Seite zu bleiben. Wenn Sie ein Zahlenfeld eingegeben haben, kehrt der Fokus zu diesem Feld zurück, damit Sie mit der Bearbeitung fortfahren können.</p>

<p>In Cheats unterscheiden Effektwechsel von Fortschrittsänderungen. Bevor Sie einen Datensatz ändern, überprüfen Sie das aktive Profil und warten Sie, bis die Bestätigungsschaltfläche verfügbar ist. Exportieren Sie Ihr Profil, bevor Sie experimentieren.</p>
</details>

<details open><summary><strong>🖥️ Display, Grafik und Frame Timing</strong></summary>

#### Anzeige, Bildrate und Sichtfeld

<p><strong>Spielfenster.</strong> Fullscreen ändert, wie das Spiel präsentiert wird. Auto folgt dem primären <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Display während des Spiels. Wählen Sie eine Anzeige nach Namen aus, um sie weiterhin zu verwenden. Die Liste zeigt Seitenverhältnis, Auflösung und Bildwiederholrate. Monitor-Aktualisierung in Hz beschreibt Display-Updates, während fps Frames misst, die vom Spiel erzeugt werden. Ein 144-Hz-Display erhöht nicht automatisch ein 60-Fps-Limit.</p>

<p><strong>Bildrate und Synchronisierung.</strong> 30 fps entsprechen der ursprünglichen Zielbildrate. Bei 60 fps muss das System häufiger neue Bilder berechnen. Die vertikale Synchronisierung stimmt die Bildausgabe auf die Bildwiederholrate des Monitors ab und kann die Eingabeverzögerung beeinflussen.</p>

<p><strong>Sichtfeld.</strong> Vergleiche den ursprünglichen und den gewählten Blickwinkel in derselben Szene. Ein größeres Sichtfeld zeigt mehr von der Umgebung und lässt Objekte in der Mitte kleiner erscheinen. Prüfe Szenen in Innenräumen und im Freien.</p>

<p><strong>Kalibrierung.</strong> Wähle ein Bild mit Schatten und hellen Bereichen. Verschiebe die Trennlinie, um zu sehen, wo Details verloren gehen. Die Vorschau hilft dir beim Einstellen des Bildes, führt aber keine Messungen an deinem Bildschirm durch.</p>

#### Grafik, Filterung und Schärfe

<p>Wählen Sie das Rendering-Gerät und die Qualitätsvoreinstellung getrennt vom Display. Beginnen Sie mit Auto. Version 1.02 fügt jeweils fünf Detailebenen für Texturen und Modelle hinzu. Zur zeitlichen Rekonstruktion siehe <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>. · <a href="#grafik-und-leistung">Rendervorrichtung und Qualitätsvorgabe</a></p>

<p><strong>Interne Auflösung.</strong> Das Spiel berechnet die Szene mit der gewählten Auflösung und zeigt sie im Fenster an. Eine höhere Auflösung kann feine Details besser darstellen und die GPU stärker belasten. Nach einem Wechsel der Skalierung musst du die Shader eventuell erneut vorbereiten.</p>

<p><strong>Filterung und Kantenglättung.</strong> Beurteile die anisotrope Filterung anhand entfernter Bodenmuster. Die <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>-Stufen ändern die Verarbeitung kontrastreicher Kanten im gerenderten Bild. Achte auf dünne Linien und Diagonalen. Die SMAA-Stufe ist kein Auflösungsmultiplikator.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Scharfe). Der Filter verwendet den kontrastadaptiven Schärfungsalgorithmus (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Vergleichen Sie beide Hälften eines einzelnen Frames. Wenn helle Halos oder Geräusche auftreten, reduzieren Sie den Wert. Schärfen betont bestehende Kanten und kann fehlende Texturdetails nicht wiederherstellen.</p>

<p>Die Filterung kann ausgeschaltet oder auf 2x, 4x, 8x oder 16x eingestellt werden. Wenn <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> ausgeschaltet ist, wählen Sie ein <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA-Level von 1 bis 4 oder schalten Sie es aus. Eine Schärfe von 0% deaktiviert <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Die Schattenqualität kann unabhängig eingestellt werden.</p>

#### Bildeinstellungen wählen

<p><strong>Vorgeschlagene Reihenfolge.</strong> Prüfe zuerst die Fenstereinstellungen und die angestrebte Bildrate. Miss die Bildzeit in einer Szene. Passe interne Auflösung, Filterung und <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> einzeln an und stelle danach die Schärfe ein. So kannst du Änderungen am Detailgrad besser von Änderungen am Kantenkontrast unterscheiden.</p>

<p><strong>So funktioniert <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> Der Algorithmus erkennt Kanten aus Luminanzunterschieden und verwendet dann nahe gelegene Kanten und Nachschlagetabellen, um Mischgewichte zu berechnen. Der letzte Durchgang vermischt benachbarte Pixel mit diesen Gewichten. Das Anbringen eines starken Schärfens danach kann Kanten wieder betonen.</p>

<p><strong>Grenzen des Vergleichs.</strong> Im Vorschaubild erkennst du feine Details. Starte einen Level, um Bewegungen, Eingabeverzögerungen und gelegentliche Ruckler zu beurteilen. Die Werte in der Vorschau geben nicht die Leistung deines PCs wieder.</p>

#### Leistungswerte anzeigen und verstehen

<p><strong>Ansicht auswählen.</strong> „Nur FPS“ eignet sich für einen dauerhaft eingeblendeten Zähler. Die kompakte Ansicht zeigt zusätzlich die Gleichmäßigkeit der Bildausgabe. Die System- und Detailansichten helfen beim Vergleich von Auslastung und Zeitwerten. Das Diagramm „Bildabstände“ zeigt Schwankungen der Bildzeit.</p>

<p><strong>Werte interpretieren.</strong> Bei konstanten 60 fps stehen pro Bild etwa 16,7 ms zur Verfügung, bei 30 fps etwa 33,3 ms. Spitzen zeigen längere Bildzeiten an. Der Wert „1% low“ macht kurze Einbrüche sichtbar, die im Durchschnitt untergehen können.</p>

<p><strong>Vorschau und Messung.</strong> Der Launcher zeigt Beispielwerte, damit du Position und Größe einstellen kannst. Echte Messwerte siehst du im Spiel. Vergleiche dieselbe Szene unter ähnlichen Bedingungen und ändere jeweils nur eine Einstellung.</p>

<p>Verdeckt der Zähler die Minikarte? Öffne im Overlay „Anzeige“. Unter „Leistungsanzeige“ kannst du den Zähler horizontal oder vertikal verschieben und die Größe auf 75–150 % einstellen. Wähle „Aus“, um ihn auszublenden.</p>
</details>

<details open><summary><strong>🔊 Audiokanäle und Einstellungen nach Profil</strong></summary>

#### Audio, Samples und Synchronisation

<p><strong>Output.</strong> Auto folgt während des Spiels dem Standard-<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Ausgang. Wenn der Anschluss des Kopfhörers diesen Standard ändert, wechselt der Sound ohne Neustart. Das Icon zeigt den Gerätetyp an. Um eine Ausgabe weiterhin zu verwenden, wählen Sie sie nach Namen aus. Verwenden Sie die Pfeile, um die Liste zu aktualisieren.</p>

<p><strong>Lautstärkepegel.</strong> Master-Volume kontrolliert das Gesamtniveau. Effekte, Stimmen und Musik haben getrennte Kontrollen. Das Anheben einer Kategorie kann den Sound nicht wiederherstellen, während die Master-Ebene Null ist. Überprüfen Sie nach dem Ausstecken der Kopfhörer die Ausgabe des Spiels und die Einstellung im Volume Mixer. Jeder Ausgang kann einen anderen Stummzustand haben.</p>

<p><strong>Vorschau.</strong> Verwenden Sie die Lautsprechertasten, um Kategorien zu vergleichen. Die russische Schnittstelle verwendet ein russisches Voice-Sample. Alle anderen Schnittstellensprachen verwenden das englische Sample. Die Vorschau von Audio lässt die Spielsprache unverändert. Ein Film-Soundtrack kann bereits Sprache, Musik und Effekte miteinander mischen.</p>

<p><strong>Synchronisation.</strong> Der Offset verschiebt Audio relativ zu Video in Millisekunden. Nehmen Sie kleine Anpassungen vor und vergleichen Sie das gleiche Ereignis. Überprüfen Sie erneut nach dem Wechsel des Ausgabegeräts. Menu-Musik hat ein eigenes Volumen. Das Stummschalten des Spielers hält die Strecke am Laufen. · <a href="#menümusik">Menümusik</a></p>

#### Spieleinstellungen auf dem PC

<p><strong>Display</strong> wählt den Bildschirm für das Fenster aus. Die Rendervorrichtung zieht die Rahmen. Die Renderauflösung legt die Bildgröße fest, bevor sie das Display erreicht.</p>

<p><strong>Anzeige und Grafik.</strong> Unter „Anzeige“ stellst du Fenstermodus, Bildrate, Sichtfeld und Farben ein. Unter „Grafik“ findest du Renderauflösung, Texturfilterung, Kantenglättung und Nachschärfung.</p>

<p><strong>Steuerung.</strong> Belege Tastaturtasten, Maustasten und das Mausrad mit Aktionen. Wähle ein Controller-Layout und passe Sticks und Vibration an. Die Tastenhinweise richten sich nach dem gewählten Gerät und der aktuellen Belegung. Die Vibration hängt von der Hardware und der Verbindungsart ab.</p>

<p><strong>HUD-Editor.</strong> Wähle einen Modus und eine Szene. Verschiebe Elemente in der Vorschau, ändere ihre Größe oder blende sie ein und aus. Markiere häufig verwendete Elemente mit einem Stern und vergleiche deine Anordnung mit dem Original.</p>

<p><strong>Audio und Leistungsanzeige.</strong> Stelle die Gesamtlautstärke und die Lautstärke der einzelnen Audiokategorien ein. Wähle zwischen einem einfachen FPS-Zähler und einer detaillierten Anzeige der Bildzeiten. In der Vorschau kannst du die Anzeige verschieben und ihre Größe ändern.</p>

<p><strong>Profile.</strong> Einstellungen, Spielstände, lokale Trophäen und Statistiken werden für jeden Spieler getrennt gespeichert. Exportiere dein Profil, um es zu übertragen. Spielmodifikatoren können den Fortschritt beeinflussen. Sichere daher vorher dein Profil.</p>
</details>

<details open><summary><strong>🎮 Bindungen und Geräteaufforderungen</strong></summary>

#### Overlay-Taste und Eingabegerät

<p>Wähle unter „Steuerung“ dein Gerät aus. Öffne „Overlay-Taste“ und wähle „Öffnen / schließen“. Drücke die gewünschte Taste auf der Tastatur oder dem Controller.</p>

<p>Mit den Achsen der Analogsticks, dem Mausrad oder den Maustasten kannst du das Overlay nicht ein- oder ausblenden. Wähle eine freie Taste, damit du das Overlay beim Spielen nicht versehentlich öffnest.</p>

<p>Wenn die Taste nicht funktioniert, prüfe die Eingabequelle. Tastatur, Gamepad und benutzerdefiniertes Gerät haben jeweils eine eigene Belegung. Das Symbol neben der Taste stellt die Standardbelegung wieder her.</p>

#### Aktionen, Belegung und Symbole

<p>Suche die Aktion unter „Steuerung“ nach ihrem Namen. Die Belegung kann für Tastatur und Maus, Gamepad und benutzerdefiniertes Gerät unterschiedlich sein. Orientiere dich bei Anleitungen am Namen der Aktion.</p>

<p>Das Symbol neben „Pause“ zeigt die Belegung für die gewählte Eingabequelle. Wenn du den Symbolsatz wechselst, ändern sich die Tastenhinweise. Wähle die Aktion aus, um ihr eine andere Taste zuzuweisen.</p>

<p>Weicht ein Tastenhinweis ab, prüfe dein Profil und das zuletzt im Modus „Auto“ verwendete Gerät. Vergleiche die Belegung unter „Steuerung“ mit dem Hinweis im HUD. Das Overlay hat eine eigene Aktion „Öffnen / schließen“.</p>
</details>

<details open><summary><strong>🧩 Eingabegeräte, HUD und Tastenaufforderungen</strong></summary>

#### Tastatur, Maus und Tastenhinweise

<p><strong>Tasten neu belegen.</strong> Wählen Sie ein Eingabegerät und eine Aktion aus und drücken Sie dann die gewünschte Taste oder Taste. Drehen Sie das Rad, um das Scrollen zu binden. Beide Richtungen teilen sich eine Bindung. Middle-Click ist eine separate Eingabe. Prüfen Sie, ob verwandte Aktionen nach Änderungen zugänglich bleiben.</p>

<p><strong>Kontext der Aktion.</strong> Kurzes Drücken und Gedrückthalten können verschiedene Aktionen auslösen. So hängen Nachladen und Interagieren von der Druckdauer ab. Auf der Tastatur lässt sich zum Hinlegen eine eigene Taste belegen.</p>

<p><strong>Beschriftungen.</strong> Die Tastenhinweise richten sich nach dem aktiven Layout. Bei einem unerwarteten Symbol prüfe Profil, Eingabegerät und gespeicherte Änderungen. Die Größe der HUD-Symbole ist unabhängig von der Tastenbelegung.</p>

<p>„Auto“ wechselt zum aktiven Eingabegerät. Drücke eine Taste oder bewege die Maus und betätige dann eine Gamepad-Taste oder einen Stick. Beobachte die Tastenhinweise. Bewegungen verschiedener Geräte werden nicht addiert. Wähle für andere Geräte „Benutzerdefiniertes Gerät“ und belege die Tasten sowie beide Richtungen jeder Achse.</p>

<p>Erweitern Sie im Overlay die vordere oder hintere Konsolenansicht und klicken Sie auf einen hervorgehobenen Bereich, um zu seiner Aktionsgruppe zu springen. Um nur eine Bindung wiederherzustellen, klicken Sie mit der rechten Maustaste auf die geänderte Zeile und wählen Sie Bindung zurücksetzen.</p>

#### Controller, Sticks, Bewegungssensoren und Vibration

<p><strong>Tastenlayout.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box und <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console ändern die Tastensymbole. Die gewählte Farbe zeigt den Verbindungsstatus und die verfügbaren Funktionen an. Drückst du eine Taste, werden die zugehörigen Aktionen hervorgehoben. Die Grafik zeigt die Bewegungen der Sticks.</p>

| Symbolfamilie | Beispiele |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Spielstation | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Spielbox | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Konsole | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Geräteinformationen.</strong> Zur Auswahl des aktiven Controllers ermittelt der Launcher mit <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> die ID, die Gerätefamilie, die Verbindungsart und die Unterstützung für Vibration und Gyroskop. Die Diagnose verwendet Achsenwerte und Tastenzustände. Der Gyroskoptest misst die Winkelgeschwindigkeit um drei Achsen. Diese Daten werden auf deinem PC verarbeitet.</p>

<p><strong>Eingabetests.</strong> Wählen Sie in Controls den angeschlossenen Controller aus. Verwenden Sie Test-Sticks mit den Sticks in Ruhe, dann bewegen Sie sie durch ihre volle Reichweite. Wenn Test-Gyroskop verfügbar ist, überprüfen Sie die Messwerte, während der Controller noch ist, und kippen Sie ihn dann. Das Ändern des Tastenlayouts kann einen fehlenden Sensor nicht aktivieren.</p>

<p><strong>Vibration.</strong> Halten Sie das Launcher-Programm im Fokus. Aktivieren Sie Vibrationen, wählen Sie eine geringe Stärke über Null und wählen Sie einmal Testvibration. Warten Sie, bis der Button wieder verfügbar ist. Wenn es beim Wechseln der Verbindungen verschwindet, prüfen Sie, ob die neue Verbindung die Vibrationsunterstützung meldet. Vergleichen Sie den Test mit einem bestimmten In-Game-Ereignis und melden Sie die beiden Ergebnisse separat. Stärke gilt für lokale Spielereignisse. Motor- und Effektunterstützung hängen vom Controller und der Verbindung ab. · <a href="../SUPPORT.md#controller-überprüfen">Berichten Sie die beiden Ergebnisse getrennt</a></p>

<p>Die Namen bezeichnen Layoutfamilien. Welche Achsen, Tasten und Sensoren verfügbar sind, hängt von der Erkennung durch <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows und <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ab. Für den <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller ist ein passender Treiber oder Adapter nötig. Ein einzelner <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> hat nur einen Stick. Verwende ein Paar, das als ein Gamepad erkannt wird.</p>

#### HUD-Editor, Favoriten und Voreinstellungen

<p><strong>Szenenauswahl.</strong> Wähle „Operationen“, „Zeitprüfungen“ oder „Feinde“. Klicke auf ein Vorschaubild oder verwende die Pfeile. Im Vergleich siehst du das Originalbild neben deinem Entwurf. Ein Wechsel der Vorschau startet keine Mission und schaltet sie auch nicht im Profil frei.</p>

<p><strong>Katalog.</strong> Suche nach dem Namen des Elements. Mit dem Stern verwaltest du deine Favoriten, mit dem Auge die Sichtbarkeit im Spiel. Entfernst du einen Favoriten, bleibt er im Gesamtkatalog und seine Sichtbarkeit ändert sich nicht.</p>

<p><strong>Bearbeitung direkt im Bild.</strong> Wähle ein Element, verschiebe es und passe seine Größe an. Nutze das Raster und die Vollbildansicht für die genaue Platzierung. Klappe das schwebende Bedienfeld ein oder ziehe es an der Titelleiste aus dem Bearbeitungsbereich.</p>

<p><strong>Tasten und Hinweise zur Belegung.</strong> Prüfe Größe und Deckkraft der Tastensymbole, die Interaktionshinweise und den Hinweis zum Überspringen. Vergleiche kurze und lange Beschriftungen. Manche Hinweise erscheinen trotz aktivierter Anzeige erst beim entsprechenden Ereignis.</p>

<p><strong>Ein Layout speichern.</strong> Geben Sie dem Layout einen Namen und öffnen Sie dann den HUD-Editor im selben Profil erneut. Überprüfen Sie den voreingestellten Namen, die Favoriten und die Position des Floating Panels. Wenn das Launcher-Programm einen Save nicht bestätigen kann, überprüfen Sie das ausgewählte Profil, bevor Sie es erneut versuchen. Behalten Sie die vorherige Voreinstellung bei, bis Sie wissen, welches Layout aktiv ist. Bestätigen Sie vor dem Zurücksetzen, welche Voreinstellung ausgewählt ist.</p>

#### HUD-Ereignisse und Überspringen von Videos

<p><strong>Tastenhinweise.</strong> Das Aktionssymbol zeigt die aktuelle Tastenbelegung an. Verschiebe es über die zugehörige HUD-Gruppe. Lass beim Skalieren Platz für lange Namen, Zahlen und Tastensymbole. Prüfe die Anordnung in allen Spielmodi.</p>

<p><strong>Vorübergehend sichtbare Elemente.</strong> Ausrüstungswechsel, Warnungen und Interaktionen hängen vom Spielgeschehen ab. Aktivierte Elemente erscheinen, sobald das passende Ereignis eintritt. Im Editor kann ein Beispiel dauerhaft sichtbar bleiben, damit du es platzieren kannst.</p>

<p><strong>Videos.</strong> Halten Sie die angezeigte Taste gedrückt, bis der Ring voll ist, um die aktuelle Sequenz zu überspringen. Wenn Sie die Taste zu früh loslassen, wird der Countdown abgebrochen. Halten Sie sie erneut gedrückt, um den ausgeblendeten Hinweis wieder anzuzeigen.</p>
</details>

## Fehlende Statistiken verstehen

Ein Dash kann bedeuten, dass kein aufgezeichneter Wert vorhanden ist. Ein alter Save kann einem Counter vorausgehen. Ein fehlender Zeitstempel wird nicht durch das Importdatum ersetzt. Fügen Sie keine Aufschlüsselung zu dem Gesamtbetrag hinzu, den es beschreibt.

[Informationen zu Daten und Netzwerk lesen](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff) · [Fehler in der Dokumentation melden](../CONTRIBUTING.md)

---

[Erste Schritte](../README.md#erste-schritte) · [Profile verwalten](Profiles.md) · [Tracktrophäen](Profiles.md#lokale-trophäen)

[Kontroll- und Gerätebericht](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Zurück zu den Spielereinstellungen](README.md#spielereinstellungen) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
