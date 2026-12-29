# Leistungs- und Regressionstests

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Comparison.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Comparison.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Comparison.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Comparison.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Comparison.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Comparison.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [📊 Tests](README.md#tests)</sub>

[📊 Wählen Sie einen aufgezeichneten Test](Performance.md#einen-test-auswählen) · [🧮 Auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub berechnen](#auf-github-berechnen) · [🐞 Regression melden](#bei-einer-regression-in-einer-neuen-version)

## Zwei Testläufe vergleichen

Im [Batterietest](Performance.md#radeon-testreihe) hat nur Mission_01 Ergebnisse für beide Versionen. Die eingesteckten Retests decken die Missionen 1 und 7 ab. Vergleichen Sie Läufe der gleichen Mission mit der gleichen Stromquelle. Der Mission 7-Wiederholbarkeitstest hat seine eigene Baseline. · [Eingesteckte Retests](Performance.md#wiederholungstests-im-netzbetrieb) · [Wiederholbarkeitstest für Mission 7](Performance.md#reproduzierbarkeit-der-tests-in-mission-7)

Verwenden Sie die gleiche [Edition und Patch](Editions.md), Szene, Kameraposition und Eingabesequenz. Ändere eine Variable. Für einen Versionsvergleich behalten Sie die gleichen Grafikeinstellungen bei. Für einen Einstellungsvergleich behalten Sie die gleiche Version.

| Fragestellung | Lauf A | Lauf B | Aufzeichnung |
| --- | --- | --- | --- |
| Wird das Öffnen des Overlays geladen? | Titelbildschirm, Panel geschlossen | Gleicher Bildschirm, Trophäen geöffnet | CPU, GPU und Resident-Speicher für die gleichen Prozesse |
| Beeinflusst die Navigation das Launcher-Programm? | Zuhause, sichtbar | Schalten Sie Tabs in einem stetigen Tempo | Shell und alle <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 Prozesse |
| Ist eine Mission weniger reibungslos geworden? | Frühere Version | Neuere Version | Durchschnittlicher FPS, 1% niedrig und p99 Frame Time |
| Hat ein Input aufgehört zu reagieren? | Arbeitsversion | Verdächtige Fassung | Profileinstellungen, Gerät, zugeordnete Aktion und beobachtetes Ergebnis |

### Prüfung wiederholen

1. Sichern Sie Ihr Profil, bevor Sie die Versionen wechseln. Verwenden Sie ein Einwegprofil für Tests, die den Fortschritt verändern könnten. Halten Sie Ihre Backups privat.
2. Notieren Sie sich die Version, Titel ID, Spielversion, Treiber, Auflösung, Skala, Frame Cap, VSync und Power Mode. Halten Sie das Fenster sichtbar.
3. Lassen Sie Shader Vorbereitung zu beenden. Führen Sie die Route einmal zum Aufwärmen aus. Für eine First-Run-Ausgabe notieren Sie diesen ersten Durchlauf separat.
4. Wechseln Sie A, B, A, B mit gleichen Probenahmefenstern. Für den Overlay-Test überspringen Sie die ersten vier Sekunden nach jedem Umschalten und probieren Sie etwa zwölf Sekunden. · [Überlagerungstest](Performance.md#leistungseinbußen-durch-das-overlay)
5. Halten Sie jedes Ergebnis. Wenn der Spread zwischen den Wiederholungen die scheinbare Veränderung übersteigt, beschreiben Sie die Variation. Vermeiden Sie einen allgemeinen Geschwindigkeitsanspruch.

## Auf GitHub berechnen

Wenn Schreibzugriff und Aktionen aktiviert sind, öffnen Sie Aktionen → Vergleichen Sie zwei Durchläufe → Workflow ausführen. Der Workflow muss im Default Branch vorhanden sein. Wählen Sie einen vertrauenswürdigen Branch aus. Diese Berechnung verwendet nur gelieferte Zahlen. Es läuft nie das Spiel.

1. Geben Sie ein oder mehrere Paare ein. Jedes Feld nimmt A, ein Leerzeichen, dann B. Verwenden Sie bis zu acht Stellen vor dem Komma und bis zu vier Dezimalstellen. Lassen Sie Einheiten und Tausende Separatoren weg. FPS und p99 müssen positiv sein. CPU und GPU akzeptieren 0-100, und der Speicher akzeptiert null oder mehr MiB. Lassen Sie nicht gemessene Zeilen leer. Personen mit Repository-Zugriff können Workflow-Eingaben und Protokolle sehen. Geben Sie nur die Messungen ein, die Sie teilen möchten.
2. Geben Sie für das Beispiel Titelbildschirm <code>13.87 13.93</code> unter GPU und <code>811.7 813.3</code> unter Resident-Speicher ein. · [Title-Screen Beispiel](Performance.md#leistungseinbußen-durch-das-overlay)
3. Öffnen Sie den abgeschlossenen Lauf und lesen Sie die Zusammenfassung. Das Beispiel zeigt +0.06 pp und +1.6 MiB aus den angezeigten Figuren. Kein Problem oder Kommentar wird automatisch veröffentlicht.
4. Wählen Sie mit Ihren eigenen Daten Entwurf eines Vergleichs oder Entwurf einer Regression in der Zusammenfassung. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub öffnet ein editierbares Formular mit den Messungen im Ergebnisfeld. Bestätigen Sie die Einheiten, fügen Sie Versionskennungen und Wiederholungszählungen hinzu und überprüfen Sie dann den Bericht, bevor Sie ihn einreichen. Wenn das Feld leer ist, kopieren Sie die Tabelle aus der Zusammenfassung. Legen Sie das Beispiel niemals als neue Beobachtung vor.

Verwenden Sie ohne Schreibzugriff direkt Performance-Vergleich oder [Regression nach einem Update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). · [Leistungsvergleich](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Ein Formular auswählen](../SUPPORT.md#meldeformular-auswählen) · [Manuelle Berechnung](#messwerte-interpretieren).

## Messwerte interpretieren

Beispiel aus [Mission 1](Performance.md#beleuchtungstest-in-mission-1). Mit der Nachverfolgung stieg der durchschnittliche FPS von 14.32 auf 15.24, während die p95-Rahmenzeit von 83.70 auf 88.15 ms stieg. Mehr Frames pro Sekunde können im Durchschnitt immer noch längere Wartezeiten für einige Frames bedeuten.

Subtrahieren Sie A von B. Ein GPU-Wert von 13.87%, gefolgt von 13.93% ändert sich um +0.06 Prozentpunkte. Eine höhere p99-Rahmenzeit bedeutet langsamere Frames in der Nähe des Schwanzes. Eine höhere 1% niedrig in der Regel zeigt eine glattere Lieferung. Vergleichen Sie bei einer Obergrenze von 60 FPS beide Metriken, auch wenn der Durchschnitt in der Nähe von 60 bleibt.

Verwenden Sie den gleichen CPU Nenner durchweg. Ein Prozess mit einem vollständigen logischen Kern liest 100% in einem Pro-Core-Tool und etwa 8.33% einer 12-Thread-Maschine. Geben Sie maschinenweite Prozentsätze für Vergleiche ein. Lassen Sie fehlende Metriken leer.

## Bei einer Regression in einer neuen Version

Eine Regression ist ein Verhalten, das vorher funktioniert hat und jetzt fehlschlägt. Notieren Sie die letzte funktionierende Version, die Sie tatsächlich getestet haben, und die früheste fehlgeschlagene Version, die Sie getestet haben. Wenn es unerprobte Versionen dazwischen gibt, sagen Sie es. Wenn Sie nur eine Version haben, melden Sie einen Fehler. · [Melden Sie einen Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)

**Beispiel** - Eine Eingabe funktionierte bei Version A und wurde bei Version D gestoppt. Wenn B und C nie getestet wurden, melden Sie A als die letzte funktionierende Version, die Sie ausprobiert haben, und D als den frühesten Fehler, den Sie beobachtet haben. Lassen Sie die Ursache offen. Es ist keine Herabstufung oder Wiederholung eines riskanten Schritts erforderlich.

[Offene Regressionen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Regression melden](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Eine gemeldete Fehlerbehebung überprüfen](Reports.md#eine-gemeldete-fehlerbehebung-überprüfen)

| Berichtsfeld | Einschließlich |
| --- | --- |
| Umwelt | Titel ID, Patch, OS, CPU, GPU, RAM, Treiber und Power Mode |
| A und B | Build-Identifier, die einzelne Änderung und jede ungetestete Lücke |
| Stufen | Szene, Einstellungen, Aktionen, erwartetes und tatsächliches Verhalten |
| Nachweise | Beschreiben Sie für einen funktionalen Fehler die erste sichtbare Änderung. Für einen Referenzwert sind Wiederholungen, Einheiten, Probenahmedauer und Prozessumfang anzugeben. |

Entfernen Sie private Pfade und Kontonamen. Fügen Sie niemals Spielinhalte, Firmware, Schlüssel, Speicher oder Speicherabzüge an.

[Aufgezeichnete Messungen](Performance.md) · [Testverlauf](../CHANGELOG.md) · [Support](../SUPPORT.md)

---

<sub>[↑ Zurück zu den Tests](README.md#tests) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
