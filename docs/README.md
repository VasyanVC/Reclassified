# 🧭 <picture><img src="marks/reclassified.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Reclassified guides

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/README.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/README.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/README.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/README.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/README.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/README.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/README.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Guides</sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Files and build steps</summary>

The launcher, recompiler and runtime sources are in src. A full build requires separate dependencies and local inputs. The repository excludes the game, firmware and keys.

To build the 0.0.2 desktop preview, you also need the original Windows ZIP for 0.0.1. It supplies resources and precompiled players.

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

📄 [recomplauncher.json](../src/recomplauncher.json) · [src/NOTICE.txt](../src/NOTICE.txt)

</details>

> [!NOTE]
> **<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, the first release for <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, came out on December 31, 2026.** You can set up a profile without the game. Play stays locked until you prepare your own copy, system software and shaders. · [Releases](https://github.com/VasyanVC/Reclassified/releases) · [Getting started](Installation.md)<br>The repository archive contains source and documentation. Download the ready-to-run launcher from [Releases](https://github.com/VasyanVC/Reclassified/releases).

| Where are you starting? | Next step |
| --- | --- |
| 🗺️ I want to know when I can play | [Platform status](Installation.md#platforms) · [Port sequence](ROADMAP.md#platform-sequence) · [Test history](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Check the requirements](Installation.md#requirements) · [Identify your edition](Editions.md#find-a-game-language) · [Open your checklist](Setup.md#choose-your-copy) |
| 🐞 I ran into a problem | [Find the symptom](../SUPPORT.md#troubleshoot-by-symptom) · [Check existing reports](Reports.md#find-an-existing-report) · [Choose a form](../SUPPORT.md#choose-an-issue-form) |

[📖 Launcher help](Information.md) · [🎮 Setup](#first-launch) · [🎛️ Play](#player-settings) · [🛟 Help](#troubleshooting) · [📊 Testing](#testing) · [🧩 Project](#project-reference)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

| Launcher section | Practical guides |
| --- | --- |
| 🚀 <a href="guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a> | <a href="Installation.md">From your <picture><img src="marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita copy to first launch</a> · <a href="../SUPPORT.md">Support</a> |
| 🖥️ <a href="guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a> | <a href="Performance.md">Performance and resource use</a> · <a href="ROADMAP.md">Development roadmap</a> |
| 📦 <a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a> | <a href="Editions.md">Edition guide</a> · <a href="Setup.md">First launch by edition</a> |
| 🎮 <a href="guide/en.md#04-pc-game-settings">04 PC game settings</a> | <a href="PLAYER.md">Player guide</a> · <a href="Comparison.md">Performance and regression testing</a> |
| 🎛️ <a href="guide/en.md#05-in-game-overlay-and-settings">05 In-game overlay and settings</a> | <a href="PLAYER.md">Player guide</a> · <a href="../SUPPORT.md">Support</a> |
| 👤 <a href="guide/en.md#06-profile-and-progress">06 Profile and progress</a> | <a href="Profiles.md">Profiles, saves and trophies</a> · <a href="Reports.md">Report a problem</a> |
| 🛠️ <a href="guide/en.md#07-my-work-on-the-project">07 My work on the project</a> | <a href="Projects.md">Project guide</a> · <a href="AI.md">AI disclosure</a> |
| ⚙️ <a href="guide/en.md#08-technology-and-data">08 Technology and data</a> | <a href="TECHNOLOGY.md">From <picture><img src="marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita to <picture><img src="windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Security policy</a> |
| ⚖️ <a href="guide/en.md#09-rights-and-terms">09 Rights and terms</a> | <a href="Rights.md">Rights and distribution</a> · <a href="../CONTRIBUTING.md">Documentation feedback</a> |
| 📜 <a href="guide/en.md#10-license-texts-and-notices">10 License texts and notices</a> | <a href="Notices.md">Component notices</a> · <a href="Rights.md">Rights and distribution</a> |

</details>

## First launch

**Portable build 0.0.1** · Extract the entire archive to a writable folder. Open <code>Reclassified.exe</code> next to the <code>App</code> folder. The source code ZIP on <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> does not include the launcher.

📦 [Installation steps](Installation.md) · 👤 [Transfer a profile](Profiles.md) · 🛟 [Startup help](../SUPPORT.md) · [Requirements](Installation.md#requirements) · [Play locked?](../SUPPORT.md#why-is-play-locked)

| I have… | Start here | Then check |
| --- | --- | --- |
| **A <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita copy** | [Requirements](Installation.md#requirements) · [Find your title ID](Installation.md#1-identify-your-copy) | [Game languages](Editions.md#find-a-game-language) |
| **A folder, PKG or archive** | [Choose an import method](Setup.md#import-methods) | [Checklist by edition and version](Setup.md#choose-your-copy) |
| **An update file** | [Game patch or system software?](Installation.md#updates) | [System software](Installation.md#4-set-up-system-software) |
| **An existing profile** | [Move to another PC](Profiles.md#move-to-another-pc) | [Compare the ZIP files](Profiles.md#check-the-zip-before-import) · [Verify progress](Profiles.md#verify-the-transfer) |

<sub>Need instructions offline? [Prepare a personal checklist](Setup.md#build-a-single-checklist) before you disconnect. The workflow uses your selections and doesn’t need access to your game files.</sub>

## Player settings

**Find a control** · [Search the settings index](Settings.csv) or open the [player guide](PLAYER.md). [Search inside the launcher](PLAYER.md#searching-the-launcher-guide) for help in your selected language.

🔎 [Search in the launcher](PLAYER.md#searching-the-launcher-guide) · [Display](PLAYER.md#display-frame-rate-and-field-of-view) · [Audio](PLAYER.md#audio-samples-and-synchronization) · [Input](PLAYER.md#controls)

| Area | Adjust | If something looks wrong |
| --- | --- | --- |
| 🎮 Input | [Controls](PLAYER.md#controls) · [Overlay shortcut](PLAYER.md#in-game-overlay) | [Double inputs or wrong symbols](../SUPPORT.md#double-inputs-and-changing-prompts) |
| 🖥️ Picture | [Graphics](PLAYER.md#graphics-and-performance) · [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [HUD editor](PLAYER.md#hud-editor) | [Blur or cropped edges](../SUPPORT.md#visual-checks) |
| 🔊 Sound | [Volume](PLAYER.md#sound-and-timing) · [Menu music](PLAYER.md#menu-music) · [Delay correction](PLAYER.md#audio-delay-correction) | [Dialogue, movies and dropouts](../SUPPORT.md#sound-and-movies) |
| 🏆 Progress | [Local trophies](Profiles.md#local-trophies) · [Statistics](PLAYER.md#understanding-missing-statistics) | [Missing progress](Profiles.md#missing-progress) |

## Troubleshooting

> [!IMPORTANT]
> **Missing a save?** Keep the last working backup intact. [Check the player and edition](Profiles.md#missing-progress) before importing, resetting or starting a new game.

- **Play is locked** → [Check the two preparation steps](../SUPPORT.md#why-is-play-locked).
- **Blank launcher or black screen?** → [Choose the last window you saw](../SUPPORT.md#startup-and-black-screens).
- **Something went wrong** → [Choose a symptom](../SUPPORT.md#troubleshoot-by-symptom) · [Known limits](Feedback.md#known-limits-and-test-gaps) · [Find an existing report](Reports.md#find-an-existing-report).
- **Ready to report it?** → [Choose an issue form](../SUPPORT.md#choose-an-issue-form) · [Follow up on a fix](Reports.md#check-a-reported-fix).
- **Have a question or idea?** → [Choose a discussion](Community.md#choose-a-channel) · [Suggest a change](Feedback.md#suggest-an-improvement).

## Testing

*Package checks, [launch tests](Editions.md#launch-checks), short mission samples and full playthroughs answer different questions.*

| Question | Evidence | Try it yourself |
| --- | --- | --- |
| **Which editions were checked?** | [Compatibility records](Compatibility.csv) · [How to read them](Editions.md#how-to-read-the-results) | [Share a test result](Community.md#share-a-compatibility-result) |
| **How fast did it run?** | [Test results by scenario](Performance.md#choose-a-test) · [Frame data](Campaign.csv) · [Frame-time chart](Campaign.svg) | [Compare two runs on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#calculate-on-github) |
| **What changed?** | [Test history](../CHANGELOG.md) · [Changes to verify](Feedback.md#recent-improvements-to-verify) | [Check for a regression](Comparison.md#when-a-build-regresses) |

## Project reference

- **Development** · [Roadmap](ROADMAP.md) · [Contributing](../CONTRIBUTING.md) · [Security policy](../SECURITY.md)
- **Technology** · [Launch diagram](TECHNOLOGY.md#launch-diagram) · [Runtime and graphics](TECHNOLOGY.md#during-play) · [Glossary](TECHNOLOGY.md#glossary)
- **People and tools** · [Developer](Projects.md#developer) · [Credits](Projects.md#credits) · [Supporter board](Projects.md#supporter-board) · [Related projects](Projects.md#how-other-projects-approach-the-problem) · [AI disclosure](AI.md)
- **Distribution** · [Rights and licenses](Rights.md) · [Component notices](Notices.md) · [Local data and network access](TECHNOLOGY.md#local-data-and-network-access)
- **Privacy and updates** · [Accounts and local data](../SUPPORT.md#accounts-privacy-and-local-data) · [External requests](../SUPPORT.md#updates-downloads-and-external-sites) · [Verify a file](../SUPPORT.md#certificates-digital-signatures-and-file-verification)

<sub>[↑ Back to first launch](#first-launch) · [Report a documentation issue](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Repository overview](../README.md#start-here)</sub>
