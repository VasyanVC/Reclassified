# 🧭 <picture><img src="marks/reclassified.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Reclassified guides

<sub>[<picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Guides</sub>

[<img src="marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../i18n/ru/docs/README.md) · **[<img src="marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English&nbsp;✓](README.md)** · [<img src="marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../i18n/de/docs/README.md) · [<img src="marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../i18n/fr/docs/README.md) · [<img src="marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../i18n/es/docs/README.md) · [<img src="marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../i18n/it/docs/README.md) · [<img src="marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../i18n/pl/docs/README.md) · [<img src="marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../i18n/ja/docs/README.md)

> [!NOTE]
> **No public build is available.** The ZIP contains documentation and project resources. These instructions cover the internal <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 build. [Downloads and ZIP files](../SUPPORT.md#faq)

| Where are you starting? | Next step |
| --- | --- |
| 🗺️ I want to know when I can play | [Platform status](Installation.md#platforms) · [Port sequence](ROADMAP.md#platform-sequence) · [Test history](../CHANGELOG.md) |
| 🎮 I have access to the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows build | [Check the requirements](Installation.md#requirements) · [Identify your edition](Editions.md#find-a-game-language) · [Open your checklist](Setup.md#choose-your-copy) |
| 🐞 I ran into a problem | [Find the symptom](../SUPPORT.md#troubleshoot-by-symptom) · [Check existing reports](Reports.md#find-an-existing-report) · [Choose a form](../SUPPORT.md#choose-an-issue-form) |

[📖 Launcher help](Information.md) · [🎮 Setup](#first-launch) · [🎛️ Play](#player-settings) · [🛟 Help](#troubleshooting) · [📊 Testing](#testing) · [🧩 Project](#project-reference)

## First launch

| I have… | Start here | Then check |
| --- | --- | --- |
| **A <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita copy** | [Requirements](Installation.md#requirements) · [Find your title ID](Installation.md#1-identify-your-copy) | [Game languages](Editions.md#find-a-game-language) |
| **A folder, PKG or archive** | [Choose an import method](Setup.md#import-methods) | [Checklist by edition and version](Setup.md#choose-your-copy) |
| **An update file** | [Game patch or system software?](Installation.md#updates) | [Verify the official PUP](Installation.md#4-set-up-system-software) |
| **An existing profile** | [Move to another PC](Profiles.md#move-to-another-pc) | [Compare the ZIP files](Profiles.md#check-the-zip-before-import) · [Verify progress](Profiles.md#verify-the-transfer) |

<sub>Need instructions offline? [Prepare a personal checklist](Setup.md#build-a-single-checklist) before you disconnect. The workflow uses your selections and doesn’t need access to your game files.</sub>

## Player settings

**Find a control** · [Search the settings index](Settings.csv) or open the [player guide](PLAYER.md). [Search inside the launcher](PLAYER.md#searching-the-launcher-guide) for help in your selected language.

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

[<img src="marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../i18n/ru/docs/README.md) · **[<img src="marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English&nbsp;✓](README.md)** · [<img src="marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../i18n/de/docs/README.md) · [<img src="marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../i18n/fr/docs/README.md) · [<img src="marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../i18n/es/docs/README.md) · [<img src="marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../i18n/it/docs/README.md) · [<img src="marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../i18n/pl/docs/README.md) · [<img src="marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../i18n/ja/docs/README.md)
