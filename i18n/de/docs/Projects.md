# Projektleitfaden

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Sprache auswählen</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#erste-schritte"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Alle Anleitungen</a> › <a href="README.md#projektreferenz">🧩 Projektreferenz</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Quellcode und Build-Anleitung](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Passende Themen im Launcher</strong></summary>

Öffne im Launcher den Bereich „Informationen“ und wähle einen Abschnitt aus. Über die folgenden Links kannst du die Themen auch hier lesen.

- 📦 **<a href="../../../docs/guide/de.md#03-einrichtung-und-start">03 Einrichtung und Start</a>** — <a href="../../../docs/guide/de.md#freiwillige-unterstützung-des-autors">Freiwillige Unterstützung des Autors</a>
- 🛠️ **<a href="../../../docs/guide/de.md#07-meine-arbeit-am-projekt">07 Meine Arbeit am Projekt</a>** — <a href="../../../docs/guide/de.md#meine-arbeit-am-projekt">Meine Arbeit am Projekt</a>
- ⚙️ **<a href="../../../docs/guide/de.md#08-technologie-und-daten">08 Technologie und Daten</a>** — <a href="../../../docs/guide/de.md#untersuchte-projekte-und-ihre-unterschiede">Untersuchte Projekte und ihre Unterschiede</a> · <a href="../../../docs/guide/de.md#untersuchte-recompiler-und-sdks">Untersuchte Recompiler und SDKs</a>

</details>

[🧩 Rechtliche Hinweise zu den Komponenten](Notices.md) · [📜 Lizenzierung](Rights.md) · [👥 Mitwirkende](#mitwirkende) · [KI-Unterstützung](AI.md)

## Was Reclassified verwendet

| Projekt | Rolle |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statische Übersetzung und Laufzeitumgebung für die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Dienste, die dieses Spiel nutzt. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) und [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Kompilieren den erzeugten C-Code und die Laufzeitumgebung des Hostsystems für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR-Bildrekonstruktion](PLAYER.md#amd-fsr) und <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS-Nachschärfung im Grafikmenü. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) und [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Einbindung von Fenstern, Geräten und Grafik auf der aktuellen PC-Plattform. |

Einzelheiten zur Lizenzierung findest du in den [Hinweisen zu den Komponenten](../../../docs/NOTICES.txt). [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) pflegt das Projekt eigenständig.

## Wie andere Projekte das Problem angehen

Die folgenden Verweise beschreiben andere Implementierungen. Die Erwähnung eines Projekts bedeutet weder gemeinsame Codebasis noch Kompatibilität, Empfehlung oder organisatorische Verbindung.

| Frage | Weiterführende Informationen |
| --- | --- |
| Wie geht ein statischer Recompiler mit dem Kontrollfluss um? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) und [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) dokumentieren die Übersetzung für verschiedene Prozessoren. |
| Wie nutzen Spieleportierungen diese Werkzeuge? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) verwendet <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) verwendet das <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Warum braucht ein übersetztes Programm eine Laufzeitumgebung? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) und das [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) zeigen, wie sich Laufzeitumgebung und Plattform integrieren lassen. |
| Warum GPU-Programme separat behandeln? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) dokumentiert ein Werkzeug zum Übersetzen von Grafikcode für <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nutzt den Grafikpfad der <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Was dokumentiert ein spielspezifisches <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita-Projekt? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) und [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) beschreiben jeweils Einrichtung, Steuerung und Entwicklungsstand. Verwende für dieses Spiel die [Installationsanleitung für <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md). |
| Wie dokumentiert ein Emulator die Kompatibilität mit verschiedenen Spielen? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) und [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) gliedern ihre Kompatibilitätsangaben nach Spielen und Systemen. |
| Wo finde ich Analysewerkzeuge und Projekte zur Erhaltung von Spielen? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) bietet Werkzeuge für Reverse Engineering. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) und [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) führen unabhängige Projekte auf. |

## Vergleich der Ansätze

