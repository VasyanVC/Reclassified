# Projektleitfaden

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Projects.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Projects.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Projects.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Projects.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Projects.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Projects.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🧩 Projektreferenz](README.md#projektreferenz)</sub>

[🧩 Rechtliche Hinweise zu den Komponenten](Notices.md) · [📜 Lizenzierung](Rights.md) · [👥 Mitwirkende](#mitwirkende) · [KI-Unterstützung](AI.md)

## Was Reclassified verwendet

| Projekt | Rolle |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statische Übersetzung und die Laufzeit, die die von diesem Spiel verwendeten <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Dienste bereitstellt. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) und [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilieren Sie die generierte C- und Host-Laufzeit für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR Rekonstruktion](PLAYER.md#amd-fsr) und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS Schärfung im Grafikmenü. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) und [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Fenster-, Geräte- und Grafikintegration auf dem aktuellen PC-Ziel. |

Siehe die Komponentenhinweise für Lizenzierungsdetails.Das Projekt wird unabhängig von [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) gepflegt. · [Hinweise zu den Komponenten](../../../docs/NOTICES.txt)

## Wie andere Projekte das Problem angehen

Diese Referenzen beschreiben andere Implementierungen. Die Auflistung eines Projekts bedeutet hier keinen gemeinsamen Code, Kompatibilität, Billigung oder Zugehörigkeit.

| Fragestellung | Weiterlesen |
| --- | --- |
| Wie geht ein statischer Recompiler mit dem Kontrollfluss um? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) und [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) dokumentieren die Übersetzung für verschiedene Prozessoren. |
| Wie nutzen Game Ports diese Tools? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) verwendet <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) verwendet das <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Warum braucht ein übersetztes Programm eine Laufzeit? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) und [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) veranschaulichen Laufzeit und Plattformintegration. |
| Warum GPU-Programme separat behandeln? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) dokumentiert ein Grafikübersetzungstool für <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified verwendet den <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Grafikpfad. |
| Was dokumentiert ein spielspezifisches <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Projekt? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) und [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) beschreiben ihre eigene Einrichtung, Steuerung und Status. Befolgen Sie die [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md)-Installationsanleitung für dieses Spiel. |
| Wie meldet ein Multi-Titel-Emulator Kompatibilität? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) und [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organisieren Unterstützung für verschiedene Spiele und Systeme. |
| Wo kann ich Analysewerkzeuge und Konservierungsprojekte erkunden? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) bietet Reverse-Engineering-Tools. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) und [Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) indexieren unabhängige Projekte. |

## Vergleich der Ansätze

Statische Rekompilierung übersetzt Maschinenanweisungen vor dem Spielen. Die Dekompilation stellt eine Darstellung auf höherer Ebene für die Analyse wieder her. Die Emulation liefert das von der ursprünglichen Hardware- oder Softwareumgebung erwartete Verhalten. Ein Projekt kann diese Techniken kombinieren. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified führt übersetzte Spiellogik neben Implementierungen der Systemdienste aus, die das Spiel verwendet.

