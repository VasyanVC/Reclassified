# Performance and resource use

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [📊 Testing](README.md#testing)</sub>

## Choose a test

| Test | What it shows | Scope |
| --- | --- | --- |
| 🔋 [Radeon on battery](#radeon-campaign) | Frame times at mission entry | Ten missions, one baseline |
| 🔌 [Radeon on AC power](#plugged-in-retests) | Variation between runs | Missions 1 and 7 |
| 🔁 [Repeatability](#mission-7-repeatability) | Whether lower memory use persisted | Mission 7, three runs |
| 💡 [Lighting comparison](#mission-1-lighting-test) | Average and slow frames after a rendering change | Mission 1, two pairs |
| 💻 [GeForce RTX 4060 Laptop GPU](#operation-1) | Frame rates at two settings presets | Historical Operation 1 test |

*Start by [matching your hardware](Installation.md#compare-your-pc). Results from different GPUs, power modes, and builds are not directly comparable.*

<sub>[Compare two runs](Comparison.md) · [Overlay](#overlay-cost) · [Launcher](#launcher-measurements) · [Storage](#local-storage)</sub>

**How much memory does the launcher use?** On one Windows laptop, the launcher and its browser processes used 388.5 MiB while the home screen was open. The browser processes closed during gameplay. The remaining launcher shell used 24.8–25.9 MiB, excluding the game and helper. [See the process breakdown](#launcher-measurements).

**Did a new build change how the game runs?** [Compare the same scene twice](Comparison.md) and record the last build that worked. A single slow frame is worth investigating, but it does not identify a regression.

## Radeon campaign

December 15, 2026 · PCSB00232 · Windows laptop on battery · Ryzen 5 7535HS · integrated AMD Radeon Graphics · Vulkan · 1920 × 1080

**15.24 FPS** across 2,400 frames · **65.61 ms** per frame · **6 frames** within the 16.67 ms target.

The updated build averaged less than 60 FPS in every mission tested. The measurements cover only the first few moments of ten missions. They do not establish that the missions can be completed. The [earlier Operation 1 test](#operation-1) used a different graphics processor and sampling window.

![Mean and 99th percentile frame times. Mean intervals range from 56.7 to 80.6 ms.](Campaign.svg)

[Explore all 11 samples](Campaign.csv) · [Compare your own runs](Comparison.md#compare-two-runs)

**Reading the chart.** Each dot shows the average interval. The white mark shows p99, the frame time at or below which 99% of the samples fell. Level IDs follow the capture order. A longer line means slower frames stand out more from the average.

<details>
<summary>Find one mission or compare the two builds</summary>

Open the CSV on GitHub and filter for <code>Mission_01</code>. Select a row number to share that measurement. Filter for <code>Updated</code> to exclude the baseline.

Only the first mission has a baseline in this battery test. Its average moved from 12.391 to 12.411 FPS while p99 rose from 116.735 to 118.321 ms. One run per build with slightly different workloads cannot establish a speedup or a regression.

</details>

<details>
<summary>Test conditions and measurement limits</summary>

- The executable SHA-256 prefixes are <code>2e8afce3</code> (baseline) and <code>acc91ec3</code> (updated). Both ran directly with an isolated profile, muted audio, skipped movies and networking disabled.
- Both used FIFO presentation, 2× render scale, SMAA level 2 and 16× anisotropic filtering. FSR and frame generation were off.
- Each entry covers frames 2201–2440. The window ends before a later retry screen on the first route. Each new game frame counts once. Overall FPS divides the frame count by total elapsed time.
- The CSV includes the frame count within budget, GPU 3D utilization and process resident memory in MiB. GPU utilization alone cannot identify the cost of a specific effect.

</details>

## Plugged-in retests

December 15, 2026 · PCSB00232 · Ryzen 5 7535HS · integrated Radeon · AC power · 2× render scale · SMAA level 2 · 1920 × 1080 window. Each run sampled 240 frames. Compare across a row. The [battery samples](#radeon-campaign) used a separate baseline.

| Mission | Baseline FPS | Updated FPS | Repeat FPS | Within 16.67 ms across all three runs |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 of 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 of 720 |

**Mission 7** ran faster in both updated samples. **Mission 1** had different combat and camera movement. Its first updated run had a worse p95 frame time (118.38 ms versus 100.25 ms). Neither route sustained 60 FPS. These short tests cannot predict performance across the campaign or battery life.

[Compare your own runs](Comparison.md#compare-two-runs) · [Report a regression](Reports.md#did-it-work-before)

### Mission 7 repeatability

**December 15, 2026 · Separate AC power test** · PCSB00232 · Ryzen 5 7535HS · integrated Radeon · Vulkan

Each run sampled 240 consecutive frames at the start of Mission 7 with scripted input and a warm shader cache. These runs used a separate baseline. Compare the three columns below with each other, not with the earlier mission samples.

| Metric | Baseline | Final build | Same build, repeated |
| --- | ---: | ---: | ---: |
| 🎞️ Average FPS | 15.35 | 15.55 | 15.51 |
| Mean frame time | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th percentile frame time | 71.94 ms | 67.92 ms | 67.42 ms |
| GPU 3D utilization | 99.25% | 99.04% | 98.93% |
| Process working set | 2,707 MiB | 2,559 MiB | 2,716 MiB |

**What changed?** The two final runs averaged **15.53 FPS** together. Both missed the 16.67 ms frame budget for 60 FPS. The lower memory use in the first run did not carry over to the repeat. The camera ended at a different angle on the repeat, so these results do not establish a general speedup.

[How to compare builds](Comparison.md#compare-two-runs) · [Battery test chart](#radeon-campaign)

## Mission 1 lighting test

**December 15, 2026 · Windows x64 · PCSB00232** · Ryzen 5 7535HS · integrated Radeon · Vulkan FIFO · 2× render scale · SMAA level 2

Each run sampled 240 frames at the start of the first mission. The graphics settings and input sequence stayed the same. The number of draw calls varied slightly. The second pair ran in reverse order, with the updated build first.

| GPU fence tracing | Average FPS | Mean frame time | p95 frame time | p99 frame time |
| --- | ---: | ---: | ---: | ---: |
| On | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Off | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Read each row from baseline to updated build.** Lower frame times are better. The average improved in both pairs, but with tracing off, the 95th percentile rose by 4.45 ms. Neither updated run produced a frame within the 16.67 ms budget for 60 FPS.

<sub>The 15.24 FPS result with tracing off and the [ten-mission battery average](#radeon-campaign) round to the same value. They come from different tests.</sub>

## Operation 1

Historical Windows test, December 6, 2026. Build 40124763, 2× render scale, FIFO presentation, 60 FPS target. The test covered 42 runs across 18 settings combinations. Each run measured frames 2201–2800, giving 25,200 frames overall. The comparison below selects the two endpoints. The recorded project laptop has a Ryzen 5 7535HS, RTX 4060 Laptop GPU with 8 GB VRAM, 16 GB RAM and Windows 11 Pro. No 8 GB system benchmark is available.

Each cell is the median of the individual run results. The 1% low reflects slow frames. Within a run, p99 is the frame time at or below which 99% of the samples fell. RSS measures resident process memory. System CPU includes other processes. These figures are for the game scene, not the standalone launcher.

| Scene settings | Runs | FPS | 1% low | p99 ms | System CPU | GPU 3D | RSS MiB | Dedicated GPU MiB |
|---|---|---|---|---|---|---|---|---|
| Highest | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Lowest | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

The highest setting ranged from 57.41 to 60.00 FPS across five runs. Its weakest 1% low was 16.02 FPS. The two presets had different sample counts and were capped. This does not show that higher quality is faster.

## Overlay cost

### Repeated title-screen test

December 15, 2026 · PCSB00232 1.02 · updated Windows build · 960 × 544 · FIFO · muted audio · AC power. On the Ryzen 5 7535HS laptop, the tester alternated between the title screen and the Trophies panel twice. Each state averages two windows of about 12 seconds. Sampling skipped four seconds after each toggle.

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

### What stays active after Play

| State | Processes counted | Resident memory | CPU | GPU |
| --- | --- | --- | --- | --- |
| Visible home | Shell and six WebView2 processes | 388.5 MiB | 0.36% | 0.07% |
| Animated tab changes | Same seven processes | 486.0 MiB | 2.54% | 3.56% |
| Minimized after navigation | Same seven processes | 206.5 MiB | 0.03% | 0.00% |
| Playing | Shell alone, 12 samples | 24.8–25.9 MiB | — | — |
| Offline practice | Shell alone, 11 samples | 16.4–17.6 MiB | — | — |

The first three rows are single sampling windows. Navigation switched among Sound, Trophies, Controls and Display. In a separate launch test, the browser processes exited after handoff. The last two rows exclude the game and its helper. A dash means no value is reported. Working sets can include shared pages. These figures are unsuitable for estimating minimum system RAM by addition.

### Help content

Loading four help images on demand reduced the launcher entry document from 4,107,148 to 3,489,252 bytes. In seven isolated WebView2 samples using the same locale, median time to construct the help content went from 25.5 to 10.6 ms. These measurements exclude painting and do not measure total launcher startup. The full license texts remain searchable.

A later package reduced the entry document again to 3,235,749 bytes by leaving out unused demonstration frames. The earlier timing measurements do not apply to that change.

## Local storage

**Planning an import?** [Check temporary space first](Installation.md#archive-space-check). The figures below describe an existing library.

Logical file sizes in MiB, from one development library on December 15. Rows can include working data and overlapping content. The large PCSB00232 working tree is specific to this library. These values are not download sizes or minimum disk requirements.

| Edition | Base | Patch | Prepared with update |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

The private preview manifest covers 135 files totaling 936.0 MiB across multiple runtimes and tools. Keep extra room for the original archive, temporary extraction, firmware, shader caches and backups. Hard links can reduce physical usage. Do not sum these columns to estimate the size of one release.

## Network and repeatable tests

Prepared local play requires no dedicated Reclassified server. Firmware retrieval uses Sony, configured release checks use GitHub and external trophy guides open in the browser. The game runs on your PC. There is no measured hosting budget or supported online matchmaking service.

Record title ID, patch, build, driver, resolution, cap, VSync and power mode. Warm the shaders and repeat one route twice. At 30 FPS a frame has 33.3 ms, at 60 FPS about 16.7 ms. Change only one setting per comparison. Use the reporting form in the community guide.

---

[Start here](../README.md#start-here) · [Compare graphics settings](PLAYER.md#graphics-and-performance) · [Share measurements](Community.md)

---

<sub>[↑ Back to 📊 Testing](README.md#testing) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
