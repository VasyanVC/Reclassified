# Ein Problem melden

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Reports.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Reports.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Reports.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Reports.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Reports.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Reports.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Reports.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Reports.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🛟 Fehlerbehebung](README.md#fehlerbehebung)</sub>

**Ein Bug kann es wert sein, gemeldet zu werden, auch wenn er nur einmal passiert ist.** Wenn der Fortschritt zu fehlen scheint, hören Sie auf, bevor Sie ein Speichern überschreiben, ein Backup importieren oder ein Profil zurücksetzen. Bewahren Sie eine separate private Kopie, wenn möglich. Riskieren Sie nicht, Daten zu verlieren, um einen Fehler zu reproduzieren.

[Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Meldeformular auswählen](../SUPPORT.md#meldeformular-auswählen) · [Private Sicherheitsvorkehrungen](../SECURITY.md)

[Bekannte Einschränkungen prüfen](Feedback.md#bekannte-einschränkungen-und-testlücken) · [Fehlerhaften Text melden](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) · [Änderung vorschlagen](Feedback.md#verbesserung-vorschlagen)

[Schützen Sie ein bestehendes Save](Profiles.md#fehlender-spielfortschritt) · [Eine Frage stellen](Community.md#einen-kanal-auswählen)

[Eine gemeldete Fehlerbehebung überprüfen](#eine-gemeldete-fehlerbehebung-überprüfen) · [Kommentar zur Nachverfolgung kopieren](#kommentar-zur-nachverfolgung-kopieren)

## Eine vorhandene Meldung finden

Suchen Sie nach einem unverwechselbaren Symptom oder dem Namen des betroffenen Menüs. In den [Editions-Checklisten](Setup.md#eigene-spielkopie-auswählen) sucht diese Version nach Ihrem Titel ID und patcht zusammen. Wählen Sie Alle Versionen aus, um nach Titel ID allein zu suchen. Beide Suchanfragen beinhalten geschlossene Themen und arbeiten ohne Labels.

<details><summary>Meldungen nach Bereich durchsuchen</summary>

Wählen Sie einen Bereich aus, um zuerst die zuletzt aktualisierten Probleme anzuzeigen. Diese Filter verwenden Etiketten. Für ältere Berichte oder ein Repository ohne Labels suchen Sie stattdessen alle Probleme nach Symptomen.

| Fläche | Offen | Geschlossen |
| --- | --- | --- |
| Einrichtung und Start | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Asetup+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Asetup+sort%3Aupdated-desc) |
| Grafik und HUD | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Agraphics+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Agraphics+sort%3Aupdated-desc) |
| Steuerung | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Ainput+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Ainput+sort%3Aupdated-desc) |
| Speichern und Profile | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aprogress+sort%3Aupdated-desc) |
| Ton und Videos | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aaudio-video+sort%3Aupdated-desc) |
| Sprache und Text | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Alanguage+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Alanguage+sort%3Aupdated-desc) |
| Regressionen | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aregression+sort%3Aupdated-desc) |
| Leistungsvergleiche | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aperformance+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aperformance+sort%3Aupdated-desc) |
| Kompatibilitätsprüfungen | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Acompatibility+sort%3Aupdated-desc) | [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Acompatibility+sort%3Aupdated-desc) |

</details>

