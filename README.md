<p align="center"><a href="https://github.com/VasyanVC/Reclassified"><img src="docs/cover.svg" width="100%" alt="Reclassified project on GitHub"></a><br><a href="https://github.com/TheLostPantheon/nativ"><picture><source media="(max-width: 700px)" srcset="docs/nativ-small.svg"><img src="docs/nativ.svg" width="31%" alt="Reclassified is built on Project Nativ · TheLostPantheon/nativ"></picture></a><a href="https://github.com/VasyanVC"><picture><source media="(max-width: 700px)" srcset="docs/vasyanvc-small.svg"><img src="docs/vasyanvc.svg" width="36%" alt="VasyanVC · From Russia with Love · github.com/VasyanVC"></picture></a><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="docs/boosty-small.svg"><img src="docs/boosty.svg" width="33%" alt="Support the project on Boosty · boosty.to/vasyanvc"></picture></a></p>

<p align="center"><strong>Reclassified</strong> is an unofficial, non-commercial project built on <a href="https://github.com/TheLostPantheon/nativ">Project Nativ</a>.<br>It uses static recompilation to bring the original PlayStation Vita version of <strong>Call of Duty: Black Ops Declassified</strong> to multiple platforms.</p>

<p align="center">By&nbsp;&nbsp;<a href="https://github.com/VasyanVC"><img src="docs/author-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;VasyanVC</a> &#8201;with&#8201; <a href="https://github.com/TheLostPantheon/nativ"><img src="docs/nativ-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;Project&nbsp;Nativ</a> &#8201;|&#8201; AI&nbsp;assistance:&nbsp;<a href="https://github.com/zai-org"><img src="docs/glm-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;GLM</a> (<a href="https://zcode.z.ai/en"><img src="docs/zcode-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;ZCode</a>)&#8239;, <a href="https://github.com/deepseek-ai"><img src="docs/deepseek-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;DeepSeek</a> (<a href="https://opencode.ai/docs/"><img src="docs/opencode-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;OpenCode</a>)&#8239;, and&nbsp;<a href="https://chatgpt.com/"><img src="docs/chatgpt-mini.svg" width="21" height="21" align="absmiddle" alt=""/>&nbsp;ChatGPT</a> (<a href="https://github.com/codex"><img src="docs/codex-mini.svg" width="21" height="21" align="absmiddle" alt="Codex agent"/></a>&nbsp;<a href="https://github.com/openai/codex">Codex</a>)</p>

