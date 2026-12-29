# Leistung und Ressourcennutzung

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Performance.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Performance.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Performance.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Performance.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Performance.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Performance.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Performance.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Performance.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [📊 Tests](README.md#tests)</sub>

## Einen Test auswählen

| Test | Was es zeigt | Anwendungsbereich |
| --- | --- | --- |
| 🪟 [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Launcher](#ressourcenverbrauch-des-launchers) | CPU und privater Speicher vor und nach dem Update des Launcher-Programms | Home, Information und minimiertes Fenster |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon auf Batterie](#radeon-testreihe) | Frame-Zeiten bei Missionseintritt | Zehn Missionen, eine Baseline |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon auf AC power](#wiederholungstests-im-netzbetrieb) | Variation zwischen Läufen | Missionen 1 und 7 |
| 🔁 [Wiederholbarkeit](#reproduzierbarkeit-der-tests-in-mission-7) | Ob eine niedrigere Speichernutzung fortbesteht | Mission 7, drei Runs |
| 💡 [Beleuchtungsvergleich](#beleuchtungstest-in-mission-1) | Durchschnittliche und langsame Frames nach einer Rendering-Änderung | Mission 1, zwei Paare |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operation-1) | Frame-Raten bei zwei Einstellungen Presets | Historische Operation-1-Prüfung |

*Beginnen Sie mit dem Abgleich Ihrer Hardware. Ergebnisse aus verschiedenen GPUs, Power-Modi und Versionen sind nicht direkt vergleichbar.* · [Passend zu Ihrer Hardware](Installation.md#den-eigenen-pc-vergleichen)

<sub>[Zwei Testläufe vergleichen](Comparison.md) · [Overlay](#leistungseinbußen-durch-das-overlay) · [Launcher](#messungen-am-launcher) · [Lagerung](#lokaler-speicher)</sub>

**Wie viel Speicher verbraucht das Launcher-Programm?** Vergleichen Sie CPU und privaten Speicher, während das Launcher-Programm sichtbar oder minimiert ist. Das Spiel hat seine eigenen Gedächtnisanforderungen. In einem früheren Test wurden die Browserprozesse während des Spiels geschlossen. Die verbleibende Shell verwendete 24.8-25.9 MiB des Resident-Speichers, mit Ausnahme des Spiels und seines Helfers. [Siehe die früheren Gameplay-Messungen](#was-nach-auswahl-von-spielen-aktiv-bleibt). · [CPU und privates Gedächtnis](#ressourcenverbrauch-des-launchers)

**Hat eine neue Version geändert, wie das Spiel läuft?** Vergleichen Sie die gleiche Szene zweimal und notieren Sie die letzte Version, die funktioniert hat. Ein einziger langsamer Frame ist es wert, untersucht zu werden, aber er identifiziert keine Regression. · [Vergleichen Sie dieselbe Szene zweimal](Comparison.md)

## Radeon-Testreihe

15. Dezember 2026 · PCSB00232 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Laptop auf Batterie · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integriertes <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** über 2.400 Frames · **65.61 ms** pro Frame · **6 Frames** innerhalb des 16.67 ms-Ziels.

Die aktualisierte Version durchschnittlich weniger als 60 FPS in jeder getesteten Mission. Die Messungen decken nur die ersten Momente von zehn Missionen ab. Sie stellen nicht fest, dass die Missionen abgeschlossen werden können. Der frühere Operation 1-Test verwendete einen anderen Grafikprozessor und ein anderes Abtastfenster. · [Vorherige Operation-1-Prüfung](#operation-1)

![Mittelwert und 99. Perzentil der Bildzeiten. Die mittleren Zeitabstände liegen zwischen 56.7 und 80.6 ms.](Campaign.svg)

[Alle 11 Stichproben ansehen](Campaign.csv) · [Eigene Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen)

**Lesen Sie die Tabelle.** Jeder Punkt zeigt das durchschnittliche Intervall. Die weiße Markierung zeigt p99, die Frame-Zeit, bei oder unter die 99% der Proben fielen. Level-IDs folgen der Erfassungsreihenfolge. Eine längere Linie bedeutet, dass langsamere Frames sich mehr vom Durchschnitt abheben.

<details>
<summary>Finden Sie eine Mission oder vergleichen Sie die beiden Versionen</summary>

Öffnen Sie den CSV auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub und filtern Sie nach <code>Mission_01</code>. Wählen Sie eine Zeilennummer aus, um diese Messung zu teilen. Filter für <code>Updated</code>, um die Baseline auszuschließen.

Nur die erste Mission hat eine Baseline in diesem Batterietest. Der Durchschnitt bewegte sich von 12.391 auf 12.411 FPS, während p99 von 116.735 auf 118.321 ms stieg. Ein Lauf pro Version mit leicht unterschiedlichen Workloads kann keine Beschleunigung oder Regression feststellen.

</details>

<details>
<summary>Prüfbedingungen und Messgrenzwerte</summary>

- Die ausführbaren <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256-Präfixe sind <code>2e8afce3</code> (Baseline) und <code>acc91ec3</code> (aktualisiert). Beide liefen direkt mit einem isolierten profil, stummgeschaltetem audio, übersprungenen filmen und deaktiviertem netzwerk.
- Beide verwendeten FIFO-Präsentation, 2x Renderskala, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA Level 2 und 16x anisotrope Filterung. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR und Frame Generation waren ausgeschaltet.
- Jeder Eintrag umfasst die Rahmen 2201-2440. Das Fenster endet vor einem späteren Wiederholbildschirm auf der ersten Route. Jeder neue Spielrahmen zählt einmal. Insgesamt teilt FPS die Bildanzahl durch die gesamte verstrichene Zeit.
- Der CSV enthält die Frame-Anzahl im Budget, die GPU 3D-Auslastung und den Prozess-Resident-Speicher in MiB. Die GPU-Auslastung allein kann die Kosten eines bestimmten Effekts nicht identifizieren.

</details>

## Wiederholungstests im Netzbetrieb

15. Dezember 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integriert <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · AC-Leistung · 2 x Rendermaßstab · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA Level 2 · 1920 × 1080 Fenster. Jeder Durchlauf beprobt 240 Frames. Vergleichen Sie über eine Reihe. Die [Batterieproben](#radeon-testreihe) verwendeten eine separate Baseline.

| Mission | Basiswert FPS | Aktualisiert FPS | Wiederholen FPS | Innerhalb von 16.67 ms über alle drei Durchläufe |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 von 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 von 720 |

**Mission 7** lief in beiden aktualisierten Samples schneller. Mission 1 hatte unterschiedliche Kampf- und Kamerabewegungen. Der erste aktualisierte Lauf hatte eine schlechtere p95-Rahmenzeit (118.38 ms gegenüber 100.25 ms). Keine der beiden Routen hat 60 FPS aufrechterhalten. Diese kurzen Tests können die Leistung während der Kampagne oder der Batterielebensdauer nicht vorhersagen.

[Eigene Testläufe vergleichen](Comparison.md#zwei-testläufe-vergleichen) · [Regression melden](Reports.md#hat-es-vorher-funktioniert)

### Reproduzierbarkeit der Tests in Mission 7

15. Dezember 2026 · Separate AC-Leistungsprüfung · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integriert <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Jeder Lauf hat 240 aufeinanderfolgende Frames zu Beginn von Mission 7 mit Skript-Eingaben und einem warmen Shader-Cache abgetastet. Diese Läufe verwendeten eine separate Baseline. Vergleichen Sie die drei Spalten unten miteinander, nicht mit den früheren Missionsproben.

| Metrisch | Ausgangsversion | Endgültige Fassung | Gleiche Version, wiederholt |
| --- | ---: | ---: | ---: |
| 🎞️ Durchschnittlicher FPS | 15.35 | 15.55 | 15.51 |
| Mittlere Rahmenzeit | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th Perzentil Frame Time | 71.94 ms | 67.92 ms | 67.42 ms |
| GPU 3D-Auslastung | 99.25% | 99.04% | 98.93% |
| Prozessarbeitssatz | 2,707 MiB | 2,559 MiB | 2,716 MiB |

**Was hat sich geändert?** Die beiden letzten Läufe durchschnittlich 15.53 FPS zusammen. Beide verpassten das 16.67 ms Rahmenbudget für 60 FPS. Die geringere Speichernutzung im ersten Durchlauf wurde nicht auf die Wiederholung übertragen. Die Kamera endete bei der Wiederholung in einem anderen Winkel, so dass diese Ergebnisse keine allgemeine Beschleunigung darstellen.

[Wie man Versionen vergleicht](Comparison.md#zwei-testläufe-vergleichen) · [Batterieprüfstand](#radeon-testreihe)

## Beleuchtungstest in Mission 1

15. Dezember 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integriert <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2 x Rendermaßstab · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA Level 2

Jeder Lauf beprobt 240 Frames zu Beginn der ersten Mission. Die Grafikeinstellungen und die Eingabesequenz blieben gleich. Die Anzahl der Draw Calls variierte leicht. Das zweite Paar lief in umgekehrter Reihenfolge, mit der aktualisierten Version zuerst.

| GPU Zaunverfolgung | Durchschnittlicher FPS | Mittlere Rahmenzeit | p95 Rahmenzeit | p99 Rahmenzeit |
| --- | ---: | ---: | ---: | ---: |
| am | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Ausgeschaltet | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Lesen Sie jede Zeile von der Baseline bis zur aktualisierten Version.** Niedrigere Frame-Zeiten sind besser. Der Durchschnitt verbesserte sich in beiden Paaren, aber mit der Nachverfolgung stieg das 95th-Perzentil um 4.45 ms. Kein aktualisierter Lauf erzeugte einen Rahmen innerhalb des 16.67 ms Budgets für 60 FPS.

<sub>Der 15.24 FPS ergibt sich mit dem Abfahren und der Zehn-Missionen-Batterie im Durchschnitt auf den gleichen Wert. Sie stammen aus unterschiedlichen Tests. · [Zehn-Missionen-Batterie durchschnittlich](#radeon-testreihe)</sub>

## Operation 1

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Test vom 6. Dezember 2026. Build 40124763, Renderskalierung 2×, FIFO-Präsentation, Zielwert 60 FPS. In 42 Durchläufen wurden 18 Einstellungskombinationen getestet. Pro Durchlauf wurden die Frames 2201 bis 2800 gemessen, insgesamt 25.200 Frames. Der folgende Vergleich zeigt die beiden Extremwerte. Der verwendete Projektlaptop verfügt über einen <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, eine <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU mit 8 GB VRAM, 16 GB RAM und <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. Für ein System mit 8 GB RAM liegt kein Benchmark vor.

Jede Zelle ist der Median der einzelnen Laufergebnisse. Die 1% niedrig spiegelt langsame Frames. Innerhalb eines Durchlaufs ist p99 die Frame-Zeit, bei oder unter die 99% der Proben fielen. RSS misst den Resident Process Memory. Das System CPU umfasst weitere Prozesse. Diese Zahlen sind für die Spielszene, nicht für den Standalone-Launcher.

| Szeneneinstellungen | Läufe | FPS | 1% niedrig | p99 ms | System CPU | GPU 3D | RSS MiB | Dedizierte GPU MiB |
|---|---|---|---|---|---|---|---|---|
| Höchster Wert | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| niedrigste | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

Die höchste Einstellung reichte von 57.41 bis 60.00 FPS über fünf Läufe. Sein schwächstes 1% niedrig war 16.02 FPS. Die beiden Presets hatten unterschiedliche Stichprobenzahlen und waren gedeckelt. Dies zeigt nicht, dass höhere Qualität schneller ist.

## Leistungseinbußen durch das Overlay

### Wiederholter Test am Titelbildschirm

15. Dezember 2026 · PCSB00232 1.02 · Aktualisierte <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Version · 960 × 544 · FIFO · stummgeschaltetes Audio · AC Leistung. Auf dem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS-Laptop wechselte der Tester zweimal zwischen dem Titelbildschirm und dem Trophies-Panel. Jeder Zustand durchschnittlich zwei Fenster von etwa 12 Sekunden. Das Sampling übersprang vier Sekunden nach jedem Umschalten.

| Spiel- und Konsolenhelfer | CPU | GPU | Arbeitssatz | Private Verpflichtung |
| --- | --- | --- | --- | --- |
| Overlay geschlossen | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Trophäen offen | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU ist hier ein Anteil an der Gesamtkapazität der Maschine. Mit den angezeigten gerundeten Werten wurden beim Öffnen des Panels 0.16 CPU Prozentpunkte, 0.06 GPU Punkte und 1.6 MiB des Resident-Speichers hinzugefügt. Die ursprünglichen Messungen vor dem Runden ergeben 0.15-Punkte, 0.06-Punkte und 1.5 MiB. Dies ist ein statischer Menü-Test. Es kann Mission FPS oder Batterielebensdauer nicht vorhersagen.

### Frühere Einzelmessung

15. Dezember 2026 · Ein Vorher-Nachher-Lauf bei 960 × 544 mit gedämpftem Audio. Jeder Zustand wurde fünf Sekunden lang abgetastet. Das offene Panel zeigte Trophäen auf dem gleichen Titelbildschirm an. CPU wird für den gesamten Spielprozess gemessen, wobei ein logischer Kern gleich 100% ist. Der frühere Szenen-Benchmark verwendet das Ganzsystem CPU.

| Staat | CPU vor | CPU nach | RSS vorher (MiB) | RSS nach (MiB) |
| --- | --- | --- | --- | --- |
| Geschlossen | 29.1% | 35.6% | 822.2 | 814.5 |
| Offen | 46.9% | 34.4% | 862.0 | 817.7 |
| Wieder geschlossen | 35.0% | 27.5% | 853.4 | 817.7 |

Die Open-Panel-Probe verwendete im zweiten Durchlauf weniger Resident-Speicher. Die erste geschlossene CPU-Lesung ging nach oben, während die letzte nach unten ging. Dieses kurze Paar kann keine typische CPU-Einsparung, Framerate-Änderung oder Batterievorteile feststellen.

## Messungen am Launcher

### Ressourcenverbrauch des Launchers

29. Dezember 2026 · Interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 Versionen. Diese kurzen Tests vergleichen den vorherigen Launcher mit dem aktualisierten auf demselben Laptop, der an AC angeschlossen ist. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 verwendete das integrierte <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU mit <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Beide Versionen verwendeten einen 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS Pixel Viewport im Maßstab 140%. Jeder Wert ist der Median von vier Läufen, die als vorherige → aktualisiert angezeigt werden.

| Startzustand | CPU (% eines logischen Prozessors) | Private Commit (MiB) |
| --- | --- | --- |
| Zuhause, Musik spielen | 42.22% → 15.61% | 291.5 → 285.3 |
| Home, Musik gedämpft | 16.47% → 9.60% | 283.5 → 282.3 |
| Informationen, 2–10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Informationen, 12–20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Minimiert nach einer verzögerten Anfrage | 1.64% → 0.31% | 294.9 → 261.2 |
| Home Musik spielt wieder | 41.67% → 16.62% | 332.0 → 344.9 |
| Information, zweiter Besuch | 1.48% → 1.48% | 340.7 → 314.1 |
| Home, wieder stumm | 18.34% → 9.21% | 321.8 → 311.0 |

Die mittlere CPU-Nutzung fiel in 4 von 4 Homescreen-Vergleichen. Median Private Commit stieg in 3 von 8 gemessenen Zuständen. Diese Zählungen verwenden die gerundeten Mediane in der Tabelle. Die Messungen umfassen den ersten Besuch bei Information und einen Gegenbesuch später in derselben Sitzung.

In einem separaten Test schloss der Menüplayer seinen Audiokontext etwa 15.0 Sekunden, nachdem wir ihn stummgeschaltet hatten. Die Wiedergabeposition schreitet weiter voran. Unmuting nahm die Wiedergabe nahe der erwarteten Position wieder auf. Das Schließen des Audiokontexts garantiert keine sofortige Verringerung der <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Speichernutzung. Der Launcher wiederholt die Browseraussetzung, wenn eine ausstehende Anfrage den ersten Versuch verhindert. Während des ersten Minimierungs- und Wiederherstellungszyklus protokollierte das Startprogramm die <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Suspension in 0 von 4 läuft vor dem Wechsel und 4 von 4 danach.

<details>
<summary>Probenbereiche und Prüfmethode</summary>

| Startzustand | Metrisch | Vorheriger Bereich | Aktualisierte Reichweite |
| --- | --- | --- | --- |
| Zuhause, Musik spielen | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| Zuhause, Musik spielen | Private Commit (MiB) | 290.4–292.3 | 283.9–286.4 |
| Home, Musik gedämpft | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Home, Musik gedämpft | Private Commit (MiB) | 281.9–285.8 | 277.7–284.4 |
| Informationen, 2–10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Informationen, 2–10 s | Private Commit (MiB) | 309.8–427.4 | 356.9–423.5 |
| Informationen, 12–20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Informationen, 12–20 s | Private Commit (MiB) | 298.9–342.7 | 301.1–329.6 |
| Minimiert nach einer verzögerten Anfrage | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Minimiert nach einer verzögerten Anfrage | Private Commit (MiB) | 290.1–297.2 | 253.0–269.5 |
| Home Musik spielt wieder | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| Home Musik spielt wieder | Private Commit (MiB) | 307.4–380.4 | 302.7–394.9 |
| Information, zweiter Besuch | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Information, zweiter Besuch | Private Commit (MiB) | 326.8–391.4 | 312.9–316.9 |
| Home, wieder stumm | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| Home, wieder stumm | Private Commit (MiB) | 313.6–331.4 | 307.5–316.4 |

Der Test verwendete vier Läufe, wobei jede Version zweimal zuerst ging. Jeder Lauf verwendet ein neues lokales Profil. Wir haben jeden Heimatzustand und das minimierte Fenster für 10 Sekunden gemessen. Beim ersten Besuch der Information nahmen wir zwei Proben von je 8 Sekunden, von 2 bis 10 Sekunden und von 12 bis 20 Sekunden nach dem Öffnen der Seite. Das erste stummgeschaltete Sample begann 17 Sekunden nach dem Stummschalten des Spielers. Um die Wiederholung nach der Minimierung des Fensters zu testen, plante das Skript eine simulierte Antwort für 5.1 Sekunden später. Nach der Wiederherstellung des Fensters bestätigten wir, dass die simulierte Anforderung in weniger als neun Sekunden abgeschlossen war. Die 10-Sekunden-Probe begann neun Sekunden nach der Minimierung.

Nach einem zweiten Minimierungs- und Wiederherstellungszyklus maß das Skript weitere 10 Sekunden in jedem Zustand, während es Musik zu Hause abspielte, Informationen las und mit der gedämpften Musik nach Hause zurückkehrte. Diese Messungen begannen mindestens 95 Sekunden nach der Sitzung. Die letzte Probe begann 18 Sekunden nach dem Stummschalten.

Die erste Home-Screen-Probe begann nach einem 16-Sekunden-Warm-up. Die <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Jobbuchhaltung umfasste das Startkommando und seine Nachkommen, einschließlich kurzlebiger Prozesse, die zwischen den Schecks gestartet und beendet wurden. Wir subtrahierten die eigene CPU-Zeit des Testprozesses. Für privates Commit haben wir die privaten Bytes der Kindprozesse des Startkommandos und ihrer Nachkommen einmal pro Sekunde addiert. Dies schloss den Command Wrapper und den Testprozess aus. Wir nahmen den Median für jeden Lauf, dann den Median dieser vier Ergebnisse. Private Commit unterscheidet sich vom Resident Memory. Diese Proben können kurzlebige Prozesse und Peaks verpassen. Ein abgerundeter CPU-Wert von 0.00% schließt eine kurze Aktivität nicht aus. Die Audioausgabe wurde durchweg stummgeschaltet. Wir haben den Spielerzustand und die Position in der Strecke vor und nach jeder Home-Messung überprüft, einschließlich beider stummgeschalteter Samples.

Wir haben jede Version von einer separaten, verifizierten Kopie auf einem inaktiven <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Desktop ausgeführt, um die Zeigereingabe zu isolieren. Ein Fenster auf dem aktiven Desktop kann verschiedene Ressourcen verwenden. Hintergrundaufgaben und Leistungsbedingungen können sich auf die Messungen auswirken, insbesondere wenn sich Bereiche überschneiden. Diese Ergebnisse können keine Spielrahmenraten, die Gesamtsystem-CPU-Nutzung oder die Akkulaufzeit vorhersagen.

</details>


<details>
<summary>Wie viel Speicher verbraucht das Launcher-Programm nach dem Seitenwechsel?</summary>

In einem separaten Stresstest haben wir jede Version zweimal gestartet und neun Seiten in jeder Launcher-Sprache besucht. Wir haben alle 113 Einträge in Information erweitert, bevor wir nach Hause zurückkehrten. Wir haben das gleiche PC und reduzierte Bewegung in beiden Versionen verwendet. Wir haben die Müllsammlung nicht erzwungen.

| Als wir die Probe nahmen | Vorheriger Launcher (MiB) | Aktualisierter Launcher (MiB) |
| --- | ---: | ---: |
| Nach 72 Seitenbesuchen | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| Nach 30 Sekunden zu Hause | 539.1–551.9 | 548.8–556.6 |
| Nach weiteren 30 Sekunden minimiert | 422.8–431.1 | 402.7–410.9 |
| 10 Sekunden nach dem Wiederherstellen des Fensters | 468.1–477.0 | 475.6–481.8 |

Jeder Bereich zeigt zwei Beobachtungen des privaten Commits über die Launcher-Programmprozesse hinweg, einschließlich <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Private Commit unterscheidet sich sowohl von der physischen RAM-Nutzung als auch von der Verwendung von Videospeichern. Beide Versionen veröffentlichten den Speicher nach der Rückkehr nach Hause. Die aktualisierte Version verwendet mehr nur nach der Navigation und weniger, während minimiert. Diese kurzen Überprüfungen können keine Spitzennutzung feststellen oder ein Speicherleck ausschließen.

</details>

### Was nach Auswahl von „Spielen“ aktiv bleibt

Frühere <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. Bei diesem Test wurde das Resident Memory gemessen. Es zählte die Browserprozesse, während das Launcher-Programm geöffnet war, und die verbleibende Shell während des Spiels.

| Staat | Gezählte Prozesse | Bewohnergedächtnis | CPU | GPU |
| --- | --- | --- | --- | --- |
| Sichtbares Zuhause | Shell und sechs <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 Prozesse | 388.5 MiB | 0.36% | 0.07% |
| Animierte Tab-Änderungen | Die gleichen sieben Prozesse | 486.0 MiB | 2.54% | 3.56% |
| Minimiert nach der Navigation | Die gleichen sieben Prozesse | 206.5 MiB | 0.03% | 0.00% |
| Spielen | Alleine Schale, 12 Proben | 24.8–25.9 MiB | — | — |
| Offline-Training | Alleine Schale, 11 Proben | 16.4–17.6 MiB | — | — |

Die ersten drei Reihen decken jeweils ein Probenahmefenster ab. Der Navigationstest wechselte zwischen Sound, Trophies, Controls und Display. In einem separaten Starttest wurden die Browserprozesse beim Start des Spiels beendet. Die letzten beiden Reihen schließen das Spiel und seinen Helfer aus. Ein Dash bedeutet, dass kein Wert aufgezeichnet wurde. Das Hinzufügen von Arbeitssätzen kann freigegebene Seiten mehr als einmal zählen. Diese Zahlen können keine minimale RAM-Anforderung festlegen.

### Hilfeinhalte

In einer früheren Version reduzierte das Laden von vier Hilfebildern bei Bedarf das Startprogrammeingabedokument von 4.107.148 auf 3.489.252 Bytes. In sieben isolierten <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Samples mit dem gleichen Gebietsschema ging die Medianzeit für die Erstellung des Hilfeinhalts von 25.5 auf 10.6 ms. Diese Messungen schließen die Lackierung aus und messen nicht den gesamten Start des Trägers. Die vollständigen Lizenztexte bleiben durchsuchbar.

Eine andere Version reduzierte das Eingabedokument auf 3.235.749 Bytes, indem sie unbenutzte Demo-Frames entfernte. Die Vorschau vom 29. Dezember verwendet 3.872.216 Bytes. Es enthält den erweiterten Leitfaden, aktualisierte Übersetzungen, das Entwicklerprofil und das Supporter Board. Die früheren Timing-Messungen decken diese Änderungen nicht ab.

## Lokaler Speicher

Planen Sie einen Import? Überprüfen Sie zuerst den temporären Speicherplatz. Die folgenden Zahlen beschreiben eine vorhandene Bibliothek. · [Zuerst den Platz für temporäre Dateien prüfen](Installation.md#speicherplatz-für-das-archiv-prüfen)

Logische Dateigrößen in MiB, aus einer Entwicklungsbibliothek am 15. Dezember. Zeilen können Arbeitsdaten und überlappende Inhalte enthalten. Der große PCSB00232-Arbeitsbaum ist spezifisch für diese Bibliothek. Diese Werte sind keine Download-Größen oder Mindestdatenträgeranforderungen.

| Edition | Basis | Patch | Vorbereitet mit Update |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

Die interne Vorschau vom 29. Dezember enthält 1.141 Dateien mit insgesamt etwa 2.28 GiB nach logischer Größe. Dazu gehören sechs Spiellaufzeiten und ungefähr 1.42 GiB an Launcher-Webressourcen, von denen die meisten bei Bedarf geladen werden. Sie müssen die Original-Spieldaten und die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Systemsoftware separat angeben. Die Summe deckt nur den Vorschauordner ab. Der interne Launcher benötigt auch Support-Dateien außerhalb dieses Ordners, um Profile zu laden und das Spiel vorzubereiten. Ermöglichen Sie zusätzlichen Speicherplatz für das Originalarchiv, temporäre Extraktion, Firmware, Shader-Caches und Backups. Harte Links können den auf der Festplatte verwendeten Speicherplatz reduzieren.

## Netzwerk und reproduzierbare Tests

Vorbereitetes lokales Spiel läuft auf Ihrem PC ohne einen dedizierten <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Server. Der Launcher kann Systemsoftware von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony herunterladen und die Unterstützerliste von <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist abrufen. Diese Version hat kein Update-Repository konfiguriert. Externe Guides werden in Ihrem Browser geöffnet. [Multiplayer](ROADMAP.md#mehrspielermodus) ist geplant, ohne bestätigtes Startdatum. Es sind keine Server-Ressourcenmessungen verfügbar. · [Liste der Unterstützer](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)

Record Titel ID, Patch, Version, Treiber, Auflösung, Cap, VSync und Power-Modus. Erwärmen Sie die Shader und wiederholen Sie eine Route zweimal. Bei 30 FPS hat ein Rahmen 33.3 ms, bei 60 FPS etwa 16.7 ms. Ändern Sie nur eine Einstellung pro Vergleich. Verwenden Sie das Berichtsformular im Community Guide.

---

[Erste Schritte](../README.md#erste-schritte) · [Grafikeinstellungen vergleichen](PLAYER.md#grafik-und-leistung) · [Messwerte teilen](Community.md)

---

<sub>[↑ Zurück zu den Tests](README.md#tests) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
