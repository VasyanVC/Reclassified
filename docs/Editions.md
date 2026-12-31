# Edition guide

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Editions.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Editions.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Editions.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Editions.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Editions.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Editions.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Editions.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#first-launch">🎮 First launch</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 📦 **<a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="guide/en.md#your-game-and-system-software">Your game and system software</a> · <a href="guide/en.md#game-setup-and-version-checks">Game setup and version checks</a> · <a href="guide/en.md#launcher-language-game-language-and-region">Launcher language, game language and region</a>

</details>

Find the title ID on your game card or in the application metadata. Start with your own legally purchased copy of the original 1.00 game. For version **1.02**, add the update with the same title ID. [Offline practice](Profiles.md#offline-practice-and-local-records) requires that update. Both paths require [official, unmodified <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software](Installation.md#4-set-up-system-software). The target is 3.74 or later. This build accepts 3.74 only.

> 💡 **Already using 1.02?** Importing `app0` again keeps the update for that title ID. To try 1.00 separately, extract the ZIP into a new, empty folder and import only `app0` there. Keep your original library intact.

> 📂 In 0.0.2, choose Folder in Game setup and select a parent folder for one edition. The launcher reads `sce_sys/param.sfo` in subfolders to identify the base game, update, region and versions. For 1.00, only the base game is required.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Start with the exact version checklist](Setup.md) · [Why the runtime changes](TECHNOLOGY.md#launch-diagram)

## Find a game language

Choose a language, confirm the title ID on your copy and open the checklist for your version. A patch must match the base game even when two editions share a language.

| Game languages | Title ID | Setup by version |
| --- | --- | --- |
| <kbd><picture><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English</kbd> <kbd><picture><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;French</kbd> <kbd><picture><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;German</kbd> <kbd><picture><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italian</kbd> <kbd><picture><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spanish</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanese</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polish</kbd> <kbd><picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russian</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### Which language setting should I change?

| What you want to change | Where to look | What to expect |
| --- | --- | --- |
| 🌐 Launcher menus and messages | Language selector in the profile menu | The skip prompt and local trophy notifications follow this setting. The [voice preview](PLAYER.md#sound-and-timing) is Russian for the Russian interface and English otherwise. |
| 🎮 Game menus, dialogue or movies | **Game setup** → edition and game language → **Check and apply** | The files in your copy determine the available languages. Applying a game language also sets the launcher and overlay languages. You can change the interface language afterward. |

<details><summary>🌐 My copy includes English. Which update do I need?</summary>

Match the update to the title ID on your copy. Both [PCSE00097](#pcse00097) and [PCSB00213](#pcsb00213) include **English**, but their updates are not interchangeable. [Back up your profile](Profiles.md#on-the-original-pc) before switching editions.

*Example* · Choose a <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US copy in **Game setup**, apply English and switch the launcher to German. The menus appear in German. Both the voice preview and mission dialogue are in English. If dialogue is silent, [check the audio settings](../SUPPORT.md#sound-and-movies).

</details>

**Launcher languages** · English, Russian, German, French, Spanish, Italian, Polish and Japanese.

[Report a language problem](Feedback.md#report-a-language-problem) · [Request another language](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Search the test records

Open [Compatibility.csv](Compatibility.csv). Search for **English** to find both editions that include English, **1.02** for updated editions or **Operation 1** for the recorded mission. The runtime group identifies the executable used by the package. Editions marked **Shared update** still require their own region's patch. The launcher identifies the build it needs from the title ID and game version.

Select a version in the [edition checklist](Setup.md#choose-your-copy) for report links specific to your copy. To reference a table row, select its number on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub and copy the address. Include the title ID and version too, since rows can move.

## How to read the results

✅ **The developer confirms that players can finish the campaign in all four editions on both 1.00 and 1.02.** The developer completed every mission and tested replays without encountering any issues that blocked progress.

These checks apply to the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows build. A title ID identifies an edition of the game, not a supported host platform. [Check platform status](Installation.md#platforms).

[Compare all editions and versions](Setup.md#choose-your-copy) · [Find reports by test stage](Community.md#which-test-stage-should-i-choose)

| What the record says | What a tester confirmed |
| --- | --- |
| 📦 **Package verified** | The package included the expected executable for this title ID and version. |
| 🚀 **Launch and return verified** | The launcher started the expected runtime, recorded a session and returned to the same test profile. |
| 🎮 **Operation 1 observed** | In a separate test, a player was able to start playing the first operation in this edition. |

### Launch checks

<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64 · December 29, 2026.** In all **30 sessions**, the game started and the launcher returned to the same player profile.

- **18** with a selected language, covering every listed language on both 1.00 and 1.02
- **8** with the initial selection, once per edition and version
- **4** in offline practice on 1.02, once per edition

| Title ID | Selected game languages on 1.00 and 1.02 | Initial selection | Practice on 1.02 | Starts |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russian</kbd> <kbd><picture><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polish</kbd> | Both versions | <kbd><picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russian</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English (US)</kbd> | Both versions | <kbd><picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English (US)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English (UK)</kbd> <kbd><picture><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;German</kbd> <kbd><picture><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;French</kbd> <kbd><picture><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italian</kbd> <kbd><picture><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spanish</kbd> | Both versions | <kbd><picture><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;English (UK)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanese</kbd> | Both versions | <kbd><picture><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japanese</kbd> | 5 |

<details>
<summary>🔍 How we checked each launch</summary>

<sub>Results from an earlier build. Launch checks for this build are tracked separately.</sub>

Each test used a disposable player, a prepared copy of the selected edition and official <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software 3.74. The launcher detected the title ID, loaded its trophy catalog, prepared shaders and reloaded before **Play**. The checks confirmed that the expected runtime mounted the right edition, reached frame 489 and recorded one new session. The launcher returned to the same profile without asking to prepare shaders again.

Each run used a separate working folder, keyboard and mouse controls, muted audio and a hidden game window. We checked the language selected in the launcher and whether the game started. These checks do not confirm the language heard in the game, subtitle accuracy, visual quality, mission progress or campaign completion. The eight combinations used prepared files, so the results do not cover every import format.

</details>

[How to report a gameplay result](Community.md#which-test-stage-should-i-choose)

[Test another build of this edition](Comparison.md) · [See the recorded test history](../CHANGELOG.md)

## PCSB00232

<picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Russia and <picture><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Poland** · Russian, Polish

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSB00232 base | Package verified. Launch and return verified |
| 1.02 | PCSB00232 base and PCSB00232 patch | Package verified. Launch and return verified. Operation 1 observed |

Use this edition for Russian or Polish. The [Operation 1 record](../CHANGELOG.md#test-results) applies to version 1.02.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSE00097

<picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**United States** · English

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSE00097 base | Package verified. Launch and return verified |
| 1.02 | PCSE00097 base and PCSE00097 patch | Package verified. Launch and return verified |

The <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US update has its own runtime. The European patch cannot substitute for it.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSB00213

<picture><img src="marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Europe** · English, German, French, Italian, Spanish

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSB00213 base | Package verified. Launch and return verified |
| 1.02 | PCSB00213 base and PCSB00213 patch | Package verified. Launch and return verified |

The other European edition, [PCSB00232](#pcsb00232), uses different language files. Keep the two installations separate.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSG00135

<picture><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Japan** · Japanese

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSG00135 base | Package verified. Launch and return verified |
| 1.02 | PCSG00135 base and PCSG00135 patch | Package verified. Launch and return verified |

The launcher can display English while the game stays in Japanese. The interface language does not replace dialogue or movies.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## Switching editions

> [!TIP]
> [Back up the active profile](Profiles.md#on-the-original-pc) before changing editions. A shared language does not make updates interchangeable.

Back up the active profile before switching. Select the new title ID, verify the files, then check shader readiness. Use separate profiles for independent saves. Keep source packages and profile backups private.

[Start here](../README.md#start-here) · [Why there are six executables](#reading-the-table)

## Reading the table

The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code.

**Why six executables cover eight combinations.** Each 1.00 edition has a dedicated build. On 1.02 the <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US edition uses one executable and the other three share a second executable with region-specific files. Both versions passed package checks for all four title IDs. Use the update for your exact title ID. Check shader readiness after changing your GPU or updating its driver.

[See a runtime selection example](TECHNOLOGY.md#what-gets-compiled-on-my-pc) · [Return to compatibility](../README.md#compatibility)

---

<sub>[↑ Back to 🎮 First launch](README.md#first-launch) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
