# Test history

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="i18n/ru/CHANGELOG.md"><img src="docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/de/CHANGELOG.md"><img src="docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/fr/CHANGELOG.md"><img src="docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/es/CHANGELOG.md"><img src="docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/it/CHANGELOG.md"><img src="docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/pl/CHANGELOG.md"><img src="docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/ja/CHANGELOG.md"><img src="docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#start-here"><picture><img src="docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;All guides</a> › <a href="docs/README.md#testing">📊 Testing</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Files and build steps

- 📂 In 0.0.2, choose Folder in Game setup and select a parent folder for one edition. The launcher reads `sce_sys/param.sfo` in subfolders to identify the base game, update, region and versions. For 1.00, only the base game is required.
- 📦 ZIP, 7z and RAR archives can be nested two levels deep. The entire import is limited to 16 archives, 50,000 entries and 8 GiB of unpacked data.
- 🌐 Multiplayer is currently unavailable. Launch is planned for 2027.

Local tests covered all four regional selections, invalid inputs, profile separation and a launch of PCSB00232 with update 1.02. These tests used SDK arguments. Catalog installation has not been tested.

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

📄 [recomplauncher.json](src/recomplauncher.json) · [src/NOTICE.txt](src/NOTICE.txt)

## 2026-12-31

**What’s new · 0.0.1** · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, the first release for <a href="https://www.microsoft.com/windows/"><picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, came out on December 31, 2026. Create a profile and use the preset display, graphics, sound, controls and HUD settings. Review them one by one or go straight to game setup. Prepare your files and shaders, then play offline. The launcher includes eight languages and keeps your profiles and saves in Data by default.

