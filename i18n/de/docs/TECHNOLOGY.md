# Von der PS Vita zu Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🧩 Projektreferenz](README.md#projektreferenz)</sub>

[Ablaufdiagramm zum Spielstart](#ablaufdiagramm-zum-spielstart) · [Glossar](#glossar) · [Originalspiel](#originalspiel) · [Kredite und verwandte Projekte](Projects.md#mitwirkende)

<sub>Diese Seite beschreibt die interne <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version.Zukünftige Ports finden Sie in der [Plattform-Roadmap](ROADMAP.md#reihenfolge-der-plattformen).</sub>

## Ablaufdiagramm zum Spielstart

Der Entwickler übersetzt den Spielcode und versioniert die ausführbare <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows im Voraus. Der Launcher wählt eine Laufzeit aus, die Ihrem Titel ID und der Spielversion entspricht. Das Ziel der Systemsoftware ist 3.74 oder höher. Jede Version benötigt eine verifizierte Original-<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony-Datei. Diese Version akzeptiert Sonys unmodifiziertes PUP nur für Version 3.74. Der Launcher bereitet die Grafik-Pipelines auf Ihrem PC vor. · [Systemsoftwareziel](Installation.md#4-systemsoftware-einrichten)

```mermaid
flowchart TD
    subgraph Dev["Build beim Entwickler"]
        A["Vita-Code in C übersetzen"] --> B["Für Windows x64 kompilieren"]
    end
    subgraph PC["Einrichtung beim Spieler"]
        C["Spiel und Patch prüfen"] --> D["Passende Laufzeitumgebung auswählen"]
        D --> E["Aktuelle Version: offizielle PUP-Datei 3.74 prüfen"]
        E --> F["Grafikpipelines vorbereiten"]
        F --> G["Mit lokalem Profil starten"]
    end
    B --> C
```

[Edition prüfen](Setup.md) · [Ablauf als Tabelle anzeigen](#einen-spielstart-schritt-für-schritt-verfolgen) · [Shader-Vorbereitung](#shader-vorbereitung)

## Einen Spielstart Schritt für Schritt verfolgen

| Phase | Was passiert | Was zu überprüfen ist |
| --- | --- | --- |
| Build beim Entwickler | Spielanweisungen werden im Voraus übersetzt und mit der Laufzeit kompiliert. | [Baukomponenten](Projects.md#was-reclassified-verwendet) |
| Editionsauswahl | Der Launcher kombiniert den Titel ID und die Version mit einer von sechs verpackten Laufzeiten. | [Acht verifizierte Pakete](Editions.md) |
| Lokale Zubereitung | Spieldateien und Systemsoftware werden separat verifiziert. | [Import und Firmware](Installation.md) |
| Grafische Vorbereitung | Die ausgewählten Grafikeinstellungen bestimmen, welche Pipelines bereit sein müssen. | [Shader-Cache](#shader-vorbereitung) |
| Gameplay | Das Runtime-Services-Spiel ruft an und sendet Grafikarbeit. | [Bildzeiten und Speicherverbrauch](Performance.md) |

## Was wird auf meinem PC kompiliert?

Der Launcher bereitet Grafik-Pipelines für Ihren GPU vor. Der Spielcode wurde bereits zusammengestellt. Wenn die Vorbereitung nach einem Treiberupdate erneut ausgeführt wird, überprüfen Sie die Shader-Bereitschaft, bevor Sie das Spiel erneut importieren. · [Scharfbereitschaft](Installation.md#aktualisierungen)

| Fragestellung | Antwort |
| --- | --- |
| Was ist der statische Recompiler? | Das [Tool in <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), das <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU-Anweisungen in C übersetzt. |
| Was ist <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Ein spielspezifischer Port, der mit statischer Rekompilation erstellt wurde. Der Launcher wählt eine vorgefertigte ausführbare Datei für Ihre [Edition und Version](Setup.md#eigene-spielkopie-auswählen) aus. |
| Kann ich das Spiel aus diesem Repository kompilieren? | Das Repository enthält nur Dokumentations- und Projektressourcen. Es enthält weder das ausführbare noch ein Quellversionskit. |

<details><summary>🔎 Bearbeitetes Beispiel · Was ändert sich, wenn ich ein Spiel-Update installiere?</summary>

Betrachten Sie eine <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US-Kopie mit dem Titel ID PCSE00097. Der Titel ID bleibt unverändert, wenn sich die Spielversion ändert.

| Ihre Kopie | Was das Launcher-Programm auswählt | Checkliste |
| --- | --- | --- |
| Nur Basisspiel | Die Laufzeit für PCSE00097 Version 1.00 | [Basisspiel](Setup.md#pcse00097-100) |
| Basisspiel mit dem passenden 1.02 Update | Die <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US Laufzeit für Version 1.02 | [Aktualisierte Spiel](Setup.md#pcse00097-102) |

Der Entwickler hat bereits beide Laufzeiten zusammengestellt. Wenn das Launcher-Programm Sie auffordert, Shader erneut vorzubereiten, betrifft dieser Schritt Grafiken auf Ihrem PC. Es baut das ausführbare Spiel nicht neu auf. Sehen Sie, wie die anderen Editionen Laufzeiten teilen. · [Gemeinsame Laufzeitumgebungen der anderen Editionen ansehen](Editions.md#die-tabelle-lesen)

</details>

## Vor dem Spiel

1. Eingabeauswahl: Ein Titel ID und eine Version kennzeichnen die Spielausführbarkeit, die für einen bestimmten Test verwendet wird.
2. **Statische Übersetzung.** Die Toolchain übersetzt <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM und Thumb-Code im Voraus in C.
3. **Host Compilation.** Ein Compiler erzeugt nativen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64-Code. Verpackungsprüfungen vergleichen das Ergebnis mit der ausführbaren Datei im Testpaket.

## Während des Spiels

[📊 Bildzeiten messen](Performance.md#einen-test-auswählen) · [💡 Beleuchtungsergebnisse vergleichen](Performance.md#beleuchtungstest-in-mission-1) · [🎛️ Grafik anpassen](PLAYER.md#grafik-und-leistung)

| Komponente | Verantwortung |
| --- | --- |
| Laufzeit | Bietet die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Dienste die übersetzten Programmaufrufe |
| Grafikebene | Karten <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM Grafiken arbeiten auf den Host GPU bis <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU und <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Desktop-Launcher | Wählen Sie ein Profil aus und verwalten Sie lokale Einstellungen |
| In-Game Menü | Enthüllt Einstellungen in der laufenden Sitzung und teilt sie mit dem Launcher-Programm |

Eine erfolgreiche Compilation testet die Übersetzung und Toolchain. Eine Paketprüfung bestätigt, dass die erwarteten Dateien vorhanden sind. Ein Starttest überprüft die ausgewählte Laufzeit, die Sitzungsaufzeichnung und die Rückkehr zum Startprogramm. Eine Missionssitzung übt Eingabe und Rendering während des Gameplays aus. Jedes Ergebnis beantwortet eine andere Frage. · [Startprüfung](Editions.md#startprüfungen)

## Shader-Vorbereitung

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ übersetzt unterstützte <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP-Programme in <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Eine Grafik-Pipeline kombiniert Shader mit dem für ein Draw benötigten Rendering-Zustand. Der Launcher prüft vorbereitete Varianten für die ausgewählten Spiel- und Rendereinstellungen. Ein Treiber- oder Cache-Wechsel kann einen ersten Besuch in einer Szene noch langsamer machen.

## Lokale Daten und Netzwerkzugriff

| Aktion | Datenfluss |
| --- | --- |
| Suchen Sie Informationen oder sehen Sie sich Ihr Profil an | Die <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2-Schnittstelle liest lokale Inhalte. |
| Spielen Sie offline | Das aktive Profil speichert Einstellungen, Speicher und lokale Datensätze auf dem PC. |
| Erfrischen Sie das [Supporter Board](Projects.md#unterstützerliste) | Der Launcher liest eine öffentliche JSON-Datei von <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub, ohne sich anzumelden, und behält die letzte gültige Liste lokal. |
| Systemsoftware herunterladen | Wenn Sie Download auswählen, kontaktiert das Launcher-Programm <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony und überprüft die Datei, bevor Sie sie installieren. Sie können auch Ihr eigenes Original PUP liefern. |
| Nach Updates suchen | Diese Version liest die installierte Version lokal aus. Wenn ein Update-Repository konfiguriert ist, kann das Launcher-Programm <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub auf die neueste öffentliche Version überprüfen. Der Download-Button öffnet die Freigabe in Ihrem Browser. |
| Externe Anleitung öffnen | Der Systembrowser verbindet sich mit der ausgewählten Site. |
| Exportieren eines Profils | Der Launcher schreibt ein unverschlüsseltes ZIP an das gewählte Ziel. |

Der Launcher überprüft die Liste, wenn Sie den Startbildschirm zum ersten Mal öffnen, etwa einmal pro Stunde, während sie sichtbar ist und wenn Ihre Verbindung zurückkehrt. Wenn ein Check fehlschlägt, ist der erste Wiederholungsversuch eine Minute später. Weitere Versuche sind bis zu 15 Minuten voneinander entfernt. Prüft Pause, während der Startbildschirm ausgeblendet ist.

Die lokale Kopie enthält Spitznamen, Abonnementstufen und einmalige Beträge in Rubel. Der Launcher lässt die Liste, die Sie lesen, an Ort und Stelle, während Sie einen QR-Code suchen oder scannen. Schließen Sie den vergrößerten Code und das erweiterte Board, um ein ausstehendes Update zu sehen.

Die anfrage enthält nicht ihren lokalen spitznamen, spieldateien, profil oder zahlungsdaten. Der Host kann die Netzwerkadresse sehen und Header anfordern. Eine fehlende oder ungültige Antwort blockiert das Spiel nicht.

Lokale profile halten die einstellungen jedes spielers getrennt. Andere <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Benutzer mit Zugriff auf die zugrunde liegenden Dateien können sie möglicherweise lesen.

## Mitwirkende und Geltungsbereich

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified Versionen auf [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Siehe [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) und [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) für die Host-Technologien. Dieses Dokumentations-Repository verteilt keine Runtime- oder Drittanbieter-Spielinhalte.

<details>
<summary><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ nach Themen erkunden</summary>

| Fragestellung | <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ Dokumentation |
| --- | --- |
| Wie wird <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Code zu einem nativen Programm? | [Architektur](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Was bietet die Dienste, die ein Spiel von der Konsole erwartet? | [Laufzeit](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Wie übersetzt der Compiler Grafikprogramme? | [Shader-Compiler](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Wie überprüft <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ seine Ergebnisse? | [Überprüfung](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Diese Anleitungen folgen dem Hauptzweig von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ.Für die spezifischen Versionen und Editionen, die hier getestet wurden, siehe [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified Testhistorie](../CHANGELOG.md#testergebnisse).

</details>

## Glossar

| Laufzeit | Bedeutung in diesem Projekt |
| --- | --- |
| AOT | Ahead-of-Time-Übersetzung und Zusammenstellung des Spielcodes vor dem Start. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM und Daumen | Befehlssätze, die vom ursprünglichen CPU-Programm verwendet werden. |
| ABI | Die aufrufenden Regeln, die bestimmen, wie Funktionen Argumente erhalten und Ergebnisse zurückgeben. |
| HLE | High-Level-Emulation eines Systemdienstes, der vom übersetzten Programm benötigt wird. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Grafikoberfläche, die zum Einreichen von Rendering-Arbeiten verwendet wurde. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Das Programmformat <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU, das vom Übersetzungspfad bearbeitet wird. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Eine Zwischendarstellung für Shader-Programme, die mit <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan verwendet werden. |
| Titel-ID | Eine regionale Kennung wie z. B. PCSE00097. Sie bleibt bei übereinstimmenden Spielaktualisierungen gleich. |
| PKG und PUP | Ein Spiel- oder Patchpaket bzw. ein Systemsoftware-Update. |

---

[Erste Schritte](../README.md#erste-schritte) · [Vergleichsergebnisse](Performance.md) · [Rechtliche Hinweise zu den Komponenten](../../../docs/NOTICES.txt)

## Über Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ übersetzt seine <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM- und Daumenanweisungen im Voraus in C. Ein nativer Compiler versioniert dann die ausführbare PC-Datei. Beim Start passt <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified die ausgewählte Edition an ihre Laufzeit an, überprüft die Dateien und lädt Ihr Profil. Sie können lokal spielen, ohne einen separaten <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Emulator zu installieren oder ein Online-Konto zu erstellen.

**Was ändert sich an PC?** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) integrierte die Laufzeit mit einem Desktop-Launcher und einem In-Game-Overlay. Verwenden Sie eine Installation für mehrere Spieler, jeder mit seinen eigenen Saves, Kontrollen, HUD und Trophäenhistorie. Wechseln Sie von der Maus zum Controller, verschieben Sie ein HUD-Element oder vergleichen Sie die Bildzeit vor und nach einer Grafikänderung. Sie können dasselbe Profil überprüfen, wenn Sie zum Launcher-Programm zurückkehren.

<details open><summary><strong>🖥️ Von <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita bis PC</strong></summary>

#### Was sich seit der Version für PlayStation Vita geändert hat

<p>Auf der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita nutzt das Spiel Bildschirm, Tasten und Touchflächen. Am PC richten sich die Eingabehinweise nach dem aktiven Gerät und deiner Belegung.</p>

<p>Profile speichern deine Einstellungen. Im Overlay kannst du einige davon während des Spiels ändern. HUD-Größe, Sichtfeld und Farbkorrektur beeinflussen die Darstellung. Welche Missionen verfügbar sind, hängt von der Spielversion ab.</p>

#### Vor dem ersten Start

<p>Erstelle ein Profil und prüfe die Menüsprache. Öffne „Spiel einrichten“. Vergleiche den Regionscode mit deiner Spielkopie, bevor du die Spielsprache wählst.</p>

<p>Prüfe Spieldateien und Systemsoftware getrennt. Schlägt eine Prüfung fehl, wähle auf der entsprechenden Karte die richtigen Dateien aus und wiederhole die Prüfung. Prüfe anschließend, ob die Shader bereit sind.</p>
</details>

## Originalspiel

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) wurde 2012 für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita veröffentlicht. Seine kurzen Missionen wurden für Handheld-Spiel konzipiert. Operations enthält zehn Missionen, Time Trials bietet fünf zeitgesteuerte Herausforderungen und Feindselige Tests, wie lange Sie aufeinanderfolgenden Wellen standhalten können. Das Original zeigte auch Multiplayer.

Die aktuelle Version unterstützt das lokale Spielen. [Multiplayer](ROADMAP.md#mehrspielermodus) hat zwei mögliche Startphasen und kein bestätigtes Datum. Das Projekt stellt derzeit keine Verbindung zu offiziellen Spielservern her, meldet sich nicht bei einem Online-Konto an oder synchronisiert <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation-Trophäen. Sehen Sie sich die Originalmodi und die [<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Trophäenliste](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies) an. · [Originalbetriebsarten](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/)

## Launcher-Referenz

<details open><summary><strong>⚙️ Von <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM-Anweisungen zu einem gerenderten Frame</strong></summary>

#### Statische Rekompilierung Schritt für Schritt

<p>Die Analyse ermittelt die Grenzen der Funktionen und die Sprünge zwischen ihnen. Der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Prozessor unterstützt zwei Befehlskodierungen, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> und Thumb. Zum korrekten Lesen einer Anweisung braucht man ihre Adresse und den Ausführungsmodus.</p>

<p>Der erzeugte C-Code bildet Register, Flags und Verzweigungen nach. Ein bedingter Sprung kann etwa von den Flags abhängen, die der vorherige Befehl gesetzt hat. Die Übersetzung erhält diese Abhängigkeit. Die ursprünglichen Kommentare und Variablennamen der Entwickler lassen sich damit nicht wiederherstellen.</p>

<p>Der PC-Compiler erstellt aus dem C-Code und der Laufzeitumgebung vorab ein Programm für x64. Daher spricht man von statischer Rekompilierung. Beim Spielstart müssen die Funktionen nicht erneut übersetzt werden. Die Vorbereitung der GPU-Shader erfolgt separat.</p>

#### Speicher, Systemaufrufe und Kompatibilität

<p>Die Laufzeitumgebung ordnet Adressen im Speicher des <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Spiels den entsprechenden Speicherbereichen auf dem PC zu. Wo sie die Argumente eines Funktionsaufrufs findet und den Rückgabewert ablegt, ist in der Binärschnittstelle (ABI) festgelegt.</p>

<p>Die übersetzten Module verarbeiten einige der Aufrufe. Für andere bildet die Laufzeitumgebung die nötige Systemfunktion auf hoher Ebene nach (HLE). Beim Lesen einer Datei erwartet das Spiel zum Beispiel Daten und einen Ergebniscode im gewohnten Format.</p>

<p>Dieser Ansatz verbindet vorkompilierten Code mit der Emulation einzelner Systemdienste. Die Funktionen und ihre Zuordnungen sind auf ein einziges Spiel zugeschnitten. Bei einer anderen ausführbaren Datei können Adressen, Verzweigungen und Importe abweichen.</p>

#### Vom Zeichenbefehl zum Bild

<p>Die Spiellogik legt fest, was zu sehen sein soll. Die Grafikschicht verarbeitet die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM-Befehle und bereitet Ressourcen für die GPU vor. Shader übernehmen einzelne Berechnungen wie die Transformation von Eckpunkten und die Bestimmung der Pixelfarben.</p>

<p>Der Cache ermöglicht die Wiederverwendung vorbereiteter Ergebnisse. Prüfe nach einem Wechsel der GPU oder des Treibers den Cache-Status im Launcher. Eine erneute Shader-Vorbereitung bedeutet für sich genommen keinen Verlust von Spielständen.</p>
</details>

<details open><summary><strong>🎨 <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM Übersetzung, Shadervorbereitung und Cache</strong></summary>

#### Reverse Engineering und statische Rekompilierung

<p>Beim Reverse Engineering wird untersucht, wie ein Programm mit seiner Laufzeitumgebung zusammenarbeitet. Die Controller-Unterstützung hängt zum Beispiel davon ab, wann das Spiel Eingaben abfragt, in welcher Reihenfolge es die Tastenzustände liest und welchen Wertebereich die Achsen haben.</p>

<p>Bei der Dekompilierung werden Maschinenbefehle in einer höheren Programmiersprache dargestellt. Ursprüngliche Namen, Kommentare und die Projektstruktur können dabei verloren gehen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified benötigt die Originalquelldateien des Entwicklerstudios nicht, bearbeitet sie nicht und liefert sie nicht mit.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified übersetzt <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a>-Anweisungen vorab in C und kompiliert den Code für x64. Der erzeugte Code setzt die Spiellogik um. Die Rechte zur Vervielfältigung, Bearbeitung und Verbreitung sind gesondert zu prüfen, auch wenn das ursprüngliche Quellprojekt im Paket fehlt.</p>

<p>Ein universeller Konsolenemulator ist für mehrere Programme ausgelegt. Diese Laufzeitumgebung bildet ausgewählte Systemdienste für ein einziges Spiel nach. Der Launcher prüft, ob die Spielausgabe unterstützt wird, bereitet lokale Dateien vor und übergibt die Profileinstellungen. Das Umbenennen des Ordners eines anderen Spiels macht dieses nicht kompatibel.</p>

#### So funktioniert Reclassified

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> und die Mitwirkenden von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ haben den statischen Recompiler und die Laufzeitumgebung entwickelt.</p>

<p><strong>Rekompilierung.</strong> Beim Erstellen der Anwendung übersetzt der Recompiler <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a>-Anweisungen in C-Quellcode. Ein Compiler erzeugt daraus eine ausführbare Datei für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Die Übersetzung muss nicht bei jedem Start wiederholt werden.</p>

<p><strong>Lokale Vorbereitung.</strong> Der Launcher prüft und entpackt die ausgewählten Daten, bereitet die Bibliothek vor und wendet das aktive Profil an. Er erstellt Arbeitsdateien, Konfigurationsdateien und Caches. Level, Texturen und Ton benötigen weiterhin deine Spieldaten.</p>

<p><strong>Zur Laufzeit.</strong> Die Laufzeitumgebung verarbeitet Systemaufrufe, Eingaben und Ton. Die PC-Version verwendet <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> und die Grafikschnittstelle <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Die Shader-Vorbereitung verringert den Aufwand beim Rendern. Die Leistung hängt von GPU, Treiber und Auflösung ab.</p>

#### Shader, Cache und Startbereitschaft

<p><strong>Zweck.</strong> Shader beschreiben die Rechenschritte, mit denen die GPU das Bild erzeugt. Die Vorbereitung verarbeitet bekannte Varianten im Voraus, damit beim ersten Anzeigen einer Szene weniger Arbeit anfällt. Die Übersetzung von CPU-Anweisungen erfolgt separat.</p>

<p><strong>Prüfung der Startbereitschaft.</strong> Starte nach der Prüfung von Spiel und Systemsoftware die Shader-Kompilierung. Der Launcher prüft das Ergebnis und vermerkt den Abschluss lokal. Warte, bis „Spielen“ verfügbar ist. Nach einer Unterbrechung musst du den Vorgang eventuell wiederholen.</p>

<p><strong>Verzögerungen beim ersten Start.</strong> Auch nach der Vorbereitung muss der Grafiktreiber manche Szenen beim ersten Aufruf eventuell noch verarbeiten, besonders nach einem Update oder dem Leeren des Caches.</p>

#### So funktioniert die Shader-Kompilierung

<p><strong>GPU-Programme.</strong> Bei unterstützten <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP-Programmen übersetzt <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> die Grafikanweisungen in <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. Unter <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows verarbeitet das <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>-Backend diese Zwischendarstellung. Die integrierten Bildverarbeitungsprogramme und die aus Spieldaten abgeleiteten Shader haben unterschiedliche Ursprünge.</p>

<p><strong>Vorbereitung von Pipelines.</strong> Zum Zeichnen eines Objekts sind Shader und ein passender Renderzustand erforderlich. Zusammen bilden sie eine Grafikpipeline. Der Launcher erstellt bekannte Kombinationen im Voraus. Bei späteren Starts kann der Grafiktreiber frühere Kompilierungsergebnisse wiederverwenden.</p>

<p><strong>Was „Shader bereit“ bedeutet.</strong> Die Prüfung vergleicht die bekannten Module mit den erfolgreich kompilierten Modulen. Bei der gewählten Skalierung übersprungene Varianten werden gesondert berücksichtigt. Geprüft werden der Abschluss der Pipeline-Vorbereitung, mögliche Fehler und der lokale Eintrag in warm.txt. Die Bereitschaft gilt für die geprüfte Konfiguration.</p>

<p><strong>Wann eine erneute Vorbereitung nötig ist.</strong> Readiness zeichnet Informationen über die ausführbaren Dateien, Shaderliste und Rendering-Skala auf. Einige lokale Einträge enthalten Dateipfade, Größen und Änderungszeiten. Fahrer können zwischengespeicherte Einträge vertreiben. Bereiten Sie Shader auf dem Ziel PC vor, anstatt einen Bereitschaftsrekord zu kopieren. Wenn eine Versionswarnung angezeigt wird, öffnen Sie Grafiken und wählen Sie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 oder 2.3.4, auch wenn der Effekt ausgeschaltet ist. Speichern Sie Ihre Änderungen und überprüfen Sie erneut die Bereitschaft.</p>
</details>

<details open><summary><strong>🧰 Build Tools, Fonts und Komponentenversionen</strong></summary>

#### Herkunft des Codes und Entwicklungswerkzeuge

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version. <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a>- und <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a>-Skripte koordinieren die Vorbereitung und den Build. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> und <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> aus <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> kompilieren nativen Code. Die <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a>-Shell verwendet .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> und <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> stellt die lokale Oberfläche aus <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> und <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a> dar.</p>

<p><strong>Grafik und Medien.</strong> Das Projekt verwendet <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> und <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> stützt sich auf veröffentlichten Shader-Code und Lookup-Tabellen. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> verwendet Informationen aus früheren Frames. Die aktuelle Version unterstützt FSR 3.1.6 und 2.3.4 ohne Frame Generation. Das Inventar von <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> listet auch die <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>-Mediendecodierung, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> und <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG-Koeffizienten aus <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream auf. Tatsächliche Paketinhalte sind abhängig von Plattform und Version. · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>Quellen und Hinweise.</strong> Die Datei <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> des Ursprungsprojekts nennt Beiträge aus <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, der Kennungsdatenbank von <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> und unterstützenden Bibliotheken. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL steht unter der <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>-Lizenz, <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 unter der <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>-Lizenz. Prüfe bei jeder Komponente die geltende Version, die Bedingungen und den Wortlaut der Hinweise.</p>

#### Schriften für Launcher, HUD und Tasten

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Die Hauptoberfläche verwendet die im Launcher eingebettete variable Schriftart Onest. Einige Einblendungen nutzen dieselbe Schriftfamilie. Die Tastenbeschriftungen verwenden einen aus Onest erstellten Zeichensatz. © 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Systemschriften.</strong> Editionskennungen und einige Zahlenwerte erscheinen in nichtproportionalen Schriften wie <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a>, sofern verfügbar. Als Ersatz dienen <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> und eine serifenlose Standardschrift. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows kann fehlende Zeichen ergänzen. Der Verweis auf eine installierte Schriftfamilie verleiht keine Rechte zur Weitergabe der Schriftdatei.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> und <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. Der Quellbaum enthält <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed mit lateinischen und kyrillischen Zeichen für die native Oberfläche sowie <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit für das Markendesign. Diese Schriften kommen nicht zwangsläufig in jeder Ansicht zum Einsatz. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Beide stehen unter der <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Benutzeroberfläche des Originalspiels.</strong> Für einige HUD-Beispiele liest das Build-Werkzeug die Glyphenkonturen und Vorschubbreiten aus der Spielressource fonts.gfx unter dem internen Namen <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed aus. Diese separate Quelle fällt nicht unter die freien Schriftlizenzen des Launchers. Die Nutzung und Veröffentlichung der Beispiele sind gesondert zu prüfen.</p>

#### Versionen und Lizenzbedingungen der Komponenten

<p><strong>Build-Werkzeuge.</strong> Die <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>-Toolchain enthält <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> und <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Die Hinweise zu diesen Entwicklungspaketen sind hier aufgeführt, darunter <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> mit den <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM-Ausnahmen. Zum Ausführen der fertigen Anwendung musst du diese Entwicklungswerkzeuge nicht separat installieren.</p>

<p><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Shell. Die x64-Version verwendet <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft.NET</a> 8.0.34 und <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. Der SDK verbindet die Shell mit dem Interface. Die installierte <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> wird separat aktualisiert und hat möglicherweise eine andere Version. Siehe die Komponentenhinweise für Versionen und Lizenztexte. · <a href="Notices.md">Hinweise zu den Komponenten</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Der Hinweis bezieht sich auf das externe Archivprogramm 7-Zip 26.05. Der größte Teil des Codes steht unter der <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, einzelne Teile unter <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Für Teile des Codes gilt die <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR-Beschränkung, unter anderem für die Entwicklung eines kompatiblen RAR-Kompressors. Lies bei einer abweichenden Version die Datei License.txt der installierten Version.</p>

<p><strong>Bilder, Kompression und Audio.</strong> Der Quellbaum enthält <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> und <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write zum Lesen und Schreiben von Bildern, wahlweise unter der <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>-Lizenz oder als gemeinfreie Software. Der Hinweis zu <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 enthält die Bedingungen von Jean-loup Gailly und Mark Adler. Für die <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a>-Koeffizienten aus <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream gilt die <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>-Lizenz.</p>
</details>

---

<sub>[↑ Zurück zur Projektreferenz](README.md#projektreferenz) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
