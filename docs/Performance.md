# Performance and resource use

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Performance.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Performance.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Performance.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Performance.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Performance.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Performance.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Performance.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#testing">📊 Testing</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🖥️ **<a href="guide/en.md#02-compatibility-and-performance">02 Compatibility and performance</a>** — <a href="guide/en.md#windows-hardware-guide"><picture><img src="windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows hardware guide</a> · <a href="guide/en.md#performance-and-frame-time">Performance and frame time</a>
- 🎮 **<a href="guide/en.md#04-pc-game-settings">04 PC game settings</a>** — <a href="guide/en.md#choosing-picture-settings">Choosing picture settings</a> · <a href="guide/en.md#monitoring-and-interpreting-metrics">Monitoring and interpreting metrics</a>

</details>

## Choose a test

| Test | What it shows | Scope |
| --- | --- | --- |
| 🪟 [<picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows launcher](#launcher-resource-use) | CPU and private memory before and after the launcher update | Home, Information and minimized window |
| 🔋 [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon on battery](#radeon-campaign) | Frame times at mission entry | Ten missions, one baseline |
| 🔌 [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon on AC power](#plugged-in-retests) | Variation between runs | Missions 1 and 7 |
| 🔁 [Repeatability](#mission-7-repeatability) | Whether lower memory use persisted | Mission 7, three runs |
| 💡 [Lighting comparison](#mission-1-lighting-test) | Average and slow frames after a rendering change | Mission 1, two pairs |
| 💻 [<picture><img src="marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operation-1) | Frame rates at two settings presets | Historical Operation 1 test |

*Start by [matching your hardware](Installation.md#compare-your-pc). Results from different GPUs, power modes, and builds are not directly comparable.*

<sub>[Compare two runs](Comparison.md) · [Overlay](#overlay-cost) · [Launcher](#launcher-measurements) · [Storage](#local-storage)</sub>

**How much memory does the launcher use?** Compare [CPU and private memory](#launcher-resource-use) while the launcher is visible or minimized. The game has its own memory requirements. In an earlier test, the browser processes closed during gameplay. The remaining shell used 24.8–25.9 MiB of resident memory, excluding the game and its helper. [See the earlier gameplay measurements](#what-stays-active-after-play).

**Did a new build change how the game runs?** [Compare the same scene twice](Comparison.md) and record the last build that worked. A single slow frame is worth investigating, but it does not identify a regression.

## <picture><img src="marks/amd.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Radeon campaign

December 15, 2026 · PCSB00232 · <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows laptop on battery · <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** across 2,400 frames · **65.61 ms** per frame · **6 frames** within the 16.67 ms target.

The updated build averaged less than 60 FPS in every mission tested. The measurements cover only the first few moments of ten missions. They do not establish that the missions can be completed. The [earlier Operation 1 test](#operation-1) used a different graphics processor and sampling window.

![Mean and 99th percentile frame times. Mean intervals range from 56.7 to 80.6 ms.](Campaign.svg)

[Explore all 11 samples](Campaign.csv) · [Compare your own runs](Comparison.md#compare-two-runs)

**Reading the chart.** Each dot shows the average frame time. The white mark shows p99, the frame time at or below which 99% of the samples fell. The chart lists level IDs in the order in which the measurements were taken. A longer line means slower frames stand out more from the average.

<details>
<summary>Find one mission or compare the two builds</summary>

Open the CSV on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub and filter for <code>Mission_01</code>. Select a row number to share that measurement. Filter for <code>Updated</code> to exclude the baseline.

Only the first mission has a baseline in this battery test. Its average frame rate rose from 12.391 to 12.411 FPS while p99 rose from 116.735 to 118.321 ms. One run per build with slightly different workloads cannot establish a speedup or a regression.

</details>

<details>
<summary>Test conditions and measurement limits</summary>

- The executable <picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 prefixes are <code>2e8afce3</code> (baseline) and <code>acc91ec3</code> (updated). Both ran directly with an isolated profile, muted audio, skipped movies and networking disabled.
- Both used FIFO presentation, 2× render scale, <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA level 2 and 16× anisotropic filtering. <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR and frame generation were off.
- Each entry covers frames 2201–2440. The window ends before a later retry screen on the first route. Each new game frame counts once. Overall FPS divides the frame count by total elapsed time.
- The CSV includes the frame count within budget, GPU 3D utilization and process resident memory in MiB. GPU utilization alone cannot identify the cost of a specific effect.

</details>

## Plugged-in retests

December 15, 2026 · PCSB00232 · <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · AC power · 2× render scale · <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA level 2 · 1920 × 1080 window. Each run sampled 240 frames. Compare across a row. The [battery samples](#radeon-campaign) used a separate baseline.

| Mission | Baseline FPS | Updated FPS | Repeat FPS | Within 16.67 ms across all three runs |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 of 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 of 720 |

**Mission 7** ran faster in both updated samples. **Mission 1** differed between runs in both combat and camera movement. Its first updated run had a worse p95 frame time (118.38 ms versus 100.25 ms). Neither route sustained 60 FPS. These short tests cannot predict performance across the campaign or battery life.

[Compare your own runs](Comparison.md#compare-two-runs) · [Report a regression](Reports.md#did-it-work-before)

### Mission 7 repeatability

**December 15, 2026 · Separate AC power test** · PCSB00232 · <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Each run sampled 240 consecutive frames at the start of Mission 7 with scripted input and a warm shader cache. These runs used a separate baseline. Compare the three columns below only with each other. Avoid comparisons with the earlier mission samples.

| Metric | Baseline | Final build | Same build, repeated |
| --- | ---: | ---: | ---: |
| 🎞️ Average FPS | 15.35 | 15.55 | 15.51 |
| Mean frame time | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th percentile frame time | 71.94 ms | 67.92 ms | 67.42 ms |
| GPU 3D utilization | 99.25% | 99.04% | 98.93% |
| Process working set | 2,707 MiB | 2,559 MiB | 2,716 MiB |

**What changed?** The last two runs averaged **15.53 FPS** together. Both missed the 16.67 ms frame budget for 60 FPS. The lower memory use in the first run did not carry over to the repeat. The camera ended at a different angle on the repeat, so these results do not establish a general speedup.

[How to compare builds](Comparison.md#compare-two-runs) · [Battery test chart](#radeon-campaign)

## Mission 1 lighting test

**December 15, 2026 · <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2× render scale · <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA level 2

Each run sampled 240 frames at the start of the first mission. The graphics settings and input sequence stayed the same. The number of draw calls varied slightly. The second pair ran in reverse order, with the updated build first.

| GPU fence tracing | Average FPS | Mean frame time | p95 frame time | p99 frame time |
| --- | ---: | ---: | ---: | ---: |
| On | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Off | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Read each row from baseline to updated build.** Lower frame times are better. The average improved in both pairs, but with tracing off, the 95th percentile rose by 4.45 ms. Neither updated run produced a frame within the 16.67 ms budget for 60 FPS.

<sub>The 15.24 FPS result with tracing off and the [ten-mission battery average](#radeon-campaign) round to the same value. They come from different tests.</sub>

## Operation 1

Historical <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows test, December 6, 2026. Build 40124763, 2× render scale, FIFO presentation, 60 FPS target. The test covered 42 runs across 18 settings combinations. Each run measured frames 2201–2800, giving 25,200 frames overall. The comparison below selects the two endpoints. The recorded project laptop has a <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, <picture><img src="marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU with 8 GB VRAM, 16 GB RAM and <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB RAM](ROADMAP.md#4-benchmark-a-pc-with-8-gb-ram)** · No 8 GB system benchmark is available.

The second column shows the number of runs for each preset. Each remaining column shows the median for that metric across those runs. The 1% low reflects slow frames. Within a run, p99 is the frame time at or below which 99% of the samples fell. RSS measures resident process memory. System CPU includes other processes. These figures are for the game scene, not the standalone launcher.

| Scene settings | Runs | FPS | 1% low (FPS) | p99 ms | System CPU | GPU 3D | RSS MiB | Dedicated VRAM (MiB) |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Highest | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Lowest | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

The highest setting ranged from 57.41 to 60.00 FPS across five runs. Its weakest 1% low was 16.02 FPS. The two presets had different sample counts and were capped. This does not show that higher quality is faster.

## Overlay cost

### Repeated title-screen test

December 15, 2026 · PCSB00232 1.02 · updated <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows build · 960 × 544 · FIFO · muted audio · AC power. On the <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS laptop, the tester alternated between the title screen and the Trophies panel twice. Each state averages two windows of about 12 seconds. Sampling skipped four seconds after each toggle.

| Game and console helper | CPU | GPU | Working set | Private commit |
| --- | --- | --- | --- | --- |
| Overlay closed | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Trophies open | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU here is a share of the machine’s total capacity. Using the displayed rounded values, opening the panel added 0.16 CPU percentage points, 0.06 GPU points and 1.6 MiB of resident memory. The original measurements before rounding give 0.15 points, 0.06 points and 1.5 MiB respectively. This is a static menu test. It cannot predict mission FPS or battery life.

### Earlier single pass

December 15, 2026 · One before-and-after run at 960×544 with audio muted. Each state was sampled for five seconds. The open panel displayed trophies on the same title screen. CPU is measured for the whole game process, with **one logical core equal to 100%**. The earlier scene benchmark uses whole-system CPU.

| State | CPU before | CPU after | RSS before (MiB) | RSS after (MiB) |
| --- | --- | --- | --- | --- |
| Closed | 29.1% | 35.6% | 822.2 | 814.5 |
| Open | 46.9% | 34.4% | 862.0 | 817.7 |
| Closed again | 35.0% | 27.5% | 853.4 | 817.7 |

The open-panel sample used less resident memory in the second run. The first closed-panel CPU reading went up while the final one went down. This short pair cannot establish a typical CPU saving, frame-rate change or battery benefit.

## Launcher measurements

### Launcher resource use

**December 29, 2026 · Internal <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 builds.** These short tests compare the previous launcher with the updated one on the same laptop, plugged into AC power. <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 used the integrated <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU with <picture><img src="marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Both builds used a 785 × 569 <picture><img src="marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS pixel viewport at 140% scale. Each value is the median of four runs, shown as *previous → updated*.

| Launcher state | CPU (% of one logical processor) | Private commit (MiB) |
| --- | --- | --- |
| Home, music playing | 42.22% → 15.61% | 291.5 → 285.3 |
| Home, music muted | 16.47% → 9.60% | 283.5 → 282.3 |
| Information, 2–10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Information, 12–20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Minimized after a delayed request | 1.64% → 0.31% | 294.9 → 261.2 |
| Home, music playing again | 41.67% → 16.62% | 332.0 → 344.9 |
| Information, second visit | 1.48% → 1.48% | 340.7 → 314.1 |
| Home, muted again | 18.34% → 9.21% | 321.8 → 311.0 |

Median CPU use fell in **4 of 4** home screen comparisons. Median private commit rose in **3 of 8** measured states. These counts use the rounded medians in the table. The measurements include the first visit to Information and a return visit later in the same session.

In a separate test, the menu player closed its audio context about **15.0 seconds** after we muted it. The playback position kept advancing. Unmuting resumed playback near the expected position. Closing the audio context does not guarantee an immediate decrease in <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows memory use. The launcher retries browser suspension if a pending request prevented the first attempt. During the first minimize and restore cycle, the launcher logged <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 suspension in **0 of 4** runs before the change and **4 of 4** afterward.

<details>
<summary>Sample ranges and test method</summary>

| Launcher state | Metric | Previous range | Updated range |
| --- | --- | --- | --- |
| Home, music playing | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| Home, music playing | Private commit (MiB) | 290.4–292.3 | 283.9–286.4 |
| Home, music muted | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Home, music muted | Private commit (MiB) | 281.9–285.8 | 277.7–284.4 |
| Information, 2–10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Information, 2–10 s | Private commit (MiB) | 309.8–427.4 | 356.9–423.5 |
| Information, 12–20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Information, 12–20 s | Private commit (MiB) | 298.9–342.7 | 301.1–329.6 |
| Minimized after a delayed request | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Minimized after a delayed request | Private commit (MiB) | 290.1–297.2 | 253.0–269.5 |
| Home, music playing again | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| Home, music playing again | Private commit (MiB) | 307.4–380.4 | 302.7–394.9 |
| Information, second visit | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Information, second visit | Private commit (MiB) | 326.8–391.4 | 312.9–316.9 |
| Home, muted again | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| Home, muted again | Private commit (MiB) | 313.6–331.4 | 307.5–316.4 |

The test used four pairs of runs, with each build going first twice. Each run used a new local profile. We measured each home state and the minimized window for 10 seconds. On the first visit to Information, we took two samples of 8 seconds each, from 2 to 10 seconds and from 12 to 20 seconds after the page opened. The first muted sample started 17 seconds after muting the player. To test the retry after minimizing the window, the script scheduled a simulated reply for 5.1 seconds later. After restoring the window, we confirmed that the simulated request had completed in under nine seconds. The 10-second sample began nine seconds after minimization.

After a second minimize and restore cycle, the script measured another 10 seconds in each state while playing music at home, reading Information and returning home with the music muted. These measurements started at least 95 seconds into the session. The last sample began 18 seconds after muting.

The first home screen sample started after a 16-second warm-up. <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows job accounting covered the launch command and its descendants, including short-lived processes that started and exited between checks. We subtracted the test process’s own CPU time. For private commit, we summed the private bytes of the launch command’s child processes and their descendants once per second. This excluded the command wrapper and the test process. We took the median for each run, then the median of those four results. Private commit differs from resident memory. These samples can miss short-lived processes and peaks. A rounded CPU reading of 0.00% does not rule out brief activity. Audio output was muted throughout. We checked the player state and the position in the track before and after each Home measurement, including both muted samples.

We ran each build from a separate, verified copy on an inactive <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows desktop to isolate pointer input. A window on the active desktop may use different resources. Background tasks and power conditions can affect the measurements, especially when ranges overlap. These results cannot predict game frame rates, total system CPU usage or battery life.

</details>


<details>
<summary>How much memory does the launcher use after switching pages?</summary>

In a separate stress test, we started each build twice and visited nine pages in every launcher language. We expanded all 113 entries in **Information** before returning to Home. We used the same PC and reduced motion in both builds. We did not force garbage collection.

| When we took the sample | Previous launcher (MiB) | Updated launcher (MiB) |
| --- | ---: | ---: |
| After 72 page visits | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| After 30 seconds on Home | 539.1–551.9 | 548.8–556.6 |
| After another 30 seconds minimized | 422.8–431.1 | 402.7–410.9 |
| 10 seconds after restoring the window | 468.1–477.0 | 475.6–481.8 |

Each range shows two observations of **private commit** across the launcher processes, including <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Private commit differs from both physical RAM use and video memory use. Both builds released memory after returning to Home. The updated build used more just after navigation and less while minimized. These brief checks cannot establish peak use or rule out a memory leak.

</details>

### What stays active after Play

*Earlier <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows build.* This test measured resident memory. It counted the browser processes while the launcher was open and the remaining shell during gameplay.

| State | Processes counted | Resident memory | CPU | GPU |
| --- | --- | --- | --- | --- |
| Visible home | Shell and six <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 processes | 388.5 MiB | 0.36% | 0.07% |
| Animated tab changes | Same seven processes | 486.0 MiB | 2.54% | 3.56% |
| Minimized after navigation | Same seven processes | 206.5 MiB | 0.03% | 0.00% |
| Playing | Shell alone, 12 samples | 24.8–25.9 MiB | — | — |
| Offline practice | Shell alone, 11 samples | 16.4–17.6 MiB | — | — |

The first three rows each cover one sampling window. The navigation test switched among Sound, Trophies, Controls and Display. In a separate launch test, the browser processes exited when the game started. The last two rows exclude the game and its helper. A dash means no value was recorded. Adding working sets can count shared pages more than once. These numbers cannot establish a minimum RAM requirement.

### Help content

In an earlier build, loading four help images on demand reduced the launcher entry document from 4,107,148 to 3,489,252 bytes. In seven isolated <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 samples using the same locale, median time to construct the help content went from 25.5 to 10.6 ms. These measurements exclude painting and do not measure total launcher startup. The full license texts remain searchable.

Another build reduced the entry document to 3,235,749 bytes by removing unused demo frames. The December 29 preview uses 3,872,216 bytes. It includes the expanded guide, updated translations, the developer profile and the supporter board. The earlier timing measurements do not cover these changes.

## Local storage

**Planning an import?** [Check temporary space first](Installation.md#archive-space-check). The figures below describe an existing library.

Logical file sizes in MiB, from one development library on December 15. Rows can include working data and overlapping content. The large PCSB00232 working tree is specific to this library. These values are not download sizes or minimum disk requirements.

| Edition | Base | Patch | Prepared with update |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

The December 29 internal preview contains **1,141 files** totaling about **2.28 GiB** by logical size. This includes six game runtimes and roughly 1.42 GiB of launcher web resources, most of which load on demand. You must supply the original game data and <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita system software separately. The total covers the preview folder only. The internal launcher also needs support files outside that folder to load profiles and prepare the game. Allow extra space for the original archive, temporary extraction, firmware, shader caches, and backups. Hard links can reduce the space used on disk.

## Network and repeatable tests

Prepared local play runs on your PC without a dedicated <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified server. The launcher can download system software from <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony and fetch the [supporter list](TECHNOLOGY.md#local-data-and-network-access) from <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. This build has no update repository configured. External guides open in your browser. [Multiplayer](ROADMAP.md#multiplayer) is planned, with no confirmed launch date. No server resource measurements are available.

Record title ID, patch, build, driver, resolution, cap, VSync and power mode. Warm the shaders and repeat one route twice. At 30 FPS a frame has 33.3 ms, at 60 FPS about 16.7 ms. Change only one setting per comparison. Use the reporting form in the community guide.

---

[Start here](../README.md#start-here) · [Compare graphics settings](PLAYER.md#graphics-and-performance) · [Share measurements](Community.md)

---

<sub>[↑ Back to 📊 Testing](README.md#testing) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
