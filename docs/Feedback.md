# Bugs and improvements

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🛟 Troubleshooting](README.md#troubleshooting)</sub>

**Something broke?** [Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Check open bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Find a specialist form](../SUPPORT.md#choose-an-issue-form)

**Something could work better?** [Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Open proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Most discussed proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Known limits and test gaps

[System software compatibility](Installation.md#4-set-up-system-software) · Use the unmodified official Sony PUP. The target is 3.74 or later. This build accepts 3.74 only.

The table lists known limitations and gaps in testing for the internal Windows build from December 15, 2026. Some entries may have no corresponding GitHub issue. The [live tracker](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) and [test history](../CHANGELOG.md) answer different questions.

| Area | What is known | What would help |
| --- | --- | --- |
| 🖥️ Platform availability | Only Windows x64 is in internal testing. [Planned ports](ROADMAP.md#platform-sequence) have no release dates. Wii U is tentative. | For platform suggestions, [describe your use case](#suggest-an-improvement). |
| 📊 Frame rate | The integrated Radeon missed the 60 FPS target in the [Mission 7 retest](Performance.md#mission-7-repeatability) and the [Mission 1 lighting test](Performance.md#mission-1-lighting-test). | Include your GPU, power source, render scale, and scene in a [comparison](Comparison.md). |
| Game languages | The edition determines dialogue and movies. The launcher language controls its own interface, trophy notifications and the skip prompt. | [Check your title ID](Editions.md). [Report incorrect text](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) if a supported selection displays the wrong language. |
| Overlay shortcut | The toggle accepts a keyboard key or controller button. Mouse buttons and stick axes cannot toggle it. | [Report a binding that fails](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) or [request another input type](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml). |
| Statistics | A missing timestamp or an old save without a recorded counter can leave a blank value. | [Review missing statistics](PLAYER.md#understanding-missing-statistics). If a previously recorded value disappears, preserve the original save. |
| Campaign | All eight combinations passed packaging checks. The recorded mission run covers Operation 1 on PCSB00232 1.02. | [Share a test result](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) with the edition, mission and last checkpoint reached. |
| Physical controllers | DualSense detection was verified. The software input tests do not establish vibration or motion support on a physical device. | [Describe the device](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), connection and action that should produce feedback. |
| Offline practice | Seven of eight tested effects had supporting observations. Ally protection remains unconfirmed. | Record the scene and observed outcome in a [test report](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml). |
| Performance | The published laptop results use 16 GB of RAM. No equivalent 8 GB measurement is recorded. | [Compare two runs](Comparison.md) with the same route, driver, scale and cap. |

## Recent improvements to verify

Already tracking a specific issue? [Compare your result with the original report](Reports.md#check-a-reported-fix).

| Internal change | How to check it | If it differs |
| --- | --- | --- |
| Input hints follow a new overlay binding | Assign a different key in the overlay. Reopen the launcher and check the same profile. | [Input report](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| New profiles start at full master volume | With playback muted, inspect the slider on a fresh profile. Switch back and verify the saved value on your original profile. | [Audio or profile bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Launcher releases browser processes during play | Compare the visible launcher with a running session. Count the game and launcher separately. | [Process scope and measurements](Performance.md#launcher-measurements) |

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
