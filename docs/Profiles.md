# Profiles, saves and trophies

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Profiles.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Profiles.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Profiles.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Profiles.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Profiles.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Profiles.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Profiles.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#player-settings">🎛️ Player settings</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 👤 **<a href="guide/en.md#06-profile-and-progress">06 Profile and progress</a>** — <a href="guide/en.md#profiles-archives-and-reset">Profiles, archives and reset</a> · <a href="guide/en.md#inside-a-profile-archive">Inside a profile archive</a> · <a href="guide/en.md#what-resetting-progress-does">What resetting progress does</a> · <a href="guide/en.md#trophy-collection-and-status">Trophy collection and status</a> · <a href="guide/en.md#cheats-training-and-progress-changes">Cheats, training and progress changes</a>

</details>

<sub>These steps cover <picture><img src="windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows profile transfers. [Future platform plans](ROADMAP.md#platform-sequence) do not imply that saves will transfer between platforms.</sub>

> [!WARNING]
> **Missing progress?** Check the selected player and title ID before resetting, deleting or importing anything. Keep your last working backup separate. Never overwrite it to reproduce a bug.

[Resume setup](#resume-profile-setup) · [Switch builds](Installation.md#updates) · [Move to another PC](#move-to-another-pc) · [Check a transfer](#verify-the-transfer) · [Compare reset options](#before-you-reset) · [Report missing progress](#missing-progress)

[Offline practice](#offline-practice-and-local-records) · [Local trophies](#local-trophies) · [Statistics](PLAYER.md#understanding-missing-statistics)

## Resume profile setup

During [first launch](Installation.md#first-launch), enter a nickname and select **Next**. After the launcher saves the name, it can resume setup from the last saved step. Check which profile is active before you continue.

**Seeing a generic profile name?** A profile created in an earlier build may contain saved progress even if it has no nickname. The launcher shows the existing online ID if one is available. Otherwise, it shows **Profile** in the selected language. Changing the language or portrait leaves the saved name alone. Check your playtime and trophies before choosing a nickname.

| Situation | What to do |
| --- | --- |
| Creating your first player | Complete the steps for this profile. There is no previous player to return to. The first profile comes with display, graphics, sound, controls and HUD settings already in place. Only the first profile has a "<strong>Go straight to game setup</strong>" checkbox. It starts unchecked. Select Next to review or change the settings on steps 2–6. To jump to step 7 with the same settings, check the box first. |
| Creating another player | Typing a name alone does not create a profile. Select **Next** to save it. To leave setup, choose **Cancel**. **Continue** takes you back to setup. After two seconds, **Stop** becomes available. It discards the unfinished profile. Check which player is active when you return. |
| Returning to the HUD from Game setup | Close the language list or Database first. Once the step is ready, select **Back** to return to the HUD. If a change is still being saved, wait for the result before going back. |
| Unsure whether an import finished | Check the selected player and the list of profiles before importing again. Importing the same ZIP twice can create a second copy. |
| The launcher could not confirm a file selection | Stay on the same step. Check the [edition, language and status](Installation.md#5-verify-and-play) after setup refreshes. If the files are missing, reconnect the drive or select them again. If the correct settings are already there, continue. |
| A setting did not save | Check the selected profile, try **Save** again and verify the value after reopening the launcher. If the error returns, [report it](../SUPPORT.md#troubleshoot-by-symptom) without attaching your profile. |
| My nickname did not save | Keep the current profile. If the editor shows an error, check the selected player and the name shown after reopening the launcher. If other profile changes also fail, verify that the [internal installation](Installation.md#first-launch) includes the <picture><img src="marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python interpreter and support scripts. Do not reset the profile to fix a failed rename. |

## Which files do I need?

| Item | How to move it | What to expect |
| --- | --- | --- |
| Local player | Export the selected profile as a private ZIP | The export can include saves, settings, HUD presets, play time, statistics and local trophies. |
| Game and optional update | Prepare [your edition](Setup.md) separately | Match the title ID and version used on the original PC. A game ZIP and a profile ZIP have different purposes. |
| <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software | Use [Game setup](Installation.md#4-set-up-system-software) on the destination | The profile does not include the firmware installer. |
| Graphics preparation | Check shader readiness on the destination PC | A changed graphics driver or edition can require a cache refresh. |

<details><summary>💾 Will importing a profile resume the exact moment I exported it?</summary>

A profile ZIP backs up saved data. It doesn’t capture a game in progress. Compare the last **saved checkpoint** with the checkpoint on the destination PC. The last scene you saw may have been later.

| What you remember | What to compare |
| --- | --- |
| A scene you reached | The last checkpoint you know was saved |
| A trophy notification | The entry in the same player's [local trophy list](#local-trophies) |
| A HUD change | The saved preset for the same mode and scene |

If a previously saved checkpoint is missing, [protect the original profile](#missing-progress) before continuing. Do not replay a mission to prove the loss.

</details>

## Move to another PC

**Portable build 0.0.1 · December 31, 2026** · By default, <code>Data</code> holds your profiles, saves, settings, game library and shader cache. Close the game and launcher before moving them. Copy the entire Reclassified folder and keep the original until you’ve checked your progress in the new location.

📦 [Installation steps](Installation.md) · 🛟 [Startup help](../SUPPORT.md)

**What we tested.** On one PC, the launcher exported a test profile, refused to overwrite the ZIP, imported it as a separate player and kept that player selected after a restart. When moving to a different PC, [compare your saves and trophies](#verify-the-transfer) before removing the original profile.

### On the original PC

1. Finish the current session and return to the launcher. Confirm the selected player, title ID and game version.
2. Make a note of one recognizable save, one HUD preset and the number of trophies you’ve earned. Keep the notes private.
3. Export the active profile to a new ZIP. The launcher suggests a timestamped filename. If that filename is already in use, choose a different one. Keep each player’s exports separate. Keep one copy away from the destination library.
4. Treat the archive as personal data. It is **unencrypted** and may include the player name. Transfer it privately. Do not upload it to <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions or Actions.

### On the destination PC

1. Confirm the [<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows requirements](Installation.md#requirements). Prepare the matching game edition, patch if used and system software. If the destination already has progress, back up those profiles first.
2. [Check the transferred ZIP](#check-the-zip-before-import) if you have the original. Import your own unmodified profile ZIP through the profile controls. Game setup handles game packages separately.
3. Check that the imported profile is selected. Confirm the edition before pressing Play and complete any pending preparation.

**A number after the name is normal.** Each import creates a separate player profile. For example, an older profile with no saved nickname is listed as `Default` in the archive and can appear as `Default (2)` after import. Your original profile keeps its name and progress.

### Check the ZIP before import

<details>
<summary>Did the file change between PCs? Compare the two copies without opening them.</summary>

Compare the original export with the copy you transferred. Two separate exports can differ even when the player has made no progress.

1. On the original PC, open <picture><img src="marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell in the folder containing the export. Replace `Profile.zip` with the actual filename.
2. Run the same command on the destination PC in the folder containing the transferred copy.
3. Compare the full results privately. The command reads the file without extracting it or sending it anywhere.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Result | Next step |
| --- | --- |
| Both values match | The file contents match. Confirm you chose the right player's export, then [verify the imported progress](#verify-the-transfer). |
| Values differ | Stop before importing. Keep the original and copy it again under a new name. Compare the new copy with the original. |
| No result or an error | Check the filename and folder and wait for the transfer to finish. A missing result tells you nothing about file integrity. |

A match cannot tell you whether the original export was complete or came from a trusted source. If the launcher rejects a matching copy, [check the archive requirements](#if-the-archive-is-rejected). In a report, share only **matched**, **differed** or **not checked**. Keep the ZIP, filenames, paths and hashes private.

</details>

## Verify the transfer

Use the original PC as a reference. Keep it intact until all relevant checks pass.

| Check | Compare | If something differs |
| --- | --- | --- |
| Identity | Active player and title ID | Select the expected profile before changing files. |
| Progress | A familiar save or checkpoint | Stop before creating a replacement save. Check the original edition and version. |
| Layout | Your saved HUD preset in the same mode | Compare the same mode and scene in the [HUD editor](PLAYER.md#hud-editor). |
| Trophies | Earned count and one known entry | Check the grade and status filters. Local records belong to the selected player. |
| Preferences | Volume, display mode and one input binding | Check the selected device and whether the change was saved. |

### If the archive is rejected

The manifest records the format version, title ID, profile name, sizes and <picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 hashes. The importer checks required files and rejects duplicate or unexpected entries. Checksums cannot establish who created an archive.

Keep the rejected copy separate. [Compare it with the original ZIP](#check-the-zip-before-import) before exporting again. If both copies match and the original player still has the expected progress, make a fresh export under a different name. Leave the manifest intact. Record the first error in your own words if the failure persists.

## Before you reset

| Action | Scope | What to do first |
| --- | --- | --- |
| Restore a setting | The selected settings panel | Use this for graphics, audio or input changes. Record the current value. |
| Reset progress | Saves, local trophies, play time, counters and modifier snapshots | Export the active player first. Launcher preferences and HUD layouts remain separate. |
| Delete a profile | The entire selected local player | Verify an independent backup. The launcher requires another profile before the last one can be removed. |

Earlier exports are separate files. A progress reset will not update them. Keep the copy made before the reset.

## Missing progress

**Pause before the next write.** If the game is still saving, let it finish. Keep the original PC and any earlier export intact. Skip any check that could replace data.

| What looks wrong | Check without writing a new save |
| --- | --- |
| A checkpoint looks older | Compare the selected player, title ID and game version with your last session. Avoid starting a new game in that slot. |
| A transfer stopped | Keep the rejected ZIP unchanged. Note whether the failure occurred before or after player selection. [Review the transfer checklist](#verify-the-transfer). |
| The trophy count differs | Clear the grade and status filters. Compare the total earned with the number visible in the list. [Review local trophies](#local-trophies). |
| A HUD layout changed | Check the profile, [named preset](PLAYER.md#hud-editor-favorites-and-presets) and game mode. If a save was interrupted, reopen the editor and check the preset name, favorites and panel location before you overwrite anything. |

[Search open reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Report a save or profile issue](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Example of a report that needs no attachments</summary>

> After importing a profile on a second PC, the same checkpoint appears on both machines. The original shows 12 earned trophies and the imported player shows 9 with both filters cleared. I stopped before starting another session. The original export is intact.

Include only what you already observed. A report cannot restore a save.

</details>

A blank timestamp can mean no time was recorded. Older saves can predate a counter. [Read about missing statistics](PLAYER.md#understanding-missing-statistics) before concluding that a record disappeared.

For a **question**, use [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) when available.

Include the launcher build, title ID, game version, last successful step and the type of record affected. Leave out player names, private paths, exports, saves, keys and complete logs.

[Community guide](Community.md) · [Reporting guide](Reports.md) · [Return to the README](../README.md#start-here)

## Find files in the database

Open **Game setup → Database** to locate files for an installed edition. Choose **Show** for a file or **Open** for a folder.

In a small window, the edition buttons and section links each scroll horizontally. Use the scrollbars or press **Tab** and **Shift+Tab** to move between controls. The highlighted section follows the focused folder or file.

## Progress and trophies

### Offline practice and local records

**Practice requires game update 1.02.** In **Cheats**, enable at least one combat modifier and select **Play**. Practice uses a temporary save and separate trophy records. Turn off every combat modifier before returning to normal play. Skipping cutscenes alone leaves normal play active.

Direct edits to your level, mission access, stars, scores, times or trophies persist in the selected profile. Export your profile before editing records. A local trophy reflects the current profile and does not establish that a playthrough was unmodified.

### Local trophies

A trophy card showing **3 / 5** needs two more steps. Check the lock to see whether it has been earned. Platinum tracks the other 33 trophies. The arrow under a locked trophy opens its guide.

The launcher reads the trophy catalog for the edition shown in **Game setup**. Progress belongs to the active profile. If the list looks wrong, [confirm the edition and language](Installation.md#5-verify-and-play) and check the profile before reporting a missing trophy.

[<picture><img src="marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

The 34 <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita trophies include 18 bronze, 11 silver, four gold and one platinum. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified keeps a separate record for every local player. Open **Trophies**, filter by grade or earned status, then select an entry for its requirements. A notification appears in the launcher language. Where a timestamp is available, the launcher displays it in your <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows time zone.

To check progress after a transfer, switch to the imported profile and clear both filters. A missing date stays blank. Manually edited records can affect the list. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified does not submit these records to <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Launcher reference

<details open><summary><strong>🏆 Reading trophy progress and comparing sessions</strong></summary>

#### Trophy progress and guides

<p>The Trophies tab lists 34 awards. Open the counter to select a grade. Locked and Unlocked filter the list without deleting records.</p>

<p>The card tracks the objective. For example, 3 / 5 means two steps remain. Check the lock for award status. Platinum counts the other 33 trophies.</p>

<p>The arrow below the cup opens a guide for a locked trophy. It disappears after unlocking. Select Guides to open the full list on <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Missing an award?</strong> Scroll over the cards. Hover over the grade counter and select the first row to show all grades. Click the active status filter again to clear it. Changing a filter returns the list to the top.</p>

#### When results differ

<p>Missing bindings or trophies? Check your nickname, game region and active layout. Back up your profile before importing or resetting it. A reset can change data you need to diagnose the problem.</p>

<p>If the game stutters, replay the same scene after preparing shaders. Note the resolution, FPS cap and when the stutter occurs. Check whether it happens only the first time or on every pass. If safe, check whether the problem happens again after restarting. In your <a href="Reports.md#what-to-include">bug report</a>, include the launcher version, title ID, game version, steps, expected result and what happened. Leave out saves, profile archives and game files.</p>
</details>

<details open><summary><strong>💾 Exports, resets and statistics</strong></summary>

#### Profiles, archives and reset

<p><strong>Active profile.</strong> Choose from 27 avatars. Check the player name and portrait in the launcher and overlay. Exit the game before switching profiles. Controls, picture, audio, HUD layouts, results and saves belong to the selected profile. Profiles on the same PC can use shared prepared game files. The starter settings apply only when the first profile is created. The launcher keeps your changes when you restart it. Additional and imported profiles keep their own settings.</p>

<p>Open the profile settings with the gear icon. Select Edit to change your nickname or portrait, then save. You can also check play time and statistics here.</p>

<p><strong><a href="#resume-profile-setup">Resume setup.</a></strong> When adding another profile, select Next to save the name. If setup is interrupted after that, the launcher resumes at the last saved step. Select Cancel, then choose Continue to resume setup or Stop to discard the unfinished profile. After importing a profile, check the player list before opening the same archive again.</p>

<p><strong>Export and import.</strong> Export creates a profile ZIP. Choose a new filename. Existing archives are left untouched. It may contain personal preferences, name and progress. Keep it as a private backup. Verify an archive’s source before import and check that your saves and presets are still available afterward.</p>

<p>Under Transfer, importing a ZIP creates a separate profile and makes it active. If the name is taken, the launcher adds a number. Existing profiles keep their settings.</p>

<p><strong>Reset and deletion.</strong> Resetting progress affects game results and trophies. Reset individual settings from their own menus. Deletion affects the entire selected profile. If you have only one profile, you’ll need to create another before you can delete it.</p>

#### Inside a profile archive

<p><strong>File selection.</strong> Export collects the portable files defined by the profile format. They can include saves, local trophies, settings, HUD presets and statistics. The profile archive does not transfer the game library or system software installer.</p>

<p>The ZIP also carries your avatar selection, button bindings, saved graphics presets and play time when available. After importing, check which display, audio device and controller are selected.</p>

<p><strong>Import checks.</strong> The ZIP contains a manifest with format version, title ID, profile name, sizes and <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> hashes. Import checks the structure, required entries and consistency with the manifest. Duplicate and unexpected entries are rejected.</p>

<p><strong>Archive privacy.</strong> Hashes can detect differences from the manifest. They do not authenticate the creator or hide contents. The exported ZIP is unencrypted. Check access to the destination and its backups before transferring a profile.</p>

#### What resetting progress does

<p><strong>Affected data.</strong> A reset affects saves, trophy records, local cheat snapshots, play time, and combat counters for the active profile. Confirm the selected player first.</p>

<p><strong>Retained data.</strong> Resetting progress leaves your launcher settings and HUD layouts intact. Use the individual settings panels to restore graphics, sound or controls.</p>

<p><strong>Remaining data.</strong> Reset can move previous records into an internal profile backup directory. It is not a secure disk erasure function. Separately exported archives also remain at their chosen destinations.</p>

#### Play time and statistics

<p><strong>Launch history.</strong> The launcher shows total play time and the first and most recent recorded launches. Time played on another device or before tracking began may be missing.</p>

<p><strong>Combined totals.</strong> Combat statistics combine recorded events across modes, including eliminations, headshots, equipment events and movement. A breakdown and a total can refer to the same events. Do not add them together.</p>

<p><strong>Limits.</strong> Some counters update only when the corresponding event occurs in the game. Older saves may lack counters needed to reconstruct a complete history. Resets and edited results can affect comparisons.</p>
</details>

<details open><summary><strong>📅 Trophy dates and external guides</strong></summary>

#### Trophy collection and status

<p>The notification shows your current overlay shortcut on the right. Use it to open the panel, then select <strong>Trophies</strong> to review the award.</p>

<p><strong>Collection.</strong> Open Trophies for the active profile. Filter by status and grade. If an entry seems missing, check the filters and profile first.</p>

<p><strong>Local records.</strong> Unlock status and timestamps reflect the current profile. Cheat actions can change the list. A local trophy cannot establish unmodified completion and is not synchronized to an official account.</p>

<p>Expand Trophies in your profile and select All trophies under the grades. The orange number on the right is the goal. The left number turns orange when you reach it.</p>

#### Reading trophy dates and play time

<p><strong>When you earned a trophy.</strong> Dates and times use your <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows time zone and the language you selected in the launcher. If you change time zones, a trophy earned near midnight may show a different date.</p>

<p><strong>Missing dates.</strong> An invalid or missing timestamp leaves the date blank. The launcher does not substitute today’s date, the profile import date or a guide’s publication date. A trophy can have an earned status without an exact date.</p>

<p><strong>Duration.</strong> The counter shows seconds below one minute, then minutes and seconds. Once you reach an hour, it shows hours and whole minutes. A dash means no valid value is available. The interval between first and last launch includes breaks and does not measure playing time.</p>

<p><strong>Using a guide.</strong> Match the trophy name and requirement to the launcher entry. For a console guide, identify the action and look up its current binding in Controls. A broken link does not change the local trophy status.</p>

#### Trophy links and third-party guides

<p><strong>Trophy guides.</strong> In the launcher, Russian links open <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. The other seven languages open the English guide on <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. If the guide opens at the top, search for the English trophy name. The in-game overlay links to <picture><img src="marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege in all languages.</p>

<p><strong>Placement terms.</strong> These links are provided for reference. The <a href="https://github.com/VasyanVC"><picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified author</a> has no promotional arrangements with the sites, receives no referral fees and does not represent their operators.</p>

<p><strong>What the link includes.</strong> The launcher opens the address in the system browser only when you select the link. A link can identify a particular achievement. It does not embed your nickname, unlock status, timestamp, saves or player statistics. Local trophy viewing requires no visit to a guide site.</p>

<p><strong>External site policies.</strong> After navigation, the browser connects to the selected site. Its operator sets terms of use, request processing and cookie policies. Guide authors and other rightsholders retain rights to their materials. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified does not control publications, advertising, availability or the accuracy of advice.</p>
</details>

<details open><summary><strong>🎯 Practice, progress and planned mods</strong></summary>

#### Cheats, training and progress changes

<p><strong>Gameplay.</strong> On 1.02, enable a combat modifier in Cheats and select Play to start practice with a temporary save and separate trophies. Progress from that session does not transfer to your main save. Skipping cutscenes alone does not start a practice session.</p>

<p><strong>Results.</strong> Level, mission access, stars, scores, times and trophies are saved in the selected profile. Check the active profile before confirming. Use a separate one for experiments.</p>

<p><strong>Resetting a result.</strong> When previous values were saved before activation, reset uses those values. Without a snapshot, the selected result may return to its default. Restoring a snapshot may replace a more recent result. Export a backup first.</p>

<p><strong>Training.</strong> With Always offer training enabled, you’ll see the invitation each time you open the relevant menu. Turning it off restores normal behavior. Repeating training does not require wiping your profile.</p>

#### How local modifiers are applied

<p><strong>No recoil or spread.</strong> In offline practice, use the overlay to toggle recoil and spread for hip fire and aiming down sights.</p>

<p><strong>Operations.</strong> <strong>Invulnerable allies</strong> is intended to protect allies from ordinary damage. Its effect in combat still needs verification. Scripted events can remove characters. <strong>Skip videos</strong> applies to the ten Operations videos. In-game sequences and mission results remain visible.</p>

<p><strong>Toggles.</strong> The launcher records gameplay modifier values in profile settings. At launch the runtime uses those settings to change game behavior. The effect can depend on the mode and whether the scene uses the relevant mechanic.</p>

<p><strong>Returning to normal play.</strong> Exit practice and turn off all combat modifiers, including <strong>Invulnerable allies</strong>, before selecting <strong>Play</strong> again. Direct edits to profile records persist. Review results and restore individual records or use an earlier export as needed. Profile operations are not intended to modify official online service records.</p>

#### Modifications and optimization

<p><strong>Available today.</strong> Graphics settings, the HUD editor and built-in gameplay modifiers work independently of the planned Modifications menu. Select a profile and use the relevant settings panel. This menu cannot install third-party add-ons yet.</p>

<p><strong>What settings change.</strong> Profile settings control how the runtime processes frames and positions the HUD. Shader preparation creates a local cache. Changing gamma, HUD scale or anti-aliasing does not require the launcher to overwrite the game files you supplied.</p>

<p><strong>Plans for author-created mods.</strong> I intend to offer my mods free of charge, with no contribution required. I plan to store add-ons separately and apply changes at launch while preserving the original files supplied by the user. Package formats, activation steps and compatible versions will be documented before release.</p>

<p>Ideas for mods include new campaign modes and improved cutscenes. The final selection is still open. We plan to develop mods alongside the <picture><img src="linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux and <picture><img src="android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ports. <a href="ROADMAP.md#platform-sequence">Development phases</a></p>

<p><strong>Campaign.</strong> One idea is to replay a mission against the clock or with a limited selection of weapons. Before choosing a mode, we’ll need to check mission objectives, checkpoints and how results are saved to each profile.</p>

<p><strong>Cutscenes.</strong> For higher-quality videos, we’ll need to keep dialogue and subtitles in sync, preserve scene skipping and let players switch back to the original videos. Both ideas are still under consideration.</p>

<p><strong>Compatibility and progress.</strong> Performance gains vary by scene, hardware and driver. Back up your profile before experimenting. Turning off a setting does not undo recorded results, save changes or awarded trophies.</p>

<p>Participation in development and testing is voluntary. I plan no sales, paid activation, subscriptions or donor privileges for my add-ons. Releasing a third-party add-on in the project’s name requires separate approval from the author.</p>
</details>

---

<sub>[↑ Back to 🎛️ Player settings](README.md#player-settings) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
