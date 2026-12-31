# Performance and regression testing

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Comparison.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Comparison.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Comparison.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Comparison.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Comparison.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Comparison.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Comparison.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#testing">📊 Testing</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🚀 **<a href="guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a>** — <a href="guide/en.md#how-to-test-settings-while-playing">How to test settings while playing</a>
- 🖥️ **<a href="guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a>** — <a href="guide/en.md#performance-and-frame-time">Performance and frame time</a>
- 🎮 **<a href="guide/en.md#04-pc-game-settings">04 PC game settings</a>** — <a href="guide/en.md#monitoring-and-interpreting-metrics">Monitoring and interpreting metrics</a>
- 🎛️ **<a href="guide/en.md#05-in-game-overlay-and-settings">05 In-game overlay and settings</a>** — <a href="guide/en.md#display-audio-and-monitoring-in-game">Display, audio and monitoring in game</a>

</details>

[📊 Pick a recorded test](Performance.md#choose-a-test) · [🧮 Calculate on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calculate-on-github) · [🐞 Report a regression](#when-a-build-regresses)

## Compare two runs

In the [battery test](Performance.md#radeon-campaign), only Mission_01 has results for both builds. The [plugged-in retests](Performance.md#plugged-in-retests) cover missions 1 and 7. Compare runs of the same mission using the same power source. The [Mission 7 repeatability test](Performance.md#mission-7-repeatability) has its own baseline.

Use the same [edition and patch](Editions.md), scene, camera position and input sequence. Change one variable. For a build comparison keep the same graphics settings. For a settings comparison keep the same build.

| Question | Run A | Run B | Record |
| --- | --- | --- | --- |
| Does opening the overlay add load? | Title screen, panel closed | Same screen, Trophies open | CPU, GPU and resident memory for the same processes |
| Does navigation affect the launcher? | Home, visible | Switch tabs at a steady pace | Shell and all <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 processes |
| Did a mission get less smooth? | Earlier build | Newer build | Average FPS, 1% low and p99 frame time |
| Did an input stop responding? | Working build | Suspected build | Profile settings, device, assigned action and observed result |

### Repeat the check

1. Back up your profile before switching builds. Use a disposable profile for tests that could change progress. Keep your backups private.
2. Write down the build, title ID, game version, driver, resolution, scale, frame cap, VSync and power mode. Keep the window visible.
3. Allow shader preparation to finish. Run the route once to warm up. For a first-run issue, record that first pass separately.
4. Alternate A, B, A, B with equal sampling windows. For the [overlay test](Performance.md#overlay-cost), skip the first four seconds after each toggle and sample about twelve seconds.
5. Keep each result. If the spread between repeats exceeds the apparent change, describe the variation. Avoid a general speed claim.

## Calculate on <picture><img src="marks/github.svg" width="20" height="20" align="absmiddle" alt=""/></picture>GitHub

With write access and Actions enabled, open **Actions → Compare two runs → Run workflow**. The workflow must exist on the default branch. Select a trusted branch. This calculation uses supplied numbers only. It never runs the game.

1. Enter one or more pairs. In each field, enter A and B separated by a space. Use up to eight digits before the decimal point and up to four decimal places. Omit units and thousands separators. FPS and p99 must be positive. CPU and GPU accept 0–100, and memory accepts zero or more MiB. Leave unmeasured rows blank. People with repository access may see workflow inputs and logs. Enter only the measurements you intend to share.
2. For the [title-screen example](Performance.md#overlay-cost), enter <code>13.87 13.93</code> under GPU and <code>811.7 813.3</code> under resident memory.
3. Open the completed run and read **Summary**. The example gives **+0.06 pp** and **+1.6 MiB** from the displayed figures. No issue or comment is posted automatically.
4. With your own data, choose **Draft a comparison** or **Draft a regression** in the summary. <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub opens an editable form with the measurements in the results field. Confirm the units, add build identifiers and repetition counts, then review the report before submitting. If the field is empty, copy the table from the summary. Never submit the example as a new observation.

Without write access, use [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) or [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) directly. [Choose a form](../SUPPORT.md#choose-an-issue-form) · [Manual calculation](#read-the-numbers).

## Read the numbers

**Example from [Mission 1](Performance.md#mission-1-lighting-test).** With tracing off, average FPS rose from 14.32 to 15.24 while p95 frame time increased from 83.70 to 88.15 ms. More frames per second on average can still mean longer waits for some frames.

Subtract A from B. A rise in GPU usage from 13.87% to 13.93% is a change of **+0.06 percentage points**. A higher p99 frame time means that the slowest frames take longer to render. A higher 1% low usually indicates smoother delivery. At a 60 FPS cap, compare both metrics even when the average stays near 60.

Measure CPU usage on the same scale throughout. A process using one full logical core reads 100% in a per-core tool and about 8.33% of a 12-thread machine. Enter machine-wide percentages for comparisons. Leave missing metrics blank.

## When a build regresses

A regression occurs when a feature that worked in an earlier build stops working. Record the last working build you actually tested and the earliest failing build you tested. If there are untested versions in between, say so. If you have only one build, [report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Example** — A control worked in build A and stopped working in build D. If B and C were never tested, report A as the last working build you tried and D as the earliest failure you observed. Leave the cause open. You don’t need to downgrade or repeat a risky step.

[Search open regressions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Submit a regression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Check a reported fix](Reports.md#check-a-reported-fix)

| Report field | Include |
| --- | --- |
| Environment | Title ID, patch, OS, CPU, GPU, RAM, driver and power mode |
| A and B | Build identifiers, the single change and any untested gap |
| Steps | Scene, settings, actions, expected and actual behavior |
| Evidence | For a functional bug, describe the first visible change. For a benchmark, include repetitions, units, sampling duration and process scope. |

Remove private paths and account names. Never attach game content, firmware, keys, saves or memory dumps.

[Recorded measurements](Performance.md) · [Test history](../CHANGELOG.md) · [Support](../SUPPORT.md)

---

<sub>[↑ Back to 📊 Testing](README.md#testing) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
