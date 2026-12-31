# Bugs and improvements

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Feedback.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Feedback.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Feedback.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Feedback.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Feedback.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Feedback.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Feedback.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Feedback.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#troubleshooting">🛟 Troubleshooting</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🚀 **<a href="guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a>** — <a href="guide/en.md#troubleshooting-and-reporting-bugs">Troubleshooting and reporting bugs</a>
- ⚖️ **<a href="guide/en.md#09-rights-and-terms">09 Rights and terms</a>** — <a href="guide/en.md#ways-to-contribute">Ways to contribute</a> · <a href="guide/en.md#modifications-and-optimization">Modifications and optimization</a>

</details>

**Something broke?** [Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Check open bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Find a specialist form](../SUPPORT.md#choose-an-issue-form)

**Something could work better?** [Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Open proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Most discussed proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Known limits and test gaps

[System software compatibility](Installation.md#4-set-up-system-software) · Use an unmodified <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP or download the system software from Sony. The target is 3.74 or later. This build accepts 3.74 only. In 0.0.2, use "3.74 folder" only for system files extracted by a previous installation.

This table covers current limitations, planned features, and gaps in testing. The [test history](../CHANGELOG.md#test-results) distinguishes the December 15 gameplay results from the December 29 launcher checks. Some entries have no corresponding issue. See the [issue tracker](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) for reports.

| Area | What is known | What would help |
| --- | --- | --- |
| 🖥️ Platform availability | <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 0.0.1. [Planned ports](ROADMAP.md#platform-sequence) have no release dates. <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U is tentative. | For platform suggestions, [describe your use case](#suggest-an-improvement). |
| 📊 Frame rate | The integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon missed the 60 FPS target in the [Mission 7 retest](Performance.md#mission-7-repeatability) and the [Mission 1 lighting test](Performance.md#mission-1-lighting-test). | Include your GPU, power source, render scale, and scene in a [comparison](Comparison.md). |
| Game languages | Your edition determines which languages and movies are available. The game language you select also affects dialogue. The launcher language controls its own interface, trophy notifications and the skip prompt. | [Check your title ID](Editions.md). [Report incorrect text](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) if a supported selection displays the wrong language. |
| Overlay shortcut | The toggle accepts a keyboard key or controller button. Mouse buttons and stick axes cannot toggle it. | [Report a binding that fails](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) or [request another input type](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml). |
| Statistics | A missing timestamp or an old save without a recorded counter can leave a blank value. | [Review missing statistics](PLAYER.md#understanding-missing-statistics). If a previously recorded value disappears, preserve the original save. |
| Campaign | The developer completed every mission and tested replays without encountering any issues that blocked progress. All eight combinations passed [launch and return checks](Editions.md#launch-checks). The separate gameplay record covers Operation 1 on PCSB00232 1.02. | [Share a test result](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) with the edition, mission and last checkpoint reached. |
| Multiplayer | Planned for 2027. | See the [roadmap](ROADMAP.md#multiplayer). The current build supports local play. |
| Physical controllers | Vibration worked on the controllers the developer tested. <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense detection was verified. The software input tests do not establish vibration or motion support on a physical device. | [Describe the device](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), connection and action that should produce feedback. |
| Offline practice | Seven of eight tested effects had supporting observations. Ally protection remains unconfirmed. | Record the scene and observed outcome in a [test report](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml). |
| Performance | The published laptop results use 16 GB of RAM. No equivalent 8 GB measurement is recorded. | [Compare two runs](Comparison.md) with the same route, driver, scale and cap. |

### Two observations to watch for

Each symptom appeared once during internal testing. Neither recurred in follow-up checks. You can report either one even if you cannot reproduce it.

| What you notice | What to include |
| --- | --- |
| The focus outline disappears as you press **Tab** in [Game setup → Database](Profiles.md#find-files-in-the-database). | The German test reached the intended edition, but the browser did not indicate keyboard focus. [Report the last visible button](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml), interface language, display scale and whether you had just resized the window or switched apps. |
| The [menu music](PLAYER.md#menu-music) position jumps or stalls while muted. | One timing check fell outside the 160 ms tolerance before any touch input. We could not tell why. [Report the displayed times](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml), whether the window was visible and whether the track had just looped. |

## Recent improvements to verify

Already tracking a specific issue? [Compare your result with the original report](Reports.md#check-a-reported-fix).

| Change | How to check it | If it differs |
| --- | --- | --- |
| Input hints follow a new overlay binding | Assign a different key in the overlay. Reopen the launcher and check the same profile. | [Input report](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| New profiles start at full master volume | With playback muted, inspect the slider on a fresh profile. Switch back and verify the saved value on your original profile. | [Audio report](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| The [menu player](PLAYER.md#menu-music) keeps time while muted | Start the track, mute it for 20 seconds, then check the position before and after unmuting. The track loops, so use a point near the beginning. | [Report a playback problem](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Touch seeking in the [menu player](PLAYER.md#menu-music) | Pause the track. Drag the waveform with one finger and hold it still. Touch another point with a second finger. The preview should stay under the first finger. If the gesture is canceled, the previous position should be restored. | [Report the device, window size and time shown](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Launcher releases browser processes during play | Compare the visible launcher with a running session. Count the game and launcher separately. | [Process scope and measurements](Performance.md#launcher-measurements) |
| Selecting a game archive | Select one supported edition in a folder, ZIP, <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z or <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Check the detected title ID and version before applying anything. Cancel and verify that the installed game has not changed. | [Archive requirements](Installation.md#3-import-the-game) · [Setup report](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Check first-profile settings | Change one setting, save it and restart the launcher. Check that the new value is still selected. | [Profile recovery](Profiles.md#resume-profile-setup) |
| A profile can resume setup after a restart | On a new test profile, complete one step, close the launcher and reopen it. The wizard should return to the last saved step. If a file selection fails, check that the wizard keeps that step open. | [Profile recovery](Profiles.md#resume-profile-setup) |
| Names after a language change | In a test profile, name a color preset `Display`. Switch languages. The menu label should change while the preset name stays the same. Check the [profile list](Profiles.md#resume-profile-setup) and [Database](Profiles.md#find-files-in-the-database) too. | [Interface or profile bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Undo a preset change | Save a preset in a test profile. Change the tint, rename the preset and select **Undo**. The previous name should return with the new tint. Choose **Cancel** when leaving. Reopen **Display** in the same profile and check that the original saved tint has returned. | [Color presets](PLAYER.md#color-presets) · [Report a problem](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Language changes on return to the home screen | Leave **Graphics** and immediately switch languages in the profile menu. The menu and the same profile should use that language after a restart. | [Report a language issue](#report-a-language-problem) |
| Finding a license in a small window | In **Information**, search for `zlib`, then `vgmstream`. Check that the selected heading stays below the search bar. Clear the query and check that previously open topics are still open. | [Guide search and shortcuts](PLAYER.md#searching-the-launcher-guide) |
| Returning to the audio delay field | In a test profile, type a new audio delay in **Sound**. While the cursor is still in the field, try to close the launcher. Press **Esc** at the save prompt. You should be able to edit the same value without clicking the field again. Close the launcher and choose **Cancel** at the next prompt. Restart and check the original delay and volume. | [Save, cancel and reset](PLAYER.md#save-cancel-and-reset) |
| Going back during setup | While creating a profile, press **Esc** as **Game setup** opens. If you land back on **Interface (HUD)**, select **Next** again. Once **Game setup** is open, check that **Back** and **Next** are visible and **Back** returns you to the HUD. | [Resume setup](Profiles.md#resume-profile-setup) |
| A confirmed game language stays with the profile | In **Game setup**, select the highlighted language and apply it. Restart the launcher with a second edition available. The [saved edition](Installation.md#5-verify-and-play) should remain selected. | [Setup report](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| A HUD preset survives a restart | In a test profile, save a named layout, mark a favorite and move the floating panel. Reopen the launcher and check all three in the same profile. | [Check a saved layout](PLAYER.md#hud-editor-favorites-and-presets) |
| File checks and shader preparation are separate | With the game and system software ready and shaders still pending, check the message in Game setup. It should point to shader compilation. **Play** unlocks when preparation finishes. | [Check readiness](Installation.md#5-verify-and-play) |
| Database navigation stays visible in a short window | In **Game setup → Database**, press **Tab** to focus the last section link. Narrow the window, then move through the folders. The selected link should stay in view and the heading should never cover the focused row. | [Database navigation](Profiles.md#find-files-in-the-database) |
| The controller opens the selected menu item | On the home screen, focus **Settings** with its submenu closed and hover over the profile without clicking. Press **Down** to select **Trophies**. Confirm with the controller, then go back. **Trophies** should still be selected. | [Home menu and controls](PLAYER.md) |
| The supporter board recovers after an outage | With the board open, reconnect. If the last valid list was empty, the first available names should appear without reopening the board. A cached list can stay visible during an outage. | [Board troubleshooting](../SUPPORT.md#supporter-board) |
| Device changes reach the Sound page | Connect a headset while another page is open. Return to **Sound** and check the output list. | [Report an audio issue](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| A controller reconnects during a test | In **Controls**, try **Test vibration** once. If the connection changes, check whether the test is available for the current device. Record the test result separately from any feedback in the game. | [Controller checks](../SUPPORT.md#controller-checks) |
| Native picker titles follow the launcher language | Select a different interface language, open a game or profile picker and cancel. Check the title, separately from the standard <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows buttons. | [Report a translation](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

A change visible in a development build may not exist in the build you have. If a previously working behavior fails, [report a regression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). Include both identifiers if known.

## Suggest an improvement

1. Check the [settings index](Settings.csv), [roadmap](ROADMAP.md) and [previous proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement). A setting may already exist under another name.
2. If a matching proposal exists, add a reaction or explain a use case that the thread has not covered. Subscribe for updates. Comment count measures discussion, not priority.
3. Otherwise, [open one feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml). Describe the task, where it becomes difficult and one way to verify a solution. No medical history or personal data is needed.

<details><summary>♿ Suggest an accessibility improvement</summary>

Describe the task in terms of what the player needs to see, hear, or do. You can leave out personal or medical details.

| Instead of… | Give a testable example |
| --- | --- |
| “Add larger text.” | “Let me enlarge dialogue subtitles without scaling the minimap.” |
| “Improve button prompts.” | “Show the assigned button next to the hold indicator, even when I switch controllers.” |

A public example from another project is optional. Link directly to the relevant section, explain which behavior helps, and say what should stay unchanged. No screenshots or copied assets are needed.

Select **Accessibility** in the **Area** field. The form records this choice in the issue body. A maintainer can also add the accessibility label.

[Search requests by area](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Browse labeled issues](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Propose a change](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

**Example proposal · Preview longer HUD labels before saving**

- **Task** — Arrange a HUD layout that works across two interface languages.
- **Barrier** — A short label fits. Checking the longer version requires switching languages and revisiting the same layout.
- **Success check** — The player can preview the longer label and cancel without changing the saved layout or active language.

This example illustrates a request. It is not a roadmap commitment.

## Report a language problem

🌐 **Check both selections first.** [Compare launcher and game languages](Editions.md#which-language-setting-should-i-change) · [Find previous language reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Use [Language or text issue](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) for incorrect wording, an unexpected fallback or missing characters. Write the report in English. A short description of the affected action is enough. Never paste dialogue, upload language files or attach a profile.

- **Correct wording but cropped text** — Use the [graphics form](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) with resolution, UI scale and the affected screen.
- **Language absent from your game edition** — Review the [language table](Editions.md#find-a-game-language) before filing a defect.
- **New language request** — Use [Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) and specify launcher, overlay or game content.

[Track my reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Bug reporting guide](Reports.md) · [Security policy](../SECURITY.md)

---

<sub>[↑ Back to 🛟 Troubleshooting](README.md#troubleshooting) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
