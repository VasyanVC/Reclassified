# Project guide

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🧩 Project reference](README.md#project-reference)</sub>

[🧩 Component notices](Notices.md) · [📜 Licensing](Rights.md) · [👥 Credits](#credits) · [AI assistance](AI.md)

## What Reclassified uses

| Project | Role |
| --- | --- |
| [Project Nativ](https://github.com/TheLostPantheon/nativ) | Static translation and the runtime that provides the Vita services used by this game. |
| [LLVM](https://github.com/llvm/llvm-project) and [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compile the generated C and host runtime for Windows. |
| [AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [FSR reconstruction](PLAYER.md#amd-fsr) and CAS sharpening in the graphics menu. |
| [SDL](https://github.com/libsdl-org/SDL) and [Vulkan](https://www.vulkan.org/) | Window, device and graphics integration on the current PC target. |

See the [component notices](NOTICES.txt) for licensing details. The project is independently maintained by [VasyanVC](https://github.com/VasyanVC).

## How other projects approach the problem

These references describe other implementations. Listing a project here does not imply shared code, compatibility, endorsement or affiliation.

| Question | Further reading |
| --- | --- |
| How does a static recompiler handle control flow? | [N64Recomp](https://github.com/N64Recomp/N64Recomp) and [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) document translation for different processors. |
| How do game ports use these tools? | [Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) uses N64Recomp. [NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) uses the ReXGlue SDK. |
| Why does a translated program need a runtime? | [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) and [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrate runtime and platform integration. |
| Why handle GPU programs separately? | [XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documents a graphics translation tool for Xbox 360. Reclassified uses the Vita graphics path. |
| What does a game-specific Vita project document? | [ss-delta](https://github.com/vita-recomps/ss-delta), [utakata](https://github.com/vita-recomps/utakata) and [Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) describe their own setup, controls and status. Follow the [Reclassified installation guide](Installation.md) for this game. |
| How does a multi-title emulator report compatibility? | [Vita3K](https://github.com/Vita3K/Vita3K), [PCSX2](https://github.com/PCSX2/pcsx2) and [RPCS3](https://github.com/RPCS3/rpcs3) organize support around different games and systems. |
| Where can I explore analysis tools and preservation projects? | [Ghidra](https://github.com/NationalSecurityAgency/ghidra) provides reverse-engineering tools. [Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) and [Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) index independent projects. |

## Comparing approaches

**Static recompilation** translates machine instructions before play. **Decompilation** recovers a higher-level representation for analysis. **Emulation** provides behavior expected from the original hardware or software environment. A project can combine these techniques. Reclassified executes translated game logic alongside implementations of the system services the game uses.

[Return to the README](../README.md#start-here) · [Read the technical guide](TECHNOLOGY.md)

<details><summary><strong>🔎 Other projects studied during development</strong></summary>

#### Projects reviewed and how they differ

<p><strong>Static recompilation.</strong> The documentation for <a href="https://github.com/N64Recomp/N64Recomp">N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp">XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp">XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk">ReXGlue</a> and <a href="https://github.com/andrewrk/jamulator">jamulator</a> illustrates different approaches to translating machine code, processing shaders and running programs across platforms and data formats.</p>

<p><strong>User-supplied data.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp">Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp">UnleashedRecomp</a> and <a href="https://github.com/HarbourMasters/Shipwright">Ship of Harkinian</a> explain the requirement to provide a compatible game. <a href="https://github.com/OpenMW/openmw">OpenMW</a> and <a href="https://github.com/scummvm/scummvm">ScummVM</a> describe how users supply game data. These are useful setup documentation examples. Each distribution needs its own inventory.</p>

<p><strong>Meaning of these references.</strong> Reviewing documentation does not imply code incorporation, partnership or transfer of another project’s license to Reclassified. Actual dependencies are credited separately. A project’s asset exclusions describe its own package only.</p>

#### Recompilers and SDKs reviewed

<p><strong><a href="https://github.com/TheLostPantheon/nativ">Project Nativ</a> and <a href="https://github.com/sp00nznet/vitarecomp">VitaRecomp</a>.</strong> This version builds on Project Nativ. The separate sp00nznet/vitarecomp project describes binary analysis, <a href="https://www.arm.com/">ARM</a> to C translation and runtime libraries. Similar tool names in different repositories do not establish file provenance. Attribution follows the source actually used.</p>

<p><strong><a href="https://github.com/rexglue/rexglue-sdk">ReXGlue SDK</a> and <a href="https://github.com/zonehammer/conan-recomp">Conan Recompiled</a>.</strong> ReXGlue documents tooling and runtime support for <a href="https://www.xbox.com/">Xbox 360</a> projects and credits <a href="https://github.com/xenia-project/xenia">Xenia</a>. Conan Recompiled describes translating PowerPC to C++ for Windows x64 and distinguishes its code license from dependency licenses. These projects were reviewed as architecture and attribution examples.</p>

<p><strong><a href="https://github.com/vitasdk">VitaSDK</a> and supporting libraries.</strong> Headers, function identifiers and sample programs serve distinct purposes. Project Nativ credits the VitaSDK identifier database for mapping numeric IDs to names. This does not confer rights in the vendor’s system software implementation.</p>
</details>

## Developer

I’m [VasyanVC](https://github.com/VasyanVC), an independent developer based in Sevastopol, Crimea. I’m between 20 and 35 years old. I studied economics and finance. Reclassified is my first project. My goal is to keep the original game playable on new platforms. I work on the Windows port, design the launcher and review changes before each build.

[My Boosty page](https://boosty.to/vasyanvc) · [Supporter board](#supporter-board) · [Reclassified on GitHub](https://github.com/VasyanVC/Reclassified)

## Credits

| Project or tool | Role in Reclassified | GitHub profiles |
| --- | --- | --- |
| [Reclassified](../README.md) | Project direction, game adaptation, launcher, interface and testing | [VasyanVC](https://github.com/VasyanVC) |
| [Project Nativ](https://github.com/TheLostPantheon/nativ) | Static recompiler and runtime | [TheLostPantheon](https://github.com/TheLostPantheon) · [Contributors](#project-nativ-contributors) |
| <img src="glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [GLM](https://docs.z.ai/guides/overview/overview) via <img src="zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [ZCode](https://zcode.z.ai/en) | Core implementation, architecture and module boundaries | [Z.ai](https://github.com/zai-org) |
| <img src="deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [DeepSeek](https://www.deepseek.com/) via <img src="opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [OpenCode](https://opencode.ai/docs/) | Primary assistance with testing, bug fixes, performance, feature integration and interface design | <img src="deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [DeepSeek](https://github.com/deepseek-ai) |
| <img src="chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [ChatGPT](https://chatgpt.com/) (<img src="codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/> [Codex](https://openai.com/codex/)) | Additional help reviewing build logs, making targeted fixes and checking performance, workflows and the interface for regressions | [OpenAI](https://github.com/openai) · [Codex repository](https://github.com/openai/codex) |

VasyanVC maintains Reclassified and makes release decisions. The last three entries are development tools. Playing requires no AI account or API key. [How AI was used](AI.md#tools-and-responsibilities)

<details><summary>Explore the work behind these credits</summary>

| What changed? | GitHub history |
| --- | --- |
| Project overview and status | [README revisions](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Measured results | [Performance guide revisions](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Authorship and acknowledgments | [Credit revisions](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Upstream recompiler and runtime | [Nativ commits](https://github.com/TheLostPantheon/nativ/commits/main/) |

The first three links track this repository’s documentation. An upstream change may take time to reach a Reclassified build.

</details>

### Project Nativ contributors

[TheLostPantheon](https://github.com/TheLostPantheon) develops Nativ. Its [contributor list](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) also credits the following people for code, research or ideas used upstream.

- [Tzeentchnet](https://github.com/Tzeentchnet) — Windows firmware reporting, build documentation and graphics analysis.
- [Luufen](https://github.com/Luufen) — runtime build caching, audio decoding and instruction handling.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — support for palettized textures.
- [nckstwrt](https://github.com/nckstwrt) — a fix for queued reads after decompression.

[Source revision](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Nativ license notice](NOTICES.txt#L30) · [Suggest a credit correction](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Project background

<details><summary><strong>👥 Development roles in the author’s own words</strong></summary>

<p><a href="https://github.com/VasyanVC">VasyanVC</a></p>

<p><strong>Project Creator</strong> — I define the project vision and decide which original features to preserve on PC.</p>

<p><strong>Game Producer</strong> — I plan milestones, prioritize player feedback and decide which changes go into each update.</p>

<p><strong>Visual Designer</strong> — I design the visual identity, logos, typography and window animations.</p>

<p><strong>UI/UX Designer</strong> — I design navigation, search and responsive settings layouts.</p>

<p><strong>UI Programmer</strong> — I implement panel transitions, controller focus navigation and persistent settings.</p>

<p><strong>Launcher Developer</strong> — I build onboarding, edition verification, the database and profile migration.</p>

<p><strong>Tools Engineer</strong> — I develop tools for comparing frames, checking assets and diagnosing builds.</p>

<p><strong>HUD Programmer</strong> — I build the HUD editor and tune scaling, anchoring and alignment for counters, prompts and button icons.</p>

<p><strong>PC Port Engineer</strong> — I integrate the Project Nativ runtime with the launcher and adapt game startup to Windows x64.</p>

<p><strong>Graphics Programmer</strong> — I implement render resolution controls, field of view settings and before-and-after previews.</p>

<p><strong>Rendering Engineer</strong> — I check Vulkan frame output, shadow rendering and HUD composition at different resolutions.</p>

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

<p><strong>Build Engineer</strong> — I build the Windows x64 runtime and launcher and verify package contents and file hashes.</p>
</details>

*Call of Duty: Black Ops Declassified* for PlayStation Vita © 2012 Activision Publishing, Inc.

### Libraries and artwork

- [SDL](https://www.libsdl.org/), [Vulkan](https://www.vulkan.org/) and [LLVM](https://llvm.org/) — host graphics, platform and compiler technologies.

[Monocypher](https://github.com/LoupVaillant/Monocypher) · [Kenney](https://kenney.nl/assets/input-prompts) · [VitaSDK](https://vitasdk.org/) · [SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[License texts and component notices](NOTICES.txt)

<details><summary><strong>🧭 Project goals, maintenance and voluntary support</strong></summary>

#### Project goals and distribution

<p><strong>Purpose.</strong> Use the launcher to prepare files, select a profile and start the game with saved settings. Create separate profiles for players who share a PC but want their own saves and controls.</p>

<p><strong>Distribution terms.</strong> Each component’s license governs its use, modification and distribution. The decision to distribute Reclassified at no charge places no additional restrictions on rights granted under those licenses.</p>

<p>This build runs only <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified">Call of Duty®: Black Ops Declassified</a>. The launcher selects a runtime by edition and version. The runtime checks required components against known <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final">SHA-256</a> hashes. Renaming another title cannot change those hashes. Mismatches block launch.</p>

#### Project maintenance and updates

<p><strong>Author’s role.</strong> <a href="https://github.com/VasyanVC">VasyanVC</a> maintains the game-specific adaptation, launcher interface and Windows settings integration. Reclassified builds on <a href="https://github.com/TheLostPantheon/nativ">Project Nativ</a>. Each project makes its own release decisions.</p>

<p><strong>Version differences.</strong> Controls, HUD layout, graphics options and data preparation may differ from the original game and other Project Nativ builds. Instructions for other builds may refer to different folders, commands or configuration formats.</p>

<p><strong>Release process.</strong> The Reclassified author selects changes, checks compatibility and decides when to publish. Upstream changes are not automatically incorporated. Before upgrading, check the installed version in the profile menu, read release notes and export your profile. Launcher updates and game patches are distributed separately.</p>

#### Voluntary support for the author

<p>Support is optional. Visit <a href="https://boosty.to/vasyanvc">Boosty</a> in your browser to subscribe or make a one-time contribution. You can also use the link or QR code on the launcher home screen or in <strong>Information</strong>.</p>

<p><strong>Equal access.</strong> Access to the application, features and updates is independent of contributions. Support conveys no game rights, priority service or promise to implement a feature.</p>

<p><strong>Payments.</strong> The launcher does not accept payments or request payment details. Check the recipient, fees, refund rules and privacy terms of the payment service before transferring funds. No charitable status or tax benefit is promised. Legal treatment depends on the circumstances and applicable law.</p>
</details>


## Supporter board

The home screen shows a preview. When names are available, expand the list to search for a nickname or jump to a group. In a compact window, open **Supporter board**. You can enlarge the Boosty QR code. Closing it returns you to the board.

| Section | What appears |
| --- | --- |
| ₽ **One-time donations** | Nicknames and amounts in rubles. The list is ordered by nickname, regardless of the amount. |
| 🎖️ **Subscriptions** | Marshal, General, Captain, Sergeant and Private, in that order. Each group lists nicknames without subscription prices. Empty groups stay hidden. |

Names starting with 0–9 appear first, followed by names starting with A–Z or a–z, then all other names. Within each group, numbers sort naturally, so *2Fox* comes before *12Fox*.

I update the [public supporter list](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) manually. A payment does not automatically add a name. The launcher checks the list on the home screen and can display a cached copy offline. For details, see [network access](TECHNOLOGY.md#local-data-and-network-access) and [troubleshooting](../SUPPORT.md#supporter-board). Keep payment details and receipts out of public reports.

[Full wordmark](reclassified-wordmark.svg) · [Short mark](reclassified-app-icon.svg) · [Back to start](../README.md#start-here)

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
