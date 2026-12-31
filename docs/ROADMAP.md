# Development roadmap

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/ROADMAP.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="ROADMAP.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/ROADMAP.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/ROADMAP.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/ROADMAP.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/ROADMAP.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/ROADMAP.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/ROADMAP.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#project-reference">🧩 Project reference</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Files and build steps</summary>

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

📄 [recomplauncher.json](../src/recomplauncher.json) · [src/NOTICE.txt](../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🖥️ **<a href="guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a>** — <a href="guide/en.md#platforms-and-system-requirements">Platforms and system requirements</a> · <a href="guide/en.md#linux-test-plan"><picture><img src="linux-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Linux test plan</a> · <a href="guide/en.md#macos-and-apple-silicon"><picture><img src="macos-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;macOS and Apple Silicon</a> · <a href="guide/en.md#original-nintendo-switch">Original <picture><img src="nintendoswitch-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>
- ⚖️ **<a href="guide/en.md#09-rights-and-terms">09 Rights and terms</a>** — <a href="guide/en.md#modifications-and-optimization">Modifications and optimization</a>

</details>

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, the first release for <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, came out on December 31, 2026. This version supports offline play. We’ll keep improving performance, stability and the launcher interface. There are no release dates yet for other platforms.

[🗺️ Platforms](#platform-sequence) · [🌐 Multiplayer](#multiplayer) · [Test history](../CHANGELOG.md#test-results)

| Status | What it means | Jump to a task |
| --- | --- | --- |
| ✅ **Verified** | These results include technical checks and hands-on testing by the developer. | [<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows package](#1-verify-the-windows-x64-package) · [Editions](#2-check-four-editions-at-two-versions) · [Benchmarks](#3-compare-operation-1-benchmarks) <br>[Vibration](#5-test-physical-controller-vibration) · [Repeat playthroughs by edition](#6-complete-playthroughs-by-region) |
| 🔎 **To verify** | Testing or review is still needed. | [8 GB RAM](#4-benchmark-a-pc-with-8-gb-ram) · [Release review](#10-review-distribution-rights-and-package-contents) |
| 🗓️ **Planned** | Work is planned without a release date. | [<picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](#7-evaluate-linux-x86-64) · [<picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android](#11-plan-the-android-port) · [<picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS](#8-evaluate-macos-on-apple-silicon) · [<picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](#9-assess-the-original-nintendo-switch) |

💭 **Tentative** · We may explore a [<picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port](#possible-wii-u-port) after the <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch phase. No work is scheduled.

## Multiplayer

🌐 **Multiplayer is currently unavailable. Launch is planned for 2027.** The <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows build currently supports local play. Online modes and matchmaking services have not been confirmed.

There are no guarantees that the project will restore the original servers, <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation sign-in or trophy synchronization. [Network access today](TECHNOLOGY.md#local-data-and-network-access) · [Offline practice](Profiles.md#offline-practice-and-local-records)

## Platform sequence

```mermaid
flowchart TD
    W["Windows x64 · 0.0.1"] --> P["Linux x86-64 + Android + mods"]
    P --> M["macOS · Apple Silicon + Vita Sync"]
    M --> S["Original Nintendo Switch"]
    S -.-> U["Wii U · Tentative"]
    W -.-> MP["Multiplayer is planned for 2027."]

```

**At every stage** we’ll keep optimizing performance, improving stability and refining the launcher and its interface.

| Phase | Platform work | In parallel |
| --- | --- | --- |
| 1 | <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86-64 and <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android | Develop [mods](Profiles.md#modifications-and-optimization). New campaign modes and improved cutscenes are ideas. The final selection is still open. |
| 2 | <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS on Apple Silicon | Add synchronization through Vita Sync. It is unavailable in the current build. |
| 3 | Original <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch | Check memory, graphics and controls on the console. |
| Possible later port | <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U | No work is scheduled. |

🌐 [Multiplayer is planned for 2027.](#multiplayer)

### What we’ll test in each phase

<p><strong>Phase 1.</strong> On <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux, we’ll test shader compilation, audio and input, then compare frame times with <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows in the same mission. On <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android, we’ll start with launch checks and longer play sessions. Supported devices are still to be determined.</p>

<p><strong>Phase 2.</strong> On <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, we’ll compare <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal performance with 8 GB and 16 GB of unified memory. For <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync, we’ll need to test progress transfers between devices and what happens when two saves conflict.</p>

<p><strong>Phase 3.</strong> On the original <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch, we’ll compare handheld and TV modes. We’ll check memory use, image quality and input response. We’ll decide whether to pursue a <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port after this phase.</p>

### Mod ideas

<p><strong>Campaign.</strong> One idea is to replay a mission against the clock or with a limited selection of weapons. Before choosing a mode, we’ll need to check mission objectives, checkpoints and how results are saved to each profile.</p>

<p><strong>Cutscenes.</strong> For higher-quality videos, we’ll need to keep dialogue and subtitles in sync, preserve scene skipping and let players switch back to the original videos. Both ideas are still under consideration.</p>

<sub>[Platform requirements](Installation.md#platforms) · [Recorded results](Performance.md) · [Known limitations](Feedback.md#known-limits-and-test-gaps)</sub>

[Suggest an improvement](Feedback.md#suggest-an-improvement) · [Open proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Most discussed proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Current build

**Portable build 0.0.1** · Extract the entire archive to a writable folder. Open <code>Reclassified.exe</code> next to the <code>App</code> folder. The source code ZIP on <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> does not include the launcher.

📦 [Installation steps](Installation.md) · 👤 [Transfer a profile](Profiles.md) · 🛟 [Startup help](../SUPPORT.md)

### 1 Verify the <picture><img src="windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Windows x64 package

**Verified** · <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows

Windows tests covered archive extraction, file integrity, profile creation, both setup paths and offline launch on the test PC. A clean PC with 8 GB of RAM still needs testing. · [Getting started](Installation.md)

[Evidence and context](../CHANGELOG.md#test-results)

### 2 Check four editions at two versions

**Verified** · Editions

All eight combinations passed package and [launch checks](Editions.md#launch-checks). Full playthroughs are tracked separately.

[Evidence and context](../README.md#compatibility)

### 3 Compare Operation 1 benchmarks

**Verified** · Performance

Report frame times for each mission separately. Measurements alone cannot establish minimum system requirements.

[Evidence and context](Performance.md)

## PC validation

### 4 Benchmark a PC with 8 GB RAM

**To verify** · Performance

Repeat the same route after shader warm-up. Measure the 99th percentile frame time, 1% low FPS, and memory use. Use [the same scene and test conditions](Comparison.md#compare-two-runs) for each run.

[Evidence and context](Performance.md) · [Related task 3](#3-compare-operation-1-benchmarks)

### 5 Test physical controller vibration

**Verified** · Controls

Vibration worked on the controllers the developer tested. Vibration can vary by manufacturer, controller model and revision, driver, and connection type.

[Evidence and context](PLAYER.md#controls-in-version-001) · [Related task 1](#1-verify-the-windows-x64-package)

### 6 Complete playthroughs by region

**Verified** · Editions

The developer completed every mission and tested replays without encountering any issues that blocked progress. The developer confirms that players can finish the campaign in all four editions on both 1.00 and 1.02.

[Evidence and context](Editions.md#how-to-read-the-results) · [Related task 2](#2-check-four-editions-at-two-versions)

<a name="desktop-ports"></a>

## Planned ports

### 7 Evaluate <picture><img src="linux-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Linux x86-64

**Planned** · Platforms

Plan the <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux port alongside <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android and mods. Start with <picture><img src="marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS. Check <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, profile paths and input.

[Evidence and context](Installation.md#platforms)

<a name="after-nintendo-switch"></a>

### 11 Plan the <picture><img src="android-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Android port

**Planned** · Platforms

We plan to develop the <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android port alongside <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux and mods. Supported devices, system requirements, and a release date have yet to be determined.

[Platform overview](Installation.md#platforms) · [Parallel task 7](#7-evaluate-linux-x86-64)

### 8 Evaluate <picture><img src="macos-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>macOS on Apple Silicon

**Planned** · Platforms

In the next phase, we plan to integrate Vita Sync and test the <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 build with <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal on an M1 <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac. The minimum <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS version has yet to be determined.

[Evidence and context](Installation.md#platforms) · [First phase · task 7](#7-evaluate-linux-x86-64) · [Task 11](#11-plan-the-android-port)

<a name="after-the-linux-and-macos-ports"></a>

## After the <picture><img src="macos-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>macOS port

### 9 Assess the original <picture><img src="nintendoswitch-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Nintendo Switch

**Planned** · Platforms

After the <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS port, we plan a console port. Assess memory requirements, graphics, input, and distribution terms for the original <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch.

[Evidence and context](Installation.md#platforms) · [Previous task 8](#8-evaluate-macos-on-apple-silicon)

<a name="after-android"></a>

## Possible <picture><img src="wiiu-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Wii U port

**Tentative** · <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U

We may consider a <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port once the <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch phase is complete. There is no commitment to develop or release this version.

[Previous task 9](#9-assess-the-original-nintendo-switch)

## Release checklist

### 10 Review distribution rights and package contents

**To verify** · Release

**Reclassified 0.0.1 · Windows x64** · [Releases](https://github.com/VasyanVC/Reclassified/releases)<br>The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code.

Check each file’s origin, license, source requirements and privacy implications. On a clean <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows PC, use only the proposed distribution and the player’s own game and system software. Verify first launch, profile creation, preparation, Play and return without access to the development folders.

[Evidence and context](Rights.md)

---

[Start here](../README.md#start-here) · [Test results](../CHANGELOG.md#test-results) · [Test history](../CHANGELOG.md)

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
