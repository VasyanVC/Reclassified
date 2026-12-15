<p align="center"><a href="https://github.com/VasyanVC/Reclassified"><img src="docs/cover.svg" width="100%" alt="Reclassified project on GitHub"></a></p>

<p align="center"><strong>Reclassified</strong> is a free, unofficial, non-commercial project to bring <strong>Call of Duty: Black Ops Declassified</strong>, originally released on PlayStation Vita, to new platforms through static recompilation.</p>

<p align="center">By&nbsp;&nbsp;<a href="https://github.com/VasyanVC"><img src="https://avatars.githubusercontent.com/u/346879793?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;VasyanVC</a> &nbsp;with&nbsp;&nbsp;<a href="https://github.com/TheLostPantheon/nativ"><img src="https://avatars.githubusercontent.com/u/23112860?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;Project&nbsp;Nativ</a> &nbsp;|&nbsp; AI&nbsp;assistance:&nbsp;&nbsp;<a href="https://github.com/zai-org"><img src="https://avatars.githubusercontent.com/u/223098841?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;GLM&nbsp;(Z.ai)</a>&#8239;, &nbsp;<a href="https://github.com/deepseek-ai"><img src="https://avatars.githubusercontent.com/u/148330874?s=80" width="26" height="26" align="absmiddle" alt=""/>&nbsp;DeepSeek</a>&#8239;, and&nbsp;&nbsp;<a href="https://github.com/codex"><img src="https://avatars.githubusercontent.com/u/267193182?s=80" width="26" height="26" align="absmiddle" alt="Codex agent"/></a>&nbsp;<a href="https://github.com/openai/codex">Codex</a></p>

> **In development · No public build yet.** The repository ZIP contains documentation and project resources only.<br>
> **Game and firmware not included.** Bring [your own legally purchased copy of the game](docs/Installation.md#1-identify-your-copy). [Official, unmodified PS Vita system software](docs/Installation.md#4-set-up-system-software) · verified versions **3.74 or later** (currently **3.74 only**).

## Start here

| I want to… | Quick links · [All guides](docs/README.md) |
| --- | --- |
| 🎮 **Set up the game** | [Choose my edition](#compatibility) · [Install and launch](docs/Installation.md) |
| 🎛️ **Customize play** | [Player guide](docs/PLAYER.md) · [Find a setting](docs/Settings.csv) · [Move my profile](docs/Profiles.md) |
| 🛟 **Get help** | [Troubleshoot by symptom](SUPPORT.md#troubleshoot-by-symptom) · [FAQ](SUPPORT.md#faq) · [Ask the community](docs/Community.md) |
| 🧭 **Follow development** | [Roadmap](docs/ROADMAP.md) · [Project board](https://github.com/users/VasyanVC/projects/1/views/2) · [Test history](CHANGELOG.md) · [Contribute](CONTRIBUTING.md) |

🐞 **[Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)** · 💡 **[Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)** · [Find reports](docs/Reports.md#find-an-existing-report) · [Known limits](docs/Feedback.md#known-limits-and-test-gaps)

## Compatibility

**Current development build** · [Windows x64](docs/Installation.md#requirements) · 8 GB RAM · Vulkan · WebView2. [Planned platforms](docs/ROADMAP.md#desktop-ports) include Linux, macOS on Apple Silicon and Nintendo Switch.

Match the title ID on your copy, then select a version for its checklist. **1.00** requires no game patch. For **1.02**, add the [official game update](docs/Installation.md#updates) for the same title ID.

| Title ID | Game languages | Setup |
| --- | --- | --- |
| PCSB00232 | Russian, Polish | [1.00](docs/Setup.md#pcsb00232-100) · [1.02](docs/Setup.md#pcsb00232-102) |
| PCSE00097 | English (US) | [1.00](docs/Setup.md#pcse00097-100) · [1.02](docs/Setup.md#pcse00097-102) |
| PCSB00213 | English (UK), German, French, Italian, Spanish | [1.00](docs/Setup.md#pcsb00213-100) · [1.02](docs/Setup.md#pcsb00213-102) |
| PCSG00135 | Japanese | [1.00](docs/Setup.md#pcsg00135-100) · [1.02](docs/Setup.md#pcsg00135-102) |

✅ **8 of 8 package checks passed.** A recorded test reached Operation 1 on **PCSB00232 1.02**. *Full playthroughs remain unverified.*

<sub>[Edition details](docs/Editions.md) · [Compatibility table](docs/Compatibility.csv) · [Benchmarks](docs/Performance.md)</sub>

## What changes on PC

| Feature | What you can do |
| --- | --- |
| 🎮 **[Controls](docs/PLAYER.md#controls)** | Remap keyboard, mouse and controller actions. Choose your own [overlay shortcut](docs/PLAYER.md#in-game-overlay) to adjust settings during a mission. |
| 🖥️ **[Graphics](docs/PLAYER.md#graphics-and-performance)** | Set render resolution independently of window size, compare frame times and save [custom HUD layouts](docs/PLAYER.md#hud-editor). |
| 🏆 **[Profiles](docs/Profiles.md)** | Share one installation while keeping saves, preferences and progress toward [34 local trophies](docs/Profiles.md#local-trophies) separate. |

<sub>PlayStation trophy sync and official online services are unavailable.</sub>

## About the project

Built on [Project Nativ](https://github.com/TheLostPantheon/nativ). The game code is [recompiled ahead of time](docs/TECHNOLOGY.md#launch-diagram). The launcher selects the runtime that matches your copy. This repository contains no game updates, keys or recompiled game executable. Reclassified is independent of Activision and Sony.

[How it works](docs/TECHNOLOGY.md) · [Credits and profiles](docs/Projects.md#credits) · [AI disclosure](docs/AI.md) · [Rights and licenses](docs/Rights.md) · [Automation license](docs/Rights.md#repository-license) · [Security](SECURITY.md)
