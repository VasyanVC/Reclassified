# Leistung und Ressourcennutzung

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#tests">📊 Tests</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 🖥️ **<a href="../../../docs/guide/de.md#02-kompatibilität-und-leistung">02 Kompatibilität und Leistung</a>** — <a href="../../../docs/guide/de.md#windows-hardware"><picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows-Hardware</a> · <a href="../../../docs/guide/de.md#leistung-und-framezeit">Leistung und Framezeit</a>
- 🎮 **<a href="../../../docs/guide/de.md#04-spieleinstellungen-auf-dem-pc">04 Spieleinstellungen auf dem PC</a>** — <a href="../../../docs/guide/de.md#bildeinstellungen-wählen">Bildeinstellungen wählen</a> · <a href="../../../docs/guide/de.md#leistungswerte-anzeigen-und-verstehen">Leistungswerte anzeigen und verstehen</a>

</details>

## Einen Test auswählen

| Test | Aussage | Testumfang |
| --- | --- | --- |
| 🪟 [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher](#ressourcenverbrauch-des-launchers) | CPU-Auslastung und privater Speicher vor und nach dem Launcher-Update | Startbildschirm, „Informationen“ und minimiertes Fenster |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon im Akkubetrieb](#radeon-testreihe) | Bildzeiten beim Missionsstart | Zehn Missionen, eine Vergleichsmessung |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon im Netzbetrieb](#wiederholungstests-im-netzbetrieb) | Schwankungen zwischen Testläufen | Missionen 1 und 7 |
| 🔁 [Wiederholbarkeit](#reproduzierbarkeit-der-tests-in-mission-7) | Ob der Speicherbedarf dauerhaft geringer blieb | Mission 7, drei Testläufe |
| 💡 [Beleuchtungsvergleich](#beleuchtungstest-in-mission-1) | Durchschnittliche Bildzeit und langsame Einzelbilder nach einer Änderung am Rendering | Mission 1, zwei Vergleichspaare |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operation-1) | Bildraten mit zwei Voreinstellungen | Früherer Test mit Operation 1 |

*Vergleiche zuerst die [Testhardware mit deiner eigenen](Installation.md#den-eigenen-pc-vergleichen). Ergebnisse mit unterschiedlichen GPUs, Energiemodi und Versionen sind nicht direkt vergleichbar.*

<sub>[Zwei Testläufe vergleichen](Comparison.md) · [Overlay](#leistungseinbußen-durch-das-overlay) · [Launcher](#messungen-am-launcher) · [Speicherplatz](#lokaler-speicher)</sub>

**Wie viel Arbeitsspeicher benötigt der Launcher?** Vergleiche [CPU-Auslastung und privaten Speicher](#ressourcenverbrauch-des-launchers) bei sichtbarem und minimiertem Launcher. Das Spiel hat einen eigenen Speicherbedarf. Bei einem früheren Test wurden die Browserprozesse während des Spiels beendet. Die verbleibende Launcher-Shell belegte 24,8–25,9 MiB im Arbeitsspeicher, ohne das Spiel und dessen Hilfsprozess. [Siehe die früheren Messungen während des Spiels](#was-nach-auswahl-von-spielen-aktiv-bleibt).

**Läuft das Spiel mit einer neuen Version anders?** [Vergleiche zwei Durchläufe derselben Szene](Comparison.md) und notiere die letzte Version, die funktioniert hat. Eine einzelne lange Bildzeit ist eine Untersuchung wert, belegt aber noch keine Verschlechterung.

## Radeon-Testreihe

15. Dezember 2026 · PCSB00232 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Laptop im Akkubetrieb · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15,24 FPS** bei 2.400 Bildern · **65,61 ms** pro Bild · **6 Bilder** innerhalb der Zielzeit von 16,67 ms.

Die aktualisierte Version erreichte in jeder getesteten Mission im Durchschnitt weniger als 60 FPS. Die Messungen erfassen nur die ersten Augenblicke von zehn Missionen. Sie belegen nicht, dass sich diese Missionen abschließen lassen. Beim [früheren Test mit Operation 1](#operation-1) wurden ein anderer Grafikprozessor und ein anderes Messzeitfenster verwendet.

![Mittelwert und 99. Perzentil der Bildzeiten. Die mittleren Zeitabstände liegen zwischen 56,7 und 80,6 ms.](Campaign.svg)

[Alle 11 Stichproben ansehen](Campaign.csv) · [Eigene Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen)

**Diagramm lesen.** Jeder Punkt steht für den mittleren Bildabstand. Die weiße Markierung zeigt p99, die Bildzeit, die 99 % der Messwerte nicht überschreiten. Die Level-IDs folgen der Reihenfolge der Aufzeichnung. Je länger die Linie, desto stärker weichen langsame Bilder vom Durchschnitt ab.

<details>
<summary>Eine Mission suchen oder beide Versionen vergleichen</summary>

Öffne die CSV-Datei auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub und filtere nach <code>Mission_01</code>. Wähle eine Zeilennummer aus, um die zugehörige Messung zu teilen. Filtere nach „<code>Aktualisiert</code>“, um die Ausgangsversion auszublenden.

Bei diesem Test im Akkubetrieb gibt es nur für die erste Mission eine Vergleichsmessung der Ausgangsversion. Der Durchschnitt stieg von 12,391 auf 12,411 FPS, p99 von 116,735 auf 118,321 ms. Ein einzelner Durchlauf je Version unter leicht unterschiedlicher Last belegt weder eine Beschleunigung noch eine Verschlechterung.

</details>

<details>
<summary>Testbedingungen und Grenzen der Messungen</summary>

- Die <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Werte der ausführbaren Dateien beginnen mit <code>2e8afce3</code> (Ausgangsversion) und <code>acc91ec3</code> (aktualisierte Version). Beide Versionen wurden direkt mit einem isolierten Profil gestartet. Der Ton war stummgeschaltet, Videos wurden übersprungen und die Netzwerkfunktionen waren deaktiviert.
- Beide Versionen nutzten den FIFO-Ausgabemodus, eine Renderskalierung von 2×, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA auf Stufe 2 und 16× anisotrope Filterung. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR und Frame Generation waren ausgeschaltet.
- Jeder Eintrag umfasst die Bilder 2201–2440. Das Messfenster endet vor dem Bildschirm für einen erneuten Versuch, der auf der ersten Route später erscheint. Jedes neue Spielbild zählt einmal. Die Gesamtbildrate in FPS ergibt sich aus der Bildzahl geteilt durch die gesamte verstrichene Zeit in Sekunden.
- Die CSV-Datei enthält die Anzahl der Bilder innerhalb der Zielzeit, die 3D-Auslastung der GPU und den vom Prozess belegten physischen Speicher in MiB. Aus der GPU-Auslastung allein lässt sich der Aufwand für einen einzelnen Effekt nicht bestimmen.

</details>

## Wiederholungstests im Netzbetrieb

15. Dezember 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Netzbetrieb · Renderskalierung 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA auf Stufe 2 · Fenster mit 1920 × 1080 Pixeln. Pro Durchlauf wurden 240 Bilder erfasst. Vergleiche die Werte innerhalb einer Zeile. Für die [Messungen im Akkubetrieb](#radeon-testreihe) gab es eine eigene Vergleichsmessung.

| Mission | FPS der Ausgangsversion | FPS nach dem Update | FPS bei Wiederholung | Bilder innerhalb von 16,67 ms in allen drei Durchläufen zusammen |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11,98 | 11,84 | 14,93 | 0 von 720 |
| 7 | 14,55 | 17,12 | 17,61 | 3 von 720 |

**Mission 7** lief in beiden Tests der aktualisierten Version schneller. In Mission 1 unterschieden sich Kampfverlauf und Kamerabewegungen. Im ersten Durchlauf nach dem Update fiel die p95-Bildzeit schlechter aus (118,38 ms gegenüber 100,25 ms). Auf keiner der beiden Routen hielt das Spiel durchgehend 60 FPS. Aus diesen kurzen Tests lässt sich weder die Leistung über die gesamte Kampagne noch die Akkulaufzeit ableiten.

[Eigene Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen) · [Regression melden](Reports.md#hat-es-vorher-funktioniert)

### Reproduzierbarkeit der Tests in Mission 7

15. Dezember 2026 · Separater Test im Netzbetrieb · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

In jedem Durchlauf wurden zu Beginn von Mission 7 bei skriptgesteuerten Eingaben und bereits gefülltem Shader-Cache 240 aufeinanderfolgende Bilder erfasst. Für diese Tests gab es eine eigene Ausgangsmessung. Vergleiche die drei folgenden Spalten nur untereinander und ziehe die früheren Missionsmessungen nicht zum Vergleich heran.

| Messgröße | Ausgangsversion | Letzte Testversion | Wiederholung mit derselben Version |
| --- | ---: | ---: | ---: |
| 🎞️ Durchschnittliche FPS | 15,35 | 15,55 | 15,51 |
| Mittlere Bildzeit | 65,16 ms | 64,31 ms | 64,48 ms |
| 99. Perzentil der Bildzeiten | 71,94 ms | 67,92 ms | 67,42 ms |
| 3D-Auslastung der GPU | 99,25% | 99,04% | 98,93% |
| Arbeitssatz des Prozesses | 2.707 MiB | 2.559 MiB | 2.716 MiB |

**Was hat sich geändert?** Die beiden letzten Durchläufe erreichten zusammen durchschnittlich 15,53 FPS. Beide verfehlten die Zielzeit von 16,67 ms pro Bild für 60 FPS. Der geringere Speicherbedarf im ersten Durchlauf bestätigte sich bei der Wiederholung nicht. Da die Kamera am Ende der Wiederholung einen anderen Blickwinkel hatte, belegen die Ergebnisse keine allgemeine Beschleunigung.

[Versionen vergleichen](Comparison.md#zwei-testläufe-vergleichen) · [Diagramm zum Test im Akkubetrieb](#radeon-testreihe)

## Beleuchtungstest in Mission 1

**15. Dezember 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · Renderskalierung 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA auf Stufe 2

Pro Durchlauf wurden beim Start der ersten Mission 240 Bilder erfasst. Grafikeinstellungen und Eingabefolge blieben gleich. Die Anzahl der Zeichenaufrufe schwankte leicht. Beim zweiten Vergleichspaar war die Reihenfolge umgekehrt. Die aktualisierte Version lief zuerst.

| Aufzeichnung der GPU-Fences | Durchschnittliche FPS | Mittlere Bildzeit | p95-Bildzeit | p99-Bildzeit |
| --- | ---: | ---: | ---: | ---: |
| Ein | 13,69 → 15,19 | 73,07 → 65,85 ms | 95,61 → 75,58 ms | 108,80 → 93,44 ms |
| Aus | 14,32 → 15,24 | 69,85 → 65,60 ms | 83,70 → 88,15 ms | 104,59 → 98,40 ms |

**Lies jede Zeile von der Ausgangsversion zur aktualisierten Version.** Kürzere Bildzeiten sind besser. Der Durchschnitt verbesserte sich in beiden Vergleichspaaren. Bei ausgeschalteter Aufzeichnung stieg das 95. Perzentil jedoch um 4,45 ms. In keinem der beiden Durchläufe mit der aktualisierten Version lag auch nur ein Bild innerhalb der Zielzeit von 16,67 ms für 60 FPS.

<sub>Das Ergebnis von 15,24 FPS bei ausgeschalteter Aufzeichnung und der [Durchschnitt über zehn Missionen im Akkubetrieb](#radeon-testreihe) stimmen nach dem Runden überein. Sie stammen aus verschiedenen Tests.</sub>

## Operation 1

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Test vom 6. Dezember 2026. Build 40124763, Renderskalierung 2×, FIFO-Ausgabemodus, Zielwert 60 FPS. In 42 Durchläufen wurden 18 Einstellungskombinationen getestet. Pro Durchlauf wurden die Bilder 2201 bis 2800 erfasst, insgesamt 25.200 Bilder. Der folgende Vergleich zeigt die höchste und die niedrigste Einstellung. Der dokumentierte Testlaptop verfügt über einen <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, eine <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU mit 8 GB VRAM, 16 GB RAM und <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB RAM](ROADMAP.md#4-leistung-eines-pcs-mit-8-gb-ram-messen)** · Für ein System mit 8 GB RAM liegt kein Benchmark vor.

Die zweite Spalte zeigt die Anzahl der Durchläufe pro Grafikprofil. In den folgenden Spalten steht jeweils der Median der Messwerte aus diesen Durchläufen. Der Wert „1% low“ gibt Aufschluss über langsame Bilder. Innerhalb eines Durchlaufs bezeichnet p99 die Bildzeit, die 99 % der Messwerte nicht überschreiten. RSS gibt den vom Prozess belegten physischen Speicher an. Die CPU-Auslastung des Systems umfasst auch andere Prozesse. Die Zahlen beziehen sich auf die Spielszene. Sie beschreiben nicht den Launcher im Einzelbetrieb.

| Grafikprofil | Durchläufe | FPS | 1% low (FPS) | p99 ms | CPU (System) | GPU 3D | RSS MiB | Dedizierter VRAM (MiB) |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Höchste | 5 | 60,00 | 52,38 | 17,90 | 10,38% | 36,62% | 921,16 | 794,18 |
| Niedrigste | 3 | 59,90 | 40,48 | 19,20 | 10,06% | 33,48% | 937,67 | 822,61 |

Bei der höchsten Einstellung lag die Bildrate in fünf Durchläufen zwischen 57,41 und 60,00 FPS. Der schwächste Wert für „1% low“ betrug 16,02 FPS. Die Zahl der Messungen unterschied sich zwischen den Voreinstellungen und in beiden Fällen war die Bildrate begrenzt. Daraus lässt sich nicht schließen, dass eine höhere Qualität zu mehr Leistung führt.

## Leistungseinbußen durch das Overlay

### Wiederholter Test am Titelbildschirm

15. Dezember 2026 · PCSB00232 1.02 · aktualisierte <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version · 960 × 544 · FIFO · stummgeschalteter Ton · Netzbetrieb. Auf dem Laptop mit <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS wechselte der Tester zweimal zwischen Titelbildschirm und Trophäenansicht. Die Werte je Zustand sind Mittelwerte aus zwei Messfenstern von jeweils etwa 12 Sekunden. Die ersten vier Sekunden nach jedem Wechsel blieben unberücksichtigt.

| Spiel und Hilfsprozess der Konsole | CPU | GPU | Arbeitssatz | Privater zugesicherter Speicher |
| --- | --- | --- | --- | --- |
| Overlay geschlossen | 2,89% | 13,87% | 811,7 MiB | 1306,9 MiB |
| Trophäenansicht geöffnet | 3,05% | 13,93% | 813,3 MiB | 1308,2 MiB |

Die CPU-Auslastung bezieht sich hier auf die Gesamtleistung des Rechners. Aus den gerundeten Anzeigewerten ergibt sich beim Öffnen des Overlays ein Anstieg um 0,16 Prozentpunkte bei der CPU, 0,06 Prozentpunkte bei der GPU und 1,6 MiB beim belegten physischen Speicher. Die ungerundeten Messwerte ergeben 0,15 Prozentpunkte, 0,06 Prozentpunkte und 1,5 MiB. Dieser Test mit einem statischen Menü erlaubt keine Vorhersagen zur Bildrate in Missionen oder zur Akkulaufzeit.

### Frühere Einzelmessung

15. Dezember 2026 · Ein Vorher-Nachher-Vergleich bei 960×544 mit stummgeschaltetem Ton. Jeder Zustand wurde fünf Sekunden lang gemessen. Das geöffnete Overlay zeigte die Trophäen auf demselben Titelbildschirm. Die CPU-Auslastung wurde für den gesamten Spielprozess gemessen. Dabei entspricht ein logischer Kern 100 %. Der frühere Szenentest bezog sich auf die CPU-Auslastung des gesamten Systems.

| Zustand | CPU vorher | CPU nachher | RSS vorher (MiB) | RSS nachher (MiB) |
| --- | --- | --- | --- | --- |
| Geschlossen | 29,1% | 35,6% | 822,2 | 814,5 |
| Offen | 46,9% | 34,4% | 862,0 | 817,7 |
| Wieder geschlossen | 35,0% | 27,5% | 853,4 | 817,7 |

Bei geöffnetem Overlay war im zweiten Durchlauf weniger physischer Speicher belegt. Bei geschlossenem Overlay stieg der erste CPU-Messwert, während der letzte sank. Dieses kurze Messpaar belegt weder eine typische Entlastung der CPU noch eine Änderung der Bildrate oder einen Vorteil für die Akkulaufzeit.

## Messungen am Launcher

### Ressourcenverbrauch des Launchers

29. Dezember 2026 · Interne Versionen für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Diese kurzen Tests vergleichen den vorherigen und den aktualisierten Launcher auf demselben Laptop im Netzbetrieb. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 nutzte die integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU mit <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Bei beiden Versionen betrug der sichtbare Bereich 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS-Pixel bei 140 % Skalierung. Jeder Wert ist der Median aus vier Durchläufen. Die Reihenfolge ist vorherige → aktualisierte Version.

| Zustand des Launchers | CPU (% eines logischen Prozessors) | Privater zugesicherter Speicher (MiB) |
| --- | --- | --- |
| Startbildschirm, Musik läuft | 42,22% → 15,61% | 291,5 → 285,3 |
| Startbildschirm, Musik stummgeschaltet | 16,47% → 9,60% | 283,5 → 282,3 |
| Informationen, 2–10 s | 7,12% → 3,80% | 371,9 → 390,4 |
| Informationen, 12–20 s | 2,73% → 4,39% | 318,2 → 328,9 |
| Minimiert nach einer verzögerten Anfrage | 1,64% → 0,31% | 294,9 → 261,2 |
| Startbildschirm, Musik läuft wieder | 41,67% → 16,62% | 332,0 → 344,9 |
| Informationen, zweiter Aufruf | 1,48% → 1,48% | 340,7 → 314,1 |
| Startbildschirm, Musik erneut stummgeschaltet | 18,34% → 9,21% | 321,8 → 311,0 |

Der Median der CPU-Auslastung sank in 4 von 4 Vergleichen auf dem Startbildschirm. Der Median des privaten zugesicherten Speichers stieg in 3 von 8 gemessenen Zuständen. Die Zählung beruht auf den gerundeten Medianen in der Tabelle. Gemessen wurden unter anderem der erste Aufruf von „Informationen“ und ein späterer Aufruf in derselben Sitzung.

In einem separaten Test schloss der Menüplayer seinen Audiokontext etwa 15,0 Sekunden nach dem Stummschalten. Die Wiedergabeposition lief weiter. Nach dem Aufheben der Stummschaltung setzte die Wiedergabe nahe der erwarteten Position ein. Das Schließen des Audiokontexts garantiert nicht, dass die Speichernutzung unter <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows sofort sinkt. Verhindert eine ausstehende Anfrage beim ersten Versuch das Anhalten des Browsers, versucht es der Launcher erneut. Beim ersten Minimieren und Wiederherstellen des Fensters protokollierte der Launcher vor der Änderung in 0 von 4 Durchläufen das Anhalten von <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2, danach in 4 von 4.

<details>
<summary>Spannweiten der Messwerte und Testmethode</summary>

| Zustand des Launchers | Messgröße | Spannweite vor dem Update | Spannweite nach dem Update |
| --- | --- | --- | --- |
| Startbildschirm, Musik läuft | CPU (%) | 35,73–43,33 | 14,98–16,69 |
| Startbildschirm, Musik läuft | Privater zugesicherter Speicher (MiB) | 290,4–292,3 | 283,9–286,4 |
| Startbildschirm, Musik stummgeschaltet | CPU (%) | 14,83–17,64 | 9,05–10,45 |
| Startbildschirm, Musik stummgeschaltet | Privater zugesicherter Speicher (MiB) | 281,9–285,8 | 277,7–284,4 |
| Informationen, 2–10 s | CPU (%) | 5,07–8,58 | 2,73–5,46 |
| Informationen, 2–10 s | Privater zugesicherter Speicher (MiB) | 309,8–427,4 | 356,9–423,5 |
| Informationen, 12–20 s | CPU (%) | 1,76–9,17 | 1,76–8,39 |
| Informationen, 12–20 s | Privater zugesicherter Speicher (MiB) | 298,9–342,7 | 301,1–329,6 |
| Minimiert nach einer verzögerten Anfrage | CPU (%) | 0,78–2,50 | 0,16–0,78 |
| Minimiert nach einer verzögerten Anfrage | Privater zugesicherter Speicher (MiB) | 290,1–297,2 | 253,0–269,5 |
| Startbildschirm, Musik läuft wieder | CPU (%) | 38,39–43,54 | 15,14–20,12 |
| Startbildschirm, Musik läuft wieder | Privater zugesicherter Speicher (MiB) | 307,4–380,4 | 302,7–394,9 |
| Informationen, zweiter Aufruf | CPU (%) | 1,09–4,53 | 0,78–3,28 |
| Informationen, zweiter Aufruf | Privater zugesicherter Speicher (MiB) | 326,8–391,4 | 312,9–316,9 |
| Startbildschirm, Musik erneut stummgeschaltet | CPU (%) | 15,29–20,76 | 7,34–10,14 |
| Startbildschirm, Musik erneut stummgeschaltet | Privater zugesicherter Speicher (MiB) | 313,6–331,4 | 307,5–316,4 |

Der Test umfasste vier Paare von Durchläufen. Jede Version kam zweimal zuerst an die Reihe. Für jeden Durchlauf legten wir ein neues lokales Profil an. Jeden Zustand des Startbildschirms und das minimierte Fenster erfassten wir jeweils 10 Sekunden lang. Beim ersten Aufruf von „Informationen“ maßen wir zweimal je 8 Sekunden lang, von 2 bis 10 Sekunden und von 12 bis 20 Sekunden nach dem Öffnen der Seite. Die erste Messung mit stummgeschaltetem Player begann 17 Sekunden nach dem Stummschalten. Um den erneuten Versuch nach dem Minimieren zu testen, plante das Skript eine simulierte Antwort für 5,1 Sekunden später ein. Nach dem Wiederherstellen des Fensters bestätigten wir, dass die simulierte Anfrage in weniger als neun Sekunden abgeschlossen war. Die 10 Sekunden lange Messung begann neun Sekunden nach dem Minimieren.

Nachdem das Fenster ein zweites Mal minimiert und wiederhergestellt worden war, maß das Skript erneut je 10 Sekunden lang auf dem Startbildschirm mit laufender Musik, beim Lesen der Informationen und nach der Rückkehr zum Startbildschirm mit stummgeschalteter Musik. Diese Messungen begannen frühestens 95 Sekunden nach Sitzungsbeginn. Die letzte Messung begann 18 Sekunden nach dem Stummschalten.

Die erste Messung auf dem Startbildschirm begann nach einer Aufwärmphase von 16 Sekunden. Die <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Jobstatistik erfasste den Startbefehl und alle daraus hervorgegangenen Prozesse, auch solche, die zwischen zwei Prüfungen starteten und endeten. Wir zogen die CPU-Zeit des Testprozesses ab. Für den privaten zugesicherten Speicher summierten wir einmal pro Sekunde die privaten Bytes der vom Startbefehl erzeugten Prozesse und ihrer Unterprozesse. Der Befehlswrapper und der Testprozess blieben dabei unberücksichtigt. Wir bestimmten zunächst den Median je Durchlauf und dann den Median dieser vier Ergebnisse. Der private zugesicherte Speicher unterscheidet sich vom belegten physischen Speicher. Kurzlebige Prozesse und Spitzen können bei solchen Stichproben unbemerkt bleiben. Ein gerundeter CPU-Wert von 0,00 % schließt kurze Aktivität nicht aus. Die Tonausgabe blieb durchgehend stummgeschaltet. Vor und nach jeder Messung auf dem Startbildschirm prüften wir den Zustand des Players und die Abspielposition, auch bei beiden Messungen mit stummgeschaltetem Player.

Um Zeigereingaben auszuschließen, starteten wir jede Version aus einer eigenen geprüften Kopie auf einem inaktiven <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Desktop. Auf dem aktiven Desktop kann der Ressourcenbedarf eines Fensters abweichen. Hintergrundaufgaben und Stromversorgung können die Messwerte beeinflussen. Das ist besonders bei überlappenden Wertebereichen zu beachten. Aus diesen Ergebnissen lassen sich weder Bildraten im Spiel noch die CPU-Auslastung des gesamten Systems oder die Akkulaufzeit vorhersagen.

</details>


<details>
<summary>Wie viel Speicher benötigt der Launcher nach Seitenwechseln?</summary>

In einem separaten Belastungstest starteten wir jede Version zweimal und riefen in jeder Sprache des Launchers neun Seiten auf. Unter „Informationen“ klappten wir alle 113 Einträge auf, bevor wir zum Startbildschirm zurückkehrten. Für beide Versionen nutzten wir denselben PC und reduzierte Animationen. Wir erzwangen keine Speicherbereinigung.

| Messzeitpunkt | Vorheriger Launcher (MiB) | Aktualisierter Launcher (MiB) |
| --- | ---: | ---: |
| Nach 72 Seitenaufrufen | 1,050,5–1,051,0 | 1,076,2–1,098,5 |
| Nach 30 Sekunden auf dem Startbildschirm | 539,1–551,9 | 548,8–556,6 |
| Nach weiteren 30 Sekunden bei minimiertem Fenster | 422,8–431,1 | 402,7–410,9 |
| 10 Sekunden nach dem Wiederherstellen des Fensters | 468,1–477,0 | 475,6–481,8 |

Jede Spanne umfasst zwei Messungen des privaten zugesicherten Speichers aller Launcher-Prozesse einschließlich <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Dieser Wert unterscheidet sich sowohl vom belegten physischen Arbeitsspeicher als auch vom belegten Videospeicher. Beide Versionen gaben nach der Rückkehr zum Startbildschirm Speicher frei. Die aktualisierte Version benötigte direkt nach dem Seitenwechsel mehr und bei minimiertem Fenster weniger Speicher. Diese kurzen Prüfungen können weder den Spitzenbedarf bestimmen noch ein Speicherleck ausschließen.

</details>

### Was nach Auswahl von „Spielen“ aktiv bleibt

Frühere <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. Dieser Test erfasste den belegten physischen Speicher. Bei geöffnetem Launcher wurden die Browserprozesse berücksichtigt, während des Spiels die verbleibende Shell.

| Zustand | Erfasste Prozesse | Belegter physischer Speicher | CPU | GPU |
| --- | --- | --- | --- | --- |
| Startbildschirm sichtbar | Shell und sechs <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Prozesse | 388,5 MiB | 0,36% | 0,07% |
| Animierte Tabwechsel | Die gleichen sieben Prozesse | 486,0 MiB | 2,54% | 3,56% |
| Nach Seitenwechsel minimiert | Die gleichen sieben Prozesse | 206,5 MiB | 0,03% | 0,00% |
| Im Spiel | Nur Shell, 12 Messungen | 24,8–25,9 MiB | — | — |
| Offline-Training | Nur Shell, 11 Messungen | 16,4–17,6 MiB | — | — |

Die ersten drei Zeilen decken jeweils ein Messfenster ab. Beim Navigationstest wurde zwischen „Ton“, „Trophäen“, „Steuerung“ und „Anzeige“ gewechselt. Bei einem separaten Starttest wurden die Browserprozesse beim Spielstart beendet. Die letzten beiden Zeilen lassen das Spiel und dessen Hilfsprozess unberücksichtigt. Ein Strich bedeutet, dass kein Wert aufgezeichnet wurde. Beim Addieren von Arbeitssätzen können gemeinsam genutzte Speicherseiten mehrfach gezählt werden. Aus diesen Zahlen lässt sich kein Mindestbedarf an RAM ableiten.

### Hilfeinhalte

In einer früheren Version wurden vier Bilder der Hilfe erst bei Bedarf geladen. Dadurch schrumpfte das Startdokument des Launchers von 4.107.148 auf 3.489.252 Byte. In sieben isolierten <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Messungen mit derselben Spracheinstellung sank der Median der Zeit für den Aufbau der Hilfeinhalte von 25,5 auf 10,6 ms. Die Messungen erfassen weder das Zeichnen auf dem Bildschirm noch den gesamten Startvorgang des Launchers. Die vollständigen Lizenztexte bleiben durchsuchbar.

In einer weiteren Version schrumpfte das Startdokument durch das Entfernen ungenutzter Beispielbilder auf 3.235.749 Byte. In der Vorschau vom 29. Dezember ist es 3.872.216 Byte groß. Es enthält die erweiterte Anleitung, aktualisierte Übersetzungen, das Entwicklerprofil und die Ehrentafel. Die früheren Zeitmessungen decken diese Änderungen nicht ab.

## Lokaler Speicher

**Planst du einen Import?** [Prüfe zuerst den Platz für temporäre Dateien](Installation.md#speicherplatz-für-das-archiv-prüfen). Die folgenden Zahlen beziehen sich auf eine vorhandene Bibliothek.

Logische Dateigrößen in MiB aus einer Entwicklungsbibliothek vom 15. Dezember. Die Zeilen können Arbeitsdaten und sich überschneidende Inhalte enthalten. Das große Arbeitsverzeichnis für PCSB00232 ist eine Besonderheit dieser Bibliothek. Die Werte geben weder die Downloadgröße noch den Mindestplatzbedarf auf dem Datenträger an.

| Edition | Grundspiel | Patch | Mit Update vorbereitet |
|---|---|---|---|
| PCSB00213 | 2286,6 | 425,1 | 2425,8 |
| PCSB00232 | 3629,1 | 363,4 | 6410,3 |
| PCSE00097 | 2239,6 | 380,2 | 2378,6 |
| PCSG00135 | 2201,8 | 345,8 | 2341,5 |

Die interne Vorschau vom 29. Dezember umfasst 1.141 Dateien mit einer logischen Gesamtgröße von etwa 2,28 GiB. Dazu gehören sechs Laufzeitumgebungen für das Spiel und rund 1,42 GiB an Webressourcen des Launchers, die größtenteils bei Bedarf geladen werden. Die Originalspieldaten und die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Systemsoftware musst du separat bereitstellen. Die Summe bezieht sich nur auf den Vorschauordner. Zum Laden von Profilen und Vorbereiten des Spiels benötigt der interne Launcher weitere Dateien außerhalb dieses Ordners. Plane zusätzlichen Platz für das Originalarchiv, temporär entpackte Dateien, Firmware, Shader-Caches und Sicherungen ein. Hardlinks können den tatsächlichen Platzbedarf auf dem Datenträger senken.

## Netzwerk und reproduzierbare Tests

Nach der Vorbereitung kannst du lokal auf deinem PC ohne eigenen <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Server spielen. Der Launcher kann die Systemsoftware von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony herunterladen und die [Unterstützerliste](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff) von <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist abrufen. In dieser Version ist kein Update-Repository eingerichtet. Externe Anleitungen öffnen sich im Browser. Der [Mehrspielermodus](ROADMAP.md#mehrspielermodus) ist geplant, ein Starttermin steht noch nicht fest. Zum Ressourcenbedarf der Server liegen keine Messwerte vor.

Notiere Titel-ID, Patch, Build, Treiber, Auflösung, Bildratenlimit, VSync und Energiemodus. Spiele zum Aufwärmen des Shader-Caches eine Runde und lege dann dieselbe Strecke zweimal zurück. Bei 30 FPS stehen pro Bild 33,3 ms zur Verfügung, bei 60 FPS etwa 16,7 ms. Ändere pro Vergleich nur eine Einstellung. Nutze das Meldeformular in der Community-Anleitung.

---

[Erste Schritte](../README.md#erste-schritte) · [Grafikeinstellungen vergleichen](PLAYER.md#grafik-und-leistung) · [Messwerte teilen](Community.md)

---

<sub>[↑ Zurück zu den Tests](README.md#tests) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
