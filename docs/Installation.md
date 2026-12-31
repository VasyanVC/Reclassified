# From your <picture><img src="marks/playstationvita.svg" width="20" height="20" align="absmiddle" alt=""/></picture>PS Vita copy to first launch

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Installation.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Installation.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Installation.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Installation.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Installation.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Installation.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Installation.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#first-launch">🎮 First launch</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Files and build steps</summary>

The launcher, recompiler and runtime sources are in src. A full build requires separate dependencies and local inputs. The repository excludes the game, firmware and keys.

To build the 0.0.2 desktop preview, you also need the original Windows ZIP for 0.0.1. It supplies resources and precompiled players.

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

**If Play says the game is already running**, close the other Reclassified window and try again. A new library starts at 1.00 without an update. If you already installed 1.02 for this region, importing just the base game again keeps the update.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

📄 [recomplauncher.json](../src/recomplauncher.json) · [src/NOTICE.txt](../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🚀 **<a href="guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a>** — <a href="guide/en.md#before-your-first-launch">Before your first launch</a>
- 📦 **<a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="guide/en.md#first-launch-and-personalization">First launch and personalization</a> · <a href="guide/en.md#your-game-and-system-software">Your game and system software</a> · <a href="guide/en.md#downloading-and-installing-system-software">Downloading and installing system software</a> · <a href="guide/en.md#shaders-cache-and-launch-readiness">Shaders, cache and launch readiness</a>

</details>

> [!IMPORTANT]
> This guide covers the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows launcher. The documentation ZIP does not include an installer. You need your own legally purchased copy of the original <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita game and [official system software](#4-set-up-system-software). If you use an update, match its title ID to the base game.<br>[Releases](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[Get a checklist for your edition](Setup.md) · [Choose an import method](Setup.md#import-methods) · [Report a setup issue](../SUPPORT.md#setup-reports)

[Requirements](#requirements) · [First launch](#first-launch) · [Import](#3-import-the-game) · [System software](#4-set-up-system-software) · [Next launch](#starting-a-second-session) · [Updates](#updates)

[Offline checklist and file verification](Setup.md#build-a-single-checklist)

## Requirements

The game ran on each of the PC configurations the developer tested. The <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows benchmark PC had 16 GB of system RAM.

🔎 **[8 GB RAM](ROADMAP.md#4-benchmark-a-pc-with-8-gb-ram)** · The developer hasn’t tested a PC with 8 GB of system RAM yet. Video memory is separate.

| Item | Current development setup |
| --- | --- |
| System | <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. The launcher guide recommends an up-to-date <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 installation. |
| Launcher | **Included** · <a href="https://dotnet.microsoft.com/"><picture><img src="marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| Graphics | <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan through <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Minimum GPU and video memory requirements are still under review. |
| Game | Your own copy of the corresponding <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita edition at 1.00. Normal play works with the base game. [Offline practice](Profiles.md#offline-practice-and-local-records) requires the official 1.02 update for the same title ID. |
| System software | Official <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software. The project targets **3.74 or later**, but this build accepts **3.74 only**. |
| Import | A game directory or standalone PKG. The portable build includes <a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> for ZIP, 7z and RAR archives. |

### Compare your PC

The test laptop runs <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro with a <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB of RAM and two graphics processors. **Check which GPU the game used** before comparing frame rates.

| Your setup | Closest reference | What to check |
| --- | --- | --- |
| 🔋 Integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon on battery | [Ten mission entrances](Performance.md#radeon-campaign) | Compare the same mission and power mode. |
| 🔌 Integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon on AC power | [Missions 1 and 7](Performance.md#plugged-in-retests) | Compare runs within the same row. The battery test used a different baseline. |
| 💻 <picture><img src="marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operation 1](Performance.md#operation-1) | This historical test used a different build and sampling window. |
| 🔎 8 GB system RAM | [Pending hardware test](ROADMAP.md#4-benchmark-a-pc-with-8-gb-ram) | A four-core, eight-thread CPU and a GPU with 4 GB of VRAM are planned for testing. No FPS estimate is available. |

<sub>Different hardware? [Compare two runs on your own PC](Comparison.md#compare-two-runs) with the same mission, settings and power mode.</sub>

### Platforms

[🗺️ Development sequence](ROADMAP.md#platform-sequence) · [📊 <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows test results](Performance.md) · [🛟 Setup help](../SUPPORT.md#setup-reports)

| Platform | Availability |
| --- | --- |
| <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 · <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 is recommended. <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2 is a compatibility target. |
| <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Planned alongside <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android and mods. First tests are intended for <picture><img src="marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS with <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine and <picture><img src="marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton remain unverified. |
| <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Planned alongside <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux and mods](ROADMAP.md#11-plan-the-android-port). Supported devices and minimum requirements have yet to be determined. |
| <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Planned with Vita Sync in the next phase. The first target is an M1 <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac with <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. <picture><img src="marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs are outside the current plan. |
| <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | We plan to port the game to the original console after the <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS port. Using <picture><img src="marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo button prompts on PC does not require a console build. |
| <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [Tentative](ROADMAP.md#possible-wii-u-port). We may explore a port after the <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch phase. |

<details open><summary><strong>🖥️ <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows specifications and frame times</strong></summary>

#### Platforms and system requirements

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, the first release for <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, came out on December 31, 2026. <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64 is recommended. <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 is a compatibility target. Use a GPU with a <picture><img src="marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan driver. Testing on a clean <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 PC and on a system with 8 GB of RAM is still pending.

<p>We plan to develop mods alongside the <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 and <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ports in the first phase.</p>

<p>We plan to integrate Vita Sync while developing the <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS port. We then plan to port the game to the original <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. A <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port is a possibility after that.</p>

<p>Multiplayer is currently unavailable. Launch is planned for 2027.</p>

[Development phases](ROADMAP.md#platform-sequence) · [Multiplayer](ROADMAP.md#multiplayer)

In <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, choose <code>Reclassified-0.0.1-Windows-x64.zip</code> under Assets. The Source code archives do not include a ready-to-run launcher.

<p>Future configurations are test targets. Minimum specs, frame rates and release dates remain unconfirmed. Avoid buying hardware on these estimates alone.</p>

<p><strong>Phase 1.</strong> On <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux, we’ll test shader compilation, audio and input, then compare frame times with <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows in the same mission. On <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android, we’ll start with launch checks and longer play sessions. Supported devices are still to be determined.</p>

<p><strong>Phase 2.</strong> On <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, we’ll compare <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal performance with 8 GB and 16 GB of unified memory. For <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync, we’ll need to test progress transfers between devices and what happens when two saves conflict.</p>

<p><strong>Phase 3.</strong> On the original <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch, we’ll compare handheld and TV modes. We’ll check memory use, image quality and input response. We’ll decide whether to pursue a <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port after this phase.</p>

#### <picture><img src="windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Windows hardware guide

<p>We recommend <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a>. The <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> target is 22H2 x64. Opening the launcher alone does not test game rendering.</p>

The ZIP includes <picture><img src="marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET, <picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2, <picture><img src="marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python and <picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. You don’t need to install them separately. You still need <picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 and a compatible <picture><img src="marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan driver. Testing covers specific configurations.

<p>The current <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows measurements use 16 GB of system RAM. Testing at 8 GB is still pending. Video memory is separate.</p>

<p>We tested the project on a laptop with <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB RAM and <picture><img src="marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU with 8 GB VRAM.</p>

<p>We also plan to test a less powerful PC with 4 cores, 8 threads, 8 GB of RAM and 4 GB of VRAM. Stable 30 or 60 FPS on that hardware has yet to be verified.</p>

<p>Allow space for the extracted game, update, system software, shader cache and profiles. Check available space before extraction because the archive and extracted files can coexist during import.</p>

#### Performance and frame time

<p>Start at 30 FPS with a modest render resolution. A frame has about 33.3 ms at 30 FPS or 16.7 ms at 60 FPS. Average FPS can hide stalls.</p>

<p>Choose Frame pacing in Monitoring. Repeat the same route twice after shader preparation with identical power, resolution and VSync settings.</p>

<p>If frames drop, lower render resolution one step. Test antialiasing separately. If neither helps, restore quality and check background work and power mode.</p>
</details>

<details open><summary><strong>🗓️ Platform plans and possible future ports</strong></summary>

#### <picture><img src="linux-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Linux test plan

<p>We plan to start with <a href="https://ubuntu.com/about/release-cycle"><picture><img src="marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 GB of RAM and a GPU with a <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> driver. We’ll compare this configuration with <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows and test other distributions separately.</p>

<p>We plan to keep <a href="https://github.com/libsdl-org/SDL"><picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> and <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. We’ll test <a href="https://docs.mesa3d.org/"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> and vendor drivers separately and check shader compilation, audio, input and frame pacing.</p>

<p>We’ll need to adapt the launcher window, profile paths and file locking. We haven’t tested <picture><img src="marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine or <picture><img src="marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton yet.</p>

#### <picture><img src="android-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Android

<p>Work on <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android is planned alongside <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux and mods. No build or device compatibility list is available yet.</p>

#### <picture><img src="macos-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>macOS and Apple Silicon

<p>We plan to start testing on a <a href="https://support.apple.com/en-us/111883"><picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> running <a href="https://support.apple.com/en-sg/120282"><picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. We’ll compare 8 GB and 16 GB of unified memory, starting with 16 GB. We haven’t set a minimum <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS version yet.</p>

<p>A native build for <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon requires <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. We plan to use <a href="https://developer.apple.com/metal/"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> and translate <a href="https://www.khronos.org/spirv/"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> shaders to <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Do not copy shader caches from <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>CPU and GPU share memory. Tests will cover texture uploads, memory pressure and sustained frame pacing. <picture><img src="marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs are outside the current plan.</p>

<p>We plan to add synchronization through Vita Sync alongside the <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS port. This feature is currently unavailable.</p>

#### Original <picture><img src="nintendoswitch-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Nintendo Switch

<p>After the <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS phase, we plan to port the game to the original <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. No console build is available yet. System software, storage and frame rate targets will be set after testing.</p>

<p>First we’ll evaluate memory limits, graphics and input, then compare handheld and TV modes. Compatibility is still unconfirmed.</p>

<p>The <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console layout changes the button prompts you see on PC. With <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con or a <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller attached to a PC, use the PC build.</p>

#### <picture><img src="wiiu-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Wii U

<p>We may explore a <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port after the <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch phase. No development work is scheduled.</p>
</details>

## First launch

### 📦 Portable build 0.0.1

Extract the entire archive to a writable folder. Open <code>Reclassified.exe</code> next to the <code>App</code> folder. The source code ZIP on <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> does not include a ready-to-run launcher.

By default, <code>Data</code> holds your profiles, saves, settings, game library and shader cache. Close the game and launcher before moving them. Copy the entire Reclassified folder and keep the original until you’ve checked your progress in the new location.

👤 [Transfer a profile](Profiles.md) · 🛟 [Startup help](../SUPPORT.md) · [Game files](#3-import-the-game) · [System software](#4-set-up-system-software) · [Shaders and Play](#5-verify-and-play)

1. **Create a profile.** Choose an avatar and an interface language. Your nickname must contain 10–24 characters with no spaces. Use only letters (A–Z, a–z), digits (0–9) and the symbols `! ? . _ -`. Include at least one uppercase letter, one digit and one of those symbols. The wizard saves your progress as you go. [Resume an interrupted setup](Profiles.md#resume-profile-setup).

   The launcher uses your interface language for file and folder picker titles. <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows supplies standard buttons such as *Open* and *Cancel*, so their language may differ.
2. The first profile comes with display, graphics, sound, controls and HUD settings already in place. Only the first profile has a "<strong>Go straight to game setup</strong>" checkbox. It starts unchecked. Select Next to review or change the settings on steps 2–6. To jump to step 7 with the same settings, check the box first.
3. **Open Game setup.** Select your game and system software in either order. Confirm the detected title ID, select an available language and choose **Check and apply**. During initial setup, **Next** also applies your choices.
4. **Finish creating the profile.** Select **Next**, review **Cheats** and **Information**, then select **Create profile**.
5. **Prepare shaders.** On the home screen, choose **Shader Compilation** under **Play** if prompted. A driver update or cache reset may require another compilation.
6. **Confirm the active profile and edition.** [If Play stays locked](../SUPPORT.md#why-is-play-locked), check the two preparation rows beneath it.

### Choose your starting point

<details><summary>I have a folder, a PKG or an archive</summary>

For a new edition, select the base game and, optionally, the matching regional update. You can select files in any order. If you include a PUP, the launcher installs the system software first. It installs the base game before the matching update. **Practice requires 1.02** for that edition.

If the edition is already installed, [switch without importing it again](#5-verify-and-play). For a folder, choose the directory containing <code>sce_sys</code>. A single PKG needs no ZIP wrapper. Use one edition per archive. You can package the base game, its matching update or both. [Check the layout and limits](#3-import-the-game).

To import the game and update together, select the folder containing <code>app0</code> and <code>patch0</code>. Both must have the same title ID. Importing <code>app0</code> again keeps an installed 1.02 update for that title ID. To run 1.00 separately, extract the ZIP into a new, empty folder and import only <code>app0</code> there. Before changing versions, close the game and back up your working [<picture><img src="marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) folder.

> In 0.0.2, choose Folder in Game setup and select a parent folder for one edition. The launcher reads `sce_sys/param.sfo` in subfolders to identify the base game, update, region and versions. For 1.00, only the base game is required. Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation. Keep the full installation, including Data for direct launches or recompdata when using RecompLauncher.
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>I have a backup or only an update</summary>

Keep a Content Manager backup for recovery. The launcher cannot import it directly. A 1.02 update also needs a 1.00 base with the same title ID. [Identify the edition](Editions.md) · [Review the copy requirements](#2-make-a-private-copy).

</details>

<details><summary>I have the game but still need <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita system software</summary>

For a first installation, download <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> system software 3.74 from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> or select an original PUP file. In 0.0.2, use "3.74 folder" only to reuse system software from a previous installation. The launcher checks the PUP size and SHA-256 hash or verifies the version file and two modules in the folder.

</details>

## 1. Identify your copy

[Compare title IDs and game languages](Editions.md)

Check the title ID on the card or in the installed application metadata. Use the same ID for both folders. The base is 1.00 and the supported optional update is 1.02. You cannot start the game with the patch alone. Choose the edition by ID before choosing a language. PCSB00213 and PCSB00232 have different language sets despite both being European releases.

## 2. Make a private copy

Use your own copy of the game. Choose an export method permitted for your system and location. Keep a separate save backup.

- **Console backup.** On a system with Content Manager Assistant already available, connect your <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita to the PC, open Content Manager → Copy Content → <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications, select the game if listed and copy it. Check <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony’s [application transfer](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) and [backup instructions](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html). This is a recovery copy. A Content Manager backup is not a supported launcher import.
- **Folder dump.** If your <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita already provides authorized access to readable game files, locate the title folder under `gro0:app` for a card or `ux0:app` for an installed game. Copy the complete folder to a new directory on the PC, preserving filenames and hierarchy. Copy the matching folder from `ux0:patch` separately if the update is installed. Check the transfer completed before disconnecting. See the [<picture><img src="marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K quickstart](https://vita3k.org/quickstart) for the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita directory layout. Its installer formats differ from this launcher.
- **Existing package.** If you already have a compatible PKG from an authorized source, choose it directly. The launcher does not acquire the game, updates or missing licenses. Encrypted backups, incomplete copies and modified executables can fail verification. Renaming them or putting them into a ZIP will not make them compatible.

Example for the <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US edition. Select each folder that directly contains `sce_sys`. Keep your originals outside the writable library.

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

## 3. Import the game

Create a local profile. Open Game setup and choose Folder or Package. If the base and update are separate, you can select either one first. In a combined archive, keep the two directories separate. Changing the title ID clears the previous source selection. The launcher reads the local metadata and checks the title ID and version before accepting a selection. Use **1.00** for the base game and **1.02** for its optional update. Passing this check does not guarantee that the executable or every resource will match.

The portable build includes <a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> for ZIP, 7z and RAR archives. Include at most one base game and one matching update. An unsupported version or a second game in the same archive causes the launcher to reject the whole selection. The importer rejects duplicate paths and encrypted entries. **0.0.1** · Extract nested archives separately. A standalone PKG needs no archive wrapper. **0.0.2** · ZIP, 7z and RAR archives can be nested two levels deep. The entire import is limited to 16 archives, 50,000 entries and 8 GiB of unpacked data.

**If a <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR archive fails to open**, test your own archive in <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip and check the title ID and version of each item. The launcher now recognizes ordinary <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 entries with empty link fields. If the archive passes the test but the launcher still refuses it, [report the setup issue](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Include the <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip version and the unpacked size. Keep filenames, paths and game data private.

### Archive space check

📦 **Before importing** · In <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, open the archive at its top level and select all entries. Use the total unpacked **Size** in bytes. The **Packed Size** column shows compressed data and can underestimate the space needed.

| What to check | Limit or requirement |
| --- | --- |
| Archive contents | Up to **50,000 entries** and **8 GiB** unpacked (8,589,934,592 bytes). More disk space cannot raise either limit. |
| Temporary drive | Unpacked size **plus 256 MiB**. A 3 GiB archive after extraction needs 3,328 MiB of temporary space. |
| Library drive | Leave additional space for the installed game and updates. If both locations share one drive, budget for both at once. [See measured sizes](Performance.md#local-storage). |

[Calculate temporary space on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#build-a-single-checklist) · Choose **Archive** and enter only the unpacked byte count. For the example above, enter `3221225472`. The calculation cannot inspect your archive or check either drive.

## 4. Set up system software

Use an **unmodified official PUP from <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony**. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified currently accepts **3.74 only**. The target is **3.74 or later**. We plan to add support for newer versions as we verify them.

| File | Result |
| --- | --- |
| Original <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Accepted when the header, size and <picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 match. The launcher checks the local file again before installation. |
| 📂 **3.74 folder** · 0.0.2 | Choose the expanded 3.74 folder from a previous installation. For a single PUP, select the file directly. `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| A later <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony release | Wait for a launcher build that explicitly supports it. A higher version number alone cannot confirm compatibility. |
| Older, modified, incomplete or unknown PUP | Rejected. Obtain the original file directly from <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Renaming a file cannot change its contents. |

Downloading from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requires internet access. You can verify an original PUP or a prepared 3.74 folder offline.

**If the system software still appears to be missing**, leave the existing folder in place. The launcher checks the installed version record and two required modules against the same file list the runtime uses. A folder name alone cannot establish that the installation is complete. Select the original PUP again or use **Download**, then check the system software indicator.

The expected size of the official 3.74 PUP is **133,834,240 bytes**. To inspect your own file in <picture><img src="marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, run the following from the directory containing it and substitute its actual name.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5. Verify and play

[🔒 Play is locked](../SUPPORT.md#why-is-play-locked) · [🪟 Blank window or black screen](../SUPPORT.md#startup-and-black-screens)

1. Select the game language. Use **Check and apply** to save pending changes or **Check** to verify the current setup. You can switch between installed editions without importing them again.

   🛠️ **Quick start** · The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code. Wait for the import to finish. If prompted, prepare shaders for your GPU, then select Play.
2. Review the game and system software indicators. If you selected an update, confirm the edition and version.
3. Return to the main menu. If **Shader Compilation** is pending under **Play**, select it and wait for it to finish. Changing editions or updating your graphics driver can require a new shader cache.
4. Check the active profile, then select **Play**. If the button stays locked, follow the pending step directly below it.

**Keeping an edition selected.** If the only installed edition differs from your saved choice, the launcher can show it temporarily. To keep it, select its language even if it is already highlighted, then choose **Check and apply**. Canceling leaves your saved edition unchanged. If you have several editions and none is selected, choose the title ID first.

Keep your game, PUP, saves and profile exports private. A successful hash check establishes file identity only. Remove personal file paths and notifications before sharing a screenshot or report.

---

[Start here](../README.md#start-here) · [First launch](#first-launch) · [Configure controls](PLAYER.md#controls)

[Game setup and first launch](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Starting a second session

Select the profile by name and avatar. Check the edition under Game setup and use Play. Reuse prepared files for other profiles on this PC. After a driver update or a rendering-scale change, check whether shader preparation is requested again.

**If Play is unavailable**, read the pending step directly below it. Use [Game setup → Database](Profiles.md#find-files-in-the-database) to locate the source package or prepared directory. In **Information**, search for *profiles*, *shaders* or *HUD* to find help without opening a browser.

## Updates

**Which version are you looking at?** The title bar and the profile menu show the installed <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified version. Game setup shows the game version and checks <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software separately. For example, seeing **3.74** alongside **1.00** is normal if you play without the optional patch.

| What changed | What to check |
| --- | --- |
| <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified build | Direct launch · In the profile menu, select the version number to read the installed build notes, if available. **Check for updates** has no update source in this build. [Export each player profile](Profiles.md#on-the-original-pc) before switching builds. The repository ZIP cannot update the launcher. When launched through RecompLauncher, the launcher uses recompdata and RecompLauncher manages updates. |
| Base game · 1.00 | [Check your title ID](Setup.md#choose-your-copy). If you only have the update, import the original game first. The 1.00 package does not require a patch. [Gameplay coverage](Editions.md#how-to-read-the-results) is tracked separately. |
| Official game patch · 1.02 | Keep the 1.00 base. Match the title ID on both copies and [import the update](#3-import-the-game). The system software download cannot supply this patch. |
| <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software · 3.74 only in this build | Downloading from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requires internet access. You can verify an original PUP or a prepared 3.74 folder offline. |
| Graphics driver | Check shader readiness below **Play**. If preparation is pending, let it finish before [comparing performance](Comparison.md#compare-two-runs). |

<details>
<summary>Before and after changing a build</summary>

**Before** · Finish the session and return to the launcher. Keep the previous export intact and save the new one under a different name. Profile ZIPs contain personal data and are unencrypted. Keep them private.

**After** · Confirm the active player, title ID and game version. Use the [profile checklist](Profiles.md#verify-the-transfer) to compare a familiar checkpoint, a HUD preset and the earned trophy count. If progress looks wrong, [pause before writing a new save](Profiles.md#missing-progress).

Copy this block into a private note to compare two sessions.

```text
Launcher build before / after
Title ID and game version before / after
System software check
Driver version and shader readiness
Checkpoint, HUD preset and trophy count
First difference noticed
```

</details>

**Something stopped working?** If the same action worked on a previous build, [report a regression](Reports.md#did-it-work-before). If setup never finished, [identify the first blocked step](../SUPPORT.md#setup-reports). You can report an observation without reinstalling an older build.

## Launcher reference

<details open><summary><strong>🎮 PC setup, profiles and the main menu</strong></summary>

#### <picture><img src="windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Windows 11, <picture><img src="windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Windows 10 and PC setup

<p><strong>Recommended system.</strong> Use an official, licensed and activated <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 installation with current updates. Home or Pro is suitable for personal PCs. The launcher requires no <a href="https://www.microsoft.com/microsoft-365"><picture><img src="marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a> subscription and neither asks for a <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows key nor manages activation.</p>

<p><strong><a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> compatibility.</strong> Standard support for <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home and Pro ended on October 14, 2025. LTSC releases and extended security updates have separate schedules. Compatibility depends on OS build, drivers and system components. Not every <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 release has been tested.</p>

<p>The portable build includes <a href="https://dotnet.microsoft.com/"><picture><img src="marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> and <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. If the window is blank, check that the <code>App</code> folder is present and extract the archive again to a new folder. The game requires a <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> driver from your GPU or PC manufacturer.</p>

#### First launch and personalization

<p>On first use or when adding a profile, use the pencil icon to choose from 27 avatars. Choose a menu language. Use 10–24 characters with no spaces. Only English letters, digits and <code>! ? . _ -</code> are accepted. Include at least one uppercase letter, one digit and one of those symbols.</p>

<p>The nine segments at the bottom show your progress. The first profile comes with display, graphics, sound, controls and HUD settings already in place. Only the first profile has a "<strong>Go straight to game setup</strong>" checkbox. It starts unchecked. Select Next to review or change the settings on steps 2–6. To jump to step 7 with the same settings, check the box first.</p>

<p><strong>Initial settings</strong> · The game starts in full screen with VSync on, a 60 FPS cap, a 90° field of view and 2× render scale. All four volume levels start at 100%. Input selection is automatic. Subtitle size in the HUD is set to 65%.</p>

<p>Changes are saved as you go. Back and Next switch steps. Once the name is saved, reopening the launcher resumes setup. Select Create profile to open the main menu.</p>

<p>The first profile is required. To discard an additional profile during setup, select Cancel below the progress bar. After two seconds, select Stop to delete the unfinished profile. Check which profile is active afterward.</p>

#### Main menu and launch sequence

<p><strong>Getting started.</strong> Select a profile in the main menu. If Play is unavailable, check the entries beneath it. Verify the game and system software first, then prepare shaders. Display, graphics, controls, HUD and sound can be configured before starting a mission.</p>

<p><strong>Saving changes.</strong> Most settings take effect as you change them. Select Save to keep them. If prompted when leaving, choose Save or Cancel. Named presets are created separately.</p>

<p><strong><a href="PLAYER.md#menu-music">Menu music.</a></strong> On the home screen, select the record to pause or resume playback. If the track fails to load, select the record again to retry. Drag across the waveform with your mouse or finger to seek. With the record button focused, press <kbd>Tab</kbd> to reach the timeline. Press the left or right arrow key to move one second at a time. On a controller, focus the timeline, press Confirm, then press left or right on the D-pad. Press Confirm or Back to finish.</p>

<p><strong>Links and availability.</strong> At the bottom of the home screen, the left QR code opens <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. The supporter board links to <a href="https://boosty.to/vasyanvc"><picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. At the top of <strong>Information</strong>, the three QR codes open <a href="https://github.com/VasyanVC"><picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC’s <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub profile</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> and <a href="https://boosty.to/vasyanvc"><picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. The repository archive contains source and documentation. Download the ready-to-run launcher from Releases. Modifications and Native Sync are not yet available. Native Sync is the current menu label. The <a href="ROADMAP.md#platform-sequence">roadmap</a> lists Vita Sync integration as planned work.</p>

[<picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monthly subscription ↗](https://boosty.to/vasyanvc) · [₽ One-time donation ↗](https://boosty.to/vasyanvc/donate) · [Choosing how to support the project](Projects.md#choosing-how-to-support-the-project)
</details>

<details open><summary><strong>📦 Packages, archives and temporary files</strong></summary>

#### Your game and system software

<p><strong>Source files.</strong> In Game setup, choose a folder or package from your own copy. Where permitted by law and your license, you may make a local image (dump) of your copy. Match the region and update version. Packages from different editions may be incompatible.</p>

<p><strong>System software.</strong> System software is required separately. Follow the provider’s terms when obtaining and using it. See the system software section for PUP installation instructions.</p>

<p><strong>Verification.</strong> Select <strong>Check</strong> to refresh the status of installed files. Ready indicates technical compatibility checks, which cannot establish provenance or grant rights. The database shows where the source and prepared data reside.</p>

<p><strong>Saves.</strong> Start with a new profile or import your own profile archive. Back up your progress before importing or resetting it. Keep your original game, updates and personal files separate from the working library.</p>

#### Game setup and version checks

<p><strong>Getting started.</strong> Choose your game folder or package and system software in either order. Version 1.00 is enough for normal play. Practice requires the matching 1.02 update. Select a language and choose <strong>Check and apply</strong>. During initial setup, <strong>Next</strong> also applies these changes. To import the game and update together, select the folder containing <code>app0</code> and <code>patch0</code>. Both must have the same title ID.</p>

<p><strong>Regional editions.</strong> PCSE00097 (<picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europe), PCSB00232 (<picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia and <picture><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Poland) and PCSG00135 (<picture><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japan) use separate folders. The launcher selects the executable for version 1.00 automatically. Update 1.02 and the base game must have the same title ID. Available languages vary by edition. Some enhancements and cheats target 1.02.</p>

<p><strong>Changing editions.</strong> In Game setup, select an installed edition and an available language. You can switch without importing the same files again. Choose <strong>Check and apply</strong>, then check shader readiness. Your active profile remembers the choice. Use separate profiles to keep progress apart.</p>

<p><strong>Folders and packages.</strong> Select the game directory for extracted data. The package picker lists PKG, ZIP, <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z and <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. An extension lets you select a file, but the contents still need the expected layout. An update cannot substitute for the base game. You can select files in any order. If a PUP is included, the launcher installs it first, followed by the base game and then the matching update.</p>

<p><strong>If verification fails.</strong> Check that the folder is accessible, that the drive has free space and that the package version matches. Back up progress before importing again. Avoid mixing in files from someone else’s installation. <a href="Editions.md#find-a-game-language">Check the languages for each title ID</a> before importing another edition.</p>

#### Importing ZIP, <picture><img src="marks/7zip.svg" width="20" height="20" align="absmiddle" alt=""/></picture>7z, <picture><img src="marks/winrar.svg" width="20" height="20" align="absmiddle" alt=""/></picture>RAR and PKG

<p>In Game setup, choose the package option. The portable build includes <a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> for ZIP, 7z and RAR archives. You can select a PKG file directly.</p>

<p><strong>What can go together.</strong> Use one edition per archive. Include one base game and one update, or just one of these. The importer looks for PKG files and folders containing sce_sys/param.sfo. 0.0.1 · Extract nested archives separately. A standalone PKG needs no archive wrapper. 0.0.2 · ZIP, 7z and RAR archives can be nested two levels deep. The entire import is limited to 16 archives, 50,000 entries and 8 GiB of unpacked data.</p>

<p><strong>Manual extraction.</strong> Open your own archive in <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, choose Extract and select a separate empty directory. Preserve the folder structure. Select any resulting PKG in the launcher. For an extracted game choose the folder directly containing sce_sys. Avoid merging directories from different editions.</p>

#### Import limits and temporary files

<p><strong>Before extraction.</strong> The importer checks the entry list. It rejects encrypted entries, links, duplicate paths and paths escaping the extraction folder. This archive importer accepts at most 50,000 entries and 8 GiB of total uncompressed data.</p>

<p><strong>Free space.</strong> On the drive containing the launcher’s temporary folder, allow enough space for the extracted game files plus at least 256 MiB. Allow additional space for the game library, especially if it is on the same drive.</p>

<p><strong>After extraction.</strong> Extraction has a five-minute timeout. The importer then checks resulting paths, package types and editions. Normal cleanup removes the temporary staging directory. These checks cannot authenticate the materials. Use archives from a trusted source.</p>
</details>

<details open><summary><strong>💾 System software, languages and storage</strong></summary>

#### Downloading and installing system software

<p>For a first installation, download <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> system software 3.74 from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> or select an original PUP file. In 0.0.2, use "3.74 folder" only to reuse system software from a previous installation. The launcher checks the PUP size and SHA-256 hash or verifies the version file and two modules in the folder.</p>

<p><strong>What Download does.</strong> The launcher requests the vendor page and locates the system update. Availability depends on the vendor. Addresses, regional availability and terms may change. If the download fails, you can select a compatible file you lawfully obtained earlier. The <strong>PSVUPDAT.PUP</strong> link opens <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony’s system software page. If the launcher still reports missing files, leave the folder in place. <a href="#4-set-up-system-software">Reinstall the system software</a> using <strong>Download</strong> or the original 3.74 PUP. The launcher checks the version record and two required modules.</p>

<p><strong>Separate updates.</strong> System software and game updates serve different purposes. Installing one does not update the other. The system download does not retrieve levels, saves or the game update.</p>

#### Launcher language, game language and region

<p><strong>Launcher language.</strong> Applying a game language also sets the launcher and overlay languages. You can then change the interface language in the profile menu. That choice is saved for the active profile. It affects labels, messages, the skip prompt and local trophy notifications. It leaves in-game text, dialogue and videos unchanged.</p>

<p><strong>Game language.</strong> The launcher checks the selection against the languages detected in the installation. If a language is missing, check your edition and files. The selector does not download translations or supply missing voice recordings.</p>

<p><strong>Region and transfers.</strong> Regions distinguish editions. Keep a backup before moving saves between editions. A shared language does not guarantee that another version accepts your progress or update.</p>

#### Storage, working files and backups

<p><strong>File locations.</strong> Open Game setup → Database. Choose an installed edition to locate the source package, extracted files, media, assets, system software, profile, launcher and diagnostics. Show selects a file. Open enters a folder. Entries depend on available data.</p>

<p><strong>Disk writes.</strong> Import, extraction, preparation, settings changes and gameplay create or update local files. Keep independent copies of the original image and system update. Treat the library as working storage.</p>

<p><strong>Before moving files.</strong> Exit the game and let file operations finish. Export the profiles you need separately. After moving, verify library detection, profile loading and progress before discarding old copies.</p>
</details>

---

<sub>[↑ Back to 🎮 First launch](README.md#first-launch) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
