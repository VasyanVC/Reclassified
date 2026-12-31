# From <picture><img src="marks/playstationvita.svg" width="20" height="20" align="absmiddle" alt=""/></picture>PS Vita to <picture><img src="windows-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/TECHNOLOGY.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/TECHNOLOGY.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/TECHNOLOGY.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/TECHNOLOGY.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/TECHNOLOGY.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/TECHNOLOGY.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/TECHNOLOGY.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#project-reference">🧩 Project reference</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Files and build steps</summary>

Local tests covered all four regional selections, invalid inputs, profile separation and a launch of PCSB00232 with update 1.02. These tests used SDK arguments. Catalog installation has not been tested.

The launcher, recompiler and runtime sources are in src. A full build requires separate dependencies and local inputs. The repository excludes the game, firmware and keys.

To build the 0.0.2 desktop preview, you also need the original Windows ZIP for 0.0.1. It supplies resources and precompiled players.

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

Original Reclassified code and documentation automation are licensed under [GPL-3.0-only](../LICENSE). Third-party components retain their own licenses. This grants no rights to the game, firmware, artwork or trademarks.

📄 [recomplauncher.json](../src/recomplauncher.json) · [src/NOTICE.txt](../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 📦 **<a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="guide/en.md#how-shader-compilation-works">How shader compilation works</a>
- ⚙️ **<a href="guide/en.md#08-technology-and-data">08 Technology and data</a>** — <a href="guide/en.md#static-recompilation-step-by-step">Static recompilation step by step</a> · <a href="guide/en.md#memory-system-calls-and-compatibility">Memory, system calls and compatibility</a> · <a href="guide/en.md#from-draw-call-to-frame">From draw call to frame</a> · <a href="guide/en.md#how-reclassified-works">How <picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified works</a>

</details>

[Languages and tools](#languages-and-tools) · [Launch diagram](#launch-diagram) · [Glossary](#glossary) · [Original game](#original-game) · [Credits and related projects](Projects.md#credits)

<sub>This guide covers the <picture><img src="windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows build. For future ports, see the [platform roadmap](ROADMAP.md#platform-sequence).</sub>

The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code.

## Languages and tools

| Language or format | What it does |
| --- | --- |
| <picture><img src="marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Recompiled game code, the native runtime and <picture><img src="marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan rendering. |
| <picture><img src="marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Communication between the launcher and game runtime, plus the in-game overlay. |
| <picture><img src="marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | The <picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows desktop shell and its <picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2 integration. |
| <picture><img src="marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | The structure, appearance and behavior of launcher screens. |
| <picture><img src="marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Graphics shaders compiled to SPIR-V during the build. |
| <picture><img src="marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Static recompilation tools and bundled helpers for importing files and managing profiles. |
| <picture><img src="marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Build and test scripts for developers. |
| Markdown · YAML | Guides, <picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions workflows, issue forms and discussion templates. |

> ℹ️ The [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) panel reflects files on the default branch. The launcher, recompiler and runtime sources are in src. A full build requires separate dependencies and local inputs. The repository excludes the game, firmware and keys. Code inside the ZIP attached to a release does not count toward those percentages.

## Launch diagram

The launcher identifies the build it needs from the title ID and game version. [PS Vita 3.74](Installation.md#4-set-up-system-software) · Use an unmodified <picture><img src="marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP or download the system software from Sony. The target is 3.74 or later. This build accepts 3.74 only. In 0.0.2, use "3.74 folder" only for system files extracted by a previous installation. The launcher prepares the graphics pipelines on your PC.

```mermaid
flowchart TD
    subgraph Dev["Developer build"]
        A["Translate Vita code to C"] --> B["Compile for Windows x64"]
    end
    subgraph PC["Player setup"]
        C["Check game and patch"] --> D["Select matching runtime"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Prepare graphics pipelines"]
        F --> G["Start with local profile"]
    end
    B --> C
```

[Check your edition](Setup.md) · [Read the stages as a table](#follow-one-launch) · [Shader preparation](#shader-preparation)

## Follow one launch

**📦 Version 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · December 31, 2026**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

Portable build 0.0.1 uses <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 from <code>App/WebView2</code>. Updating the system runtime leaves this copy unchanged. See <code>App/Nativ/7zip/License.txt</code> for the license of the bundled <a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06.

The portable build includes <a href="https://dotnet.microsoft.com/"><picture><img src="marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> and <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. If the window is blank, check that the <code>App</code> folder is present and extract the archive again to a new folder. The game requires a <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> driver from your GPU or PC manufacturer.

📦 [Installation steps](Installation.md) · 👤 [Transfer a profile](Profiles.md) · 🛟 [Startup help](../SUPPORT.md)

| Stage | What happens | What to check |
| --- | --- | --- |
| **Quick start** | The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code. | [Build components](Projects.md#what-reclassified-uses) |
| Edition selection | The launcher identifies the build it needs from the title ID and game version. | [1.00 · 1.02](Editions.md) |
| Local preparation | Game files and system software are verified separately. | [Import and firmware](Installation.md) |
| Graphics preparation | The selected graphics settings determine which pipelines need to be ready. | [Shader cache](#shader-preparation) |
| Gameplay | The runtime handles requests from the game and sends rendering commands to the GPU. | [Frame times and memory](Performance.md) |

## What gets compiled on my PC?

Check shader readiness after changing your GPU or updating its driver.

| Question | Answer |
| --- | --- |
| What is the static recompiler? | The [tool in <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) that translates <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU instructions into C. |
| What is <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | The launcher checks the region and version of your copy and automatically selects the matching prebuilt <a href="https://www.microsoft.com/windows/"><picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> executable. Your PC does not need to compile the game code. |
| Can I compile the game from this repository? | To build the 0.0.2 desktop preview, you also need the original Windows ZIP for 0.0.1. It supplies resources and precompiled players. |

<details><summary>🔎 Worked example · What changes when I install a game update?</summary>

Consider a <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US copy with title ID **PCSE00097**. The title ID stays the same when the game version changes.

| Your copy | What the launcher selects | Checklist |
| --- | --- | --- |
| Base game only | The runtime for PCSE00097 version 1.00 | [Base game](Setup.md#pcse00097-100) |
| Base game with the matching 1.02 update | The <picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US runtime for version 1.02 | [Updated game](Setup.md#pcse00097-102) |

Wait for the import to finish. If prompted, prepare shaders for your GPU, then select Play.

</details>

## Before play

1. **Input selection.** The title ID and game version determine which executable a test uses.
2. **Static translation.** The toolchain translates <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM and Thumb code into C ahead of time.
3. **Quick start** · Check shader readiness after changing your GPU or updating its driver.

## During play

[📊 Measure frame times](Performance.md#choose-a-test) · [💡 Compare lighting results](Performance.md#mission-1-lighting-test) · [🎛️ Adjust graphics](PLAYER.md#graphics-and-performance)

| Component | Responsibility |
| --- | --- |
| Runtime | Provides the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita services the translated program calls |
| Graphics layer | Maps <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM graphics work to the host GPU through <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU and <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Desktop launcher | Selects a profile and manages local settings |
| In-game menu | Exposes settings in the running session and shares them with the launcher |

A successful build shows that the toolchain can translate and compile the code. A package check confirms the expected files are present. A [launch test](Editions.md#launch-checks) checks the selected runtime, session recording and return to the launcher. A mission session exercises input and rendering during gameplay. Each result answers a different question.

## Shader preparation

<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ translates supported <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP programs to <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. A graphics pipeline combines shaders with the rendering state needed for a draw. The launcher checks whether the required variants are ready for the selected edition and graphics settings. After a driver or cache change, a scene may take longer to render the first time you visit it.

## Local data and network access

| Action | Data flow |
| --- | --- |
| Search Information or view your profile | The <picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 interface reads local content. |
| Play offline | The active profile stores settings, saves and local records on the PC. |
| Refresh the [supporter board](Projects.md#supporter-board) | The launcher reads a public JSON file from <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub without signing in. It keeps the last valid list locally. |
| Download system software | Downloading from <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> requires internet access. You can verify an original PUP or a prepared 3.74 folder offline. |
| Check for updates | This build reads the installed version locally. With an update repository configured, the launcher can check <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub for the latest public release. The download button opens the release in your browser. When launched through RecompLauncher, the launcher uses recompdata and RecompLauncher manages updates. |
| Open an external guide | The system browser connects to the selected site. |
| Export a profile | The launcher writes an unencrypted ZIP to the chosen destination. |

The launcher checks the list when you first open the home screen, about once an hour while it stays open and whenever your connection is restored. If a check fails, the launcher tries again after one minute. The interval between retries gradually increases to 15 minutes. Checks pause while the home screen is hidden.

[<picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Official list · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · The launcher reads the list only from the address set by the developer. Editing a local copy has no effect on other players’ boards.

The local copy lists nicknames, [subscription tiers](https://boosty.to/vasyanvc) and the amounts of [one-time donations](https://boosty.to/vasyanvc/donate) in rubles. The displayed list stays the same while you search or scan a QR code. Close the enlarged QR code and collapse the board to see any pending updates.

The request does not include your local nickname, game files, profile or payment details. The host can see the network address and request headers. A missing or invalid response does not block play.

Local profiles keep each player's settings separate. Other <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows users with access to the underlying files may be able to read them.

## Credits and scope

<picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified builds on [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). See [<picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) and [<picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) for the host technologies. This documentation repository distributes no runtime or third-party game content.

<details>
<summary>Explore <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ by topic</summary>

| Question | <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ documentation |
| --- | --- |
| How does <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita code become a native program? | [Architecture](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| What provides the services a game expects from the console? | [Runtime](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| How does the compiler translate graphics programs? | [Shader compiler](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| How does <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ check its results? | [Verification](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

These guides follow <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ’s main branch. For the specific builds and editions tested here, see [<picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified test history](../CHANGELOG.md#test-results).

</details>

## Glossary

| Term | Meaning in this project |
| --- | --- |
| AOT | Ahead-of-time translation and compilation of the game code before launch. |
| <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM and Thumb | Instruction sets used by the original CPU program. |
| ABI | The calling rules that determine how functions receive arguments and return results. |
| HLE | High-level emulation of a system service needed by the translated program. |
| <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | The <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita graphics interface used to submit rendering work. |
| <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | The <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU program format handled by the translation path. |
| <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | An intermediate representation for shader programs used with <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Title ID | A regional identifier such as PCSE00097. It stays the same across matching game updates. |
| PKG and PUP | A PKG contains a game or game update. A PUP contains a system software update. |

---

[Start here](../README.md#start-here) · [Benchmark results](Performance.md) · [Component notices](NOTICES.txt)

## About <picture><img src="marks/reclassified.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Reclassified

<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ translates the game’s <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM and Thumb instructions into C ahead of time. A native compiler then builds the PC executable. At launch, <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified matches the selected edition to its runtime, checks the files and loads your profile. You can play locally without installing a separate <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita emulator or creating an online account.

**What changes on PC.** [<picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) integrated the runtime with a desktop launcher and an in-game overlay. Several players can share one installation while keeping separate saves, controls, HUD layouts and trophy histories. Switch between a mouse and a controller, move a HUD element or compare frame times before and after changing a graphics setting. The same profile stays selected when you return to the launcher.

<details open><summary><strong>🖥️ From <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita to PC</strong></summary>

#### What changed since <picture><img src="marks/playstationvita.svg" width="20" height="20" align="absmiddle" alt=""/></picture>PlayStation Vita

<p><strong>The original.</strong> On <picture><img src="marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita, you use two sticks, the touchscreen and the rear touch pad. The PC port keeps the original missions and trophy goals. Multiplayer is currently unavailable. Launch is planned for 2027.</p>

<p><strong>Launcher.</strong> Create profiles with separate saves and settings. Search the guide, control background music and view the supporter board. Update checks require a configured source. Choose from 27 avatars and track play time. You can transfer a profile with its settings and progress in a ZIP file. The first profile comes with display, graphics, sound, controls and HUD settings already in place.</p>

<p><strong>Game setup.</strong> Import your own files, match the update to the edition and choose a language available in that region. Open the database to find game files, saves and logs.</p>

<p><strong>Shaders.</strong> Prepare known shaders for your GPU before launching. The driver may still need to process some effects the first time you see them.</p>

<p><strong>Audio.</strong> Select a wired or <picture><img src="marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth output recognized by <picture><img src="windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. Test the channels, adjust audio delay and adjust the master volume and the levels for effects, voices and music separately.</p>

<p><strong>Display.</strong> Choose a monitor, window mode, VSync and field of view. The PC preset caps the frame rate at 60 FPS. You can switch to the original 30 FPS target. Higher caps are under consideration.</p>

<p><strong>Color.</strong> Compare the same frame before and after calibration. Adjust brightness, contrast, gamma, saturation, temperature, tint, shadows and highlights.</p>

<p><strong>Graphics.</strong> Choose the GPU and render resolution. Tune shadows, texture filtering, specular highlights, halos and bloom. Version 1.02 also lets you adjust texture and model detail.</p>

<p><strong>Image quality.</strong> Use <picture><img src="marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR for anti-aliasing or upscaling without frame generation. Turn it off to adjust SMAA and CAS sharpening separately.</p>

<p><strong>Monitoring.</strong> Track FPS, frame time, CPU workload and audio playback in the game. The launcher preview uses sample data.</p>

<p><strong>Controls.</strong> Remap keyboard, mouse and controller inputs. Assign a key or button to throw grenades or hold your breath in place of touch controls. Prompts follow your layout and bindings.</p>

<p><strong>Controllers.</strong> Choose a controller layout or create a custom mapping. Switch automatically between mouse and controller. Test the sticks and adjust the dead zone. Compatible controllers support gyro aiming and vibration. Vibration worked on the controllers the developer tested.</p>

<p><strong>HUD and overlay.</strong> Preview the HUD in different modes. Move, resize or hide elements and save your layouts. Assign a shortcut to open the overlay and change settings while the game keeps running. A brief red flash confirms an elimination in 1.02. The stance indicator shows when you stand, crouch or go prone.</p>

<p><strong>Trophies.</strong> Filter the 34 original trophies by grade or status, check progress where available and open a guide. Unlocks stay in the profile and do not sync with <picture><img src="marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Practice and cheats.</strong> Skip operation videos or try one of eight combat modifiers in 1.02, such as unlimited ammo. Skipping videos alone does not start practice. Practice progress and trophies do not carry over to your main save.</p>

<p><strong>What carries over.</strong> When you exit practice normally, the game remembers your auto-sprint and subtitle settings. Editing scores or unlocking trophies directly through cheats changes the selected profile.</p>

#### Before your first launch

<p>Create a profile, check the menu language and open Game setup. If several editions are available, match the region code to your copy before you choose the game language.</p>

<p>Check the game files and system software separately. If a check fails, select the correct files on that card and run the check again. Then check whether the shaders are ready.</p>
</details>

## Original game

[<picture><img src="marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) was released for <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita in 2012. Its short missions were designed for handheld play. **Operations** contains ten missions, **Time Trials** offers five timed challenges and **Hostiles** tests how long you can withstand successive waves. The original also featured multiplayer.

The current build supports local play. [Multiplayer is planned for 2027.](ROADMAP.md#multiplayer) The project does not currently connect to official game servers, sign in to an online account or sync <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation trophies. See the [original modes](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) and [<picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita trophy list](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Launcher reference

<details open><summary><strong>⚙️ From <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM instructions to a rendered frame</strong></summary>

#### Static recompilation step by step

<p>The analyzer identifies functions and the branches between them. The <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU supports two instruction encodings, <a href="https://www.arm.com/"><picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> and Thumb. Decoding an instruction requires both its address and the execution mode.</p>

<p>The recompiler expresses each instruction’s behavior in C. For example, a conditional branch must still read the flags set by an earlier operation. This translation cannot recover the original variable names or comments.</p>

<p>A PC compiler builds the C code and runtime for x64 ahead of time. That’s what makes the recompilation static. You don’t have to translate every function again at launch. Shader preparation is a separate step.</p>

#### Memory, system calls and compatibility

<p>The runtime maps addresses in the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita game’s address space to memory on the PC. It follows rules for where to find arguments and store return values. Those rules are part of the application binary interface (ABI).</p>

<p>Translated modules handle some calls. High-level emulation (HLE) provides other system functions. For example, when the game reads a file, it expects data and a result code in a specific format.</p>

<p>This approach combines precompiled code with emulation of selected services. The mappings are specific to one game. Another executable may use different addresses, branches and imports.</p>

#### From draw call to frame

<p>Game logic determines what to display. The graphics layer processes <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM commands and prepares resources for the GPU. Shaders perform calculations such as transforming vertices and computing pixel colors.</p>

<p>The cache lets the game reuse prepared data. Check shader readiness in the launcher after changing your GPU or driver. Preparing shaders again does not erase your saves.</p>
</details>

<details open><summary><strong>🎨 <picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM translation, shader preparation and cache</strong></summary>

#### Reverse engineering and static recompilation

<p>Reverse engineering studies how a program interacts with its runtime. Controller support, for instance, depends on when the game reads input, the order of button states and the range of axis values.</p>

<p>Decompilation expresses machine instructions in a higher-level language. Original names, comments and project structure may be lost. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified does not require, edit or ship the developer’s original source files.</p>

<p><picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified translates <a href="https://www.arm.com/"><picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> instructions to C and builds for x64 ahead of time. The resulting code implements game logic. Reproduction, adaptation and distribution rights must be assessed separately even if the package omits the original source project.</p>

<p>A general console emulator targets multiple programs. This runtime reproduces selected system services for one game. The launcher checks supported editions, prepares local files and passes profile settings. Renaming a different game folder cannot make it compatible.</p>

#### How <picture><img src="marks/reclassified.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Reclassified works

<p><strong><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> and the <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ contributors developed the static recompiler and runtime.</p>

<p><strong>Recompilation.</strong> At build time, the recompiler translates <a href="https://www.arm.com/"><picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> instructions into C source. A compiler turns that source into a <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 executable. The translation does not repeat at each launch.</p>

<p><strong>Local preparation.</strong> The launcher checks and unpacks selected data, prepares the library and applies the active profile. It creates working files, configuration and caches. Levels, textures and sound still depend on your game data.</p>

<p><strong>At runtime.</strong> The runtime handles system calls, input and sound. The PC version uses <a href="https://github.com/libsdl-org/SDL"><picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> and the <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> graphics API. Preparing shaders reduces work during rendering. Performance varies with the GPU, driver and resolution.</p>

#### Shaders, cache and launch readiness

<p><strong>Purpose.</strong> Shaders describe operations used by the GPU to render the picture. Preparation handles known variants ahead of time to reduce work when a scene first appears. This is separate from translating CPU instructions.</p>

<p><strong>Readiness check.</strong> After verifying the game and system software, run shader compilation. The launcher checks the preparation result and writes a local completion record. Wait for Play to become available. An interrupted operation may need another run.</p>

<p><strong>First-run delays.</strong> Even after preparation, the driver may need to process some scenes on first use, especially after an update or cache reset.</p>

#### How shader compilation works

<p><strong>GPU programs.</strong> For supported <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP programs, <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> translates graphics instructions to <a href="https://www.khronos.org/spirv/"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. On <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows the <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a> backend accepts this intermediate representation. Built-in image processing programs and shaders derived from game resources have different origins.</p>

<p><strong>Preparing pipelines.</strong> To draw an object, the GPU needs shaders and compatible rendering settings. These form a graphics pipeline. The launcher prebuilds known combinations. The driver can reuse earlier compilation work on later runs.</p>

<p><strong>What Shaders ready means.</strong> The check compares known modules with successful builds, accounting separately for variants skipped at the selected scale. It checks pipeline completion, errors and the local warm.txt record. Readiness refers to this check for a particular configuration.</p>

<p><strong>When to prepare shaders again.</strong> The launcher records which executables, shader list and render scale were used during preparation. Some local entries include file paths, sizes and modification times. Drivers can evict cached entries. Prepare shaders on the destination PC instead of copying a readiness record. If a version warning appears, open <strong>Graphics</strong> and select <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR <strong>3.1.6</strong> or <strong>2.3.4</strong>, even if the effect is off. Save your changes and check readiness again.</p>
</details>

<details open><summary><strong>🧰 Build tools, fonts and component versions</strong></summary>

#### Code provenance and development tools

<p><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<strong>Windows build.</strong> <a href="https://www.python.org/"><picture><img src="marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> and <a href="https://learn.microsoft.com/powershell/"><picture><img src="marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> scripts coordinate preparation and builds. <a href="https://llvm.org/"><picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> and <a href="https://clang.llvm.org/"><picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> from <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> compile native code. The <a href="https://learn.microsoft.com/en-us/dotnet/csharp/"><picture><img src="marks/csharp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;C#</a> shell uses <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> and <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> renders the local <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> and <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a> interface.</p>

<p><strong>Graphics and media.</strong> The project uses <a href="https://github.com/libsdl-org/SDL"><picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> and <a href="https://www.vulkan.org/"><picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> draws on published shader code and lookup tables. <a href="PLAYER.md#amd-fsr"><picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a> uses information from earlier frames. The current build supports <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 and 2.3.4 without frame generation. <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>’s inventory also lists <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a> media decoding, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> and <a href="https://github.com/vgmstream/vgmstream"><picture><img src="marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> coefficients from <picture><img src="marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Actual package contents depend on platform and build.</p>

<p><strong>Sources and notices.</strong> Upstream <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> records contributions derived from <a href="https://github.com/Vita3K/Vita3K"><picture><img src="marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, the <a href="https://github.com/vitasdk"><picture><img src="marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> identifier database and supporting libraries. <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL uses the <a href="https://www.zlib.net/"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> license and <picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 uses <a href="https://opensource.org/license/mit"><picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Consult each component for the applicable version, conditions and notice text.</p>

#### Launcher, HUD and button typography

<p><strong><a href="https://fonts.google.com/specimen/Onest"><picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a>.</strong> The main interface uses the variable <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest typeface embedded in the launcher. Some overlays use the same family. Key labels use a glyph set prepared from <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>System fonts.</strong> Edition identifiers and some numeric readouts use monospaced fonts including <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> when available. The interface fallback list includes <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> and a generic sans serif. <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows can supply missing glyphs. Referencing an installed family does not grant redistribution rights in the font file.</p>

<p><strong><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> and <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>.</strong> The source tree contains Latin and Cyrillic <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed for native UI and <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit among the brand assets. Presence in the tree does not imply use in every view. © 2011 The <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Both carry <picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Original game interface.</strong> For some HUD samples the build tool reads outlines and advances from the game’s fonts.gfx resource under the internal name <picture><img src="marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. This is a separate source outside the launcher’s open font licenses. Use and publication of these samples require separate review.</p>

#### Component versions and terms

<p><strong>Build tools.</strong> The <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> toolchain contains <picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM/Clang, <a href="https://www.python.org/"><picture><img src="marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> and <a href="https://github.com/libffi/libffi"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. This guide includes the notices from their development packages, among them <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> with <a href="https://llvm.org/"><picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> exceptions. Running the built application requires no separate installation of these development tools.</p>

<p><picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<strong>Windows shell.</strong> The x64 build uses <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft .NET</a> 8.0.34 and <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2</a> SDK 1.0.4370.26. The SDK connects the shell to the interface. The installed <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 Runtime</a> updates separately and may have a different version. See the <a href="Notices.md">component notices</a> for versions and license texts.</p>

<p><strong><a href="https://www.7-zip.org/"><picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>.</strong> The reference notice covers the external <picture><img src="marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05 archiver. Most code uses the <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, with some parts under <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. The <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR restriction applies to portions of the code, including a restriction on developing a compatible <picture><img src="marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR compressor. Consult the installed version’s License.txt if different.</p>

<p><strong>Images, compression and audio.</strong> The source tree includes <a href="https://github.com/nothings/stb"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> and <picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write for image I/O with <a href="https://opensource.org/license/mit"><picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> and public domain alternatives. The <a href="https://www.zlib.net/"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 notice gives Jean-loup Gailly and Mark Adler’s terms. The <a href="https://github.com/vgmstream/vgmstream"><picture><img src="marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> coefficients from <picture><img src="marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream are used under <a href="https://opensource.org/license/isc"><picture><img src="marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
