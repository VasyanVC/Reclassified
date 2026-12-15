<p align="center"><img src="docs/cover.svg" width="100%" alt="Reclassified"></p>

<p align="center"><strong>Reclassified</strong> brings <strong>Call of Duty: Black Ops Declassified</strong> from PlayStation Vita to Windows through static recompilation.</p>

<p align="center">By&nbsp;&nbsp;<a href="https://github.com/VasyanVC"><img src="https://avatars.githubusercontent.com/u/346879793?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;&nbsp;VasyanVC</a> &nbsp;&nbsp;with&nbsp;&nbsp;<a href="https://github.com/TheLostPantheon"><img src="https://avatars.githubusercontent.com/u/23112860?s=80" width="26" height="26" align="absmiddle" alt="TheLostPantheon"/></a>&nbsp;&nbsp;<a href="https://github.com/TheLostPantheon/nativ">Project&nbsp;Nativ</a> &emsp;·&emsp; AI&nbsp;assistance&nbsp;&nbsp;&nbsp;<a href="https://github.com/zai-org"><img src="https://avatars.githubusercontent.com/u/223098841?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;&nbsp;GLM&nbsp;(Z.ai)</a> &emsp;&nbsp; <a href="https://github.com/deepseek-ai"><img src="https://avatars.githubusercontent.com/u/148330874?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;&nbsp;DeepSeek</a> &emsp;&nbsp; <a href="https://github.com/openai"><img src="https://avatars.githubusercontent.com/u/14957082?s=80" width="26" height="26" align="absmiddle" alt="OpenAI"/></a>&nbsp;&nbsp;<a href="https://github.com/openai/codex">Codex</a></p>

> **In development · No public build yet.** Bugs are possible. The ZIP contains documentation and project resources. The internal Windows build requires your own copy of the game and PS Vita system software 3.74.

## Start here

| I want to… | Go to |
| --- | --- |
| **Set up the game** | [Choose my edition](#compatibility) · [Install and launch](docs/Installation.md) |
| **Customize play** | [Player guide](docs/PLAYER.md) · [Find a setting](docs/Settings.csv) · [Move my profile](docs/Profiles.md) |
| **Get help** | [Support](SUPPORT.md) · [Ask the community](docs/Community.md) |
| **Follow development** | [Test history](CHANGELOG.md) · [Roadmap](docs/ROADMAP.md) · [Contribute](CONTRIBUTING.md) |

**[Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)** · **[Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)** · [Find reports](docs/Reports.md#find-an-existing-report) · [Known limits](docs/Feedback.md#known-limits-and-test-gaps)

## Compatibility

**Windows x64** · 8 GB system RAM · Vulkan · WebView2. See [PC requirements](docs/Installation.md#requirements) for hardware limits and [platform plans](docs/ROADMAP.md#desktop-ports) for Linux, Apple Silicon and Nintendo Switch.

Match the title ID on your copy, then select a version for its checklist. Version 1.02 requires the 1.00 base and the update for the same ID.

| Title ID | Game languages | Setup |
| --- | --- | --- |
| PCSB00232 | Russian, Polish | [1.00](docs/Setup.md#pcsb00232-100) · [1.02](docs/Setup.md#pcsb00232-102) |
| PCSE00097 | English (US) | [1.00](docs/Setup.md#pcse00097-100) · [1.02](docs/Setup.md#pcse00097-102) |
| PCSB00213 | English (UK), German, French, Italian, Spanish | [1.00](docs/Setup.md#pcsb00213-100) · [1.02](docs/Setup.md#pcsb00213-102) |
| PCSG00135 | Japanese | [1.00](docs/Setup.md#pcsg00135-100) · [1.02](docs/Setup.md#pcsg00135-102) |

All eight combinations passed package checks. A recorded test reached Operation 1 on **PCSB00232 1.02**. Full campaign coverage is still open. [Edition details](docs/Editions.md) · [Benchmarks](docs/Performance.md)

## What changes on PC

- **[Controls and overlay](docs/PLAYER.md#controls)** — Remap keyboard, mouse and controller actions. Choose your own overlay shortcut to adjust settings during a mission.
- **[Graphics and HUD](docs/PLAYER.md#graphics-and-performance)** — Set render resolution independently of window size, compare frame times and save custom HUD layouts.
- **[Player profiles](docs/Profiles.md#local-trophies)** — Share one installation while keeping saves, preferences and progress toward 34 local trophies separate. PlayStation trophy sync and official online services are unavailable.

## About the project

Reclassified is an independent project. This repository contains no game files, firmware, keys or translated game executable. Activision and Sony are not affiliated with the project.

[How it works](docs/TECHNOLOGY.md) · [Credits and profiles](docs/Projects.md#credits) · [AI disclosure](docs/AI.md) · [Rights and licenses](docs/Rights.md) · [Automation license](docs/Rights.md#repository-license) · [Security](SECURITY.md)
