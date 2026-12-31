# Support

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="i18n/ru/SUPPORT.md"><img src="docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="SUPPORT.md"><img src="docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/de/SUPPORT.md"><img src="docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/fr/SUPPORT.md"><img src="docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/es/SUPPORT.md"><img src="docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/it/SUPPORT.md"><img src="docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/pl/SUPPORT.md"><img src="docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/ja/SUPPORT.md"><img src="docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#start-here"><picture><img src="docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;All guides</a> › <a href="docs/README.md#troubleshooting">🛟 Troubleshooting</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](src/BUILD.txt) · [GPL-3.0-only](LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Files and build steps</summary>

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

📄 [recomplauncher.json](src/recomplauncher.json) · [src/NOTICE.txt](src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🚀 **<a href="docs/guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a>** — <a href="docs/guide/en.md#troubleshooting-and-reporting-bugs">Troubleshooting and reporting bugs</a>
- 📦 **<a href="docs/guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="docs/guide/en.md#main-menu-and-launch-sequence">Main menu and launch sequence</a> · <a href="docs/guide/en.md#import-limits-and-temporary-files">Import limits and temporary files</a> · <a href="docs/guide/en.md#shaders-cache-and-launch-readiness">Shaders, cache and launch readiness</a>
- 🎛️ **<a href="docs/guide/en.md#05-in-game-overlay-and-settings">05 In-game overlay and settings</a>** — <a href="docs/guide/en.md#overlay-shortcut-and-input-device">Overlay shortcut and input device</a>

</details>

[Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Search existing reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Follow my reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [What to include](docs/Reports.md#what-to-include)

[Known limits and test gaps](docs/Feedback.md#known-limits-and-test-gaps) · [Recent improvements](docs/Feedback.md#recent-improvements-to-verify) · [Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Verify a reported fix](docs/Reports.md#check-a-reported-fix) · [Frequently asked questions](#faq) · [Community discussions](docs/Community.md) · [Choose an issue form](#choose-an-issue-form) · [Security](SECURITY.md)

## Troubleshoot by symptom

**Portable build 0.0.1** · The portable build includes <a href="https://dotnet.microsoft.com/"><picture><img src="docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> and <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. If the window is blank, check that the <code>App</code> folder is present and extract the archive again to a new folder. The game requires a <a href="https://www.vulkan.org/"><picture><img src="docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> driver from your GPU or PC manufacturer.

📦 [Installation steps](docs/Installation.md) · 👤 [Transfer a profile](docs/Profiles.md) · [Requirements](docs/Installation.md#requirements) · [System software](docs/Installation.md#4-set-up-system-software) · [Search in the launcher](docs/PLAYER.md#searching-the-launcher-guide)

| What went wrong? | Start here |
| --- | --- |
| I can’t select Play | [Check the lock](#why-is-play-locked) · [Import or firmware failed](#setup-reports) |
| The launcher is blank or the game won’t open | [Check the first window](#startup-and-black-screens) |
| The picture looks wrong | [Blur, bright outlines or clipping](#visual-checks) · [Uneven motion](docs/PLAYER.md#graphics-and-performance) |
| A button behaves unexpectedly | [Double inputs or changing prompts](#double-inputs-and-changing-prompts) · [Controller detection](#input-checks) |
| Sound is missing or out of sync | [Dialogue, movies and dropouts](#sound-and-movies) · [Audio delay correction](docs/PLAYER.md#audio-delay-correction) |
| Progress seems to be missing | [Check your profile before saving again](docs/Profiles.md#missing-progress) |

| Device settings | What Auto does |
| --- | --- |
| 🖥️ [Display](docs/PLAYER.md#display-frame-rate-and-field-of-view) | Follows the primary display in <picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| 🔊 [Audio](docs/PLAYER.md#audio-samples-and-synchronization) | Uses the default audio output in <picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| 🎮 [Input](docs/PLAYER.md#controls) | Switches between keyboard and mouse controls and the gamepad as you use them. |

To keep using a particular display or audio output, select it by name.

## Find an answer

| Question | Guide |
| --- | --- |
| Is there a download? | [Availability and FAQ](#faq) |
| Which edition do I need? | [Find your language, title ID and version](docs/Editions.md#find-a-game-language) |
| Why do the launcher and game use different languages? | [Check both language settings](docs/Editions.md#which-language-setting-should-i-change) |
| Why does the launcher compile shaders? | [Game code and graphics preparation](docs/TECHNOLOGY.md#what-gets-compiled-on-my-pc) |
| How do I import a copy? | [Installation and system software](docs/Installation.md) |
| Setup stopped while I was creating a player | [Resume or cancel profile setup](docs/Profiles.md#resume-profile-setup) |
| My nickname is missing or a rename failed | [Check the saved name and profile tools](docs/Profiles.md#resume-profile-setup) · [Report a profile issue](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| Do I need a new build, game patch or firmware? | [Identify the update and protect your saves](docs/Installation.md#updates) |
| Why is the supporter list empty or out of date? | [Check the board and its connection](#supporter-board) |
| Can I keep the setup steps offline? | [Get the checklist and a blank report](docs/Setup.md#build-a-single-checklist) |
| How do I move to another PC? | [Transfer a player](docs/Profiles.md#move-to-another-pc) · [Check the ZIP](docs/Profiles.md#check-the-zip-before-import) · [Verify progress](docs/Profiles.md#verify-the-transfer) |
| Will a reset remove my HUD layout? | [Compare reset options](docs/Profiles.md#before-you-reset) |
| Where are my saves and trophies? | [Profiles and backups](docs/Profiles.md) |
| How do I change the overlay binding? | [In-game overlay](docs/PLAYER.md#in-game-overlay) |
| What do the performance numbers mean? | [Benchmark methodology](docs/Performance.md) |
| Where is a setting? | [Filter the settings index](docs/Settings.csv) |
| Which features are planned? | [Development roadmap](docs/ROADMAP.md) |

## Choose an issue form

Start by searching **Issues** for the symptom. Add the title ID and game version if you know them. Select **New issue** and choose the matching form. If you cannot access Issues, keep a local draft. Do not include personal information.

| What happened? | Form | What helps most |
| --- | --- | --- |
| A save, trophy or profile is missing | [Saves and profiles](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [Check before writing new data](docs/Profiles.md#missing-progress) |
| A crash, freeze or other fault | [Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [First symptoms and safe reporting](docs/Reports.md) |
| A guide is wrong or a link is broken | [Documentation feedback](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | Page, heading and proposed correction |
| Import, checks or launch cannot finish | [Game setup and first launch](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | [First unsuccessful step](#setup-reports) and source format |
| Wrong language, translation or missing characters | [Language or text issue](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [Check language and edition](docs/Feedback.md#report-a-language-problem) |
| Sound drops out or a movie falls out of sync | [Audio and movie playback](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [Identify the scene and output](#sound-and-movies) |
| A device, binding or prompt behaves incorrectly | [Controls and device report](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | [Check input stages](#input-checks) and describe the first difference |
| A scene, icon or menu looks wrong | [Graphics or HUD defect](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | [Visual checks](#visual-checks) and exact scene |
| You measured two configurations | [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [Same scene and sampling conditions](docs/Comparison.md) |
| A feature stopped working after an update | [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [Last working and first failing builds](docs/Comparison.md#when-a-build-regresses) |
| You are sharing a structured test result | [Build test report](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Steps and expected behavior |
| A task is missing or difficult | [Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Player need and a testable outcome](#feature-requests) |

If a graphics defect is also a regression, file one regression report and include the visual checks. **Anyone with repository access can read issues, comments and attachments.** Describe the problem without sharing files from that build. For sensitive reports, follow the [security policy](SECURITY.md).

## Setup reports

Use your own legally purchased game and [official, unmodified <picture><img src="docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software](docs/Installation.md#4-set-up-system-software). The target is 3.74 or later. This build accepts 3.74 only. If a PUP fails verification, report the version and whether the file size and <picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 matched. Keep the file private.

Start with the [checklist for your edition](docs/Setup.md). Report the first step that failed, even if the final symptom is an unavailable Play button.

### Why is Play locked?

The lock clears when the launcher recognizes both the game and system software and finishes shader preparation. Check the two rows beneath **Play** in order.

| What you see | Next step | If it still fails |
| --- | --- | --- |
| Game setup is incomplete | Check the [base game and optional patch](docs/Installation.md#3-import-the-game) and [system software](docs/Installation.md#4-set-up-system-software) separately. After adding files or choosing a language, select **Check and apply**. If you haven’t changed anything, use **Check**. | Name the failed indicator. For imports, include the format, title IDs and free space on the temporary and library drives. |
| The launcher cannot confirm the result | Wait for the status to refresh. Check the [active profile and saved selection](docs/Profiles.md#resume-profile-setup) before repeating the action. | If the same step blocks you again, report the last action and the message you saw. |
| The system software folder exists but setup still asks for a PUP | [Reinstall from <picture><img src="docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony or select the original 3.74 PUP](docs/Installation.md#4-set-up-system-software). The launcher checks three required files inside the installation. | For a first installation, download <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> system software 3.74 from <picture><img src="docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony or select an original PUP file. In 0.0.2, use "3.74 folder" only to reuse system software from a previous installation. |
| Setup is complete and shader preparation is available | Start shader preparation. A [driver or edition change](docs/Installation.md#updates) can require another pass. | Note the GPU, driver and last visible progress. |
| Shader preparation is running and its button is disabled | Let the current pass finish. The button stays disabled while work is in progress. | If progress stops, include how long the display stayed unchanged and whether the launcher responded. |
| <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows reports error 183 during preparation | Check whether a recently moved library or an external drive is available. Preserve existing files and folder links. A missing target for an optional capture folder should no longer block **Play**. | [Report the setup problem](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) under **Shader preparation**. Include the error code and the last step that worked. Redact personal paths. |
| Both rows are complete but the lock remains | Check the active edition and version before changing any settings. | Report both row states and any message near **Play**. |
| Play is unlocked but the game never appears | Note whether a window opens and whether you hear sound. | [Find the matching startup symptom](#startup-and-black-screens). |

Use **Issues → New issue → Game setup and first launch** if Issues is available. If import stopped before detection, choose **Unknown**. Do not send files, full paths, accounts or logs. For an error in the checklist itself, choose **Documentation feedback**.

### Startup and black screens

**Which window did you see last?** A black screen alone does not mean the game crashed. Use the closest match below. If an earlier build worked under the same conditions, [report a regression](docs/Reports.md#did-it-work-before) instead of opening two issues.

| What you observed | What to check or include | Where to report it |
| --- | --- | --- |
| 🪟 The launcher opens but its menus never appear | Extract the entire ZIP into a new folder. Check that App is next to <code>Reclassified.exe</code>. [<picture><img src="docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2](docs/Installation.md#requirements) is included. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Launcher window or menus** |
| 📂 <picture><img src="docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ reports missing files, or profiles stop loading after a move | Start from the original, complete installation. The preview folder alone cannot load a player. Keep your profiles and backups intact. Mention which folder you moved, without sharing a personal path. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Launcher window or menus** |
| ▶️ Play was available, but no game window appeared | Note the last message under **Play** and whether the launcher stayed open or returned. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Play or first window** |
| 🔊 The game window stays black, but sound or menu feedback continues | Note what you could hear, whether you ever saw a picture, and the GPU and display mode in use. | [Graphics](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → **Black screen with sound or input feedback** |
| ⏳ The first window stays blank with no clear sign of progress | Say roughly how long you waited. If audio was muted, say so. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Play or first window** |
| 🚪 The game window closed unexpectedly | Identify the last screen you saw and whether the launcher returned. Include any short, redacted error message. | [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) → **Crash or unexpected exit** |

<sub>[Search previous black screen reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Check a problem during a movie](#sound-and-movies) · [Save a report offline](docs/Community.md#report-template)</sub>

*Example* · “I selected Play. The game window stayed black for about 30 seconds. I could hear menu music and a sound when I moved the selection. The window stayed open.”

One observation is enough. Do not navigate menus blindly, reset your profile, or delete saves to reproduce the problem.

## Input checks

Use a separate test profile if you need to change a working setup. Record the build and, if known, the title ID and game version. Choose **Not applicable** if you did not select a game or **Unknown** if detection failed. If the form has a single option for both, select it and explain where you stopped.

| Stage | What to check | What to include |
| --- | --- | --- |
| Detection | Does the launcher see the device before play? | Model, connection and any input mapping layer. Omit device IDs. |
| Assignment | Does the saved action match your input? | Active mode, assigned action and whether it survives a restart. |
| Prompt | Does the action work while the wrong symbol appears? | Selected symbol layout, language and last active device. |
| Overlay | Does the hint match the assigned shortcut? | Check the active profile and use a key or controller button. Mouse buttons and stick axes cannot toggle the overlay. |
| Feedback | Does an action work without its expected physical response? | Describe vibration or motion separately. Detection alone does not confirm either one. |

For a wrong symbol with a working action, use **Controls and device report**. For a correctly selected icon that is clipped or drawn in the wrong place, use **Graphics or HUD defect**. If an earlier build worked, use one **Regression after an update** report and include the input details.

[Control settings](docs/PLAYER.md#controls) · [Verified devices](docs/PLAYER.md#controls-in-version-001) · [Settings index](docs/Settings.csv)

### Double inputs and changing prompts

In a menu with several rows, tap a direction once and release it. Keep the window in focus and leave the mouse still. Watch the selection and the button symbols separately.

| What you see | Next check |
| --- | --- |
| The selection moves twice | Repeat with a single keyboard tap in the same menu. Note which device repeats and whether it happens in the launcher, the game or both. |
| One press triggers two different actions | In [Controls](docs/PLAYER.md#controls), compare the two assignments in the active profile. If you use a remapper, check whether it also sends a keyboard key. |
| The selection moves once, but the symbols switch | In **Auto**, try the keyboard and controller in turn. A change after switching devices is expected. Note whether the symbols switch back while the other device is idle. |
| The action works but the symbol stays wrong | Compare the selected symbol layout with the prompt. Leave the working binding in place. |

[Search input reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [Report an input problem](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>Copy a short comparison into an issue or follow-up</summary>

```text
Build and menu or scene:
Device, connection and mapping software:
One tap on the controller:
One tap on the keyboard:
Symbols before and after:
```

Write “untested” for any comparison you could not make. Omit profile names and device IDs.

</details>

### Controller checks

**One button, three observations.** In a menu you can use safely, note the physical button, the action assigned in [Controls](docs/PLAYER.md#controls), and what actually happened. If the action is correct but the icon is wrong, note the selected symbol layout. If a single press moves twice, check [double inputs](#double-inputs-and-changing-prompts) first.

**Search previous reports** · [<picture><img src="docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibration](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

These searches include closed issues. A mention of a device in a report says nothing about official support.

<details><summary>My controller is detected but one feature fails</summary>

Start with a button you already use. Check whether it responds in the launcher and during play. If only a prompt looks wrong, record the active symbol layout before changing it.

| Symptom | One useful comparison |
| --- | --- |
| The selection moves twice after one press | If you use a remapper and can safely pause it, compare the same menu action with only one input path active. Restore the original setup afterward. |
| No vibration | With the launcher in focus, try [Test vibration](docs/PLAYER.md#controller-sticks-motion-and-vibration) once at a low strength above zero. Was the button missing, disabled or available? Report the connection type, then describe one in-game event separately. Stop if the effect is uncomfortable. |
| Motion is missing | Report motion separately from ordinary buttons. A controller can expose buttons through a mapping layer without exposing its sensors. |
| Only one connection works | If you already use both USB and <picture><img src="docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth, compare the same action on the same build and profile. Leave untested connections blank in your notes. |

**Example** · “<picture><img src="docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense over USB. The same button works in the launcher and in the game. With the window in focus, the action works, but I feel no vibration. I haven’t tested <picture><img src="docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth.”

</details>

[Report an input problem](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Share a successful test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Sound and movies

Keep playback at a comfortable level. Describe the first change you noticed. No recording is needed.

<details><summary>🎧 Sound disappeared after switching devices</summary>

Check which output <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows selected. Note whether other applications still play through it and whether the change happened before or after **Play**. If the launcher preview and the game use different outputs, describe each separately.

**After connecting or unplugging headphones**, open **Audio** in the overlay. Refresh the list with the circular arrows. **Auto** follows the default output during play. Select a device by name to keep using it. In **Volume Mixer**, check the game’s output, volume and mute state for that device. [More about output and timing](docs/PLAYER.md#audio-samples-and-synchronization)

*Example* · “I switched from speakers to a <picture><img src="docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth headset during a movie. Other apps used the headset. The movie went silent, but the next menu had sound.”

[Report an audio issue](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Check audio settings](docs/PLAYER.md#sound-and-timing)

</details>

| Observation | Check before reporting |
| --- | --- |
| Dialogue is silent but music plays | Check master and dialogue levels separately. Identify the selected game language and title ID. |
| A menu sample differs from a mission | The voice sample is Russian in the Russian interface and English otherwise. In-game dialogue depends on the edition and selected game language. For incorrect text, use [language feedback](docs/Feedback.md#report-a-language-problem). |
| Home screen music is silent | Check the record, speaker and volume in the [menu player](docs/PLAYER.md#menu-music). If the player is hidden, close the profile menu and enlarge the window. If a dash replaces the volume percentage, select the record to retry. |
| Only a movie sounds different | A movie may use a premixed soundtrack. Note whether gameplay audio is normal before and after the movie. |
| Sound is consistently early or late | Try [Audio delay correction](docs/PLAYER.md#audio-delay-correction). If this started after switching outputs, record the output type and the original value in ms. |
| A movie starts in sync and drifts | Compare the start and end of the same movie. Note when the gap first becomes obvious and whether it persists when gameplay resumes. |
| Sound crackles or cuts out | Keep the delay unchanged. Note whether speech, music and effects break up together. Check whether the picture also stutters at that moment using the [frame pacing view](docs/PLAYER.md#graphics-and-performance). |

[Find open playback reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [Audio settings](docs/PLAYER.md#sound-and-timing) · [File a playback report](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

If an earlier build worked, use the [regression form](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) once and include the audio details there.

## Visual checks

Revisit the same view in a test profile. Keep the camera still and change one setting at a time. Record the original value so you can restore it.

| What you see | One comparison to make |
| --- | --- |
| The scene looks soft but the overlay is sharp | Keep the window size fixed. Compare two adjacent **Render resolution** settings on a distant edge. Note whether detail changes and check [frame times](docs/PLAYER.md#graphics-and-performance). |
| Bright outlines surround objects | With <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off, set <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**CAS sharpening** to zero and compare the same edge. Keep anti-aliasing unchanged. |
| <picture><img src="docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA or sharpening is locked | Turn [<picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr) off to adjust those controls. |
| Moving objects leave trails | Compare the same camera movement in **Quality**, **Native AA** and with <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off. Keep the output size and frame cap fixed. |
| The launcher asks for an <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR version | Choose **3.1.6** or **2.3.4** in **Graphics** even if <picture><img src="docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR is off. Save and check shader readiness. |
| One HUD label runs off the screen | In the [HUD editor](docs/PLAYER.md#hud-editor), select the matching mode and scene. Compare the preview with the same event in play. Note the clipped edge, language and symbol layout. |
| Only the overlay is cut off | Double-click the [right edge of the overlay](docs/PLAYER.md#in-game-overlay) to restore its width to 100%. The performance monitor has its own size setting. |
| The whole picture is cropped | Keep render resolution fixed and compare windowed and fullscreen views. Record the output resolution and which edges are missing in each view. |

[Report a graphics or HUD issue](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) with the build, game version, GPU, driver and the two values you compared. If a button works but shows the wrong symbol, follow the [input checks](#input-checks).

## Supporter board

Open **Supporter board** on the home screen. In a larger window, the board is already visible. You can play without a <picture><img src="docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty account or a contribution. The Boosty link and QR code at the bottom of the supporter board open the creator’s profile. The separate one-time donation link is in Information.

[<picture><img src="docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monthly subscription ↗](https://boosty.to/vasyanvc) · [₽ One-time donation ↗](https://boosty.to/vasyanvc/donate) · [Choosing how to support the project](docs/Projects.md#choosing-how-to-support-the-project)

🔐 **Who updates the list** · The launcher reads the list only from the address set by the developer. Editing a local copy has no effect on other players’ boards. [<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Official list · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

| What you see | What to do |
| --- | --- |
| Loading supporters… | The launcher is still waiting for the first list. You can continue using it. |
| No names appear on the board | The list may simply be empty. Once names appear, expand the board to search or select a tier. |
| The list is unavailable | Check your connection and return to the home screen. The launcher [retries automatically](docs/TECHNOLOGY.md#local-data-and-network-access). Local play still works. |
| An older list is visible | Close the enlarged QR code, then close the expanded board to see any pending update. Check the [public list](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) if you need to compare it. |
| A nickname seems to be missing | Clear the search and check the right group. <picture><img src="docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC adds entries manually. Making a payment does not automatically update the board. |

<sub>[How the list is organized](docs/Projects.md#supporter-board) · [What the launcher downloads](docs/TECHNOLOGY.md#local-data-and-network-access)</sub>

Keep receipts, payment details and personal contact information out of <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub reports.

## Feature requests

Read the [roadmap](docs/ROADMAP.md) and [current controls](docs/PLAYER.md#controls) first. Explain the task and one way to check success. A useful accessibility request can describe a barrier without disclosing medical information.

**Example request** — A player using a distant display needs larger text in one menu. A useful test is whether the longest label remains visible after applying the new scale and reopening that menu. This example does not imply a planned feature.

## Choose a channel

Use [Discussions](docs/Community.md#choose-a-channel) for questions and ideas. For an error in the guides, identify the page, heading and suggested correction. Only testers with access to the named build should submit a build report.

Write in English. Exclude private information, game files, keys and firmware. Follow the [security policy](SECURITY.md) for sensitive reports.

[Contribution guidelines](CONTRIBUTING.md) · [Return to the README](README.md#start-here)

## FAQ

[Accounts and privacy](#accounts-privacy-and-local-data) · [Updates and file verification](#updates-signatures-and-release-files)

**Can I download it or build from source?**  
**Reclassified 0.0.1 · December 31, 2026 · Windows x64** · [Releases](https://github.com/VasyanVC/Reclassified/releases)

The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code. Wait for the import to finish. If prompted, prepare shaders for your GPU, then select Play.

Allow space for the extracted game, update, system software, shader cache and profiles. Check available space before extraction because the archive and extracted files can coexist during import.

<details><summary>📦 I have a ZIP file. What does it contain?</summary>

| Where it came from | What it contains | What to do with it |
| --- | --- | --- |
| <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> → Assets | 📦 **[Portable build 0.0.1](docs/Installation.md#first-launch)**<br><code>Reclassified-0.0.1-Windows-x64.zip</code> | Extract the entire archive to a writable folder. Open <code>Reclassified.exe</code> next to the <code>App</code> folder. |
| **Code → Download ZIP** | A snapshot of this repository | Open the [guide index](docs/README.md). There is no game installer. |
| **Actions** artifact named `Reclassified-setup-…` | An offline checklist, settings index, report draft, and checksum manifest | [Verify the checklist files](docs/Setup.md#build-a-single-checklist) before editing them. |
| **Profile export** in the launcher | Personal player data | Keep it private. See [how to transfer a profile](docs/Profiles.md#move-to-another-pc). |

If you cannot identify a ZIP, do not import it as a game or a profile.

</details>

**Can I run it on my device?**<br>
The build runs on <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. The [planned ports](docs/Installation.md#platforms) begin with <picture><img src="docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux and <picture><img src="docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android alongside mods, followed by <picture><img src="docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS with Vita Sync and then the original <picture><img src="docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. A <picture><img src="docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U port remains tentative. [See the development sequence](docs/ROADMAP.md#platform-sequence). To compare your PC with the recorded tests, start with [hardware and power mode](docs/Installation.md#compare-your-pc).

**Can I use <picture><img src="docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified with another <picture><img src="docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita game?**<br>
<picture><img src="docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified runs only <picture><img src="docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;*Call of Duty: Black Ops Declassified*. Check the [supported editions](docs/Editions.md) for this game. For other titles, see [<picture><img src="docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ).

**Does it need an account or a constant connection?**  
The launcher uses local profiles. Once setup is complete, you can play offline without a project account. The [supporter board](#supporter-board), configured release checks, system software downloads and external pages use the network.

**Can I switch the menu language without changing voices?**  
Yes. The voice preview uses Russian for the Russian interface and English for the other seven languages. The selected game edition and game language determine the dialogue you hear in play. Applying a game language in **Game setup** also sets the launcher and overlay languages. You can then change the shared launcher and overlay language in the profile menu without changing the game language.

**Why are there six builds for eight combinations?**  
The four 1.00 editions each use a separate executable. At 1.02 the <picture><img src="docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US edition has its own executable. The other three use a shared executable with their respective regional data. The launcher identifies the build it needs from the title ID and game version.

**Does changing the HUD affect my saves?**  
A preset changes the layout. Choosing another scene in the editor does not start a mission or change which missions are unlocked.

**Can two people share the same installation?**  
Yes. Give each player a separate profile. You can export one profile without exporting the game or another player's settings.

**Why did my practice progress disappear?**

[Offline practice](docs/Profiles.md#offline-practice-and-local-records) on 1.02 uses a temporary save and separate trophies. Exit the session, disable all combat modifiers and launch again to return to your main save. Direct edits to profile results persist. If normal progress is missing, [check the active profile and filters](docs/Profiles.md#missing-progress) before importing a backup.

## Accounts, privacy and local data

[Accounts](#internet-access-sign-up-and-subscriptions) · [Data transfers](#data-privacy-and-networking) · [Local access](#where-data-is-processed-and-who-has-access)

### Internet access, sign-up and subscriptions

**Local use.** Once the game and required components are set up, single-player gameplay and viewing local data require no continuous connection. Downloading system software, refreshing the supporter board, checking for releases and visiting external pages use your internet connection. You can continue using prepared files during site outages.

**Accounts.** <picture><img src="docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified requires no registration, email, phone verification, subscription or payment card. The launcher maintains no mailing list and collects no email addresses. Players choose their own local profile names. Avoid contact details if you intend to share screenshots.

### Data, privacy and networking

**On your PC.** The launcher reads selected files and device information. It stores settings, nickname, avatar, progress, trophies, play time and gameplay counters locally. Monitoring uses performance measurements. Diagnostic logs can include file paths, versions and errors.

**Data transfers.** The launcher does not send game statistics, saves or profile archives to the author. Local play requires no upload of the game to a project server. See [Updates, downloads and external sites](#updates-downloads-and-external-sites) for details on external requests.

**Game services.** Multiplayer is currently unavailable. Launch is planned for 2027. [🗺️ Development roadmap](docs/ROADMAP.md#multiplayer)

The current build does not connect to official game servers, sign in to an online account or sync <picture><img src="docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation trophies. Profile trophies and results reflect local play.

Check the overlay header and notifications before sharing a recording. Your nickname, avatar and trophies may be visible. Crop bug reports to the relevant area.

### Where data is processed and who has access

**Metadata.** File checks use local paths, edition IDs, file sizes, modification times and checksums. The game processes input, sensor readings and frame times on the player’s PC.

**Access and retention.** <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows permissions govern file access. A player profile separates application settings and is not a password or encryption mechanism. Network locations and cloud-synced folders can transfer copies through their own services independently of the launcher.

## Updates, signatures and release files

[Network requests](#updates-downloads-and-external-sites) · [Verify a file](#certificates-digital-signatures-and-file-verification) · [Release files](#releases-source-code-and-third-party-launchers)

### Updates, downloads and external sites

**Shell.** [<picture><img src="docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) maps the virtual address `reclassified.local` to the local `LauncherWeb` directory. Reading help, displaying logos and searching the text require no website download. Scanning a QR code lets you open the corresponding <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub or <picture><img src="docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty page on your device.

**Supporter board.** The launcher checks a public list on <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist when you reach the home screen. While this screen is visible, the launcher checks again about once an hour and when the connection returns. If a check fails, it retries after one minute and gradually increases the delay to 15 minutes. It caches the last valid list locally and sends no profile, save or payment data with the request. See [board troubleshooting](#supporter-board).

**Release checks.** When the package specifies a release repository, startup can query [<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;`api.github.com`](https://docs.github.com/en/rest) for the latest release. Versions are compared locally. This request does not include profile files, the game archive or gameplay statistics. Without a configured repository the launcher uses local release information.

Downloading from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requires internet access. You can verify an original PUP or a prepared 3.74 folder offline.

**Third-party services.** External guides and project pages open in the browser at the user’s request. The site can receive the network address and technical request headers. Its policies apply to that traffic. These details are separate from local combat statistics.

Direct launch · The profile menu shows your installed version of <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>. Check <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> for newer versions. Updates are installed manually. When launched through RecompLauncher, the launcher uses recompdata and RecompLauncher manages updates.

### Certificates, digital signatures and file verification

<a href="https://www.microsoft.com/windows/"><picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> may show an unknown publisher. The filename and logo alone cannot establish the file’s origin.

In <a href="https://www.microsoft.com/windows/"><picture><img src="docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>, open <picture><img src="docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell in the folder containing the ZIP and run the command below. Compare the result with the SHA-256 value for that exact file on <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. If they differ, do not run the files.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath './Reclassified-0.0.1-Windows-x64.zip'
```

**SHA-256** · `eb103fd4f99133c4b29de535daef209ed24b2bf9360f41d11829624bc3a0685b`

**Future releases.** If a future release is signed, open the file properties in <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows and inspect the signer and validity on the Digital Signatures tab. If a [<picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) digest is published, compare it with the downloaded file for that exact release. Stop installation if they differ.

**Connection security.** An [<picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS) certificate authenticates the connection to a download site. It does not establish file authorship. If a certificate warning appears, check the <picture><img src="docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows clock and site address. The launcher does not require installing a personal certificate from the author or disabling certificate validation.

### Releases, source code and third-party launchers

In <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, choose <code>Reclassified-0.0.1-Windows-x64.zip</code> under Assets. The Source code archives do not include a ready-to-run launcher. · [Source code](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases)

**Verifying a download.** Compare the downloaded file’s [<picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) digest with a trusted reference independent of the mirror, such as the author’s release notes. For immutable releases that support [<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub release verification](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity), follow the linked procedure. Matching digests establish file identity, not safety or legal status.

**Directories and launchers.** A third-party launcher may open the author’s release page. Redistributing files is subject to their respective licenses. Identify the update and support provider. Disclose additional components, network requests and data practices separately. <picture><img src="docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified’s privacy disclosures cover the application itself.

**Modified versions.** Review [repository licensing](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository) and individual file terms before reusing code. Identify changes, dates and authors. For binaries under [<picture><img src="docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/), comply with section 3 on corresponding source. An upstream archive missing your changes may be insufficient. Do not label a modification as a [<picture><img src="docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) release.