**Version 0.0.1** · [PC features](docs/guide/en.md#how-the-pc-version-differs-from-the-ps-vita-original) · [Which ZIP to get](docs/guide/en.md#releases-source-code-and-third-party-launchers) · [Verify SHA-256](docs/guide/en.md#certificates-digital-signatures-and-file-verification)

🛠️ **Quick start**

- The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code.
- For <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74, choose Download to install the system software automatically from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a>, select an original PUP file or choose an existing 3.74 system folder. The launcher checks the PUP size and SHA-256 hash or verifies three required files in the folder. Other versions are not yet supported.
- To import the game and update together, select the folder containing <code>app0</code> and <code>patch0</code>. Both must have the same title ID. For 1.00, <code>app0</code> alone is enough. Practice requires update 1.02.
- Wait for the import to finish. If prompted, prepare shaders for your GPU, then select Play.

<sub>Results from an earlier build. Launch checks for this build are tracked separately.</sub>

Windows tests covered archive extraction, file integrity, profile creation, both setup paths and offline launch on the test PC. A clean PC with 8 GB of RAM still needs testing.

<details>
<summary><picture><img src="docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🖥️ **<a href="docs/guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a>** — <a href="docs/guide/en.md#performance-and-frame-time">Performance and frame time</a>
- 📦 **<a href="docs/guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="docs/guide/en.md#shaders-cache-and-launch-readiness">Shaders, cache and launch readiness</a>
- 🎮 **<a href="docs/guide/en.md#04-pc-game-settings">04 PC game settings</a>** — <a href="docs/guide/en.md#monitoring-and-interpreting-metrics">Monitoring and interpreting metrics</a>
- 👤 **<a href="docs/guide/en.md#06-profile-and-progress">06 Profile and progress</a>** — <a href="docs/guide/en.md#play-time-and-statistics">Play time and statistics</a>

</details>

[Current compatibility](README.md#compatibility) · [Before switching builds](docs/Installation.md#updates) · [What each check means](docs/Editions.md#how-to-read-the-results)

[Open regressions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Add a follow-up to an issue](docs/Reports.md#copy-a-follow-up-comment) · [How to verify recent changes](docs/Feedback.md#recent-improvements-to-verify) · [What still needs testing](docs/Feedback.md#known-limits-and-test-gaps)

## Test results

> **Verified by the developer** · The developer completed every mission and tested replays without encountering any issues that blocked progress. Vibration worked on the controllers the developer tested. The game ran on each of the PC configurations the developer tested. The developer’s playtests and the performance benchmarks were separate checks.

[Vibration](docs/ROADMAP.md#5-test-physical-controller-vibration) · [Repeat playthroughs by edition](docs/ROADMAP.md#6-complete-playthroughs-by-region)

**Results at the time of testing** · **December 29, 2026 · <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows launcher · Internal build 0.0.1**

| Area | Verified locally | Remaining checks |
| --- | --- | --- |
| [Game startup](docs/Editions.md#launch-checks) | In all 30 tests across four editions, the game reached frame 489 and returned to the launcher. Each run used the matching data files for 1.00 or 1.02. | Playable missions and full playthroughs for each version |
| [Archive selection](docs/Installation.md#3-import-the-game) | All 40 metadata samples produced consistent results in folders, ZIP, <picture><img src="docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z and <picture><img src="docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. The 44 <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows archive selections included Cyrillic and Japanese paths. | Other compression methods and archive tools |
| [Game updates](docs/Installation.md#3-import-the-game) | Installed the Japanese base game from ZIP, <picture><img src="docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z and single-volume <picture><img src="docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5. Applied the matching 1.02 update in the same format. Verified the installation after each restart. | Installation from other editions and standalone PKG files |
| [First launch after an update](docs/Editions.md#launch-checks) | In a separate ZIP test, the installed launcher prepared shaders, ran 1.02 from the updated files and recorded one session on return. | A complete mission after upgrading |
| [Profiles](docs/Profiles.md#resume-profile-setup) | Switching profiles invalidated pending requests to reset, delete or change the edition for the previous profile. Interrupted setup resumed after a restart. | Broader migration testing with older profiles |
| [Color presets](docs/PLAYER.md#color-presets) | We checked Undo, Cancel, Reset and slot reuse after a restart. We also simulated lost responses and conflicting edits. | More profiles imported from older builds |
| [Interface](docs/PLAYER.md) | We checked 12 screens in eight languages at five window sizes. All 120 QR checks in Information matched their destinations. | Additional displays, physical controllers and language review |
| [Guide search](docs/PLAYER.md#searching-the-launcher-guide) | Searched for all 113 headings in eight languages at two window sizes. Checked the visible heading, keyboard shortcuts and the open topics after clearing the search. | More input methods and screen readers |
| [Supporter board](docs/Projects.md#supporter-board) | Checked the public list and tested search, scrolling and reconnects with simulated entries. | Future live changes to the supporter list |
| [Version check](docs/Installation.md#updates) | After one simulated response was lost, the next request succeeded and the launcher showed the local version status. The test used simulated server responses because this build has no update source. | End-to-end update check against a real release |
| [Resources](docs/Performance.md#launcher-resource-use) | Compared CPU and private memory on the same PC and repeated the minimize and restore test. | An 8 GB PC and longer sessions |

The 30 startup checks used prepared local files and separate test profiles. The import checks used a separate copy of the Japanese edition and previously verified system components. ZIP and <picture><img src="docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 stored the files without compression. The <picture><img src="docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z archives used compression.

- **Firmware checks** · The launcher rechecks a selected file before installation. [System software verification](docs/Installation.md#4-set-up-system-software) requires an unmodified official <picture><img src="docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. The target is 3.74 or later. This build accepts 3.74 only.
- <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Radeon performance** · [Plugged-in retests](docs/Performance.md#plugged-in-retests) showed mixed results. A [separate Mission 7 test](docs/Performance.md#mission-7-repeatability) averaged 15.53 FPS across the two final runs. Neither run sustained 60 FPS.

**Results at the time of testing** · **Private development build · <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Test snapshot of December 15, 2026**

| Area | Observed in the test build | What remains open |
| --- | --- | --- |
| Campaign | Operation 1 ran on PCSB00232 with update 1.02. A separate [<picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon test](docs/Performance.md#radeon-campaign) sampled ten mission entrances. | Completion of the full campaign |
| Editions | Verified the package files used by all eight edition and version combinations | Full playthroughs across regions |
| Input | Keyboard and mouse in a mission, <picture><img src="docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense detection | Physical vibration, motion input and a full controller playthrough |
| Settings | Volume, field of view and display mode persisted between the game and launcher after restart | Coverage across more displays and PCs |
| Overlay | Confirmed that an in-game binding change appeared in the launcher | Other physical controllers and custom layouts |
| Performance | Switched between five monitor views and Off | Performance across different PCs |
| Local trophies | Earned a bronze trophy and confirmed it after restarting | Every trophy condition |
| Audio | Independent mute checks for voices, effects and menu music | Listening quality throughout the game |

[Compare measurements](docs/Comparison.md) · [How to read package checks](docs/Editions.md#reading-the-table)

## 2026-12-29

- **[Game setup](docs/Installation.md)** now distinguishes a missing game, missing system software, shader preparation and a game ready to start. An incomplete firmware installation no longer counts as ready.
- **[File selection](docs/Installation.md#3-import-the-game)** now checks each base game and update in an archive before accepting the selection. **Back** and **Next** stay available after an interrupted step in the setup wizard.
- **[Profile and archive recovery](docs/Profiles.md)** keeps unfinished setup separate from completed profiles. Refreshing the active player invalidates a previous confirmation for another player. Existing exports are protected from accidental replacement.
- **[Home screen](docs/Projects.md#supporter-board)** keeps the supporter board and multiplayer notice visible when the account menu opens. A failed refresh has its own message, separate from an empty list.
- **[Menu music](docs/PLAYER.md#menu-music)** updates the progress indicator less often while muted. If loading fails after a period of silence, retrying now preserves your place in the track. When you seek by touch, only the first finger controls the preview. Canceling a drag keeps your original position.
- **[Settings](docs/PLAYER.md#save-cancel-and-reset)** wait for a pending save or cancellation before you can make more changes. Switching languages as you return to the menu now saves your choice.
- **[Display](docs/PLAYER.md#color-presets)** now lets you undo a rename without losing a previous color adjustment. Canceling on exit frees slots used only by unsaved presets.
- **[Custom names](docs/Profiles.md#resume-profile-setup)** stay as you entered them when you change languages, even if a nickname or preset name matches a menu command.
- **[HUD layouts](docs/PLAYER.md#hud-editor)** now check for the saved preset if the launcher loses the save confirmation. The vibration test also blocks duplicate clicks while it waits for a response.
- **[Information](docs/Projects.md#developer)** includes the developer profile, [AI tools and their roles](docs/AI.md#tools-and-responsibilities), support options and current feature limitations in all eight launcher languages. The [search results](docs/PLAYER.md#searching-the-launcher-guide) now keep the selected heading visible when a long license loads. Version notes retain their original wording.
- This build supported only local play. See the [current multiplayer plan](docs/ROADMAP.md#multiplayer).

## 2026-12-15

### Repeatable comparisons

- [Title-screen test](docs/Performance.md#overlay-cost) with two windows per state and a separate [launcher handoff check](docs/Performance.md#launcher-measurements). See the [comparison guide](docs/Comparison.md) to repeat the checks.

### Launcher and overlay measurements

- The launcher loads four help images on demand. The desktop and compact checks included license text, navigation and startup.
- [Before and after measurements](docs/Performance.md#overlay-cost) cover CPU and resident memory on the title screen. The scene benchmark further up that page used a different build.

### Overlay and profile controls

- The launcher reflected a change to the overlay binding made in game.
- Keyboard and controller prompts reflect the saved shortcut. The default master volume is now 100% for new settings. Existing explicit volume choices are preserved.
- The compact launcher test covered shortcut capture and restore, trophy display and navigation. Software input tests checked 26 controller button slots and triggers. They do not measure physical vibration or motion sensing.
- Results from an earlier build. Launch checks for this build are tracked separately. All six runtime builds matched their packaged counterparts. These checks do not expand mission coverage to other editions.

## 2026-12-14

- The launcher identifies the build it needs from the title ID and game version.
- **Operation 1** — tested PCSB00232 1.02 with an isolated profile. Checked keyboard and mouse, the overlay shortcut and display changes.
- **Profile persistence** — verified field of view, volume and display mode across the launcher and game after a restart.
- **Sound** — captured <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows audio output while muting dialogue, effects and menu music separately. Subjective listening quality remains unassessed.
- **Monitoring** — checked FPS, Detailed, Frame pacing, System, Compact and Off. Verified that the shortcut hint cleared while the monitor stayed visible.
- **Trophies** — confirmed that a bronze trophy earned during offline play remained after restarting.
- **Practice** — 14 scripted sessions produced evidence for seven of eight tested effects. The ally protection effect was not confirmed.

The repository archive contains source and documentation. Download the ready-to-run launcher from [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Releases](https://github.com/VasyanVC/Reclassified/releases)
