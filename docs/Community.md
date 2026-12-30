# Questions and reports

[<img src="marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../i18n/ru/docs/Community.md) · **[<img src="marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English&nbsp;✓](Community.md)** · [<img src="marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../i18n/de/docs/Community.md) · [<img src="marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../i18n/fr/docs/Community.md) · [<img src="marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../i18n/es/docs/Community.md) · [<img src="marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../i18n/it/docs/Community.md) · [<img src="marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../i18n/pl/docs/Community.md) · [<img src="marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../i18n/ja/docs/Community.md)

<sub>[<picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#start-here) › [All guides](README.md) › [🛟 Troubleshooting](README.md#troubleshooting)</sub>

Check [Support](../SUPPORT.md#troubleshoot-by-symptom) first. Use [Discussions](https://github.com/VasyanVC/Reclassified/discussions) for questions and ideas, or [Issues](../SUPPORT.md#choose-an-issue-form) for a specific bug or feature request.

## Choose a channel

| What you want to do | Where to go | What to include |
| --- | --- | --- |
| 🗺️ Ask about a future port | [Platform roadmap](ROADMAP.md#platform-sequence) | Check the status first. For a new idea, describe what you want to do on that device. |
| 💬 Get help with setup or a profile | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | A single question, the guide you used and the last step that worked |
| 💡 Compare possible improvements | [Ideas](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | The player need, alternatives and a trade-off |
| 📊 Share a HUD layout, settings or a measurement | [Show and tell](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Settings in text, the scene, the result and any limitation |
| 🐞 Describe a failure or regression | [Issues](../SUPPORT.md#choose-an-issue-form) | The first failure, expected behavior and affected build if known |
| 🛠️ Propose a specific change | [Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | A concrete outcome and a way to verify it |

In Q&A, mark the reply that solved your problem as the answer. If an idea becomes a concrete request, open a single issue and link back to the discussion. For a suspected defect, add new evidence to the existing issue where possible. Follow the [security policy](../SECURITY.md) for private concerns.

## Examples

**Q&A** · “How do I keep my HUD preset when moving to another PC?” Mention whether you exported the profile and selected the same edition. [Check the transfer guide](Profiles.md) before posting. Keep the ZIP private.

**Ideas** · “Which changes should a layout preview highlight?” Explain the task and compare options before asking for a specific implementation.

**Show and tell** · “I compared Compact and Frame pacing in the same scene.” List the two configurations, display scale and what remained readable. For a performance result, follow the [comparison method](Comparison.md). A short test on one machine does not predict every system.

[Check open proposals](Feedback.md#suggest-an-improvement) · [Report a bug](Reports.md) · [Language feedback](Feedback.md#report-a-language-problem)

## Share a compatibility result

**[Browse test results](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Check recorded coverage](Setup.md#choose-your-copy) · [See the test history](../CHANGELOG.md#test-results)

Pick your edition and version in the [setup guide](Setup.md#choose-your-copy). Check for an existing report first. Select **Share a test result** to record a successful session or a partial check. Confirm the title ID and version in the form and finish the suggested title with the scene or action.

### Which test stage should I choose?

Choose the last stage you reached yourself. Even a short test is useful if you chose to stop early.

| What you confirmed | Select in the form | Reports |
| --- | --- | --- |
| The launcher opened or checked the files | **Launcher or setup only** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| The game's own title screen or menu appeared | **Title screen or menus** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| You could control the character in a mission or mode | **Mission or mode entered** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| You reached the end of one mission or mode | **Mission or mode completed** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| You finished the entire campaign on this edition and version | **Full campaign completed** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| You checked a separate feature, such as a profile transfer | **Other check** | [Search](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Each link searches for the stage name in open and closed compatibility reports. Add your title ID and version (for example, <code>PCSB00232 1.02</code>) to narrow the results. If the search returns no results, no reports matched your query.</sub>

*Example* · “I entered Operation 1, moved around and paused. I ended the session there.” Choose **Mission or mode entered** and state where you stopped.

If a defect already has a thread, [reply there](Reports.md#copy-a-follow-up-comment). To report a new failure, use the [bug forms](../SUPPORT.md#choose-an-issue-form). Community observations do not automatically change the [verified compatibility table](Compatibility.csv).

## Report template

**Choose the right format.** Use this draft for observations. For a measured comparison, [record both runs](Comparison.md#compare-two-runs). For private information, follow the [security policy](../SECURITY.md).

Copy the text, remove irrelevant lines and review it before sharing.

```text
Build and title ID / version
OS, CPU, GPU, RAM, driver
Scene, controls and settings
Furthest stage reached and why the test ended
Last actions or steps to reproduce
Expected and actual result
Repeat count, FPS and frame time
```

Exclude game files, updates, keys, firmware, memory dumps, translated code, save archives and personal paths. Check the corners of screenshots for notifications and account names.

---

[Start here](../README.md#start-here) · [Contribution guidelines](../CONTRIBUTING.md) · [Security policy](../SECURITY.md)

---

<sub>[↑ Back to 🛟 Troubleshooting](README.md#troubleshooting) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>

[<img src="marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../i18n/ru/docs/Community.md) · **[<img src="marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English&nbsp;✓](Community.md)** · [<img src="marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../i18n/de/docs/Community.md) · [<img src="marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../i18n/fr/docs/Community.md) · [<img src="marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../i18n/es/docs/Community.md) · [<img src="marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../i18n/it/docs/Community.md) · [<img src="marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../i18n/pl/docs/Community.md) · [<img src="marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../i18n/ja/docs/Community.md)