> [!IMPORTANT]
> **No public build yet.** Only the Windows x64 build is in internal testing. The repository ZIP contains documentation and project resources only. [What can I download?](SUPPORT.md#faq)
>
> **Game and firmware not included.** Use [your own legally purchased copy of the game](docs/Installation.md#1-identify-your-copy) and [official, unmodified PS Vita system software](docs/Installation.md#4-set-up-system-software). The target is *3.74 or later*. This build accepts **3.74 only**.

## Start here

| I want to… | Quick links · [All guides](docs/README.md) |
| --- | --- |
| 🎮 **Set up the game** | [Choose my edition](#compatibility) · [Install and launch](docs/Installation.md) |
| 🎛️ **Customize play** | [Player guide](docs/PLAYER.md) · [Find a setting](docs/Settings.csv) · [Move my profile](docs/Profiles.md) |
| 🛟 **Get help** | [Troubleshoot by symptom](SUPPORT.md#troubleshoot-by-symptom) · [FAQ](SUPPORT.md#faq) · [Ask the community](docs/Community.md) |
| 🧭 **Follow development** | [Roadmap](docs/ROADMAP.md) · [Project board](https://github.com/users/VasyanVC/projects/1/views/2) · [Test history](CHANGELOG.md) · [Contribute](CONTRIBUTING.md) |

🐞 **[Report a bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)** · 💡 **[Suggest an improvement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)** · [Find reports](docs/Reports.md#find-an-existing-report) · [Known limits](docs/Feedback.md#known-limits-and-test-gaps)

## Compatibility

<img src="docs/windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **[Windows requirements](docs/Installation.md#requirements)** · 8 GB RAM test target · Vulkan · WebView2

| Platform | Status | Test results and plans |
| --- | --- | --- |
| <img src="docs/windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **Windows x64** | Internal build | [Windows 11 tests](docs/Performance.md#operation-1) used a PC with 16 GB of RAM. [Testing with 8 GB](docs/ROADMAP.md#4-benchmark-a-pc-with-8-gb-ram) is still pending. |
| <img src="docs/linux-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **Linux x86-64** | Planned | [Ubuntu 24.04 LTS with Vulkan](docs/ROADMAP.md#7-evaluate-linux-x86-64) is the first target. |
| <img src="docs/macos-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **macOS** | Planned | [Apple Silicon with Metal](docs/ROADMAP.md#8-evaluate-macos-on-apple-silicon) is the first target. |
| <img src="docs/nintendoswitch-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **Nintendo Switch** | Planned | We plan to evaluate the [original Nintendo Switch](docs/ROADMAP.md#9-assess-the-original-nintendo-switch) after completing the Linux and macOS ports. |
| <img src="docs/android-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **Android** | Planned | Work on [Android](docs/ROADMAP.md#11-plan-the-android-port) is planned after the Nintendo Switch port. |
| <img src="docs/wiiu-mini.svg" width="20" height="20" align="absmiddle" alt=""/> **Wii U** | Tentative | A [Wii U port](docs/ROADMAP.md#after-android) is a possibility after Android. |

<sub>No release dates have been announced. [Development sequence](docs/ROADMAP.md#platform-sequence) · [Platform details](docs/Installation.md#platforms) · [Test history](CHANGELOG.md#test-results)</sub>

**Choose your edition** · Match the title ID or [look up your language](docs/Editions.md#find-a-game-language). Select **1.00** for the base game or **1.02** for the base game plus its [matching update](docs/Installation.md#updates).

| Title ID | Game languages | Setup |
| --- | --- | --- |
| PCSB00232 | Russian, Polish | [1.00](docs/Setup.md#pcsb00232-100) · [1.02](docs/Setup.md#pcsb00232-102) |
| PCSE00097 | English | [1.00](docs/Setup.md#pcse00097-100) · [1.02](docs/Setup.md#pcse00097-102) |
| PCSB00213 | English, German, French, Italian, Spanish | [1.00](docs/Setup.md#pcsb00213-100) · [1.02](docs/Setup.md#pcsb00213-102) |
| PCSG00135 | Japanese | [1.00](docs/Setup.md#pcsg00135-100) · [1.02](docs/Setup.md#pcsg00135-102) |

✅ **[All 8 edition and version combinations passed launch and return checks](docs/Editions.md#launch-checks).** A separate test reached Operation 1 on **PCSB00232 1.02**. *Full playthroughs remain unverified.*

<sub>[Edition details](docs/Editions.md) · [Compatibility table](docs/Compatibility.csv) · [Benchmarks](docs/Performance.md)</sub>

## What changes on PC

| Feature | What you can do |
| --- | --- |
| 🎮 **[Controls](docs/PLAYER.md#controls)** | Remap keyboard, mouse and controller actions. Choose your own [overlay shortcut](docs/PLAYER.md#in-game-overlay) to adjust settings during a mission. |
| 🖥️ **[Graphics](docs/PLAYER.md#graphics-and-performance)** | Compare resolution scaling and [AMD FSR](docs/PLAYER.md#amd-fsr), check frame times and save [custom HUD layouts](docs/PLAYER.md#hud-editor). |
| 🏆 **[Profiles](docs/Profiles.md)** | Share one installation while keeping saves, preferences and progress toward [34 local trophies](docs/Profiles.md#local-trophies) separate. |

<sub>🌐 [Multiplayer](docs/ROADMAP.md#multiplayer) is planned for early to mid-2027. The timing may change. PlayStation trophy sync and official online services are unavailable.</sub>

## About the project

I’m [VasyanVC](https://github.com/VasyanVC), a solo developer based in Sevastopol, Crimea. I’m between 20 and 35 years old. I studied economics and finance. Reclassified is my first project. [Meet the developer](docs/Projects.md#developer) · [Support the project on Boosty](https://boosty.to/vasyanvc)

[Project Nativ translates the game code ahead of time](docs/TECHNOLOGY.md#launch-diagram). Your title ID and game version determine which runtime the launcher selects. This repository contains no game files, updates, keys or recompiled game executable. Reclassified is independent of Activision and Sony.

[How it works](docs/TECHNOLOGY.md) · [Credits and profiles](docs/Projects.md#credits) · [AI disclosure](docs/AI.md) · [Rights and licenses](docs/Rights.md) · [Automation license](docs/Rights.md#repository-license) · [Security](SECURITY.md)
