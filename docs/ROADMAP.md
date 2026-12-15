# Development roadmap

[Reclassified](../README.md#start-here) / Follow development

Windows x64 is the current development platform. Linux and Apple Silicon are planned before the original Nintendo Switch. No release dates are set. These are local tracking numbers, not GitHub issues.

[Suggest an improvement](Feedback.md#suggest-an-improvement) · [Open proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Most discussed proposals](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

[Verified results](../CHANGELOG.md#test-results) · [Desktop ports](#desktop-ports) · [Release review](#before-release)

## Current build

### 1 Verify the Windows x64 package

**Verified** · Windows

Check package integrity, launcher startup and entry into the game on the test PC.

[Evidence and context](../CHANGELOG.md#test-results)

### 2 Check four editions at two versions

**Verified** · Editions

All eight combinations passed package checks. Full playthroughs are tracked separately.

[Evidence and context](../README.md#compatibility)

### 3 Compare Operation 1 benchmarks

**Verified** · Performance

Separate recorded frame times from minimum requirements and other missions.

[Evidence and context](Performance.md)

## PC validation

### 4 Benchmark a PC with 8 GB RAM

**To verify** · Performance

Repeat the same route after shader warm-up. Measure p99, 1% lows and memory use.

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

Test ARM64 and Metal on M1. Minimum OS and release timing remain open.

[Evidence and context](Installation.md#platforms)

## After desktop ports

### 9 Assess the original Nintendo Switch

**Planned** · Platforms

Evaluate memory, graphics, input and distribution terms after desktop work.

[Evidence and context](Installation.md#platforms) · [Related task 7](#7-evaluate-linux-x86-64) · [Related task 8](#8-evaluate-macos-on-apple-silicon)

## Before release

### 10 Review distribution rights and package contents

**To verify** · Release

Verify licenses, source obligations, private data and provenance for each file. No public release date has been set.

[Evidence and context](Rights.md)

---

[Start here](../README.md#start-here) · [Test results](../CHANGELOG.md#test-results) · [Test history](../CHANGELOG.md)
