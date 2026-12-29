# Vom eigenen PS Vita-Spiel bis zum ersten Start

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) **[<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#erste-schritte) › [Alle Anleitungen](README.md) › [🎮 Erster Start](README.md#erster-start)</sub>

> [!IMPORTANT]
> Dieses Handbuch deckt den internen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Launcher ab. Die Dokumentation ZIP enthält keinen Installer. Sie benötigen Ihre eigene legal gekaufte Kopie des ursprünglichen <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Spiels und der offiziellen Systemsoftware. Wenn Sie ein Update verwenden, passen Sie den Titel ID an das Basisspiel an. · [offizielle Systemsoftware](#4-systemsoftware-einrichten)

[Checkliste für die eigene Edition abrufen](Setup.md) · [Importmethode wählen](Setup.md#importmethoden) · [Problem bei der Einrichtung melden](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

[Anforderungen](#anforderungen) · [Erster Start](#erster-start) · [Einfuhr](#3-spiel-importieren) · [Systemsoftware](#4-systemsoftware-einrichten) · [Nächster Start](#eine-zweite-sitzung-starten) · [Aktualisierungen](#aktualisierungen)

[Offline-Checkliste und Dateiverifizierung](Setup.md#eine-einzige-checkliste-erstellen)

## Anforderungen

Wir planen, einen PC mit 8 GB des Systems RAM zu testen. Bei den bisherigen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Tests wurden 16 GB verwendet. Stabile Leistung bei 8 GB bleibt ungeprüft. Der Videospeicher ist separat.

| Position | Aktueller Entwicklungsaufbau |
| --- | --- |
| System | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Der Launcher Guide empfiehlt eine aktuelle Windows 11 Installation. |
| Launcher | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime ist separat erforderlich. Das interne Paket enthält.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, den <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python-Interpreter und unterstützende Skripte. |
| Grafik | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan bis <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Minimum GPU und VRAM werden noch ausgewertet. |
| Spiel | Ihre eigene passende <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita Edition bei 1.00. Normales Spiel funktioniert mit dem Basisspiel. Die Offline-Praxis erfordert das offizielle 1.02-Update für denselben Titel ID. · [Offline-Training](Profiles.md#offline-training-und-lokale-ergebnisse) |
| Systemsoftware | Offizielle <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Systemsoftware Ziel 3.74 oder höher Nur aktuelle Version 3.74. |
| Einfuhr | Ein Spielverzeichnis oder Standalone-Handling PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) und [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) verwendet eine lokale Installation von <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Den eigenen PC vergleichen

Der Test-Laptop läuft mit <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro mit einem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB von RAM und zwei Grafikprozessoren. Überprüfen Sie, welches GPU das Spiel verwendet hat, bevor Sie die Bildraten vergleichen.

| Dein Setup | Nächstgelegene Referenz | Was zu überprüfen ist |
| --- | --- | --- |
| 🔋 Integriertes <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon auf Batterie | [Zehn Missionseingänge](Performance.md#radeon-testreihe) | Vergleichen Sie den gleichen Missions- und Power-Modus. |
| 🔌 Integriertes <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon auf AC power | [Missionen 1 und 7](Performance.md#wiederholungstests-im-netzbetrieb) | Vergleichen Sie Läufe innerhalb derselben Zeile. Der Batterietest verwendete eine andere Baseline. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operation 1](Performance.md#operation-1) | Bei diesem historischen Test wurde eine andere Version und ein anderes Probenahmefenster verwendet. |
| 🔎 8 GB-System RAM | [Ausstehender Hardware-Test](ROADMAP.md#4-leistung-eines-pcs-mit-8-gb-ram-messen) | Für die Tests sind eine CPU mit vier Kernen und acht Threads sowie eine GPU mit 4 GB VRAM vorgesehen. Es gibt noch keine FPS-Schätzung. |

<sub>Vergleichen Sie zwei Läufe auf Ihrem eigenen PC mit der gleichen Mission, den gleichen Einstellungen und dem gleichen Power-Modus. · [Zwei Testläufe auf dem eigenen PC vergleichen](Comparison.md#zwei-testläufe-vergleichen)</sub>

### Plattformen

[🗺️ Entwicklungsphasen](ROADMAP.md#reihenfolge-der-plattformen) · [📊 <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Testergebnisse](Performance.md) · [🛟 Einrichtungshilfe](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

| Plattform | Verfügbarkeit |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | Aktuelle Entwicklungsversion. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 wird empfohlen. Windows 10 22H2 ist ein Kompatibilitätsziel. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Geplant neben <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android und Mods. Erste Tests sind für <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS mit <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan vorgesehen. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine und <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton bleiben ungeprüft. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Geplant neben <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux und Mods](ROADMAP.md#11-portierung-auf-android-planen). Unterstützte Geräte und Mindestanforderungen müssen noch festgelegt werden. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Geplant mit Vita Sync in der nächsten Phase. Das erste Ziel ist ein M1 <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac mit <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs liegen außerhalb des aktuellen Plans. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Wir planen einen Port zur Originalkonsole nach dem <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS-Port. Die Verwendung von <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo-Tastenaufforderungen unter PC erfordert keine Konsolenversion. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Vorläufig. Wir können einen Port nach der <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch-Phase erkunden. · [Offen](ROADMAP.md#mögliche-portierung-auf-wii-u) |

<details open><summary><strong>🖥️ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Spezifikationen und Frame Times</strong></summary>

#### Plattformen und Systemanforderungen

<p>Die aktuelle interne Version läuft unter <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. In jeder Phase werden wir die Leistung optimieren, die Stabilität erhöhen und den Launcher und seine Oberfläche verbessern.</p>

<p>In der ersten Phase planen wir, parallel zu den Portierungen auf <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 und <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android auch Mods zu entwickeln.</p>

<p>In der nächsten Phase planen wir die Portierung auf <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS und die Integration von Vita Sync. Danach soll die Portierung auf die ursprüngliche <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> folgen. Eine Version für <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U kommt erst anschließend infrage.</p>

<p>Der Mehrspielermodus ist noch nicht verfügbar. Er könnte während der Arbeit an den Versionen für <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux und <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android und den Mods oder in der <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS-Phase erscheinen. Ein Termin steht noch nicht fest.</p>

[Entwicklungsphasen](ROADMAP.md#reihenfolge-der-plattformen) · [Mehrspielermodus](ROADMAP.md#mehrspielermodus)

<p>Jede Plattform benötigt einen kompatiblen Launcher und Laufzeit. Es ist keine öffentliche Version verfügbar. Wenn eine Version auf <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> veröffentlicht wird, überprüfen Sie das Betriebssystem, die CPU-Architektur und die Version, bevor Sie sie herunterladen.</p>

<p>Die geplanten Konfigurationen sind Testziele. Mindestanforderungen, Bildraten und Veröffentlichungstermine stehen noch nicht fest. Kaufe keine Hardware allein aufgrund dieser Schätzungen.</p>

#### Windows-Hardware

<p>Bevorzugt <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. Das <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a>-Kompatibilitätsziel ist 22H2. Überprüfen Sie den <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>-Treiber und <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Das Erreichen des Startbildschirms bestätigt, dass das Launcher-Programm gestartet und ein Profil geladen wurde. Spiel-Setup und Gameplay erfordern separate Prüfungen.</p>

<p>Die aktuellen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Messungen verwenden 16 GB des Systems RAM. Die Prüfung bei 8 GB steht noch aus. Der Videospeicher ist separat.</p>

<p>Testlaptop mit <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB RAM und <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU mit 8 GB VRAM.</p>

<p>Weiteres Testziel sind 4 Kerne, 8 Threads, 8 GB RAM und 4 GB VRAM. Stabile 30 oder 60 FPS sind unbestätigt.</p>

<p>Plane Platz für entpacktes Spiel, Update, Systemsoftware, Shader-Cache und Profile ein. Beim Import können das Archiv und die entpackten Dateien gleichzeitig Speicherplatz belegen. Prüfe vor dem Entpacken, wie viel Platz frei ist.</p>

#### Leistung und Framezeit

<p>Starte mit 30 FPS und niedriger Renderauflösung. Für ein Bild bleiben bei 30 FPS etwa 33,3 ms, bei 60 FPS etwa 16,7 ms. Der FPS-Durchschnitt kann kurze Aussetzer verdecken.</p>

<p>Wähle unter „Leistungsanzeige“ die Option „Bildabstände“. Lege nach der Shader-Vorbereitung dieselbe Strecke zweimal mit unveränderter Stromversorgung, Auflösung und VSync-Einstellung zurück.</p>

<p>Sinkt die Bildrate, senke die Renderauflösung um eine Stufe. Teste die Kantenglättung getrennt. Hilft beides nicht, stelle die ursprüngliche Qualität wieder her und prüfe Hintergrundlast und Energiemodus.</p>
</details>

<details open><summary><strong>🗓️ Plattformpläne und mögliche zukünftige Häfen</strong></summary>

#### Linux-Testplan

<p>Für die Tests sind <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 GB RAM und eine Grafikkarte mit <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>-Treiber vorgesehen. Wir vergleichen diese Konfiguration mit <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows und testen andere Distributionen separat.</p>

<p><a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> und <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan sollen erhalten bleiben. Wir testen <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> und die Herstellertreiber getrennt und prüfen jeweils Shader, Audio, Eingabe und Bildabstände.</p>

<p>Das Launcher-Fenster, Profilpfade und Dateisperren müssen angepasst werden. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine und <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton sind ungeprüft.</p>

#### Android

<p>Die Arbeiten an <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android sind neben <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux und Mods geplant. Noch ist keine Version oder Gerätekompatibilitätsliste verfügbar.</p>

#### macOS und Apple Silicon

<p>Die ersten Tests sind auf einem <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> mit <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a> geplant. Wir vergleichen 8 und 16 GB gemeinsamen Arbeitsspeicher und beginnen mit 16 GB. Die Mindestversion von macOS steht noch nicht fest.</p>

<p>Für <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon ist eine <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64-Version nötig. Wir planen, <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> zu verwenden und <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>-Shader in die <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language zu übersetzen. Übernimm den Shader-Cache der <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Version nicht.</p>

<p>CPU und GPU teilen sich den Speicher. Wir werden das Hochladen von Texturen, die Speicherauslastung und die Gleichmäßigkeit der Bildabstände nach dem Aufwärmen des Geräts prüfen. <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel-<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs sind derzeit nicht eingeplant.</p>

<p>Parallel zur Portierung auf <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planen wir die Synchronisierung über Vita Sync. Diese Funktion ist noch nicht verfügbar.</p>

#### Originale Nintendo Switch

<p>Nach der <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS-Phase planen wir eine Portierung auf die <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> der ersten Generation. Es gibt noch keine Konsolenversion. Anforderungen an die Systemsoftware, Speicherplatzbedarf und angestrebte Bildrate legen wir nach den Tests fest.</p>

<p>Zunächst prüfen wir Speichergrenzen, Grafik und Eingabe, danach den Handheld- und den TV-Modus. Die Kompatibilität ist noch offen.</p>

<p><picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console legt PC-Symbole fest. Nutze mit <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con oder <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller am PC die PC-Version.</p>

#### Wii U

<p>Nach der Nintendo-Switch-Phase könnten wir eine Portierung für <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U prüfen. Entwicklungsarbeiten sind nicht eingeplant.</p>
</details>

## Erster Start

**Halten Sie die interne Installation zusammen.** Starten Sie <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified aus seiner Launcher-Verknüpfung. Der Vorschauordner hängt von anderen Teilen der Installation ab, um Profile zu laden und das Spiel vorzubereiten. Wenn Sie nur diesen Ordner verschoben haben, [überprüfen Sie die Installation](../SUPPORT.md#startprobleme-und-schwarze-bildschirme), bevor Sie die Spielerdaten ändern.

1. Erstelle ein Profil. Wähle einen Avatar und eine Sprache für die Benutzeroberfläche. Dein Spitzname muss 10–24 Zeichen lang sein und darf keine Leerzeichen enthalten. Erlaubt sind nur Buchstaben (A–Z, a–z), Ziffern (0–9) und die Sonderzeichen (`! ? . _ -`). Verwende mindestens einen Großbuchstaben, eine Ziffer und eines dieser Sonderzeichen. Der Assistent speichert deinen Fortschritt während der Einrichtung. Unterbrochene Einrichtung fortsetzen. · [Fortsetzen eines unterbrochenen Setups](Profiles.md#profileinrichtung-fortsetzen)

   Der Launcher verwendet Ihre Schnittstellensprache für Datei- und Ordner-Picker-Titel. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows bietet Standard-Tasten wie Öffnen und Abbrechen, so dass ihre Sprache variieren kann.
2. Wählen Sie Display, Grafik, Sound, Steuerelemente und HUD-Einstellungen. Beginnen Sie mit Standardeinstellungen, wenn Sie die Leistung später vergleichen möchten.
3. **Open Game Setup.** Wählen Sie Ihr Spiel und Ihre Systemsoftware in jeder Reihenfolge aus. Bestätigen Sie den erkannten Titel ID, wählen Sie eine verfügbare Sprache aus und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch Ihre Auswahl an.
4. Beenden Sie das Erstellen des Profils. Wählen Sie Weiter, überprüfen Sie Cheats und Informationen und wählen Sie Profil erstellen.
5. **Shader vorbereiten.** Wählen Sie auf dem Startbildschirm Shader Compilation unter Play aus, wenn Sie dazu aufgefordert werden. Ein Treiberupdate oder ein Cache-Reset erfordert möglicherweise eine weitere Kompilierung.
6. Bestätigen sie das aktive profil und die edition wenn play gesperrt bleibt, überprüfen sie die beiden vorbereitungszeilen darunter. · [Wenn das Spiel gesperrt bleibt](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt)

### Ausgangspunkt auswählen

<details><summary>Ich habe einen Ordner, einen PKG oder ein Archiv</summary>

Wählen Sie für eine neue Ausgabe das Basisspiel und optional das passende regionale Update aus. Sie können Dateien in beliebiger Reihenfolge auswählen. Wenn Sie einen PUP einschließen, installiert das Launcher-Programm zuerst die Systemsoftware. Es installiert das Basisspiel vor dem Matching-Update. Praxis erfordert 1.02 für diese Edition. Wenn die Edition bereits installiert ist, wechseln Sie, ohne sie erneut zu importieren. Wählen Sie für einen Ordner das Verzeichnis mit <code>sce_sys</code> aus. Ein einzelner PKG benötigt keinen ZIP Wrapper. Verwenden Sie eine Edition pro Archiv. Sie können das Basisspiel, das passende Update oder beides verpacken. [Überprüfen Sie das Layout und die Limits](#3-spiel-importieren). · [Umschalten, ohne es erneut zu importieren](#5-prüfen-und-spielen)

</details>

<details><summary>Ich habe ein Backup oder nur ein Update</summary>

Halten Sie ein Content Manager-Backup für die Wiederherstellung bereit. Der Launcher kann es nicht direkt importieren. Ein 1.02-Update benötigt auch eine 1.00-Basis mit dem gleichen Titel ID. [Identifizieren Sie die Ausgabe](Editions.md) · Überprüfen Sie die Kopieranforderungen. · [Überprüfung der Kopieranforderungen](#2-privatkopie-anfertigen)

</details>

<details><summary>Ich habe das Spiel, brauche aber immer noch <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Systemsoftware</summary>

Verwenden Sie beim Setup des Spiels den Download oder wählen Sie Ihr eigenes PUP aus. Die aktuelle Version prüft den 3.74 PUP separat vom Spielupdate. Überprüfen Sie Dateigröße und <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. · [Dateigröße und SHA-256-Prüfsumme kontrollieren](#4-systemsoftware-einrichten)

</details>

## 1 Eigene Spielkopie identifizieren

[Titel-IDs und Spielsprachen vergleichen](Editions.md)

Überprüfen Sie den Titel ID auf der Karte oder in den Metadaten der installierten Anwendung. Verwenden Sie den gleichen ID für beide Ordner. Die Basis ist 1.00 und das unterstützte optionale Update ist 1.02. Ein Patch allein kann das Spiel nicht starten. Wählen Sie die Edition von ID, bevor Sie eine Sprache auswählen. PCSB00213 und PCSB00232 haben unterschiedliche Sprachsätze, obwohl beide europäische Veröffentlichungen sind.

## 2 Privatkopie anfertigen

Verwenden Sie Ihre eigene Kopie des Spiels. Wählen Sie eine Exportmethode, die für Ihr System und Ihren Standort zulässig ist. Führen Sie ein separates Backup.

- **Konsolen-Backup** Verbinden Sie auf einem System mit bereits verfügbarem Content Manager Assistant Ihren <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita mit dem PC, öffnen Sie Content Manager → Content Copy → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Anwendungen, wählen Sie das Spiel aus, wenn es aufgelistet ist, und kopieren Sie es. Überprüfen Sie die <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony-Anwendungsübertragungs- und Sicherungsanweisungen. Dies ist eine Wiederherstellungskopie. Ein Content Manager Backup ist kein unterstützter Launcher-Import. · [Antragsübertragung](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) · [Backup-Anweisungen](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Folder dump.** Wenn Ihr <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita bereits autorisierten Zugriff auf lesbare Spieldateien bietet, suchen Sie den Titelordner unter `gro0:app` für eine Karte oder `ux0:app` für ein installiertes Spiel. Kopieren Sie den vollständigen Ordner in ein neues Verzeichnis auf dem PC, wobei Dateinamen und Hierarchie beibehalten werden. Kopieren Sie den passenden Ordner aus `ux0:patch` separat, wenn das Update installiert ist. Überprüfen Sie die abgeschlossene Übertragung vor dem Trennen. Siehe den <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K-Schnellstart für das Vita-Verzeichnislayout. Seine Installer-Formate unterscheiden sich von diesem Launcher. · [Vita3K Schnellstart](https://vita3k.org/quickstart)
- **Bestehendes Paket.** Wenn Sie bereits ein kompatibles PKG aus einer autorisierten Quelle haben, wählen Sie es direkt aus. Der Launcher erwirbt das Spiel nicht, Updates oder fehlende Lizenzen. Verschlüsselte Backups, unvollständige Kopien und modifizierte ausführbare Dateien können die Überprüfung fehlschlagen. Wenn Sie sie umbenennen oder in ein ZIP einfügen, werden sie nicht kompatibel.

Beispiel für die <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US Edition. Wählen Sie jeden Ordner aus, der direkt `sce_sys` enthält. Halten Sie Ihre Originale außerhalb der beschreibbaren Bibliothek.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Spiel importieren

Erstellen Sie ein lokales Profil. Öffnen Sie die Spieleinrichtung und wählen Sie Ordner oder Paket. Wenn die Basis und das Update getrennt sind, können Sie zuerst eine auswählen. Halten Sie in einem kombinierten Archiv die beiden Verzeichnisse getrennt. Das Ändern des Titels ID löscht die vorherige Quellenauswahl. Der Launcher liest die lokalen Metadaten und prüft den Titel ID und die Version, bevor er eine Auswahl annimmt. Verwenden Sie 1.00 für das Basisspiel und 1.02 für sein optionales Update. Das Bestehen dieses Schecks garantiert nicht, dass die ausführbare Ressource oder jede Ressource übereinstimmt.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR benötigen [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) in seiner Standard-<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Installation. Fügen Sie höchstens ein Basisspiel und ein passendes Update hinzu. Eine nicht unterstützte Version oder ein zweites Spiel im selben Archiv führt dazu, dass das Launcher-Programm die gesamte Auswahl ablehnt. Der Importeur lehnt doppelte Pfade und verschlüsselte Einträge ab. Extrahieren Sie verschachtelte Archive separat. Ein Standalone PKG benötigt keinen Archiv-Wrapper.

Wenn ein <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR-Archiv nicht geöffnet werden kann, testen Sie Ihr eigenes Archiv in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip und überprüfen Sie den Titel ID und die Version jedes Elements. Der Launcher erkennt nun gewöhnliche <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5-Einträge mit leeren Linkfeldern. Wenn das Archiv den Test besteht, das Launcher-Programm ihn jedoch immer noch ablehnt, [melden Sie das Setup-Problem](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Fügen Sie die <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip-Version und die unverpackte Größe hinzu. Halten Sie Dateinamen, Pfade und Spieldaten privat.

### Speicherplatz für das Archiv prüfen

📦 **Vor der Einfuhr** · Öffnen Sie in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip das Archiv auf der obersten Ebene und wählen Sie alle Einträge aus. Verwenden Sie die gesamte ungepackte Größe in Bytes. Die Spalte Packed Size zeigt komprimierte Daten an und kann den benötigten Platz unterschätzen.

| Was zu überprüfen ist | Grenzwert oder Anforderung |
| --- | --- |
| Archivinhalte | Bis zu 50.000 Einträge und 8 GiB nach dem Entpacken (8.589.934.592 Byte). Mehr freier Speicherplatz erhöht keine der beiden Grenzen. |
| Temporäre Fahrweise | Unverpackte Größe plus 256 MiB. Ein 3-Gib-Archiv nach der Extraktion benötigt 3.328 MiB temporären Speicherplatz. |
| Bibliotheksantrieb | Lassen Sie zusätzlichen Platz für das installierte Spiel und Updates. Wenn sich beide Standorte ein Laufwerk teilen, Budget für beide auf einmal. Siehe gemessene Größen. · [Gemessene Größen anzeigen](Performance.md#lokaler-speicher) |

[Berechnen Sie temporären Speicherplatz auf <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#eine-einzige-checkliste-erstellen) · Wählen Sie Archiv und geben Sie nur die ungepackte Bytezahl ein. Geben Sie für das obige Beispiel `3221225472` ein. Die Berechnung kann Ihr Archiv nicht inspizieren oder beide Laufwerke überprüfen.

## 4 Systemsoftware einrichten

Verwenden Sie eine unveränderte offizielle PUP von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified akzeptiert derzeit nur 3.74. Das Ziel ist 3.74 oder höher. Wir planen, Unterstützung für neuere Versionen hinzuzufügen, wenn wir sie verifizieren.

| Datei | Ergebnis |
| --- | --- |
| Original <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Akzeptiert, wenn Header, Größe und <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 übereinstimmen. Der Launcher überprüft die lokale Datei vor der Installation erneut. |
| Ein späteres <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony Release | Warten Sie auf eine Launcher-Version, die diese explizit unterstützt. Eine höhere Versionsnummer allein kann die Kompatibilität nicht bestätigen. |
| Ältere, modifizierte, unvollständige oder unbekannte PUP | Abgelehnt. Erhalten Sie die Originaldatei direkt von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Das Umbenennen einer Datei kann ihren Inhalt nicht ändern. |

Öffnen Sie die Systemsoftware-Zeile im Spiel-Setup. Wählen Sie Herunterladen, um das Update von der [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/)-Supportseite anzufordern, oder wählen Sie ein lokales PUP aus. Der lokale Check funktioniert offline. Ein Firmware-Download installiert keinen Spiel-Patch.

Wenn die Systemsoftware immer noch zu fehlen scheint, lassen Sie den vorhandenen Ordner an Ort und Stelle. Der Launcher überprüft den installierten Versionsrekord und zwei erforderliche Module mit der gleichen Dateiliste, die die Laufzeit verwendet. Ein Ordnername allein kann nicht feststellen, dass die Installation abgeschlossen ist. Wählen Sie den ursprünglichen PUP erneut aus oder verwenden Sie den Download und überprüfen Sie dann die Systemsoftware-Anzeige.

Für den offiziellen 3.74 PUP beträgt die erwartete Größe 133.834.240 Bytes. Beide Pfade prüfen <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Um Ihre eigene Datei in <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell zu inspizieren, führen Sie das Folgende aus dem Verzeichnis aus, in dem es enthalten ist, und ersetzen Sie den tatsächlichen Namen.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Prüfen und spielen

[🔒 Play ist gesperrt](../SUPPORT.md#warum-ist-die-schaltfläche-spielen-gesperrt) · [🪟 Leeres Fenster oder schwarzer Bildschirm](../SUPPORT.md#startprobleme-und-schwarze-bildschirme)

1. Wählen Sie die Spielsprache aus. Verwenden Sie Check and apply, um ausstehende Änderungen zu speichern oder Check, um die aktuelle Einrichtung zu überprüfen. Sie können zwischen installierten Editionen wechseln, ohne sie erneut zu importieren.
2. Überprüfen Sie die Spiel- und Systemsoftware-Indikatoren.Wenn Sie ein Update ausgewählt haben, bestätigen Sie die Edition und Version.
3. Zurück zum Hauptmenü. Wenn die Shader Compilation unter Play aussteht, wählen Sie sie aus und warten Sie, bis sie abgeschlossen ist. Das Ändern von Editionen oder das Aktualisieren Ihres Grafiktreibers kann einen neuen Shader-Cache erfordern.
4. Überprüfen Sie das aktive Profil und wählen Sie Play. Wenn der Button gesperrt bleibt, folgen Sie dem ausstehenden Schritt direkt darunter.

**Eine Edition ausgewählt halten.** Wenn die einzige installierte Edition von Ihrer gespeicherten Auswahl abweicht, kann das Launcher-Programm sie vorübergehend anzeigen. Um es zu behalten, wählen Sie seine Sprache aus, auch wenn es bereits hervorgehoben ist, und wählen Sie dann Überprüfen und Anwenden. Canceling lässt Ihre gespeicherte Edition unverändert. Wenn Sie mehrere Editionen haben und keine ausgewählt ist, wählen Sie zuerst den Titel ID.

Halten Sie Ihr Spiel, PUP, speichert und Profilexporte privat. Ein erfolgreicher Hash-Check legt nur die Dateiidentität fest. Bevor Sie einen Screenshot oder Bericht freigeben, entfernen Sie persönliche Pfade und Benachrichtigungen.

---

[Erste Schritte](../README.md#erste-schritte) · [Erster Start](#erster-start) · [Bedienelemente konfigurieren](PLAYER.md#steuerung)

[Spielaufbau und erster Start](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Eine zweite Sitzung starten

Wählen Sie das Profil nach Name und Avatar aus. Überprüfen Sie die Edition unter Spieleinrichtung und verwenden Sie Play. Wiederverwendung vorbereiteter Dateien für andere Profile auf diesem PC. Überprüfen Sie nach einem Treiber-Update oder einer Änderung der Rendering-Skala, ob die Shader-Vorbereitung erneut angefordert wird.

**Wenn Play nicht verfügbar ist**, lesen Sie den ausstehenden Schritt direkt darunter. Verwenden Sie die Spieleinrichtung → Datenbank, um das Quellpaket oder das vorbereitete Verzeichnis zu finden. Suchen Sie in Informationen nach Profilen, Shadern oder HUD, um Hilfe zu finden, ohne einen Browser zu öffnen. · [Spiel-Setup → Datenbank](Profiles.md#dateien-in-der-datenbank-finden)

## Aktualisierungen

**Welche Version schaust du dir an?** Die Titelleiste und das Profilmenü zeigen die installierte <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified-Version an. Das Spiel-Setup zeigt die Spielversion an und überprüft die <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita-Systemsoftware separat. 3.74 neben 1.00 zu sehen ist normal, wenn Sie ohne den optionalen Patch spielen.

| Was sich geändert hat | Was zu überprüfen ist |
| --- | --- |
| <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified Version | Wählen Sie im Profilmenü die Versionsnummer aus, um die installierten Versionshinweise zu lesen, falls verfügbar. Überprüfen Sie auf Updates hat keine Update-Quelle in dieser Version. [Exportieren Sie jedes Spielerprofil](Profiles.md#auf-dem-ursprünglichen-pc) vor dem Wechsel der Versionen. Das Repository ZIP kann das Launcher-Programm nicht aktualisieren. |
| Basisspiel · 1.00 | Überprüfen Sie Ihren Titel ID. Wenn Sie nur das Update haben, importieren Sie zuerst das Originalspiel. Das 1.00-Paket benötigt keinen Patch. Die Gameplay-Berichterstattung wird separat verfolgt. · [Titel-ID prüfen](Setup.md#eigene-spielkopie-auswählen) · [Gameplay-Abdeckung](Editions.md#ergebnisse-richtig-einordnen) |
| Offizieller Game Patch · 1.02 | Halten Sie die 1.00-Basis. Passen Sie den Titel ID auf beiden Kopien an und [importieren Sie das Update](#3-spiel-importieren). Der Download der Systemsoftware kann diesen Patch nicht bereitstellen. |
| <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita Systemsoftware · 3.74 nur in dieser Version | Öffnen Sie [Spiel-Setup → Systemsoftware](#4-systemsoftware-einrichten). Wählen Sie Herunterladen oder verwenden Sie eine PUP-Datei vom [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/)-Support. Das Spiel wird dadurch nicht aktualisiert. |
| Grafiktreiber | Prüfen Sie die Shader-Bereitschaft unter Play. Wenn die Vorbereitung aussteht, lassen Sie sie vor dem [Vergleich der Leistung](Comparison.md#zwei-testläufe-vergleichen) abschließen. |

<details>
<summary>Vor und nach dem Ändern einer Version</summary>

**Vorher** · Beenden Sie die Sitzung und kehren Sie zum Startprogramm zurück. Halten Sie den vorherigen Export intakt und speichern Sie den neuen unter einem anderen Namen. Profil-ZIPs enthalten persönliche Daten und sind unverschlüsselt. Halten Sie sie privat.

**Nach** · Bestätigen Sie den aktiven Spieler, Titel ID und Spielversion. Verwenden Sie die Profil-Checkliste, um einen vertrauten Checkpoint, eine HUD-Voreinstellung und die Anzahl der verdienten Trophäen zu vergleichen. Wenn der Fortschritt falsch aussieht, machen Sie eine [Pause, bevor Sie ein neues Save schreiben](Profiles.md#fehlender-spielfortschritt). · [Profilprüfliste](Profiles.md#übertragung-prüfen)

Kopieren Sie diesen Block in eine private Notiz, um zwei Sitzungen zu vergleichen.

```text
Launcher-Build vorher / nachher
Titel-ID und Spielversion vorher / nachher
Prüfung der Systemsoftware
Treiberversion und Stand der Shader-Vorbereitung
Kontrollpunkt, HUD-Voreinstellung und Anzahl der Trophäen
Erster festgestellter Unterschied
```

</details>

**Irgendetwas hat aufgehört zu arbeiten?** Wenn die gleiche Aktion an einer früheren Version funktioniert hat, melden Sie eine Regression. Wenn das Setup nie abgeschlossen wurde, identifizieren Sie den ersten blockierten Schritt. Sie können eine Beobachtung melden, ohne eine ältere Version neu zu installieren. · [eine Regression melden](Reports.md#hat-es-vorher-funktioniert) · [Identifizieren des ersten blockierten Schritts](../SUPPORT.md#probleme-bei-der-einrichtung-melden)

## Launcher-Referenz

<details open><summary><strong>🎮 PC Setup, Profile und das Hauptmenü</strong></summary>

#### Windows 11, Windows 10 und PC-Einrichtung

<p><strong>Empfohlene Konfiguration.</strong> Verwende eine offizielle, lizenzierte und aktivierte Installation von <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 mit aktuellen Updates. Für private PCs eignen sich Home und Pro. Der Launcher erfordert kein Abo für <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>. Er fragt keinen <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Produktschlüssel ab und verwaltet die Aktivierung nicht.</p>

<p>Kompatibilität mit <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Der reguläre Support für Windows 10 Home und Pro endete am 14. Oktober 2025. Für LTSC-Versionen und erweiterte Sicherheitsupdates gelten eigene Fristen. Die Kompatibilität hängt vom Build des Betriebssystems, den Treibern und den Systemkomponenten ab. Es wurden nicht alle Versionen von Windows 10 getestet.</p>

<p><strong>Benutzeroberfläche und Spiel.</strong> Das <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 Paket enthält.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. Menüs erfordern <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Wenn das Fenster leer ist, überprüfen Sie die Laufzeit und reparieren Sie sie bei Bedarf mit dem Installationsprogramm von Microsoft. Der Renderer benötigt einen <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>-Treiber. Erhalten Sie Treiber-Updates von der Grafik oder PC Hersteller.</p>

#### Erster Start und Anpassung

<p>Wähle beim ersten Start oder beim Hinzufügen eines Profils über das Stiftsymbol einen von 27 Avataren aus. Wähle eine Menüsprache. Dein Spitzname muss 10–24 Zeichen lang sein und darf keine Leerzeichen enthalten. Erlaubt sind nur Buchstaben des englischen Alphabets, Ziffern und die Sonderzeichen (<code>! ? . _ -</code>). Verwende mindestens einen Großbuchstaben, eine Ziffer und eines dieser Sonderzeichen.</p>

<p>Neun Segmente am unteren Rand zeigen den aktuellen Schritt an. Nach der Namenswahl folgen „Anzeige“, „Grafik“, „Ton“, „Steuerung“, „Interface (HUD)“, „Spiel einrichten“, „Cheats“ und „Informationen“. Du musst keine Cheats aktivieren.</p>

<p>Änderungen werden automatisch gespeichert. Mit „Zurück“ und „Weiter“ wechselst du zwischen den Schritten. Nach dem Speichern des Namens setzt der Launcher die Einrichtung beim nächsten Öffnen fort. „Profil erstellen“ öffnet das Hauptmenü.</p>

<p>Das erste Profil ist erforderlich. Um die Einrichtung eines weiteren Profils abzubrechen, wähle „Abbrechen“ unter dem Fortschrittsbalken. Nach zwei Sekunden kannst du „Beenden“ wählen. Damit löschst du das unfertige Profil. Prüfe anschließend, welches Profil aktiv ist.</p>

#### Hauptmenü und Startablauf

<p><strong>Erste Schritte.</strong> Wähle im Hauptmenü ein Profil. Ist „Spielen“ nicht verfügbar, prüfe die Einträge darunter. Prüfe zuerst Spiel und Systemsoftware und bereite dann die Shader vor. Anzeige, Grafik, Steuerung, HUD und Ton lassen sich vor Missionsbeginn einstellen.</p>

<p><strong>Änderungen speichern.</strong> Änderungen an den Standardeinstellungen wirken sofort. Wähle „Speichern“, um sie zu behalten. Wenn beim Verlassen eine Abfrage erscheint, wähle „Speichern“ oder „Abbrechen“. Benannte Voreinstellungen werden separat erstellt.</p>

<p><a href="PLAYER.md#menümusik">Menü Musik</a>. Wählen Sie auf dem Startbildschirm den Datensatz aus, um die Wiedergabe zu unterbrechen oder fortzusetzen. Wenn der Track nicht geladen wird, wählen Sie den Datensatz erneut aus, um ihn erneut zu versuchen. Ziehen Sie mit der Maus oder dem Finger über die Wellenform, um zu suchen. Wenn der Record-Button fokussiert ist, drücken Sie die Registerkarte, um die Timeline zu erreichen. Drücken Sie die linke oder rechte Pfeiltaste, um eine Sekunde nach der anderen zu bewegen. Fokussieren Sie auf einem Controller die Zeitleiste, drücken Sie Bestätigen und drücken Sie dann links oder rechts auf das D-Pad. Drücken Sie Bestätigen oder Zurück zum Ende. · <kbd>Tab</kbd></p>

<p><strong>Links und Verfügbarkeit.</strong> Am unteren Rand des Startbildschirms öffnet der linke QR-Code <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Das Supporter Board verlinkt auf <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Oben in den Informationen öffnen die drei QR-Codes das <a href="https://github.com/VasyanVC">GitHub-Profil von <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified">Reclassified</a> und <a href="https://boosty.to/vasyanvc">Boosty</a>. Um das private Reclassified-Repository zu öffnen, melden Sie sich bei <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub mit einem Konto an, das Zugriff hat. Das Repository ZIP enthält Dokumentations- und Supportressourcen. Es enthält keine spielbare Version. Modifikationen und Native Sync sind noch nicht verfügbar. Native Sync ist das aktuelle Menü-Label. Die <a href="ROADMAP.md#reihenfolge-der-plattformen">Roadmap</a> listet die Vita Sync-Integration als geplante Arbeit auf.</p>
</details>

<details open><summary><strong>📦 Pakete, Archive und befristete Dateien</strong></summary>

#### Dein Spiel und die Systemsoftware

<p><strong>Quelldateien.</strong> Wähle unter „Spiel einrichten“ einen Ordner oder ein Paket aus deiner eigenen Spielkopie. Soweit Gesetz und Lizenz es zulassen, kannst du ein lokales Abbild (Dump) deiner Kopie erstellen. Achte auf die passende Region und Update-Version. Pakete verschiedener Editionen können inkompatibel sein.</p>

<p><strong>Systemsoftware.</strong> Die Systemsoftware wird separat benötigt. Beachte beim Bezug und bei der Nutzung die Bedingungen des Anbieters. Die Anleitung zur Installation der PUP-Datei findest du im Abschnitt „Systemsoftware“.</p>

<p><strong>Überprüfung.</strong> Wählen Sie Check aus, um den Status der installierten Dateien zu aktualisieren. Ready zeigt technische Kompatibilitätsprüfungen an, die keine Herkunftsnachweise oder Rechte gewähren können. Die Datenbank zeigt an, wo sich die Quelle und die aufbereiteten Daten befinden.</p>

<p><strong>Spielstände.</strong> Lege ein neues Profil an oder importiere dein eigenes Archiv. Sichere deinen Spielfortschritt vor dem Importieren oder Zurücksetzen. Bewahre dein Originalspiel, die Updates und persönliche Dateien getrennt von der Arbeitsbibliothek auf.</p>

#### Spieleinrichtung und Versionsprüfung

<p><strong>Erste Schritte.</strong> Wählen Sie Ihren Spielordner oder Ihre Paket- und Systemsoftware in jeder Reihenfolge aus. Version 1.00 ist genug für normales Spielen. Die Praxis erfordert das passende 1.02-Update. Wählen Sie eine Sprache und wählen Sie Check and apply. Während der ersten Einrichtung wendet Next auch diese Änderungen an.</p>

<p><strong>Regionale Editionen.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russland und Polen) und PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japan) verwenden separate Ordner. Für die Version 1.00 ist eine passende regionale Laufzeit erforderlich. Optionales Update 1.02 muss der Region Ihres Spiels entsprechen. Verfügbare Sprachen variieren je nach Edition. Einige Verbesserungen und Cheats zielen auf 1.02.</p>

<p><strong>Wechsel der Edition.</strong> Wählen Sie in der Spieleinrichtung eine installierte Edition und eine verfügbare Sprache aus. Sie können wechseln, ohne die gleichen Dateien erneut zu importieren. Wählen Sie Check and apply, dann überprüfen Sie die Shader-Bereitschaft. Ihr aktives Profil erinnert sich an die Wahl. Verwenden Sie separate Profile, um den Fortschritt auseinander zu halten.</p>

<p><strong>Ordner und Pakete.</strong> Wählen Sie das Spielverzeichnis für extrahierte Daten. Die Paketauswahl listet PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Mit einer Erweiterung können Sie eine Datei auswählen, aber der Inhalt benötigt immer noch das erwartete Layout. Ein Update kann das Basisspiel nicht ersetzen. Sie können Dateien in beliebiger Reihenfolge auswählen. Wenn ein PUP enthalten ist, installiert das Launcher-Programm ihn zuerst, gefolgt vom Basisspiel und dann dem passenden Update.</p>

<p><strong>Wenn die Überprüfung fehlschlägt.</strong> Überprüfen Sie, ob der Ordner zugänglich ist, ob das Laufwerk freien Speicherplatz hat und ob die Paketversion übereinstimmt. Sichern Sie den Fortschritt, bevor Sie erneut importieren. Vermeiden Sie das Mischen von Dateien aus der Installation einer anderen Person. Überprüfen Sie die Sprachen für jeden Titel ID, bevor Sie eine andere Edition importieren. · <a href="Editions.md#eine-spielsprache-finden">Sprachen für jede Titel-ID prüfen</a></p>

#### ZIP, 7z, RAR und PKG importieren

<p><strong>Launcher verwenden.</strong> Wählen Sie beim Setup des Spiels die Paketoption. Für ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z und <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR ruft diese Version die <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Installation von <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> unter C:\Programmdateien\7-Zip\7z.exe auf. Ein eigenständiges PKG kann direkt ausgewählt werden, ohne es vorher in ein ZIP einzufügen. · <code>C:\Program Files\7-Zip\7z.exe</code></p>

<p><strong>Mögliche Kombinationen.</strong> Verwende pro Archiv nur eine Edition. Das Archiv darf ein Basisspiel und ein Update oder nur eines von beiden enthalten. Der Launcher sucht nach PKG-Dateien und nach Ordnern mit sce_sys/param.sfo. Ist das Spiel in einer weiteren ZIP-Datei verpackt, entpacke diese zuerst separat.</p>

<p><strong>Manuelles Entpacken.</strong> Öffne dein eigenes Archiv in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, wähle „Entpacken“ und gib einen separaten leeren Ordner an. Behalte die Ordnerstruktur bei. Wähle eine entpackte PKG-Datei im Launcher aus. Bei einem entpackten Spiel wählst du den Ordner, der unmittelbar den Unterordner sce_sys enthält. Führe keine Ordner verschiedener Editionen zusammen.</p>

#### Importgrenzen und temporäre Dateien

<p><strong>Vor dem Entpacken.</strong> Der Launcher prüft alle Archiveinträge. Er lehnt verschlüsselte Einträge, Verknüpfungen, doppelte Pfade und Pfade außerhalb des Zielordners ab. Pro Archiv sind höchstens 50.000 Einträge und insgesamt 8 GiB unkomprimierte Daten zulässig.</p>

<p><strong>Freier Speicherplatz.</strong> Auf dem Laufwerk für temporäre Dateien muss Platz für die entpackten Daten und mindestens 256 MiB zusätzlich frei sein. Die Arbeitsbibliothek benötigt auch am Zielort Speicherplatz. Prüfe das Laufwerk für temporäre <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows-Dateien auch dann, wenn die Bibliothek auf einem anderen Datenträger liegt.</p>

<p><strong>Nach dem Entpacken.</strong> Das Entpacken ist auf fünf Minuten begrenzt. Danach prüft der Launcher die entstandenen Pfade, Pakettypen und Editionen. Bei der üblichen Bereinigung wird der temporäre Arbeitsordner entfernt. Die Prüfung belegt nicht die Echtheit der Inhalte. Verwende Archive aus einer vertrauenswürdigen Quelle.</p>
</details>

<details open><summary><strong>💾 Systemsoftware, Sprachen und Speicher</strong></summary>

#### Herunterladen und Installieren von Systemsoftware

<p><strong>Zwei Installationsmethoden.</strong> Wählen Sie einen lokalen.pup oder wählen Sie Download. Beide Pfade überprüfen derzeit die offizielle Dateigröße <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 und <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> mit bekannten Werten. Mismatches werden abgelehnt.</p>

<p><strong>So funktioniert der Download.</strong> Der Launcher fordert die Anbieterseite an und sucht das Systemupdate. Die Verfügbarkeit hängt vom Anbieter ab. Adressen, regionale Verfügbarkeit und Bedingungen können sich ändern. Wenn der Download fehlschlägt, können Sie eine kompatible Datei auswählen, die Sie rechtmäßig früher erhalten haben. Der Link PSVUPDAT.PUP öffnet die Seite von <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony zur Systemsoftware. Wenn das Launcher-Programm noch fehlende Dateien meldet, lassen Sie den Ordner an Ort und Stelle. <a href="#4-systemsoftware-einrichten">Installieren Sie die Systemsoftware</a> mit Download oder dem ursprünglichen 3.74 PUP neu. Der Launcher überprüft den Versionsrekord und zwei erforderliche Module.</p>

<p><strong>Separate Updates.</strong> Systemsoftware und Spielupdates erfüllen unterschiedliche Aufgaben. Ein Update der Systemsoftware aktualisiert das Spiel nicht und umgekehrt. Beim Herunterladen der Systemsoftware werden weder Level noch Spielstände noch Spielupdates übertragen.</p>

#### Launcher-Sprache, Spielsprache und Region

<p><strong>Sprache des Launchers.</strong> Das Anwenden einer Spielsprache legt auch das Launcher-Programm und die Overlay-Sprachen fest. Sie können dann die Schnittstellensprache im Profilmenü ändern. Diese Option wird für das aktive Profil gespeichert. Es betrifft Labels, Nachrichten, die Übersprungaufforderung und lokale Trophäenbenachrichtigungen. Es lässt text, dialoge und videos im spiel unverändert.</p>

<p><strong>Spielsprache.</strong> Der Launcher überprüft die Auswahl mit den in der Installation erkannten Sprachen. Wenn eine Sprache fehlt, überprüfen Sie Ihre Edition und Dateien. Der Selektor lädt keine Übersetzungen herunter oder liefert fehlende Sprachaufnahmen.</p>

<p><strong>Region und Datenübertragung.</strong> Die Region kennzeichnet die jeweilige Edition. Sichere deine Spielstände, bevor du sie zwischen Editionen verschiebst. Auch bei gleicher Sprache ist nicht garantiert, dass eine andere Version deinen Spielfortschritt oder dein Update akzeptiert.</p>

#### Speicherplatz, Arbeitsdateien und Sicherungen

<p><strong>Speicherorte der Dateien.</strong> Open Game Setup → Datenbank. Wählen Sie eine installierte Edition aus, um das Quellpaket, die extrahierten Dateien, Medien, Assets, Systemsoftware, Profil, Launcher und Diagnose zu finden. Show wählt eine Datei aus. Open tritt in einen Ordner ein. Einträge hängen von den verfügbaren Daten ab.</p>

<p><strong>Schreibzugriffe auf den Datenträger.</strong> Beim Importieren, Entpacken, Vorbereiten, Ändern der Einstellungen und Spielen werden lokale Dateien erstellt oder aktualisiert. Bewahre das ursprüngliche Spielabbild und das Systemupdate separat als Sicherung auf. Die Bibliothek dient als Arbeitsverzeichnis.</p>

<p><strong>Vor dem Verschieben von Dateien.</strong> Beende das Spiel und warte, bis alle Dateivorgänge abgeschlossen sind. Exportiere die benötigten Profile einzeln. Prüfe nach dem Verschieben, ob die Bibliothek erkannt wird, die Profile geladen werden und dein Fortschritt erhalten ist, bevor du alte Kopien löschst.</p>
</details>

---

<sub>[↑ Zurück zum ersten Start](README.md#erster-start) · [Alle Anleitungen](README.md) · [Hilfe erhalten](../SUPPORT.md#fehler-nach-symptom-suchen)</sub>
