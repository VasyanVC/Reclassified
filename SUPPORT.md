# Support

<sub>[Reclassified](README.md#start-here) › [All guides](docs/README.md) › [🛟 Troubleshooting](docs/README.md#troubleshooting)</sub>

[Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Search existing reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Follow my reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [What to include](docs/Reports.md#what-to-include)

[Known limits and test gaps](docs/Feedback.md#known-limits-and-test-gaps) · [Recent improvements](docs/Feedback.md#recent-improvements-to-verify) · [Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Verify a reported fix](docs/Reports.md#check-a-reported-fix) · [Frequently asked questions](#faq) · [Community discussions](docs/Community.md) · [Choose an issue form](#choose-an-issue-form) · [Security](SECURITY.md)

## Troubleshoot by symptom

| What went wrong? | Start here |
| --- | --- |
| I can’t select Play | [Check the lock](#why-is-play-locked) · [Import or firmware failed](#setup-reports) |
| The launcher is blank or the game won’t open | [Check the first window](#startup-and-black-screens) |
| The picture looks wrong | [Blur, bright outlines or clipping](#visual-checks) · [Uneven motion](docs/PLAYER.md#graphics-and-performance) |
| A button behaves unexpectedly | [Double inputs or changing prompts](#double-inputs-and-changing-prompts) · [Controller detection](#input-checks) |
| Sound is missing or out of sync | [Dialogue, movies and dropouts](#sound-and-movies) · [Audio delay correction](docs/PLAYER.md#audio-delay-correction) |
| Progress seems to be missing | [Check your profile before saving again](docs/Profiles.md#missing-progress) |

## Find an answer

| Question | Guide |
| --- | --- |
| Is there a download? | [Availability and FAQ](#faq) |
| Which edition do I need? | [Find your language, title ID and version](docs/Editions.md#find-a-game-language) |
| Why do the launcher and game use different languages? | [Check both language settings](docs/Editions.md#which-language-setting-should-i-change) |
| Why does the launcher compile shaders? | [Game code and graphics preparation](docs/TECHNOLOGY.md#what-gets-compiled-on-my-pc) |
| How do I import a copy? | [Installation and system software](docs/Installation.md) |
| Do I need a new build, game patch or firmware? | [Identify the update and protect your saves](docs/Installation.md#updates) |
| Can I keep the setup steps offline? | [Get the checklist and a blank report](docs/Setup.md#build-a-single-checklist) |
| How do I move to another PC? | [Transfer a player](docs/Profiles.md#move-to-another-pc) · [Check the ZIP](docs/Profiles.md#check-the-zip-before-import) · [Verify progress](docs/Profiles.md#verify-the-transfer) |
| Will a reset remove my HUD layout? | [Compare reset options](docs/Profiles.md#before-you-reset) |
| Where are my saves and trophies? | [Profiles and backups](docs/Profiles.md) |
| How do I change the overlay binding? | [In-game overlay](docs/PLAYER.md#in-game-overlay) |
| What do the performance numbers mean? | [Benchmark methodology](docs/Performance.md) |
| Where is a setting? | [Filter the settings index](docs/Settings.csv) |
| Which features are planned? | [Development roadmap](docs/ROADMAP.md) |

## Choose an issue form

On GitHub, search **Issues** by title ID and symptom first. Select **New issue** and choose the matching form by name. If you cannot access Issues, keep a local draft. Do not post private information.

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
| You are sharing a structured test result | [Private build test report](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Steps and expected behavior |
| A task is missing or difficult | [Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Player need and a testable outcome](#feature-requests) |

If a graphics defect is also a regression, submit one regression report and include the visual checks. **Private build** describes the software being tested. An issue is visible to people with repository access.

## Setup reports

Use your own legally purchased game and [official, unmodified PS Vita system software](docs/Installation.md#4-set-up-system-software). The target is 3.74 or later. This build accepts 3.74 only. If a PUP fails verification, report the version and whether the file size and SHA-256 matched. Keep the file private.

Start with the [checklist for your edition](docs/Setup.md). Report the first step that failed, even if the final symptom is an unavailable Play button.

### Why is Play locked?

The lock clears when the launcher recognizes both the game and system software and finishes shader preparation. Check the two rows beneath **Play** in order.

| What you see | Next step | If it still fails |
| --- | --- | --- |
| Game setup is incomplete | Check the [base game and optional patch](docs/Installation.md#3-import-the-game) and [system software](docs/Installation.md#4-set-up-system-software) separately. Select a language and press **Check**. | Name the failed indicator. For imports, include the format, title IDs and free space on the temporary and library drives. |
| Setup is complete and shader preparation is available | Start shader preparation. A [driver or edition change](docs/Installation.md#updates) can require another pass. | Note the GPU, driver and last visible progress. |
| Shader preparation is running and its button is disabled | Let the current pass finish. The button stays disabled while work is in progress. | If progress stops, include how long the display stayed unchanged and whether the launcher responded. |
| Both rows are complete but the lock remains | Check the active edition and version before changing any settings. | Report both row states and any message near **Play**. |
| Play is unlocked but the game never appears | Note whether a window opens and whether you hear sound. | [Find the matching startup symptom](#startup-and-black-screens). |

Use **Issues → New issue → Game setup and first launch** if Issues is available. If import stopped before detection, choose **Unknown**. Do not send files, full paths, accounts or logs. For an error in the checklist itself, choose **Documentation feedback**.

### Startup and black screens

**Which window did you see last?** A black screen alone does not tell us whether the game crashed. Use the closest match below. If an earlier build worked under the same conditions, [report a regression](docs/Reports.md#did-it-work-before) instead of opening two issues.

| What you observed | What to check or include | Where to report it |
| --- | --- | --- |
| 🪟 The launcher opens but its menus never appear | Check the [WebView2 requirement](docs/Installation.md#requirements). Mention whether any launcher controls appeared. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Launcher window or menus** |
| ▶️ Play was available, but no game window appeared | Note the last message under **Play** and whether the launcher stayed open or returned. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Play or first window** |
| 🔊 The game window stays black, but sound or menu feedback continues | Note what you could hear, whether you ever saw a picture, and the GPU and display mode in use. | [Graphics](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → **Black screen with sound or input feedback** |
| ⏳ The first window stays blank with no clear sign of progress | Give the approximate time you waited. If audio was muted, say so. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → **Play or first window** |
| 🚪 The game window closed unexpectedly | Identify the last screen you saw and whether the launcher returned. Include any short, redacted error message. | [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) → **Crash or unexpected exit** |

<sub>[Search previous black screen reports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Check a problem during a movie](#sound-and-movies) · [Save a report offline](docs/Community.md#report-template)</sub>

*Example* · “I selected Play. The game window stayed black for about 30 seconds. I could hear menu music and a sound when I moved the selection. The window stayed open.”

One observation is enough. Do not navigate menus blindly, reset your profile, or delete saves to reproduce the problem.

## Input checks

Use a separate test profile if you need to change a working setup. Record the title ID, version and build. Describe the first stage that differs from what you expected.

| Stage | What to check | What to include |
| --- | --- | --- |
| Detection | Does the launcher see the device before play? | Model, connection and any input mapping layer. Omit device IDs. |
| Assignment | Does the saved action match your input? | Active mode, assigned action and whether it survives a restart. |
| Prompt | Does the action work while the wrong symbol appears? | Selected symbol layout, language and last active device. |
| Overlay | Does the hint match the assigned shortcut? | Check the active profile and use a key or controller button. Mouse buttons and stick axes cannot toggle the overlay. |
| Feedback | Does an action work without its expected physical response? | Describe vibration or motion separately. Detection alone does not confirm either one. |

For a wrong symbol with a working action, use **Controls and device report**. For a correctly selected icon that is clipped or drawn in the wrong place, use **Graphics or HUD defect**. If an earlier build worked, use one **Regression after an update** report and include the input details.

[Control settings](docs/PLAYER.md#controls) · [Verified devices](docs/PLAYER.md#controls-in-the-test-build) · [Settings index](docs/Settings.csv)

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

Use “untested” for a comparison you could not make. Omit profile names and device IDs.

</details>

### Controller checks

**One button, three observations.** In a menu you can use safely, note the physical button, the action assigned in [Controls](docs/PLAYER.md#controls), and what actually happened. If the action is correct but the icon differs, record the symbol layout. If a single press moves twice, check [double inputs](#double-inputs-and-changing-prompts) first.

**Search previous reports** · [DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibration](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

These searches include closed issues. A mention of a device in a report says nothing about official support.

<details><summary>My controller is detected but one feature fails</summary>

Start with a button you already use. Check whether it responds in the launcher and during play. If only a prompt looks wrong, record the active symbol layout before changing it.

| Symptom | One useful comparison |
| --- | --- |
| A single press moves twice | If you use a remapper and can safely pause it, compare the same menu action with only one input path active. Restore the original setup afterward. |
| No vibration | Check that vibration is enabled and strength is above zero. Note whether the game was paused or in the background. Stop if feedback is uncomfortable. |
| Motion is missing | Report motion separately from ordinary buttons. A controller can expose buttons through a mapping layer without exposing its sensors. |
| Only one connection works | If you already use both USB and Bluetooth, compare the same action on the same build and profile. Leave untested connections blank in your notes. |

**Example** · “DualSense over USB. The same button works in the launcher and in the game. With the window focused, the action works, but I feel no vibration. I haven’t tested Bluetooth.”

</details>

[Report an input problem](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Share a successful test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Sound and movies

Keep playback at a comfortable level. Describe the first change you noticed. No recording is needed.

<details><summary>🎧 Sound disappeared after switching devices</summary>

Check which output Windows selected. Note whether other applications still play through it and whether the change happened before or after **Play**. If the launcher preview and the game use different outputs, describe each separately.

*Example* · “I switched from speakers to a Bluetooth headset during a movie. Other apps used the headset. The movie went silent, but the next menu had sound.”

[Report an audio issue](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Check audio settings](docs/PLAYER.md#sound-and-timing)

</details>

| Observation | Check before reporting |
| --- | --- |
| Dialogue is silent but music plays | Check master and dialogue levels separately. Identify the selected game language and title ID. |
| A menu sample differs from a mission | The voice preview uses the launcher language. Game dialogue depends on the edition. For incorrect text, use [language feedback](docs/Feedback.md#report-a-language-problem). |
| Only a movie sounds different | A soundtrack can be premixed. Note whether gameplay audio is normal before and after the movie. |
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
| Bright outlines surround objects | Set **CAS sharpening** to zero and compare the same edge. Keep anti-aliasing unchanged. |
| One HUD label runs off the screen | In the [HUD editor](docs/PLAYER.md#hud-editor), select the matching mode and scene. Compare the preview with the same event in play. Note the clipped edge, language and symbol layout. |
| Only the overlay is cut off | Double-click the [right edge of the overlay](docs/PLAYER.md#in-game-overlay) to restore its width to 100%. The performance monitor has its own size setting. |
| The whole picture is cropped | Keep render resolution fixed and compare windowed and fullscreen views. Record the output resolution and which edges are missing in each view. |

[Report a graphics or HUD issue](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) with the build, game version, GPU, driver and the two values you compared. If a button works but shows the wrong symbol, follow the [input checks](#input-checks).

## Feature requests

Read the [roadmap](docs/ROADMAP.md) and [current controls](docs/PLAYER.md#controls) first. Explain the task and one way to check success. A useful accessibility request can describe a barrier without disclosing medical information.

**Example request** — A player using a distant display needs larger text in one menu. A useful test is whether the longest label remains visible after applying the new scale and reopening that menu. This example does not imply a planned feature.

## Choose a channel

Use [Discussions](docs/Community.md#choose-a-channel) for questions and ideas. For an error in the guides, identify the page, heading and suggested correction. Only testers with access to the named build should submit a build report.

Write in English. Exclude private information, game files, keys and firmware. Follow the [security policy](SECURITY.md) for sensitive reports.

[Contribution guidelines](CONTRIBUTING.md) · [Return to the README](README.md#start-here)

## FAQ

**Can I download it or build from source?**  
This repository contains documentation and project resources. It does not include a playable build, an installer, or the full source code. Reclassified is an independent, non-commercial project. No release date has been announced.

<details><summary>📦 I have a ZIP file. What does it contain?</summary>

| Where it came from | What it contains | What to do with it |
| --- | --- | --- |
| **Code → Download ZIP** | A snapshot of this repository | Open the [guide index](docs/README.md). There is no game installer. |
| **Actions** artifact named `Reclassified-setup-…` | An offline checklist, settings index, report draft, and checksum manifest | [Verify the checklist files](docs/Setup.md#build-a-single-checklist) before editing them. |
| **Profile export** in the launcher | Personal player data | Keep it private. See [how to transfer a profile](docs/Profiles.md#move-to-another-pc). |

None of these archives is a playable release. If you cannot identify a ZIP, do not import it as a game or a profile.

</details>

**Can I run it on my device?**<br>
The internal build runs on Windows x64. Check [platform plans](docs/Installation.md#platforms) for Linux, macOS, Nintendo Switch, and Android. A Wii U port is only a possibility after Android. [See the development sequence](docs/ROADMAP.md#platform-sequence). To compare your PC with the recorded tests, start with [hardware and power mode](docs/Installation.md#compare-your-pc).

**Can I use Reclassified with another PS Vita game?**<br>
Reclassified runs only *Call of Duty: Black Ops Declassified*. Check the [supported editions](docs/Editions.md) for this game. For other titles, see [Project Nativ](https://github.com/TheLostPantheon/nativ).

**Does it need an account or a constant connection?**  
The current launcher uses local profiles. Single-player use after preparation requires no project account. System software downloads, external guides and configured release checks use the network.

**Can I switch the menu language without changing voices?**  
Yes. Interface language and game content are separate. Changing the launcher language also changes its voice preview, while actual dialogue depends on the selected game edition.

**Why are there six builds for eight combinations?**  
The four 1.00 editions each use a separate executable. At 1.02 the US edition has its own executable. The other three use a shared executable with their respective regional data.

**Does changing the HUD affect my saves?**  
A preset changes the layout. Choosing another scene in the editor does not start a mission or change which missions are unlocked.

**Can two people share the same installation?**  
Yes. Give each player a separate profile. You can export one profile without exporting the game or another player's settings.

<details><summary><strong>🔒 Accounts, privacy and local data</strong></summary><p><b>Internet access, sign-up and subscriptions</b></p><p><strong>Local use.</strong> Once the game and required components are set up, single-player gameplay and viewing local data require no continuous connection. Downloading system software, opening guides and checking releases online need ordinary internet access. You can continue using prepared files during site outages.</p><p><strong>Accounts.</strong> Reclassified requires no registration, email, phone verification, subscription or payment card. The launcher maintains no mailing list and collects no email addresses. Players choose their own local profile names. Avoid contact details if you intend to share screenshots.</p><p><b>Data, privacy and networking</b></p><p><strong>On your PC.</strong> The launcher reads selected files and device information. It stores settings, nickname, avatar, progress, trophies, play time and gameplay counters locally. Monitoring uses performance measurements. Diagnostic logs can include file paths, versions and errors.</p><p><strong>Data transfers.</strong> The launcher does not send game statistics, saves or profile archives to the author. Local play requires no upload of the game to a project server. The networking section lists external requests.</p><p><strong>Game services.</strong> This version does not implement official game server connections, online account sign-in or platform trophy synchronization. Profile trophies and results reflect local play.</p><p>Check the overlay header and notifications before sharing a recording. Your nickname, avatar and trophies may be visible. Crop bug reports to the relevant area.</p><p><b>Where data is processed and who has access</b></p><p><strong>Metadata.</strong> File checks use local paths, edition IDs, file sizes, modification times and checksums. The game processes input, sensor readings and frame times on the player’s PC.</p><p><strong>Access and retention.</strong> Windows permissions govern file access. A player profile separates application settings and is not a password or encryption mechanism. Network locations and cloud-synced folders can transfer copies through their own services independently of the launcher.</p></details>

<details><summary><strong>📦 Updates, signatures and release files</strong></summary><p><b>Updates, downloads and external sites</b></p><p><strong>Shell.</strong> <a href="https://developer.microsoft.com/microsoft-edge/webview2/">WebView2</a> maps the virtual address reclassified.local to the local LauncherWeb directory. Reading help, displaying logos and searching the text require no website download. Following the QR link opens GitHub at your request.</p><p><strong>Release checks.</strong> When the package specifies a release repository, startup can query <a href="https://docs.github.com/en/rest">api.github.com</a> for the latest release. Versions are compared locally. This request does not include profile files, the game archive or gameplay statistics. Without a configured repository the launcher uses local release information.</p><p><strong>On-demand download.</strong> Download contacts the system software provider’s page and download server. The launcher checks the complete size and <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> of downloaded update 3.74 before installation and rejects a mismatch. Supplying your own compatible PUP avoids this download.</p><p><strong>Third-party services.</strong> External guides and project pages open in the browser at the user’s request. The site can receive the network address and technical request headers. Its policies apply to that traffic. These details are separate from local combat statistics.</p><p>In the profile menu press the circular arrow by the version. An orange line marks the check. A green arrow points to a new version. What’s new shows its notes. Download opens that release on GitHub without installing it. Retry if offline.</p><p><b>Certificates, digital signatures and file verification</b></p><p><strong>Publisher signature.</strong> Launcher.exe, LauncherShell.exe and game_cascade.exe in the inspected build had no <a href="https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode">Authenticode</a> signature. Windows may display an unknown publisher. A filename, logo or version alone cannot establish provenance.</p><p><strong>Future releases.</strong> If a future release is signed, open the file properties in Windows and inspect the signer and validity on the Digital Signatures tab. If a <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> digest is published, compare it with the downloaded file for that exact release. Stop installation if they differ.</p><p><strong>Connection security.</strong> An <a href="https://developer.mozilla.org/en-US/docs/Glossary/HTTPS">HTTPS</a> certificate authenticates the connection to a download site. It does not establish file authorship. If a certificate warning appears, check the Windows clock and site address. The launcher does not require installing a personal certificate from the author or disabling certificate validation.</p><p><b>Releases, source code and third-party launchers</b></p><p><strong>Choosing a file.</strong> In <a href="https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases">GitHub Releases</a>, check the repository owner, tag, release notes and asset descriptions. Source archives correspond to a repository tag. A Windows build is a separate download if the author provided one. A GitHub listing alone does not establish provenance or redistribution rights.</p><p><strong>Verifying a download.</strong> Compare the downloaded file’s <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> digest with a trusted reference independent of the mirror, such as the author’s release notes. For immutable releases that support <a href="https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity">GitHub release verification</a>, follow the linked procedure. Matching digests establish file identity, not safety or legal status.</p><p><strong>Directories and launchers.</strong> A third-party launcher may open the author’s release page. Redistributing files is subject to their respective licenses. Identify the update and support provider. Disclose additional components, network requests and data practices separately. Reclassified’s privacy disclosures cover the application itself.</p><p><strong>Modified versions.</strong> Review <a href="https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository">repository licensing</a> and individual file terms before reusing code. Identify changes, dates and authors. For binaries under <a href="https://choosealicense.com/licenses/gpl-2.0/">GNU GPL v2</a>, comply with section 3 on corresponding source. An upstream archive missing your changes may be insufficient. Do not label a modification as a <a href="https://github.com/VasyanVC">VasyanVC</a> release.</p></details>
