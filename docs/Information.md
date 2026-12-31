# Launcher information

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Information.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Information.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Information.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Information.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Information.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Information.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Information.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Information.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › ℹ️&nbsp;Information</sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)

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

Original Reclassified code and documentation automation are licensed under [GPL-3.0-only](../LICENSE). Third-party components retain their own licenses. This grants no rights to the game, firmware, artwork or trademarks.

📄 [recomplauncher.json](../src/recomplauncher.json) · [src/NOTICE.txt](../src/NOTICE.txt)

</details>

📚 [Full guide](guide/en.md)

**Version 0.0.1** · [PC features](guide/en.md#how-the-pc-version-differs-from-the-ps-vita-original) · [Which ZIP to get](guide/en.md#releases-source-code-and-third-party-launchers) · [Verify SHA-256](guide/en.md#certificates-digital-signatures-and-file-verification)

Open **Information** on the home screen. The ten sections below appear in the same order as in the launcher. Choose a topic to open its guide for the build. The launcher offers the same topics in English, French, German, Italian, Japanese, Polish, Russian and Spanish.

**Search offline** · Type a few words in the launcher. Press <kbd>Enter</kbd> for the next match or <kbd>Shift</kbd> + <kbd>Enter</kbd> for the previous one. You’ll need an internet connection to open external links.

📖 [Read the full English text](Information.txt) · [Development roadmap](ROADMAP.md#platform-sequence)

**Quick links** · [Meet the developer](Projects.md#developer) · [Choose an edition](Editions.md#find-a-game-language) · [Search settings](Settings.csv) · [Report a translation issue](Feedback.md#report-a-language-problem) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)

## Sections

[🚀&nbsp;Overview](#overview-and-first-steps) · [🖥️&nbsp;Compatibility](#compatibility-and-performance) · [📦&nbsp;Setup](#setup-and-launch) · [🎮&nbsp;Settings](#pc-game-settings) · [🎛️&nbsp;Overlay](#in-game-overlay-and-settings)

[👤&nbsp;Profiles](#profile-and-progress) · [🛠️&nbsp;Developer](#my-work-on-the-project) · [⚙️&nbsp;Technology](#technology-and-data) · [⚖️&nbsp;Rights](#rights-and-terms) · [📜&nbsp;Notices](#license-texts-and-notices)

## Overview and first steps

<sub>🚀 <a href="guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a> · [Read this section in plain text](Information.txt#L62)</sub>

| In Information | What you can do |
| --- | --- |
| [How the PC version differs from the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita original](TECHNOLOGY.md#what-changed-since-playstation-vita) | See what the PC port adds and which changes stay in your profile. |
| [Before your first launch](TECHNOLOGY.md#before-your-first-launch) | Match your title ID and check the game and system software separately. |
| [How to test settings while playing](PLAYER.md#how-to-test-settings-while-playing) | Pause first if needed. Compare one change in the same scene and check the active profile. |
| [Troubleshooting and reporting bugs](Profiles.md#when-results-differ) | Check whether a stutter repeats and record what happened. |

## Compatibility and performance

<sub>🖥️ <a href="guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a> · [Read this section in plain text](Information.txt#L194)</sub>

| In Information | What you can do |
| --- | --- |
| [Platforms and system requirements](Installation.md#platforms-and-system-requirements) | Check the current build and [development phases](ROADMAP.md#platform-sequence). |
| [<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows hardware guide](Installation.md#windows-hardware-guide) | **Current build** · Compare the 16 GB test system with the unverified 8 GB target. The game ran on each of the PC configurations the developer tested. |
| [Performance and frame time](Installation.md#performance-and-frame-time) | Repeat the same route twice and check for frame-time spikes. |
| [<picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux test plan](Installation.md#linux-test-plan) | **Planned** · Check the proposed first test configuration. |
| [<picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS and <picture><img src="macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon](Installation.md#macos-and-apple-silicon) | **Planned** · Review memory and shader targets and plans for Vita Sync. |
| [Original <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](Installation.md#original-nintendo-switch) | **Planned** · Distinguish the console port from controller prompts on PC. |

## Setup and launch

<sub>📦 <a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a> · [Read this section in plain text](Information.txt#L327)</sub>

| In Information | What you can do |
| --- | --- |
| [First launch and personalization](Installation.md#first-launch-and-personalization) | Review the first profile’s settings or go straight to game setup. Create a profile and resume an interrupted setup. |
| [Project goals and distribution](Projects.md#project-goals-and-distribution) | Find out why a different game cannot use this runtime. |
| [Voluntary support for the author](Projects.md#voluntary-support-for-the-author) | Verify the creator and find your entry on the supporter board.<br>[<picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monthly subscription ↗](https://boosty.to/vasyanvc) · [₽ One-time donation ↗](https://boosty.to/vasyanvc/donate) |
| [<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11, <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 and PC setup](Installation.md#windows-11-windows-10-and-pc-setup) | Check what comes with the package and what you need separately. |
| [Project maintenance and updates](Projects.md#project-maintenance-and-updates) | Back up your profile before changing builds. |
| [Your game and system software](Installation.md#your-game-and-system-software) | Verify installed files and locate the working copies. |
| [Main menu and launch sequence](Installation.md#main-menu-and-launch-sequence) | Find out why Play is unavailable or how to seek through menu music. |
| [Game setup and version checks](Installation.md#game-setup-and-version-checks) | Select, import or switch editions without mixing regions. |
| [Importing ZIP, <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z, <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR and PKG](Installation.md#importing-zip-7z-rar-and-pkg) | Choose a folder or package and handle nested archives. |
| [Import limits and temporary files](Installation.md#import-limits-and-temporary-files) | Check the entry limit, temporary space and extraction timeout. |
| [Downloading and installing system software](Installation.md#downloading-and-installing-system-software) | For a first installation, download PS Vita system software 3.74 from Sony or select an original PUP file. In 0.0.2, use "3.74 folder" only to reuse system software from a previous installation. |
| [Launcher language, game language and region](Installation.md#launcher-language-game-language-and-region) | Change the menus independently of the available dialogue. |
| [Storage, working files and backups](Installation.md#storage-working-files-and-backups) | Locate files in Database before moving or backing them up. |
| [Shaders, cache and launch readiness](TECHNOLOGY.md#shaders-cache-and-launch-readiness) | Read the readiness indicator after preparing the game. |
| [How shader compilation works](TECHNOLOGY.md#how-shader-compilation-works) | Check when a new render scale requires another run. |

## PC game settings

<sub>🎮 <a href="guide/en.md#04-pc-game-settings">04 PC game settings</a> · [Read this section in plain text](Information.txt#L686)</sub>

| In Information | What you can do |
| --- | --- |
| [PC game settings](PLAYER.md#pc-game-settings) | Find the right panel for a device, picture or sound setting. |
| [Display, frame rate and field of view](PLAYER.md#display-frame-rate-and-field-of-view) | Choose a screen and compare field of view and color. |
| [Graphics, filtering and sharpness](PLAYER.md#graphics-filtering-and-sharpness) | Compare presets, texture detail, shadows and reconstruction. |
| [Choosing picture settings](PLAYER.md#choosing-picture-settings) | Tune resolution, filtering and sharpening one at a time. |
| [Monitoring and interpreting metrics](PLAYER.md#monitoring-and-interpreting-metrics) | Separate preview values from measurements taken during play. |
| [Keyboard, mouse and prompts](PLAYER.md#keyboard-mouse-and-prompts) | Remap an action or reset one modified binding. |
| [Controller, sticks, motion and vibration](PLAYER.md#controller-sticks-motion-and-vibration) | Match a symbol family to a device and test its sensors. |
| [HUD editor, favorites and presets](PLAYER.md#hud-editor-favorites-and-presets) | Compare layouts and save a named preset. |
| [HUD events and skipping videos](PLAYER.md#hud-events-and-skipping-videos) | Check event-driven prompts and hold-to-skip behavior. |
| [Audio, samples and synchronization](PLAYER.md#audio-samples-and-synchronization) | Select an output, test channels and adjust the delay. |

## In-game overlay and settings

<sub>🎛️ <a href="guide/en.md#05-in-game-overlay-and-settings">05 In-game overlay and settings</a> · [Read this section in plain text](Information.txt#L955)</sub>

| In Information | What you can do |
| --- | --- |
| [Opening and resizing the overlay](PLAYER.md#opening-and-resizing-the-overlay) | Use the current shortcut and resize the panel independently of the HUD. |
| [Overlay shortcut and input device](PLAYER.md#overlay-shortcut-and-input-device) | Set a different shortcut for each input source. |
| [Actions, bindings and icons](PLAYER.md#actions-bindings-and-icons) | Translate an action in a guide into your current binding. |
| [Display, audio and monitoring in game](PLAYER.md#display-audio-and-monitoring-in-game) | Refresh devices in play and check which options require 1.02. |
| [Trophy progress and guides](Profiles.md#trophy-progress-and-guides) | Read the counter and clear both trophy filters. |
| [Save, cancel and reset](PLAYER.md#save-cancel-and-reset) | Distinguish a single reset from discarding all pending edits. |

## Profile and progress

<sub>👤 <a href="guide/en.md#06-profile-and-progress">06 Profile and progress</a> · [Read this section in plain text](Information.txt#L1061)</sub>

| In Information | What you can do |
| --- | --- |
| [Profiles, archives and reset](Profiles.md#profiles-archives-and-reset) | Switch players and export a private backup. |
| [Inside a profile archive](Profiles.md#inside-a-profile-archive) | Check the manifest and what stays on the original PC. |
| [What resetting progress does](Profiles.md#what-resetting-progress-does) | Review exactly which records are affected. |
| [Play time and statistics](Profiles.md#play-time-and-statistics) | Read totals without counting the same event twice. |
| [Trophy collection and status](Profiles.md#trophy-collection-and-status) | Check local unlocks and the shortcut on a notification. |
| [Reading trophy dates and play time](Profiles.md#reading-trophy-dates-and-play-time) | Interpret blank dates, time zones and durations. |
| [Trophy links and third-party guides](Profiles.md#trophy-links-and-third-party-guides) | See which external guide opens in each interface. |
| [Cheats, training and progress changes](Profiles.md#cheats-training-and-progress-changes) | Distinguish temporary effects from persistent record edits. |
| [How local modifiers are applied](Profiles.md#how-local-modifiers-are-applied) | End practice and return to your main save. |

## My work on the project

<sub>🛠️ <a href="guide/en.md#07-my-work-on-the-project">07 My work on the project</a> · [Read this section in plain text](Information.txt#L1247)</sub>

| In Information | What you can do |
| --- | --- |
| [My work on the project](Projects.md#project-background) | See the developer’s roles and the upstream team’s contribution. |

## Technology and data

<sub>⚙️ <a href="guide/en.md#08-technology-and-data">08 Technology and data</a> · [Read this section in plain text](Information.txt#L1331)</sub>

| In Information | What you can do |
| --- | --- |
| [Static recompilation step by step](TECHNOLOGY.md#static-recompilation-step-by-step) | Follow the translation from console instructions to native code. |
| [Memory, system calls and compatibility](TECHNOLOGY.md#memory-system-calls-and-compatibility) | See how the runtime provides the services this game uses. |
| [From draw call to frame](TECHNOLOGY.md#from-draw-call-to-frame) | Follow a frame from a game command to a rendered image. |
| [Reverse engineering and static recompilation](TECHNOLOGY.md#reverse-engineering-and-static-recompilation) | Distinguish translation from recovery of the original sources. |
| [How <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified works](TECHNOLOGY.md#how-reclassified-works) | Separate build-time work from local preparation. |
| [Code provenance and development tools](TECHNOLOGY.md#code-provenance-and-development-tools) | Trace runtime, interface and build dependencies. |
| [Launcher, HUD and button typography](TECHNOLOGY.md#launcher-hud-and-button-typography) | Find font sources and fallback behavior. |
| [Projects reviewed and how they differ](Projects.md#projects-reviewed-and-how-they-differ) | Distinguish references from components used by the project. |
| [Recompilers and SDKs reviewed](Projects.md#recompilers-and-sdks-reviewed) | Compare approaches to translation and runtime design. |
| [Certificates, digital signatures and file verification](../SUPPORT.md#certificates-digital-signatures-and-file-verification) | Check the publisher and compare a file with its release digest. |
| [Internet access, sign-up and subscriptions](../SUPPORT.md#internet-access-sign-up-and-subscriptions) | See what works offline and what uses the network. |
| [Data, privacy and networking](../SUPPORT.md#data-privacy-and-networking) | Check local data, screenshot privacy and the [multiplayer plan](ROADMAP.md#multiplayer). |
| [Where data is processed and who has access](../SUPPORT.md#where-data-is-processed-and-who-has-access) | Understand local permissions and cloud-synced folders. |
| [Updates, downloads and external sites](../SUPPORT.md#updates-downloads-and-external-sites) | Review automatic requests, manual downloads and retry intervals. |

## Rights and terms

<sub>⚖️ <a href="guide/en.md#09-rights-and-terms">09 Rights and terms</a> · [Read this section in plain text](Information.txt#L1596)</sub>

| In Information | What you can do |
| --- | --- |
| [What the project supplies](Rights.md#what-the-project-supplies) | Distinguish repository files, preview material and your copy. |
| [Ways to contribute](Rights.md#ways-to-contribute) | Report an issue without including private files. |
| [Personal use and sharing](Rights.md#personal-use-and-sharing) | Review the boundaries of personal use. |
| [Reports, videos and add-ons](Rights.md#reports-videos-and-add-ons) | Check screenshots, recordings and files before posting. |
| [AI development tools](AI.md#ai-development-tools) | See how the developer used each tool. |
| [Porting and distribution rights](Rights.md#porting-and-distribution-rights) | Check what a port still needs before publication. |
| [Credits, rights and licenses](Rights.md#credits-rights-and-licenses) | Identify the relevant author and component license. |
| [Game, platforms and trademarks](Rights.md#game-platforms-and-trademarks) | Find credits for the original game and platform names. |
| [Component versions and terms](TECHNOLOGY.md#component-versions-and-terms) | Match a component to its notice. |
| [Screenshots, logos, sound and HUD materials](Rights.md#screenshots-logos-sound-and-hud-materials) | Check the origin of material you plan to share. |
| [Modifications and optimization](Profiles.md#modifications-and-optimization) | Compare built-in settings with ideas for campaign modes and cutscenes. |
| [Add-on rights and publication terms](Rights.md#add-on-rights-and-publication-terms) | Review the proposed add-on terms and scope. |
| [Publishing outside <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Rights.md#publishing-outside-github) | Check the author’s conditions for mirrors. |
| [Releases, source code and third-party launchers](../SUPPORT.md#releases-source-code-and-third-party-launchers) | Identify the exact release, its source and its distributor. |
| [Distribution and third-party packages](Rights.md#distribution-and-third-party-packages) | Review what a third-party package may contain. |
| [Use, warranties and liability](Rights.md#use-warranties-and-liability) | Read the limits of compatibility and support. |
| [Interoperability and limits on code use](Rights.md#interoperability-and-limits-on-code-use) | See why purpose and disclosure matter. |
| [Recompilation and interoperability in case law](Rights.md#recompilation-and-interoperability-in-case-law) | Review examples concerning interfaces and functionality. |
| [International rules and court decisions](Rights.md#international-rules-and-court-decisions) | Find the cited treaties and decisions. |
| [Compatibility, modifications and licensing](Rights.md#compatibility-modifications-and-licensing) | Explore cases by the question they address. |
| [Cases on software and licensing](Rights.md#cases-on-software-and-licensing) | Find cases on software changes and license conditions. |
| [Cases on interfaces, presentation and purpose](Rights.md#cases-on-interfaces-presentation-and-purpose) | Review examples involving visual presentation. |
| [Before sharing files or publishing a build](Rights.md#before-sharing-files-or-publishing-a-build) | Review the package contents and remove personal data. |

## License texts and notices

<sub>📜 <a href="guide/en.md#10-license-texts-and-notices">10 License texts and notices</a> · [Read this section in plain text](Information.txt#L2132)</sub>

[Browse the 25 component notices](Notices.md) or [open the original texts](NOTICES.txt). This inventory covers the project and its build tools. A particular release may include a different set of components.

---

<sub>[↑ Sections](#sections) · [All guides](README.md) · [Report a documentation issue](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)</sub>