**Statische Rekompilierung** übersetzt Maschinenbefehle vor dem Spielen. Dekompilation gewinnt für die Analyse eine Darstellung auf höherer Abstraktionsebene zurück. Emulation bildet das erwartete Verhalten der ursprünglichen Hard- oder Softwareumgebung nach. Ein Projekt kann diese Verfahren kombinieren. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified führt die übersetzte Spiellogik zusammen mit Implementierungen der benötigten Systemdienste aus.

[Zurück zur README](../README.md#erste-schritte) · [Technische Anleitung lesen](TECHNOLOGY.md)

<details open><summary><strong>🔎 Weitere Projekte, die während der Entwicklung untersucht wurden</strong></summary>

#### Untersuchte Projekte und ihre Unterschiede

<p><strong>Statische Rekompilierung.</strong> Die Dokumentationen von <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> und <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> zeigen verschiedene Ansätze zur Übersetzung von Maschinencode, zur Shader-Verarbeitung und zur Ausführung von Programmen auf unterschiedlichen Plattformen mit verschiedenen Datenformaten.</p>

<p><strong>Vom Nutzer bereitgestellte Daten.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> und <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> erläutern, dass ein kompatibles Spiel bereitgestellt werden muss. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> und <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> beschreiben, wie Nutzer die Spieldaten bereitstellen. Diese Anleitungen dienen als Beispiele für die Dokumentation der Einrichtung. Jede Distribution benötigt eine eigene Bestandsliste.</p>

<p><strong>Bedeutung dieser Referenzen.</strong> Aus der Durchsicht der Dokumentation lässt sich weder auf eine Übernahme von Code noch auf eine Partnerschaft schließen. Auch die Lizenz des jeweiligen Projekts geht dadurch nicht auf <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified über. Tatsächlich verwendete Abhängigkeiten sind gesondert aufgeführt. Angaben zu ausgeschlossenen Inhalten gelten nur für das Paket des jeweiligen Projekts.</p>

#### Untersuchte Recompiler und SDKs

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> und <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Diese Version basiert auf <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Das eigenständige Projekt <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp beschreibt die Analyse von Binärdateien, die Übersetzung von <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> nach C und Laufzeitbibliotheken. Ähnliche Werkzeugnamen in verschiedenen Repositorys belegen nicht die Herkunft einer Datei. Die Quellenangabe richtet sich nach der tatsächlich verwendeten Quelle.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> und <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue dokumentiert Werkzeuge und Laufzeitunterstützung für Projekte zur <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> und würdigt den Beitrag von <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled beschreibt die Übersetzung von <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC-Code in C++ für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 und unterscheidet die eigene Codelizenz von den Lizenzen der Abhängigkeiten. Beide Projekte dienten als Beispiele für Architektur und Quellenangaben.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> und zugehörige Bibliotheken. Headerdateien, Funktionskennungen und Beispielprogramme erfüllen unterschiedliche Aufgaben. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ nennt die Kennungsdatenbank von <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK als Quelle für die Zuordnung numerischer IDs zu Namen. Daraus ergeben sich keine Rechte an der Implementierung der Systemsoftware des Herstellers.</p>
</details>

## Entwickler

Ich bin [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), ein unabhängiger Entwickler. Ich lebe in der Russischen Föderation&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / Republik Krim&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / Heldenstadt Sewastopol&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>. Ich bin zwischen 20 und 35 Jahre alt und von Ausbildung her Ökonom und Finanzfachmann. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ist mein erstes Projekt. Ich möchte, dass Menschen ihre Lieblingsspiele unabhängig von der ursprünglichen Plattform spielen können. Deshalb unterstütze ich eine offene Entwicklung, die dazu beiträgt, Spiele zugänglich zu halten. Ich arbeite an der <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Portierung, gestalte den Launcher und prüfe vor jedem Build die Änderungen.

Ich respektiere das [Urheberrecht](Rights.md#weitergabe-und-urheberangaben). Für mich heißt das, Inhalte rechtmäßig zu nutzen, die Urheber zu nennen und die Lizenzbedingungen einzuhalten. Das Ziel, Spiele zugänglicher zu machen, rechtfertigt niemals eine Verletzung der Rechte ihrer Urheber.

Ich leite dieses nicht kommerzielle Projekt eigenständig. Ich nutze [KI-Werkzeuge](AI.md#ki-werkzeuge-für-die-entwicklung), setze die Ziele, prüfe die Ergebnisse und entscheide, welche Änderungen ich übernehme. Die Builds und die zugehörigen Versionshinweise veröffentliche ich auf <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. Die Unterstützung über <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> ist freiwillig.

[Meine <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty-Seite](https://boosty.to/vasyanvc) · [Ehrentafel](#ehrentafel) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Mitwirkende

| Projekt oder Werkzeug | Rolle in <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub-Profile |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Projektleitung, Anpassung des Spiels, Launcher, Benutzeroberfläche und Tests | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statischer Recompiler und Laufzeitumgebung | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Beitragende](#mitwirkende-an-project-nativ) |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) über [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Kernimplementierung, Architektur und Modulgrenzen | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) über [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Hauptunterstützung bei Tests, Fehlerbehebung, Leistungsoptimierung, Einbindung neuer Funktionen und Gestaltung der Benutzeroberfläche | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Zusätzliche Hilfe bei der Analyse von Build-Protokollen, bei gezielten Korrekturen und bei der Prüfung auf Verschlechterungen der Leistung, der Abläufe und der Benutzeroberfläche | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex-Repository](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC pflegt <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified und entscheidet über Veröffentlichungen. Die letzten drei Einträge sind Entwicklungswerkzeuge. Zum Spielen brauchst du weder ein KI-Konto noch einen API-Schlüssel. [So kam KI zum Einsatz](AI.md#werkzeuge-und-verantwortlichkeiten)

<details><summary>Beiträge zur Entwicklung im Detail</summary>

| Was hat sich geändert? | Verlauf auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Projektübersicht und -status | [Änderungen an der README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Gemessene Ergebnisse | [Überarbeitungen des Leistungsleitfadens](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Urheberschaft und Danksagungen | [Änderungen an der Mitwirkendenliste](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Recompiler und Laufzeitumgebung des Ursprungsprojekts | [Commits von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Die ersten drei Links zeigen den Änderungsverlauf der Dokumentation in diesem Repository. Es kann dauern, bis eine Änderung am Ursprungsprojekt in einen <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Build einfließt.

</details>

### Mitwirkende an Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) entwickelt <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. In der [Mitwirkendenliste](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) nennt das Projekt außerdem die folgenden Personen für Code, Recherchen oder Ideen, die in Nativ eingeflossen sind.

- [Tzeentchnet](https://github.com/Tzeentchnet) — Firmware-Meldungen unter <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, Build-Dokumentation und Grafikanalyse.
- [Luufen](https://github.com/Luufen) — Zwischenspeicherung von Builds der Laufzeitumgebung, Audiodekodierung und Verarbeitung von Maschinenbefehlen.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — Unterstützung für Texturen mit Farbpalette.
- [nckstwrt](https://github.com/nckstwrt) — Korrektur für Lesevorgänge in der Warteschlange nach dem Dekomprimieren.

[Stand des Quellcodes](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Lizenzhinweis zu <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Korrektur der Mitwirkendenliste vorschlagen](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Projekthintergrund

<details open><summary><strong>👥 Meine Aufgaben bei der Entwicklung</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Projektgründer</strong> — Ich definiere die Projektvision und entscheide, welche Originalfunktionen auf dem PC erhalten bleiben sollen.</p>

<p><strong>Game Producer</strong> — Ich plane Meilensteine, gewichte die Rückmeldungen der Spieler und entscheide, welche Änderungen in das jeweilige Update einfließen.</p>

<p><strong>Visual Designer</strong> — Ich entwerfe die visuelle Identität, Logos, Typografie und Fensteranimationen.</p>

<p><strong>UI/UX Designer</strong> — Ich gestalte die Navigation, die Suche und die Anordnung der Einstellungen für verschiedene Fenstergrößen.</p>

<p><strong>UI-Programmierer</strong> — Ich programmiere die Übergänge zwischen Ansichten, die Auswahl von Bedienelementen per Controller und das dauerhafte Speichern von Einstellungen.</p>

<p><strong>Launcher-Entwickler</strong> — Ich entwickle die Ersteinrichtung, die Editionsprüfung, die Datenbank und die Profilmigration.</p>

<p><strong>Entwickler von Analysewerkzeugen</strong> — Ich entwickle Werkzeuge zum Vergleichen von Einzelbildern, zum Prüfen von Ressourcen und zur Fehlerdiagnose in Builds.</p>

<p><strong>HUD-Programmierer</strong> — Ich entwickle den HUD-Editor und stimme Skalierung, Verankerung und Ausrichtung von Zählern, Hinweisen und Tastensymbolen ab.</p>

<p><strong>Entwickler der PC-Portierung</strong> — Ich integriere die Laufzeitumgebung von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ in den Launcher und passe den Spielstart an <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 an.</p>

<p><strong>Grafikprogrammierer</strong> — Ich entwickle die Einstellungen für Renderauflösung und Sichtfeld sowie die Vorher-nachher-Vorschau.</p>

<p><strong>Rendering Engineer</strong> — Ich prüfe die Bildausgabe mit <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, die Schattendarstellung und die Zusammensetzung des HUD bei verschiedenen Auflösungen.</p>

<p><strong>Technical Artist</strong> — Ich vergleiche Beleuchtung, Farben und Helligkeit mit Aufnahmen des Originalspiels und passe Gammawert und Schattendetails an.</p>

<p><strong>Shader-Programmierer</strong> — Ich passe die Bildverarbeitung in den Shadern an und prüfe Kantenglättung, Nachschärfung und Farbkorrektur in bewegten Szenen.</p>

<p><strong>Performance Engineer</strong> — Ich analysiere die Bildzeiten, optimiere die Shader-Vorbereitung und richte die Leistungsüberwachung ein.</p>

<p><strong>Programmierer für Eingabegeräte</strong> — Ich implementiere die Steuerung per Maus, Tastatur und Controller sowie die freie Tastenbelegung und die Vibration.</p>

<p><strong>Gameplay-Programmierer</strong> — Ich implementiere die Steuerung der Körperhaltung, die Trainingsoptionen und die integrierten Spielmodifikatoren.</p>

<p><strong>Systemdesigner</strong> — Ich lege fest, wie sich die Trainingseinstellungen auf den Spielfortschritt auswirken und welche Ergebnisse im Spielerprofil erhalten bleiben.</p>

<p><strong>Audioprogrammierer</strong> — Ich richte getrennte Lautstärkeregler für Dialoge, Musik und Effekte ein und ergänze das Menü um Hörproben.</p>

<p><strong>Lokalisierungsspezialist</strong> — Ich übersetze die Texte des Launchers und prüfe, ob sie in die Menüs und Hinweise passen.</p>

<p><strong>Technischer Redakteur</strong> — Ich schreibe Anleitungen zur Einrichtung und zur Wiederherstellung von Profilen, beschreibe Einstellungen und verfasse Lizenzhinweise.</p>

<p><strong>QA-Tester</strong> — Ich teste die Modi „Operationen“, „Zeitprüfungen“ und „Feinde“. Ich stelle gemeldete Probleme nach und prüfe die Korrekturen.</p>

<p><strong>Entwickler für Testautomatisierung</strong> — Ich automatisiere Tests des Launchers für verschiedene Sprachen und Fenstergrößen und spiele aufgezeichnete Einzelbilder für Regressionstests ab.</p>

<p><strong>Build Engineer</strong> — Ich erstelle die Laufzeitumgebung und den Launcher für <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 und prüfe die Paketinhalte und die Hashwerte der Dateien.</p>

<p>Das Team von <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> entwickelte die zugrunde liegende Technik der statischen Rekompilierung. Angaben zu den Urhebern des Originalspiels und der verwendeten Ressourcen findest du unter „<a href="Rights.md#credits-rechte-und-lizenzen">Rechte und Bedingungen</a>“.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified für <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliotheken und Grafiken

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) und [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — Grafik-, Plattform- und Compilertechnik des Hostsystems.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[Lizenztexte und Hinweise zu den Komponenten](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Projektziele, Wartung und freiwillige Unterstützung</strong></summary>

#### Projektziele und Verbreitung

<p><strong>Zweck.</strong> Bereite im Launcher die Dateien vor, wähle ein Profil aus und starte das Spiel mit den gespeicherten Einstellungen. Lege für Spieler, die sich einen PC teilen, aber eigene Spielstände und Tastenbelegungen möchten, getrennte Profile an.</p>

<p><strong>Bedingungen für die Weitergabe.</strong> Die Lizenz jeder Komponente regelt deren Nutzung, Änderung und Weitergabe. Die Entscheidung, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified kostenlos anzubieten, schränkt die durch diese Lizenzen gewährten Rechte nicht weiter ein.</p>

<p>Nur <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> läuft in dieser Version. Der Launcher wählt die Laufzeitumgebung passend zu Edition und Version. Sie vergleicht die <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>-Werte der benötigten Dateien mit bekannten Werten. Das Umbenennen eines anderen Spiels ändert diese Werte nicht. Abweichungen verhindern den Start.</p>

#### Projektpflege und Updates

<p><strong>Rolle des Autors.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> pflegt die Anpassungen für das Spiel, die Launcher-Oberfläche und die Integration der <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Einstellungen. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified basiert auf <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Beide Projekte entscheiden unabhängig voneinander über ihre Veröffentlichungen.</p>

<p><strong>Versionsunterschiede.</strong> Steuerung, HUD-Anordnung, Grafikoptionen und Datenvorbereitung können vom Originalspiel und von anderen Versionen auf Basis von <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ abweichen. Anleitungen für andere Versionen können sich auf andere Ordner, Befehle oder Konfigurationsformate beziehen.</p>

<p><strong>Ablauf der Veröffentlichung.</strong> Der Autor von <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified wählt Änderungen aus, prüft die Kompatibilität und entscheidet über den Zeitpunkt der Veröffentlichung. Änderungen am Ursprungsprojekt werden nicht automatisch übernommen. Prüfe vor dem Update die installierte Version im Profilmenü, lies die Versionshinweise und exportiere dein Profil. Launcher-Updates und Spielpatches werden getrennt verteilt.</p>

#### Freiwillige Unterstützung des Autors

<p>Finanzielle Unterstützung ist freiwillig. Öffne <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> im Browser, um <a href="https://boosty.to/vasyanvc">ein Abonnement abzuschließen</a> oder <a href="https://boosty.to/vasyanvc/donate">einmalig etwas beizutragen</a>. Du kannst auch den Link oder den QR-Code auf dem Startbildschirm des Launchers oder unter „Informationen“ nutzen. Prüfe vor einer Zahlung, ob die Seite <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> gehört.</p>

<p><strong>Gleicher Zugang.</strong> Der Zugriff auf Anwendung, Funktionen und Updates ist unabhängig von einer finanziellen Unterstützung. Ein Beitrag gewährt weder Rechte am Spiel noch bevorzugten Support oder eine Zusage, eine Funktion umzusetzen.</p>

<p><strong>Zahlungen.</strong> Der Launcher nimmt keine Zahlungen an und fragt keine Zahlungsdaten ab. Prüfe vor dem Überweisen den Empfänger, die Gebühren, die Erstattungsregeln und die Datenschutzbedingungen des Zahlungsdienstes. Weder Gemeinnützigkeit noch Steuervorteile werden zugesichert. Die rechtliche Einordnung hängt von den Umständen und dem geltenden Recht ab.</p>
</details>

## Ehrentafel

Der Startbildschirm zeigt eine Vorschau. Sind Namen verfügbar, klappe die Liste auf, um nach einem Spitznamen zu suchen oder zu einer Gruppe zu springen. Öffne bei einem kleinen Fenster die „Ehrentafel“. Den <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty-QR-Code kannst du vergrößern. Steht eine Aktualisierung aus, schließe die vergrößerte Ansicht des Codes und die aufgeklappte Ehrentafel, um sie zu sehen. Link und QR-Code unten auf der Unterstützertafel führen zum Boosty-Profil des Autors. Den Link für eine einmalige Spende findest du unter "Informationen".

### Unterstützung auf Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Reclassified unterstützen · Monatsabo oder einmalige Spende · Dein Spitzname auf der Ehrentafel im Launcher · boosty.to/vasyanvc"></picture></a></p>

#### So kannst du das Projekt unterstützen

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monatsabo ↗](https://boosty.to/vasyanvc)** — Scanne den QR-Code und wähle auf der Seite des Entwicklers eine Abostufe aus.
- **[₽ Einmalige Spende ↗](https://boosty.to/vasyanvc/donate)** — Der Link öffnet das Formular für eine einmalige Spende. Dafür brauchst du kein Abo.

[Sicher bezahlen](../SECURITY.md#sicher-bezahlen) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

Die Unterstützung ist freiwillig. [Abos](https://boosty.to/vasyanvc) und [einmalige Spenden](https://boosty.to/vasyanvc/donate) haben keinen Einfluss auf den Zugang zu Funktionen, Updates oder Builds.

<p align="center"><strong>Monatliche Abopreise am 30. Dezember 2026</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Rang im Launcher</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Marschall</strong></td><td align="center">5 000</td><td align="center">65,00</td><td align="center">61,00</td></tr>
<tr><td align="center"><strong>General</strong></td><td align="center">2 500</td><td align="center">33,00</td><td align="center">31,00</td></tr>
<tr><td align="center"><strong>Hauptmann</strong></td><td align="center">1 000</td><td align="center">13,00</td><td align="center">12,20</td></tr>
<tr><td align="center"><strong>Feldwebel</strong></td><td align="center">500</td><td align="center">6,50</td><td align="center">6,10</td></tr>
<tr><td align="center"><strong>Soldat</strong></td><td align="center">250</td><td align="center">3,30</td><td align="center">3,10</td></tr>
</tbody></table>

<p align="center">Prüfe vor der Zahlung Betrag und Währung auf <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.</p>

Die Liste ist öffentlich. Wähle einen Spitznamen, den andere sehen dürfen. Veröffentliche keine Belege oder Zahlungsdaten. Die aktuellen Preise findest du auf <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

| Abschnitt | Was erscheint |
| --- | --- |
| ₽ **[Einmalige Spenden](https://boosty.to/vasyanvc/donate)** | Spitznamen und Beträge in Rubel. Die Liste ist unabhängig vom Betrag nach Spitznamen sortiert. |
| 🎖️ **[Abonnements](https://boosty.to/vasyanvc)** | Marschall, General, Hauptmann, Feldwebel und Soldat in dieser Reihenfolge. Jede Gruppe zeigt Spitznamen ohne Abonnementpreise. Leere Gruppen bleiben ausgeblendet. |

Zuerst erscheinen Namen mit den Anfangszeichen 0–9, dann Namen mit A–Z oder a–z und schließlich alle übrigen Namen. Innerhalb der Gruppen werden Zahlen nach ihrem Wert sortiert, sodass 2Fox vor 12Fox steht.

Ich aktualisiere die [öffentliche Unterstützerliste](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) von Hand. Eine Zahlung fügt keinen Namen automatisch hinzu. Der Launcher prüft die Liste auf dem Startbildschirm und kann offline eine zwischengespeicherte Kopie anzeigen. Einzelheiten findest du unter „[Netzwerkzugriff](TECHNOLOGY.md#lokale-daten-und-netzwerkzugriff)“ und „[Fehlerbehebung](../SUPPORT.md#ehrentafel)“. Lass Zahlungsdaten und Belege in öffentlichen Meldungen weg.

### Wer die Liste aktualisiert

🔐 **VasyanVC** · Alle können die Liste ansehen und herunterladen. Nur der Inhaber des Entwicklerkontos kann das Original bearbeiten.

Der Launcher ruft die Liste nur von der vom Entwickler festgelegten Adresse ab. Änderungen an einer lokalen Kopie wirken sich nicht auf die Anzeige bei anderen Spielern aus. [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Offizielle Liste · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Vollständiger Schriftzug](../../../docs/reclassified-wordmark.svg) · [Kurzlogo](../../../docs/reclassified-app-icon.svg) · [Zurück zum Start](../README.md#erste-schritte)

---

<sub>[↑ Zurück zur Projektreferenz](README.md#projektreferenz) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