[Zurück zur README](../README.md#erste-schritte) · [Technische Anleitung lesen](TECHNOLOGY.md)

<details open><summary><strong>🔎 Weitere Projekte, die während der Entwicklung untersucht wurden</strong></summary>

#### Untersuchte Projekte und ihre Unterschiede

<p><strong>Statische Rekompilierung.</strong> Die Dokumentationen von <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> und <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> zeigen verschiedene Ansätze zur Übersetzung von Maschinencode, zur Shader-Verarbeitung und zur Ausführung von Programmen auf unterschiedlichen Plattformen mit verschiedenen Datenformaten.</p>

<p><strong>Vom Nutzer bereitgestellte Daten.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> und <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> erläutern, dass ein kompatibles Spiel bereitgestellt werden muss. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> und <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> beschreiben, wie Nutzer die Spieldaten bereitstellen. Diese Anleitungen dienen als Beispiele für die Dokumentation der Einrichtung. Jede Distribution benötigt eine eigene Bestandsliste.</p>

<p><strong>Bedeutung dieser Referenzen.</strong> Die Durchsicht von Dokumentation bedeutet weder eine Übernahme von Code noch eine Partnerschaft oder die Übertragung der Lizenz eines anderen Projekts auf <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Tatsächlich verwendete Abhängigkeiten sind gesondert aufgeführt. Angaben zu ausgeschlossenen Inhalten gelten nur für das Paket des jeweiligen Projekts.</p>

#### Untersuchte Recompiler und SDKs

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> und <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Diese Version basiert auf <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Das eigenständige Projekt <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp beschreibt die Analyse von Binärdateien, die Übersetzung von <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> nach C und Laufzeitbibliotheken. Ähnliche Werkzeugnamen in verschiedenen Repositorys belegen nicht die Herkunft einer Datei. Die Quellenangabe richtet sich nach der tatsächlich verwendeten Quelle.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> und <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue dokumentiert Werkzeuge und Laufzeitunterstützung für Projekte zur <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> und würdigt den Beitrag von <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled beschreibt die Übersetzung von <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC-Code in C++ für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 und unterscheidet die eigene Codelizenz von den Lizenzen der Abhängigkeiten. Beide Projekte dienten als Beispiele für Architektur und Quellenangaben.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> und zugehörige Bibliotheken. Headerdateien, Funktionskennungen und Beispielprogramme erfüllen unterschiedliche Aufgaben. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ nennt die Kennungsdatenbank von <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK als Quelle für die Zuordnung numerischer IDs zu Namen. Daraus ergeben sich keine Rechte an der Implementierung der Systemsoftware des Herstellers.</p>
</details>

## Entwickler

Ich bin [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), ein unabhängiger Entwickler. Ich lebe in der <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt="Flag of Russia"/></picture>&nbsp;Russischen Föderation / Republik Krim / Heldenstadt Sewastopol. Ich bin zwischen 20 und 35 Jahre alt. Ich habe eine Ausbildung zum Ökonomen und Finanzfachmann gemacht. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ist mein erstes Projekt. Ich möchte, dass die Leute die Spiele, die sie lieben, unabhängig von der ursprünglichen Plattform spielen können. Deshalb unterstütze ich eine offene Entwicklung, die dazu beiträgt, Spiele zugänglich zu halten. Ich arbeite am <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Port, entwerfe das Launcher-Programm und überprüfe Änderungen vor jeder Version.

Ich respektiere das [Urheberrecht](Rights.md#weitergabe-und-urheberangaben). Für mich bedeutet das, Material rechtmäßig zu verwenden, Schöpfer zu kreditieren und Lizenzbedingungen einzuhalten. Spiele zugänglicher zu machen, rechtfertigt niemals die Verletzung der Rechte ihrer Schöpfer.

Ich leite dieses nicht-kommerzielle Projekt unabhängig. Ich benutze AI-Tools, setze die Ziele fest, überprüfe die Ergebnisse und entscheide, welche Änderungen aufgenommen werden sollen. Ich plane, Versionen auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub zu veröffentlichen, wenn sie für die Verteilung bereit sind. Unterstützung für <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty ist optional. · [AI Werkzeuge](AI.md#ki-werkzeuge-für-die-entwicklung)

[Meine <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty Seite](https://boosty.to/vasyanvc) · [Unterstützerliste](#unterstützerliste) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Mitwirkende

| Projekt oder Werkzeug | Rolle in <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Profile |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Projektleitung, Spieladaption, Launcher, Interface und Testing | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statischer Recompiler und Laufzeit | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Beitragende](#mitwirkende-an-project-nativ) |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) über [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Kernimplementierung, Architektur und Modulgrenzen | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) über [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Primäre Unterstützung bei Tests, Fehlerbehebungen, Leistung, Feature-Integration und Interface-Design | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Zusätzliche Hilfe bei der Überprüfung von Versionsprotokollen, der Durchführung gezielter Korrekturen und der Überprüfung von Leistung, Workflows und der Schnittstelle für Regressionen | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex Repository](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC unterhält <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified und trifft Release-Entscheidungen. Die letzten drei Einträge sind Entwicklungswerkzeuge. Für das Spielen ist kein AI-Konto oder API-Schlüssel erforderlich. [Wie AI verwendet wurde](AI.md#werkzeuge-und-verantwortlichkeiten)

<details><summary>Entdecken Sie die Arbeit hinter diesen Credits</summary>

| Was hat sich geändert? | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Geschichte |
| --- | --- |
| Projektübersicht und -status | [README Revisionen](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Gemessene Ergebnisse | [Überarbeitungen des Leistungsleitfadens](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Urheberschaft und Anerkennung | [Kreditrevisionen](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Upstream Recompiler und Runtime | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ verpflichtet sich](https://github.com/TheLostPantheon/nativ/commits/main/) |

Die ersten drei Links verfolgen die Dokumentation dieses Repositorys. Eine vorgelagerte Änderung kann einige Zeit in Anspruch nehmen, um eine <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Version zu erreichen.

</details>

### Mitwirkende an Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) entwickelt <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Die Mitwirkendenliste schreibt auch die folgenden Personen für Code, Forschung oder Ideen an, die vorgelagert verwendet werden. · [Beitragszahlerliste](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Firmware-Reporting, Versionsdokumentation und Grafikanalyse.
- [Luufen](https://github.com/Luufen) — Laufzeitversions-Caching, Audio-Decodierung und Anleitungshandling.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) - Unterstützung für palettized Texturen.
- [nckstwrt](https://github.com/nckstwrt) — ein Fix für Warteschlangen liest nach der Dekompression.

[Quellenrevision](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ Lizenzbescheid](../../../docs/NOTICES.txt#L30) · [Korrektur der Mitwirkendenliste vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Projekthintergrund

<details open><summary><strong>👥 Entwicklungsrollen in den eigenen Worten des Autors</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Ich definiere die Projektvision und entscheide, welche Originalfunktionen auf dem PC erhalten bleiben sollen.</p>

<p><strong>Game Producer</strong> — Ich plane Meilensteine, gewichte die Rückmeldungen der Spieler und entscheide, welche Änderungen in das jeweilige Update einfließen.</p>

<p><strong>Visual Designer</strong> — Ich entwerfe die visuelle Identität, Logos, Typografie und Fensteranimationen.</p>

<p><strong>UI/UX Designer</strong> — Ich gestalte die Navigation, die Suche und die Anordnung der Einstellungen für verschiedene Fenstergrößen.</p>

<p><strong>UI Programmer</strong> — Ich programmiere die Übergänge zwischen Ansichten, die Auswahl von Bedienelementen per Controller und das dauerhafte Speichern von Einstellungen.</p>

<p><strong>Launcher Developer</strong> — Ich entwickle die Ersteinrichtung, die Editionsprüfung, die Datenbank und die Profilmigration.</p>

<p><strong>Tools Engineer</strong> — Ich entwickle Werkzeuge zum Vergleichen von Einzelbildern, zum Prüfen von Ressourcen und zur Fehlerdiagnose in Builds.</p>

<p><strong>HUD Programmer</strong> — Ich entwickle den HUD-Editor und stimme Skalierung, Verankerung und Ausrichtung von Zählern, Hinweisen und Tastensymbolen ab.</p>

<p><strong>PC Port Engineer</strong> — Ich integriere die Laufzeitumgebung von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ in den Launcher und passe den Spielstart an <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 an.</p>

<p><strong>Graphics Programmer</strong> — Ich entwickle die Einstellungen für Renderauflösung und Sichtfeld sowie die Vorher-nachher-Vorschau.</p>

<p><strong>Rendering Engineer</strong> — Ich prüfe die Bildausgabe mit <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, die Schattendarstellung und die Zusammensetzung des HUD bei verschiedenen Auflösungen.</p>

<p><strong>Technical Artist</strong> — Ich vergleiche Beleuchtung, Farben und Helligkeit mit Aufnahmen des Originalspiels und passe Gammawert und Schattendetails an.</p>

<p><strong>Shader Programmer</strong> — Ich passe die Bildverarbeitung in den Shadern an und prüfe Kantenglättung, Nachschärfung und Farbkorrektur in bewegten Szenen.</p>

<p><strong>Performance Engineer</strong> — Ich analysiere die Bildzeiten, optimiere die Shader-Vorbereitung und richte die Leistungsüberwachung ein.</p>

<p><strong>Input Programmer</strong> — Ich implementiere die Steuerung per Maus, Tastatur und Controller sowie die freie Tastenbelegung und die Vibration.</p>

<p><strong>Gameplay Programmer</strong> — Ich implementiere die Steuerung der Körperhaltung, die Trainingsoptionen und die integrierten Spielmodifikatoren.</p>

<p><strong>Systems Designer</strong> — Ich lege fest, wie sich die Trainingseinstellungen auf den Spielfortschritt auswirken und welche Ergebnisse im Spielerprofil erhalten bleiben.</p>

<p><strong>Audio Programmer</strong> — Ich richte getrennte Lautstärkeregler für Dialoge, Musik und Effekte ein und ergänze das Menü um Hörproben.</p>

<p><strong>Localization Specialist</strong> — Ich übersetze die Texte des Launchers und prüfe, ob sie in die Menüs und Hinweise passen.</p>

<p><strong>Technical Writer</strong> — Ich schreibe Anleitungen zur Einrichtung und zur Wiederherstellung von Profilen, beschreibe Einstellungen und verfasse Lizenzhinweise.</p>

<p><strong>QA Tester</strong> — Ich teste die Modi „Operationen“, „Zeitprüfungen“ und „Feinde“. Ich stelle gemeldete Probleme nach und prüfe die Korrekturen.</p>

<p><strong>QA Automation Engineer</strong> — Ich automatisiere Tests des Launchers für verschiedene Sprachen und Fenstergrößen und spiele aufgezeichnete Einzelbilder für Regressionstests ab.</p>

<p><strong>Build Engineer</strong> — Ich erstelle die Laufzeitumgebung und den Launcher für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 und prüfe die Paketinhalte und die Hashwerte der Dateien.</p>

<p>Das <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>-Team entwickelte die zugrunde liegende statische Rekompilationstechnologie. Siehe <a href="Rights.md#credits-rechte-und-lizenzen">Rechte und Bedingungen</a> für Originalspiele und Asset Credits.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliotheken und Grafiken

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) und [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — Host-Grafiken, Plattform- und Compiler-Technologien.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Lieber ImGui](https://github.com/ocornut/imgui) (Cornut) · [Ocornut](https://github.com/ocornut) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([Iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) (nichts) · [Nichtigkeiten](https://github.com/nothings)

[Lizenztexte und Bekanntmachungen für Komponenten](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Projektziele, Wartung und freiwillige Unterstützung</strong></summary>

#### Projektziele und Verbreitung

<p><strong>Zweck.</strong> Bereite im Launcher die Dateien vor, wähle ein Profil aus und starte das Spiel mit den gespeicherten Einstellungen. Lege für Spieler, die sich einen PC teilen, aber eigene Spielstände und Tastenbelegungen möchten, getrennte Profile an.</p>

<p><strong>Bedingungen für die Weitergabe.</strong> Die Lizenz jeder Komponente regelt deren Nutzung, Änderung und Weitergabe. Die Entscheidung, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified kostenlos anzubieten, schränkt die durch diese Lizenzen gewährten Rechte nicht weiter ein.</p>

<p>Nur <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> läuft in dieser Version. Der Launcher wählt die Laufzeitumgebung passend zu Edition und Version. Sie vergleicht die <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>-Werte der benötigten Dateien mit bekannten Werten. Das Umbenennen eines anderen Spiels ändert diese Werte nicht. Abweichungen verhindern den Start.</p>

#### Projektpflege und Updates

<p><strong>Rolle des Autors.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> pflegt die Anpassungen für das Spiel, die Launcher-Oberfläche und die Integration der <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Einstellungen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified basiert auf <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Beide Projekte entscheiden unabhängig voneinander über ihre Veröffentlichungen.</p>

<p><strong>Versionsunterschiede.</strong> Steuerung, HUD-Anordnung, Grafikoptionen und Datenvorbereitung können vom Originalspiel und von anderen Versionen auf Basis von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ abweichen. Anleitungen für andere Versionen können sich auf andere Ordner, Befehle oder Konfigurationsformate beziehen.</p>

<p><strong>Ablauf der Veröffentlichung.</strong> Der <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Autor wählt Änderungen aus, prüft die Kompatibilität und entscheidet, wann er veröffentlicht. Upstream-Änderungen werden nicht automatisch übernommen. Überprüfen Sie vor dem Upgrade die installierte Version im Profilmenü, lesen Sie die Release-Notizen und exportieren Sie Ihr Profil. Launcher-Updates und Spiel-Patches werden separat verteilt.</p>

#### Freiwillige Unterstützung des Autors

<p>Der Support ist optional. Besuchen Sie <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> in Ihrem Browser, um einen einmaligen Beitrag zu abonnieren oder zu leisten. Sie können den Link oder den QR-Code auch auf dem Startbildschirm des Startprogramms oder in Informationen verwenden. Bevor Sie einen Beitrag leisten, überprüfen Sie, ob der Ersteller <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> ist.</p>

<p><strong>Gleicher Zugang.</strong> Der Zugriff auf Anwendung, Funktionen und Updates ist unabhängig von einer finanziellen Unterstützung. Ein Beitrag gewährt weder Rechte am Spiel noch bevorzugten Support oder eine Zusage, eine Funktion umzusetzen.</p>

<p><strong>Zahlungen.</strong> Der Launcher nimmt keine Zahlungen an und fragt keine Zahlungsdaten ab. Prüfe vor dem Überweisen den Empfänger, die Gebühren, die Erstattungsregeln und die Datenschutzbedingungen des Zahlungsdienstes. Weder Gemeinnützigkeit noch Steuervorteile werden zugesichert. Die rechtliche Einordnung hängt von den Umständen und dem geltenden Recht ab.</p>
</details>


## Unterstützerliste

Der Startbildschirm zeigt eine Vorschau. Wenn namen verfügbar sind, erweitern sie die liste, um nach einem spitznamen zu suchen oder zu einer gruppe zu springen. In einem kompakten Fenster, offenes Supporter Board. Sie können den <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR-Code vergrößern. Wenn ein Update aussteht, schließen Sie den vergrößerten Code und das erweiterte Board, um es zu sehen.

| Abschnitt | Was erscheint |
| --- | --- |
| ₽ **Einmalige Spenden** | Spitznamen und Beträge in Rubel. Die Liste wird nach Spitznamen geordnet, unabhängig vom Betrag. |
| 🎖️ **Abonnements** | Marschall, General, Kapitän, Sergeant und Privat, in dieser Reihenfolge. Jede Gruppe listet Spitznamen ohne Abonnementpreise auf. Leere Gruppen bleiben verborgen. |

Namen, die mit 0-9 beginnen, erscheinen zuerst, gefolgt von Namen, die mit A-Z oder a-z beginnen, dann alle anderen Namen. Innerhalb jeder Gruppe sortieren Zahlen natürlich, so dass 2Fox vor 12Fox kommt.

Ich aktualisiere die [Liste der öffentlichen Unterstützer](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) manuell. Eine Zahlung fügt nicht automatisch einen Namen hinzu. Der Launcher überprüft die Liste auf dem Startbildschirm und kann eine zwischengespeicherte Kopie offline anzeigen. Details finden Sie unter Netzwerkzugriff und [Fehlerbehebung](../SUPPORT.md#unterstützerliste). Behalten Sie Zahlungsdetails und Quittungen aus öffentlichen Berichten heraus. · [Netzzugang](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)

[Vollständiges Wordmark](../../../docs/reclassified-wordmark.svg) · [Short-Marke](../../../docs/reclassified-app-icon.svg) · [Zurück zum Start](../README.md#erste-schritte)

---

<sub>[↑ Zurück zur Projektreferenz](README.md#projektreferenz) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
