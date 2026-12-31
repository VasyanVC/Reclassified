# Project guide

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/Projects.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/Projects.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/Projects.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/Projects.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/Projects.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/Projects.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/Projects.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#project-reference">🧩 Project reference</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Source and build instructions](../src/BUILD.txt) · [GPL-3.0-only](../LICENSE)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 📦 **<a href="guide/en.md#03-setup-and-launch">03 Setup and launch</a>** — <a href="guide/en.md#voluntary-support-for-the-author">Voluntary support for the author</a>
- 🛠️ **<a href="guide/en.md#07-my-work-on-the-project">07 My work on the project</a>** — <a href="guide/en.md#my-work-on-the-project">My work on the project</a>
- ⚙️ **<a href="guide/en.md#08-technology-and-data">08 Technology and data</a>** — <a href="guide/en.md#projects-reviewed-and-how-they-differ">Projects reviewed and how they differ</a> · <a href="guide/en.md#recompilers-and-sdks-reviewed">Recompilers and SDKs reviewed</a>

</details>

[🧩 Component notices](Notices.md) · [📜 Licensing](Rights.md) · [👥 Credits](#credits) · [AI assistance](AI.md)

## What <picture><img src="marks/reclassified.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Reclassified uses

| Project | Role |
| --- | --- |
| [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Static translation and the runtime that provides the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita services used by this game. |
| [<picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) and [<picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compile the generated C and host runtime for <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR reconstruction](PLAYER.md#amd-fsr) and <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS sharpening in the graphics menu. |
| [<picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) and [<picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Window, device and graphics integration on the current PC target. |

See the [component notices](NOTICES.txt) for licensing details. The project is independently maintained by [<picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC).

## How other projects approach the problem

These projects illustrate different approaches to recompilation, decompilation and emulation. Listing a project here does not imply shared code, compatibility, endorsement or affiliation.

| Question | Further reading |
| --- | --- |
| How does a static recompiler handle control flow? | [<picture><img src="marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) and [<picture><img src="marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) document translation for different processors. |
| How do game ports use these tools? | [<picture><img src="marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) uses <picture><img src="marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) uses the <picture><img src="marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Why does a translated program need a runtime? | [<picture><img src="marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) and [<picture><img src="marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrate runtime and platform integration. |
| Why handle GPU programs separately? | [<picture><img src="marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documents a graphics translation tool for <picture><img src="marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified uses the <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita graphics path. |
| What does a game-specific <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita project document? | [<picture><img src="marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) and [<picture><img src="marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) describe their own setup, controls and status. Follow the [<picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified installation guide](Installation.md) for this game. |
| How does a multi-title emulator report compatibility? | [<picture><img src="marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) and [<picture><img src="marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organize support around different games and systems. |
| Where can I explore analysis tools and preservation projects? | [<picture><img src="marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) provides reverse-engineering tools. [<picture><img src="marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) and [<picture><img src="marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) index independent projects. |

## Comparing approaches

**Static recompilation** translates machine instructions before play. **Decompilation** recovers a higher-level representation for analysis. **Emulation** provides behavior expected from the original hardware or software environment. A project can combine these techniques. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified executes translated game logic alongside implementations of the system services the game uses.

[Return to the README](../README.md#start-here) · [Read the technical guide](TECHNOLOGY.md)

<details open><summary><strong>🔎 Other projects studied during development</strong></summary>

#### Projects reviewed and how they differ

<p><strong>Static recompilation.</strong> The documentation for <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> and <a href="https://github.com/andrewrk/jamulator"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> illustrates different approaches to translating machine code, processing shaders and running programs across platforms and data formats.</p>

<p><strong>User-supplied data.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> and <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> explain the requirement to provide a compatible game. <a href="https://github.com/OpenMW/openmw"><picture><img src="marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> and <a href="https://github.com/scummvm/scummvm"><picture><img src="marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> describe how users supply game data. These are useful setup documentation examples. Each distribution needs its own inventory.</p>

<p><strong>Meaning of these references.</strong> Reviewing documentation does not imply code incorporation, partnership or transfer of another project’s license to <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Actual dependencies are credited separately. A project’s asset exclusions describe its own package only.</p>

#### Recompilers and SDKs reviewed

<p><strong><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> and <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>.</strong> This version builds on <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. The separate <picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp project describes binary analysis, <a href="https://www.arm.com/"><picture><img src="marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> to C translation and runtime libraries. Similar tool names in different repositories do not establish file provenance. Attribution follows the source actually used.</p>

<p><strong><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> and <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>.</strong> <picture><img src="marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue documents tooling and runtime support for <a href="https://www.xbox.com/"><picture><img src="marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> projects and credits <a href="https://github.com/xenia-project/xenia"><picture><img src="marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled describes translating <picture><img src="marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC to <picture><img src="marks/cplusplus.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;C++ for <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 and distinguishes its code license from dependency licenses. These projects were reviewed as architecture and attribution examples.</p>

<p><strong><a href="https://github.com/vitasdk"><picture><img src="marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> and supporting libraries.</strong> Headers, function identifiers and sample programs serve distinct purposes. <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ credits the <picture><img src="marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK identifier database for mapping numeric IDs to names. This does not confer rights in the vendor’s system software implementation.</p>
</details>

## Developer

I’m [<picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), an independent developer. I live in the Russian&nbsp;Federation&nbsp;<picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt="Flag of Russia"/></picture> / Republic&nbsp;of&nbsp;Crimea&nbsp;<picture><img src="marks/crimea.svg" width="20" height="23" align="absmiddle" alt="Coat of arms of Crimea"/></picture> / Hero&nbsp;City&nbsp;of&nbsp;Sevastopol&nbsp;<picture><img src="marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt="Coat of arms of Sevastopol"/></picture>. I’m between 20 and 35 years old. I trained as an economist and finance specialist. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified is my first project. I want people to be able to play the games they love regardless of the original platform. That is why I support open development that helps keep games accessible. I work on the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows port, design the launcher and review changes before each build.

I respect [copyright](Rights.md#sharing-and-attribution). For me, that means using material lawfully, crediting creators and complying with license terms. Making games more accessible never justifies infringing their creators’ rights.

I run this non-commercial project independently. I use [AI tools](AI.md#ai-development-tools), set the goals, review the results and decide which changes to include. I publish builds and release notes on <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. Support on <a href="https://boosty.to/vasyanvc"><picture><img src="marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> is optional.

[My <picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty page](https://boosty.to/vasyanvc) · [Supporter board](#supporter-board) · [<picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified on <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Credits

| Project or tool | Role in <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub profiles |
| --- | --- | --- |
| [<picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Project direction, game adaptation, launcher, interface and testing | [<picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Static recompiler and runtime | [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Contributors](#project-nativ-contributors) |
| <picture><img src="glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | Core implementation, architecture and module boundaries | [<picture><img src="glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Primary assistance with testing, bug fixes, performance, feature integration and interface design | <picture><img src="deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Additional help reviewing build logs, making targeted fixes and checking performance, workflows and the interface for regressions | [<picture><img src="marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [<picture><img src="codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex repository](https://github.com/openai/codex) |

<picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC maintains <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified and makes release decisions. The last three entries are development tools. Playing requires no AI account or API key. [How AI was used](AI.md#tools-and-responsibilities)

<details><summary>Explore the work behind these credits</summary>

| What changed? | <picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub history |
| --- | --- |
| Project overview and status | [README revisions](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Measured results | [Performance guide revisions](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Authorship and acknowledgments | [Credit revisions](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Upstream recompiler and runtime | [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ commits](https://github.com/TheLostPantheon/nativ/commits/main/) |

The first three links track this repository’s documentation. An upstream change may take time to reach a <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified build.

</details>

### <picture><img src="nativ-mini.svg" width="20" height="20" align="absmiddle" alt=""/></picture>Project Nativ contributors

[<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) develops <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Its [contributor list](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) also credits the following people for code, research or ideas used upstream.

- [Tzeentchnet](https://github.com/Tzeentchnet) — <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows firmware reporting, build documentation and graphics analysis.
- [Luufen](https://github.com/Luufen) — runtime build caching, audio decoding and instruction handling.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — support for palettized textures.
- [nckstwrt](https://github.com/nckstwrt) — a fix for queued reads after decompression.

[Source revision](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [<picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ license notice](NOTICES.txt#L30) · [Suggest a credit correction](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Project background

<details open><summary><strong>👥 Development roles in the author’s own words</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — I define the project vision and decide which original features to preserve on PC.</p>

<p><strong>Game Producer</strong> — I plan milestones, set priorities based on player feedback and decide which changes go into each update.</p>

<p><strong>Visual Designer</strong> — I design the visual identity, logos, typography and window animations.</p>

<p><strong>UI/UX Designer</strong> — I design navigation, search and responsive settings layouts.</p>

<p><strong>UI Programmer</strong> — I implement panel transitions, controller focus navigation and persistent settings.</p>

<p><strong>Launcher Developer</strong> — I build onboarding, edition verification, the database and profile migration.</p>

<p><strong>Tools Engineer</strong> — I develop tools for comparing frames, checking assets and diagnosing builds.</p>

<p><strong>HUD Programmer</strong> — I build the HUD editor and tune scaling, anchoring and alignment for counters, prompts and button icons.</p>

<p><strong>PC Port Engineer</strong> — I integrate the <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ runtime with the launcher and adapt game startup to <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Graphics Programmer</strong> — I implement render resolution controls, field of view settings and before-and-after previews.</p>

<p><strong>Rendering Engineer</strong> — I check <picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan frame output, shadow rendering and HUD composition at different resolutions.</p>

<p><strong>Technical Artist</strong> — I compare lighting, color and brightness against original gameplay recordings and tune gamma and shadow detail.</p>

<p><strong>Shader Programmer</strong> — I adapt image processing in shaders and check anti-aliasing, sharpening and color correction in motion.</p>

<p><strong>Performance Engineer</strong> — I analyze frame times, optimize shader preparation and configure performance monitoring.</p>

<p><strong>Input Programmer</strong> — I implement mouse, keyboard and controller input, rebinding and vibration.</p>

<p><strong>Gameplay Programmer</strong> — I implement stance controls, training options and built-in gameplay modifiers.</p>

<p><strong>Systems Designer</strong> — I define how practice settings affect progression and which results persist in the player profile.</p>

<p><strong>Audio Programmer</strong> — I implement separate volume controls for dialogue, music and effects and add audio previews to the menu.</p>

<p><strong>Localization Specialist</strong> — I localize launcher text and check how it fits in menus and prompts.</p>

<p><strong>Technical Writer</strong> — I write setup and profile recovery guides, settings descriptions and licensing notes.</p>

<p><strong>QA Tester</strong> — I test Operations, Time Trials and Hostiles. I reproduce reported issues and verify fixes.</p>

<p><strong>QA Automation Engineer</strong> — I automate launcher tests across languages and window sizes and replay recorded frames for regression checks.</p>

<p><strong>Build Engineer</strong> — I build the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 runtime and launcher and verify package contents and file hashes.</p>

<p>The <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> team developed the underlying static recompilation technology. See <a href="Rights.md#credits-rights-and-licenses">Rights and terms</a> for original game and asset credits.</p>
</details>

<picture><img src="marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;*Call of Duty: Black Ops Declassified* for <picture><img src="marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Libraries and artwork

- [<picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) and [<picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — host graphics, platform and compiler technologies.

[<picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[License texts and component notices](NOTICES.txt)

<details open><summary><strong>🧭 Project goals, maintenance and voluntary support</strong></summary>

#### Project goals and distribution

<p><strong>Purpose.</strong> Use the launcher to prepare files, select a profile and start the game with saved settings. Create separate profiles for players who share a PC but want their own saves and controls.</p>

<p><strong>Distribution terms.</strong> Each component’s license governs its use, modification and distribution. The decision to distribute <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified at no charge places no additional restrictions on rights granted under those licenses.</p>

<p>This build runs only <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. The launcher selects a runtime by edition and version. The runtime checks required components against known <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> hashes. Renaming another game’s folder won’t change those hashes. Mismatches block launch.</p>

#### Project maintenance and updates

<p><strong>Author’s role.</strong> <a href="https://github.com/VasyanVC"><picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> maintains the game-specific adaptation, launcher interface and <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows settings integration. <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified builds on <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Each project makes its own release decisions.</p>

<p><strong>Version differences.</strong> Controls, HUD layout, graphics options and data preparation may differ from the original game and other <picture><img src="nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ builds. Instructions for other builds may refer to different folders, commands or configuration formats.</p>

<p><strong>Release process.</strong> The <picture><img src="marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified author selects changes, checks compatibility and decides when to publish. Upstream changes are not automatically incorporated. Before upgrading, check the installed version in the profile menu, read release notes and export your profile. Launcher updates and game patches are distributed separately.</p>

#### Voluntary support for the author

<p>Support is optional. Visit <a href="https://boosty.to/vasyanvc"><picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> in your browser to <a href="https://boosty.to/vasyanvc">subscribe</a> or <a href="https://boosty.to/vasyanvc/donate">make a one-time contribution</a>. You can also use the link or QR code on the launcher home screen or in <strong>Information</strong>. Before contributing, check that the creator is <a href="https://boosty.to/vasyanvc"><picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Equal access.</strong> Access to the application, features and updates is independent of contributions. Contributing does not grant rights to the game, priority support or a guarantee that a feature will be added.</p>

<p><strong>Payments.</strong> The launcher does not accept payments or request payment details. Check the recipient, fees, refund rules and privacy terms of the payment service before transferring funds. No charitable status or tax benefit is promised. Legal treatment depends on the circumstances and applicable law.</p>
</details>

## Supporter board

The home screen shows a preview. When names are available, expand the list to search for a nickname or jump to a group. In a compact window, open **Supporter board**. You can enlarge the <picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR code. If an update is pending, close the enlarged code and the expanded board to see it. The Boosty link and QR code at the bottom of the supporter board open the creator’s profile. The separate one-time donation link is in Information.

### Support on Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Support Reclassified · Subscribe monthly or make a one-time donation · Your nickname on the launcher’s supporter board · boosty.to/vasyanvc"></picture></a></p>

#### Choosing how to support the project

- **[<picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monthly subscription ↗](https://boosty.to/vasyanvc)** — Scan the QR code to open the creator’s page and choose a subscription tier.
- **[₽ One-time donation ↗](https://boosty.to/vasyanvc/donate)** — This link opens the one-time donation form. No subscription is required.

[Payment safety](../SECURITY.md#payment-safety) · [<picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

Support is optional. [Subscriptions](https://boosty.to/vasyanvc) and [one-time donations](https://boosty.to/vasyanvc/donate) have no effect on access to features, updates or builds.

<p align="center"><strong>Monthly subscription prices as of December 30, 2026</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Launcher tier</th><th align="center" width="124"><picture><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Marshal</strong></td><td align="center">5 000</td><td align="center">65.00</td><td align="center">61.00</td></tr>
<tr><td align="center"><strong>General</strong></td><td align="center">2 500</td><td align="center">33.00</td><td align="center">31.00</td></tr>
<tr><td align="center"><strong>Captain</strong></td><td align="center">1 000</td><td align="center">13.00</td><td align="center">12.20</td></tr>
<tr><td align="center"><strong>Sergeant</strong></td><td align="center">500</td><td align="center">6.50</td><td align="center">6.10</td></tr>
<tr><td align="center"><strong>Private</strong></td><td align="center">250</td><td align="center">3.30</td><td align="center">3.10</td></tr>
</tbody></table>

<p align="center">Confirm the amount and currency on <picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty before paying.</p>

The list is public. Choose a nickname you’re comfortable sharing. Keep receipts and payment details private. Check <picture><img src="marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty for current prices.

| Section | What appears |
| --- | --- |
| ₽ **[One-time donations](https://boosty.to/vasyanvc/donate)** | Nicknames and amounts in rubles. The list is ordered by nickname, regardless of the amount. |
| 🎖️ **[Subscriptions](https://boosty.to/vasyanvc)** | Marshal, General, Captain, Sergeant and Private, in that order. Each group lists nicknames without subscription prices. Empty groups stay hidden. |

Names starting with 0–9 appear first, followed by names starting with A–Z or a–z, then all other names. Within each group, numbers sort naturally, so *2Fox* comes before *12Fox*.

I update the [public supporter list](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) manually. A payment does not automatically add a name. The launcher checks the list on the home screen and can display a cached copy offline. For details, see [network access](TECHNOLOGY.md#local-data-and-network-access) and [troubleshooting](../SUPPORT.md#supporter-board). Keep payment details and receipts out of public reports.

### Who updates the list

🔐 **VasyanVC** · Anyone can view and download the list. Only the owner of the developer account can edit the original.

The launcher reads the list only from the address set by the developer. Editing a local copy has no effect on other players’ boards. [<picture><img src="marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Official list · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Full wordmark](reclassified-wordmark.svg) · [Short mark](reclassified-app-icon.svg) · [Back to start](../README.md#start-here)

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
