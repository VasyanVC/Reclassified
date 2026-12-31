# Leistungs- und Regressionstests

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#tests">📊 Tests</a></sub></p>

**Version 0.0.2 ist in Entwicklung. Die neueste verfügbare Version für Windows x64 ist 0.0.1.**<br>
🛠️ [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 🚀 **<a href="../../../docs/guide/de.md#01-überblick-und-einstieg">01 Überblick und Einstieg</a>** — <a href="../../../docs/guide/de.md#änderungen-im-spiel-prüfen">Änderungen im Spiel prüfen</a>
- 🖥️ **<a href="../../../docs/guide/de.md#02-kompatibilität-und-leistung">02 Kompatibilität und Leistung</a>** — <a href="../../../docs/guide/de.md#leistung-und-framezeit">Leistung und Framezeit</a>
- 🎮 **<a href="../../../docs/guide/de.md#04-spieleinstellungen-auf-dem-pc">04 Spieleinstellungen auf dem PC</a>** — <a href="../../../docs/guide/de.md#leistungswerte-anzeigen-und-verstehen">Leistungswerte anzeigen und verstehen</a>
- 🎛️ **<a href="../../../docs/guide/de.md#05-overlay-und-einstellungen-im-spiel">05 Overlay und Einstellungen im Spiel</a>** — <a href="../../../docs/guide/de.md#anzeige-ton-und-leistungsanzeige-im-spiel">Anzeige, Ton und Leistungsanzeige im Spiel</a>

</details>

[📊 Einen dokumentierten Test auswählen](Performance.md#einen-test-auswählen) · [🧮 Auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub berechnen](#auf-github-berechnen) · [🐞 Regression melden](#bei-einer-regression-in-einer-neuen-version)

## Zwei Testläufe vergleichen

Im [Akkubetrieb](Performance.md#radeon-testreihe) liegen nur für Mission_01 Ergebnisse beider Builds vor. Die [Wiederholungstests im Netzbetrieb](Performance.md#wiederholungstests-im-netzbetrieb) umfassen die Missionen 1 und 7. Vergleiche Durchläufe derselben Mission bei gleicher Stromversorgung. Der [Wiederholbarkeitstest für Mission 7](Performance.md#reproduzierbarkeit-der-tests-in-mission-7) hat einen eigenen Ausgangswert.

Verwende [dieselbe Edition und denselben Patch](Editions.md). Behalte Szene, Kameraposition und Eingabefolge bei. Ändere nur eine Variable. Vergleiche Builds mit identischen Grafikeinstellungen und Einstellungen mit demselben Build.

| Frage | Durchlauf A | Durchlauf B | Erfassen |
| --- | --- | --- | --- |
| Erzeugt das Öffnen des Overlays zusätzliche Last? | Titelbildschirm, Bedienfeld geschlossen | Gleicher Bildschirm, Trophäen geöffnet | CPU- und GPU-Auslastung sowie residenter Speicher derselben Prozesse |
| Wie wirkt sich die Navigation auf den Launcher aus? | Startbildschirm sichtbar | In gleichmäßigen Abständen zwischen den Tabs wechseln | Shell und alle <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Prozesse |
| Läuft eine Mission weniger flüssig? | Frühere Version | Neuere Version | Durchschnittliche FPS, 1% Low und p99-Bildzeit |
| Reagiert das Spiel nicht mehr auf eine Eingabe? | Funktionierende Version | Vermutlich betroffene Version | Profileinstellungen, Gerät, zugeordnete Aktion und beobachtetes Ergebnis |

### Prüfung wiederholen

1. Sichere vor dem Versionswechsel dein Profil. Nutze für Tests, die den Spielfortschritt verändern könnten, ein entbehrliches Testprofil. Gib deine Sicherungen nicht weiter.
2. Notiere Build, Titel-ID, Spielversion, Treiber, Auflösung, Skalierung, Bildratenlimit, VSync und Energiemodus. Lass das Fenster sichtbar.
3. Warte, bis die Shader-Vorbereitung abgeschlossen ist. Lege die Strecke einmal zum Aufwärmen zurück. Bei Problemen im ersten Durchlauf erfasse diesen getrennt.
4. Wechsle in der Reihenfolge A, B, A, B und verwende gleich lange Messfenster. Lass beim [Overlay-Test](Performance.md#leistungseinbußen-durch-das-overlay) nach jedem Umschalten die ersten vier Sekunden aus und miss dann etwa zwölf Sekunden lang.
5. Halte alle Ergebnisse fest. Ist die Streuung zwischen den Wiederholungen größer als der beobachtete Unterschied, beschreibe die Schwankungen. Leite daraus keine allgemeine Leistungssteigerung ab.

## Auf GitHub berechnen

Wenn du Schreibzugriff hast und Actions aktiviert ist, öffne Actions → Compare two runs → Run workflow. Der Workflow muss auf dem Standardbranch vorhanden sein. Wähle einen vertrauenswürdigen Branch. Die Berechnung verwendet nur die eingegebenen Zahlen und startet das Spiel nicht.

1. Gib ein oder mehrere Wertepaare ein. Schreibe in jedes Feld zuerst A, dann ein Leerzeichen und anschließend B. Verwende höchstens acht Stellen vor dem Dezimalpunkt und vier danach. Lass Einheiten und Tausendertrennzeichen weg. FPS und p99 müssen positiv sein. Für CPU und GPU gilt der Bereich 0–100, für Speicher sind Werte ab null MiB zulässig. Lass Zeilen ohne Messwerte leer. Personen mit Zugriff auf das Repository können Eingaben und Protokolle des Workflows einsehen. Gib nur Messwerte ein, die du teilen möchtest.
2. Gib für das [Beispiel vom Titelbildschirm](Performance.md#leistungseinbußen-durch-das-overlay) unter GPU die Werte <code>13.87 13.93</code> und für den residenten Speicher <code>811.7 813.3</code> ein.
3. Öffne den abgeschlossenen Durchlauf und lies die Angaben unter „Summary“. Im Beispiel ergeben sich aus den angezeigten Werten +0,06 pp und +1,6 MiB. Es wird weder ein Issue noch ein Kommentar automatisch veröffentlicht.
4. Wenn du eigene Messwerte eingegeben hast, wähle in der Zusammenfassung „Draft a comparison“ oder „Draft a regression“. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub öffnet ein bearbeitbares Formular mit den Messwerten im Ergebnisfeld. Prüfe die Einheiten, ergänze die Build-Kennungen und die Anzahl der Wiederholungen und lies die Meldung vor dem Absenden durch. Ist das Feld leer, kopiere die Tabelle aus der Zusammenfassung. Reiche das Beispiel niemals als eigene neue Beobachtung ein.

Ohne Schreibzugriff kannst du direkt „[Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml)“ oder „[Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)“ verwenden. [Ein Formular auswählen](../SUPPORT.md#meldeformular-auswählen) · [Manuelle Berechnung](#messwerte-interpretieren).

## Messwerte interpretieren

Beispiel aus [Mission 1](Performance.md#beleuchtungstest-in-mission-1). Bei deaktiviertem Tracing stieg die durchschnittliche Bildrate von 14,32 auf 15,24 FPS, während die p95-Bildzeit von 83,70 auf 88,15 ms zunahm. Trotz höherer durchschnittlicher Bildrate können einzelne Bilder länger auf sich warten lassen.

Ziehe A von B ab. Steigt die GPU-Auslastung von 13,87% auf 13,93%, beträgt die Änderung +0,06 Prozentpunkte. Eine höhere p99-Bildzeit bedeutet längere Wartezeiten bei den langsamsten Bildern. Ein höherer Wert für 1% Low spricht meist für eine gleichmäßigere Bildausgabe. Vergleiche bei einem Limit von 60 FPS beide Kennzahlen, selbst wenn der Mittelwert nahe 60 liegt.

Verwende für die CPU-Auslastung immer dieselbe Bezugsgröße. Lastet ein Prozess einen logischen Kern vollständig aus, zeigt ein Messwerkzeug pro Kern 100% an. Auf einem System mit 12 Threads entspricht das etwa 8,33% der Gesamtleistung. Gib bei Vergleichen die prozentuale Auslastung des Gesamtsystems an. Lass fehlende Messwerte leer.

## Bei einer Regression in einer neuen Version

Eine Regression liegt vor, wenn etwas früher funktioniert hat und jetzt ausfällt. Gib unter den tatsächlich getesteten Builds den letzten funktionierenden und den ersten fehlerhaften an. Nenne ungetestete Versionen dazwischen. Hast du nur einen Build, [melde einen Fehler](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Beispiel** — Eine Eingabe funktionierte in Build A und fiel in Build D aus. Hast du B und C nie geprüft, melde A als letzten getesteten Build mit funktionierender Eingabe und D als ersten beobachteten Ausfall. Lass die Ursache offen. Du musst weder eine ältere Version installieren noch einen riskanten Schritt wiederholen.

[Offene Regressionen durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Regression melden](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Eine gemeldete Fehlerbehebung überprüfen](Reports.md#eine-gemeldete-fehlerbehebung-überprüfen)

| Berichtsfeld | Benötigte Angaben |
| --- | --- |
| Systemumgebung | Titel-ID, Patch, Betriebssystem, CPU, GPU, RAM, Treiber und Energiemodus |
| A und B | Build-Kennungen, die einzige Änderung und gegebenenfalls ungetestete Zwischenversionen |
| Schritte | Szene, Einstellungen, Aktionen, erwartetes und tatsächliches Verhalten |
| Nachweise | Beschreibe bei einem Funktionsfehler die erste sichtbare Abweichung. Nenne bei einer Leistungsmessung die Anzahl der Wiederholungen, Einheiten, Messdauer und erfassten Prozesse. |

Entferne private Pfade und Kontonamen. Hänge niemals Spielinhalte, Firmware, Schlüssel, Spielstände oder Speicherabbilder an.

[Aufgezeichnete Messungen](Performance.md) · [Testverlauf](../CHANGELOG.md) · [Support](../SUPPORT.md)

---

<sub>[↑ Zurück zu den Tests](README.md#tests) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
