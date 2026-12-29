# Development roadmap

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🧩 Project reference](README.md#project-reference)</sub>

**Windows x64 is the only platform in internal testing.** No release dates have been announced. Use the table to find a task by status. Task numbers identify items and do not indicate release order.

[📋 Table by area](https://github.com/users/VasyanVC/projects/1/views/1) · [📌 Board by status](https://github.com/users/VasyanVC/projects/1/views/2) · [🗺️ Platforms](#platform-sequence) · [🌐 Multiplayer](#multiplayer) · [Test history](../CHANGELOG.md#test-results)

| Status | What it means | Jump to a task |
| --- | --- | --- |
| ✅ **Verified** | The named check has recorded results. | [Windows package](#1-verify-the-windows-x64-package) · [Editions](#2-check-four-editions-at-two-versions) · [Benchmarks](#3-compare-operation-1-benchmarks) |
| 🔎 **To verify** | Testing or review is still needed. | [8 GB RAM](#4-benchmark-a-pc-with-8-gb-ram) · [Vibration](#5-test-physical-controller-vibration) · [Playthroughs](#6-complete-playthroughs-by-region) · [Release review](#10-review-distribution-rights-and-package-contents) |
| 🗓️ **Planned** | A platform is under consideration. | [Linux](#7-evaluate-linux-x86-64) · [macOS](#8-evaluate-macos-on-apple-silicon) · [Nintendo Switch](#9-assess-the-original-nintendo-switch) · [Android](#11-plan-the-android-port) |

💭 **Tentative** · [Wii U](#after-android) is a possibility after Android. No work is scheduled.

## Multiplayer

🌐 **Planned for early to mid-2027.** This is the current development target shown on the launcher home screen. The timing may change. The Windows build currently supports local play. There is no confirmed start date, list of online modes or supported matchmaking service.

This plan does not include a promise to restore the original servers, PlayStation sign-in or trophy synchronization. [Network access today](TECHNOLOGY.md#local-data-and-network-access) · [Offline practice](Profiles.md#offline-practice-and-local-records)

## Platform sequence

```mermaid
flowchart TD
    W["Windows x64 · Internal testing"] --> L["Linux x86-64"]
    W --> M["macOS · Apple Silicon"]
    L --> S["Original Nintendo Switch"]
    M --> S
    S --> A["Android"]
    A -.-> U["Wii U · Tentative"]
```

Linux and macOS are the next targets. Once both desktop ports are complete, we plan to evaluate the original Nintendo Switch. Android comes next. The dotted line marks a possibility, not a scheduled release.

<sub>[Platform requirements](Installation.md#platforms) · [Recorded results](Performance.md) · [Known limitations](Feedback.md#known-limits-and-test-gaps)</sub>

[Suggest an improvement](Feedback.md#suggest-an-improvement) · [Open proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Most discussed proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Current build

### 1 Verify the Windows x64 package

**Verified** · Windows

The internal installation passed file verification, launcher startup and entry into the game on the test PC. The [preview folder depends on other files](Installation.md#first-launch). A clean installation is still part of the [release review](#10-review-distribution-rights-and-package-contents).

[Evidence and context](../CHANGELOG.md#test-results)

### 2 Check four editions at two versions

**Verified** · Editions

All eight combinations passed package and [launch checks](Editions.md#launch-checks). Full playthroughs are tracked separately.

[Evidence and context](../README.md#compatibility)

### 3 Compare Operation 1 benchmarks

**Verified** · Performance

Separate recorded frame times from minimum requirements and other missions.

[Evidence and context](Performance.md)

## PC validation

### 4 Benchmark a PC with 8 GB RAM

**To verify** · Performance

Repeat the same route after shader warm-up. Measure the 99th percentile frame time, 1% low FPS, and memory use. Use [the same scene and test conditions](Comparison.md#compare-two-runs) for each run.

[Evidence and context](Performance.md) · [Related task 3](#3-compare-operation-1-benchmarks)

### 5 Test physical controller vibration

**To verify** · Controls

Check detection, button prompts and feedback on physical hardware.

[Evidence and context](PLAYER.md#controls) · [Related task 1](#1-verify-the-windows-x64-package)

### 6 Complete playthroughs by region

**To verify** · Editions

Record the edition, patch, operation and reproducibility for each run.

[Evidence and context](Installation.md) · [Related task 2](#2-check-four-editions-at-two-versions)

## Desktop ports

### 7 Evaluate Linux x86-64

**Planned** · Platforms

Start with Ubuntu 24.04 LTS. Check Vulkan, profile paths and input.

[Evidence and context](Installation.md#platforms)

### 8 Evaluate macOS on Apple Silicon

**Planned** · Platforms

Test the ARM64 build with Metal on an M1 Mac. The minimum macOS version has yet to be determined.

[Evidence and context](Installation.md#platforms)

## After the Linux and macOS ports

### 9 Assess the original Nintendo Switch

**Planned** · Platforms

Once the Linux and macOS ports are complete, assess memory requirements, graphics, input, and distribution terms for the original Nintendo Switch.

[Evidence and context](Installation.md#platforms) · [Related task 7](#7-evaluate-linux-x86-64) · [Related task 8](#8-evaluate-macos-on-apple-silicon)

## After Nintendo Switch

### 11 Plan the Android port

**Planned** · Platforms

We plan to work on Android after the Nintendo Switch port. Device support, system requirements, and a release date have yet to be determined.

[Platform overview](Installation.md#platforms) · [Related task 9](#9-assess-the-original-nintendo-switch)

## After Android

**Tentative** · Wii U

We may consider a Wii U port once the Android port is complete. There is no commitment to develop or release a Wii U version.

## Before release

### 10 Review distribution rights and package contents

**To verify** · Release

Check each file’s origin, license, source requirements and privacy implications. On a clean Windows PC, use only the proposed distribution and the player’s own game and system software. Verify first launch, profile creation, preparation, Play and return without access to the development folders. No public release date has been set.

[Evidence and context](Rights.md)

---

[Start here](../README.md#start-here) · [Test results](../CHANGELOG.md#test-results) · [Test history](../CHANGELOG.md)

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