| Was zu finden ist | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues |
| --- | --- |
| Alle Meldungen, auch abgeschlossene | [Alle Issues durchsuchen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) |
| Berichte als Bugs gekennzeichnet | [Offene Fehler](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Geschlossene Bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Abug) |
| Nach Ausgabe | [PCSB00232](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00232) · [PCSE00097](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSE00097) · [PCSB00213](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00213) · [PCSG00135](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSG00135) |
| Regressionen nach Titel | [Offen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+regression+in%3Atitle+sort%3Aupdated-desc) · [Geschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+regression+in%3Atitle+sort%3Aupdated-desc) · [Wie man Versionen vergleicht](Comparison.md#bei-einer-regression-in-einer-neuen-version) |
| Themen, die Sie geöffnet haben | [Meine Berichte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) bei der Anmeldung |

- **Das gleiche Problem, immer noch offen.** Fügen Sie einen Kommentar mit der Version, Edition und einem Detail hinzu, das dem Thread fehlt. Verwenden Sie Subscribe, um Updates zu folgen.
- **geschlossener Bericht.** Lesen Sie den Schlusskommentar. Eine Schließung kann ein Duplikat, eine Entscheidung oder einen Fix bedeuten. Wenn eine spätere Version es zurückbringt, melden Sie eine Regression und verweisen Sie auf das frühere Problem. · [eine Regression melden](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- Ein Absturz und ein separater Audiofehler gehören in verschiedene Berichte.

<sub>Testen einer Version, ohne einen Defekt zu melden? Finden Sie Ergebnisse nach Testphasen oder [teilen Sie Ihre Beobachtungen](Community.md#ein-kompatibilitätsergebnis-teilen). · [Ergebnisse nach Testphase suchen](Community.md#welche-testphase-sollte-ich-wählen)</sub>

## Hat es vorher funktioniert?

- **Nur eine getestete Version** — [Fehler melden](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml). Ein einzelnes Ereignis reicht aus.
- **Eine frühere Version funktionierte** - Melden Sie eine Regression. Geben Sie die letzten funktionierenden und frühesten fehlgeschlagenen Versionen an, die Sie verwendet haben. Es ist kein Benchmark erforderlich. · [Regression melden](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- Nur eine Einstellung geändert - Vergleichen Sie Messungen, wenn Sie vergleichbare Läufe haben. Für eine diskussion über vorlieben, verwenden sie [show and tell](Community.md#einen-kanal-auswählen). · [Messwerte vergleichen](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml)

Halten Sie ein Problem pro Symptom. Wenn ein Update mit einem Treiber zusammenfällt oder sich die Einstellungen ändern, erwähnen Sie beides. Riskieren Sie niemals, eine ältere Version zu speichern oder neu zu installieren, nur um einen Bericht zu vervollständigen.

<details><summary>📆 Beispiel einer Regression mit einer Testlücke</summary>

| Build | Beobachtung |
| --- | --- |
| A | Das HUD Preset wurde korrekt geladen. |
| B | Nicht getestet. |
| C | Das gleiche Preset wird mit einem fehlenden Element geladen. |

Geben Sie A als letzte funktionierende Version und C als früheste fehlgeschlagene Version ein, die Sie getestet haben. Die Änderung könnte in B oder C stattgefunden haben. Wenn Sie nur die Daten kennen, geben Sie diese stattdessen an. Halten Sie das gespeicherte Preset privat.

</details>

**Offline schreiben?** Wählen Sie Ihre [Edition und Version](Setup.md#eigene-spielkopie-auswählen), erweitern Sie das Kopieren eines Fehlerberichts für diese Version und kopieren Sie den Block in eine private Notiz. Wenn Sie wieder online sind, suchen Sie nach dem Symptom, bevor Sie es einreichen. Es ist kein Zugriff auf Aktionen erforderlich.

## Welche Angaben gehören in die Meldung?

**Ein Setting geändert?** Verwenden Sie den [Einstellungsindex](Settings.csv), um seinen Namen zu finden, und melden Sie dann den Wert aus Ihrem Profil. Zum Beispiel „Renderskala war 2x und VSync war eingeschaltet. Wenn Sie die Standardwerte nicht kennen, wählen Sie Unbekannt. Halten Sie das Profil intakt.

Identifizieren Sie bei einem Leistungsproblem das Testszenario und nennen Sie GPU, Stromquelle, Szene und Probenlänge. Wenn das Problem nur einmal aufgetreten ist, beschreiben Sie, was Sie gesehen haben. Ein Benchmark ist optional. · [Ermittlung des Testszenarios](Performance.md#einen-test-auswählen)

| Symptom | Nützlichste Beobachtung |
| --- | --- |
| [Controller oder Tastatur](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Eingabe überprüfen: Fügen Sie die Verbindung, jeden Remapper und den Ort, an dem die Eingabe funktioniert, hinzu. · [Eingaben prüfen](../SUPPORT.md#controller-überprüfen) |
| Absturz oder Einfrieren | Letzter sichtbarer Bildschirm, letzte Aktion und ob Ton oder Eingabe fortgesetzt |
| Mission stoppt den Fortschritt | Mission, Ziel, Checkpoint und das erste fehlende Ereignis |
| Fehlende Save oder Trophäe | Ob sich der ausgewählte lokale Spieler geändert hat, welcher Eintrag fehlt und ob Filter aktiv sind. Den Spielernamen weglassen. |
| [Fehlender Spielfortschritt](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | Überprüfen Sie den Player und die Filter. Beschreiben Sie den letzten sichtbaren Datensatz, ohne Speicher anzubringen. · [Spieler und Filter prüfen](Profiles.md#fehlender-spielfortschritt) |
| [Stiller Dialog](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | Gameplay oder Film, betroffene Sprache und ob Musik und Effekte noch spielen |
| Zurücksetzen der Überlagerung | Welche Einstellung, wo Sie es geändert haben und ob die Änderung einen Neustart überlebt hat |

**Beispielhafter Bericht** · Das folgende Beispiel beschreibt ein hypothetisches Problem.

> [**Bug] Audio stoppt nach der Rückkehr aus dem Pausenmenü**
>
> Während einer Mission pausierte ich, öffnete Sound und nahm wieder auf, ohne die Schieberegler zu wechseln. Ich erwartete, dass Dialog und Musik zusammen wieder aufgenommen würden. Die Musik wurde wieder aufgenommen, aber der Dialog blieb still. Das ist einmal passiert. Ich habe nicht versucht, es zu wiederholen.

Fügen Sie Ihre eigene Version, den Titel ID und die Spielversion im Formular hinzu. Verwenden Sie Unbekannt, wenn das Launcher-Programm nicht geöffnet werden kann. Teilen Sie niemals Spielinhalte, Firmware, Schlüssel, Speicher, Speicherabzüge, Kontodetails oder unbearbeitete Protokolle.

## Eine gemeldete Fehlerbehebung überprüfen

Offene Bugs mit einer verknüpften Pull Request zeigen vorgeschlagene Änderungen. Überprüfen Sie, ob die Pull-Anforderung zusammengeführt wurde und welche Version sie enthält, bevor Sie erneut testen. · [Offene Fehler mit verknüpftem Pull Request](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug+linked%3Apr+sort%3Aupdated-desc)

Beginnen Sie mit abgeschlossenen Berichten. Lesen Sie den Schlusskommentar und prüfen Sie, welche Version die Änderung enthält. Ein geschlossenes Problem allein stellt nicht fest, dass sich der Fix in Ihrer Kopie befindet. · [Berichte als abgeschlossen abgeschlossen](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+reason%3Acompleted+label%3Abug+sort%3Aupdated-desc)

1. Passen Sie den Titel ID, die Spielversion, die Szene und die relevanten Einstellungen an. Notieren Sie jeden Unterschied, den Sie nicht vermeiden können.
2. Verwenden sie bei bedarf ein separates profil Überspringen sie jeden schritt, der den fortschritt überschreiben oder private daten preisgeben könnte.
3. Vergleichen Sie die gleiche Aktion für die betroffenen und neueren Versionen, wenn beide verfügbar sind.

| Was ist passiert? | Wo zu schreiben |
| --- | --- |
| Das Symptom trat erneut auf | Antworten Sie auf den ursprünglichen Thread mit dem ersten Schritt, der immer noch fehlschlägt. |
| Sie konnten es nicht reproduzieren | Antworten Sie auf die Version und die Anzahl der Versuche. |
| Das Problem verschwand und kehrte später zurück | [Datei eine Regression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) und verknüpfen Sie das frühere Problem. |
| Ein anderes Symptom erschien | Suchen Sie nach diesem Symptom, bevor Sie einen separaten Bericht öffnen. · [Nach diesem Symptom suchen](#eine-vorhandene-meldung-finden) |

### Kommentar zur Nachverfolgung kopieren

Kopieren Sie diesen Block in das bestehende Problem und entfernen Sie nicht verwendete Zeilen. Wenn die konversation gesperrt ist, suchen sie nach einem verknüpften ersatz, bevor sie einen neuen bericht einreichen.

```text
Ergebnis: erneut beobachtet / nicht beobachtet / kein sicherer Test möglich
Getesteter Build:
Früherer betroffener Build (falls bekannt):
Titel-ID und Spielversion:
Szene und Aktion:
Bei __ von __ Versuchen beobachtet:
Abweichungen von der ursprünglichen Konfiguration:
```

[Meine Berichte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me+sort%3Aupdated-desc) · [Threads, an denen ich teilgenommen habe](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+involves%3A%40me+sort%3Aupdated-desc) · [Testverlauf](../CHANGELOG.md)

## Nach dem Absenden

Behalten Sie die Ausgabenummer und abonnieren Sie den Thread. Wenn eine neue Version verfügbar ist, [überprüfen Sie den gemeldeten Fix](#eine-gemeldete-fehlerbehebung-überprüfen), bevor Sie einen anderen Bericht einreichen.

Wenn der Tracker nicht verfügbar ist, behalten Sie einen lokalen Berichtsentwurf. Das Wort "privat" in einer Versionsbeschreibung macht ein Problem nicht vertraulich. · [Lokaler Berichtsentwurf](Community.md#berichtsvorlage)

[Bekannte Testabdeckung](../CHANGELOG.md#testergebnisse) · [Profil-Backups](Profiles.md#auf-einen-anderen-pc-umziehen) · [Zurück zur README](../README.md#erste-schritte)

---

<sub>[↑ Zurück zur Fehlerbehebung](README.md#fehlerbehebung) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
