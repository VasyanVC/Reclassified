# AI disclosure

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🧩 Project reference](README.md#project-reference)</sub>

**Reclassified was developed with AI assistance.** [VasyanVC](https://github.com/VasyanVC) used GLM, DeepSeek and OpenAI Codex for engineering work, including code generation. The maintainer reviews changes and decides what to publish. See [how to credit AI assistance](#contributing-with-ai) and [what the repository license covers](Rights.md#repository-license).

## Tools and responsibilities

| Tool | How it was used | Developer on GitHub |
| --- | --- | --- |
| [GLM](https://docs.z.ai/guides/overview/overview) | Explored the project structure, mapped dependencies between modules and drafted code changes. | [Z.ai · @zai-org](https://github.com/zai-org) |
| [DeepSeek](https://www.deepseek.com/) | Helped read existing code, compare possible implementations and investigate causes of bugs. | [DeepSeek · @deepseek-ai](https://github.com/deepseek-ai) |
| [Codex](https://openai.com/codex/) | Generated and integrated code, ran project build scripts, examined logs and tested the interface. | [Codex agent](https://github.com/codex) · [OpenAI](https://github.com/openai) · [Codex repository](https://github.com/openai/codex) |

The table identifies the tools documented in the launcher’s **Information** panel. The exact versions of GLM and DeepSeek were not recorded for every task. The links identify the providers and the Codex project. They do not imply a partnership or endorsement.

## Where to find a contribution

| Looking for | Start here |
| --- | --- |
| Who wrote a specific change | Open the [commit history](https://github.com/VasyanVC/Reclassified/commits/main/) and select the change to see its author and any linked co-authors. |
| Who developed the recompiler | See [Project Nativ and its contributors](Projects.md#project-nativ-contributors) for the upstream work behind the port. |
| Which tools helped with a change | Check the pull request’s **Sources and AI assistance** section for the tool, affected files and verification steps. |

A provider profile identifies the organization behind a tool. A commit credit identifies work on a particular change. The [full credits](Projects.md#credits) also cover research and upstream work that happened outside this repository.

## What runs on your PC

The [Project Nativ toolchain](TECHNOLOGY.md) translates game instructions ahead of time. A native compiler builds the Windows executable. At launch, Reclassified selects the runtime for your edition and loads your local profile. No AI account, model download, subscription or API key is required to play.

The launcher does not send your inputs, profiles, saves or trophy records to these AI providers. Firmware downloads, release checks and external trophy guides have separate [network behavior](TECHNOLOGY.md#local-data-and-network-access).

## How to read test claims

[📦 Package checks](Editions.md#how-to-read-the-results) · [🎮 Gameplay milestones](Community.md#which-test-stage-should-i-choose) · [📊 Measured performance](Performance.md#choose-a-test)

A suggestion from a model is a starting point for a change. The project records separate evidence for different questions.

| Question | Evidence |
| --- | --- |
| Does the package contain the intended runtime? | [Edition checks](Editions.md#how-to-read-the-results) |
| Did the game reach a mission? | [Recorded gameplay tests](../CHANGELOG.md#test-results) |
| What changed in CPU or memory use? | [Measurement conditions and limitations](Performance.md#overlay-cost) |
| What has yet to be verified? | [Development roadmap](ROADMAP.md) |

## Contributing with AI

If a tool materially helped with a contribution, describe the tool, the affected files and the checks you ran. Identify upstream sources for reused material. Keep game files, firmware, keys, private logs and personal information out of public reports and prompts.

When a version is unknown, name the tool and leave the version unspecified. If a change has only been reviewed on paper, say so. The [pull request template](../.github/PULL_REQUEST_TEMPLATE.md) includes space for this information.

[Rights and distribution](Rights.md) · [Developer credits](Projects.md#credits) · [Start here](../README.md#start-here)

<details><summary><strong>📝 Development notes from the launcher</strong></summary>

#### AI development tools

<p><strong><a href="https://docs.z.ai/guides/overview/overview">GLM</a> (<a href="https://z.ai/">Z.ai</a>).</strong> The author used GLM models to explore the project structure, understand module dependencies and draft code changes.</p>

<p><strong><a href="https://www.deepseek.com/">DeepSeek</a>.</strong> Assisted with reading existing code, comparing implementation options and investigating potential causes of errors. Specific GLM and DeepSeek model versions are not documented per task.</p>

<p><strong><a href="https://openai.com/codex/">Codex</a> (<a href="https://openai.com/">OpenAI</a>).</strong> The author used Codex to generate and integrate code, run build scripts, inspect logs and test the interface. Project tools perform compilation. The author decides which changes to include.</p>

<p><strong>Data and access.</strong> Playing requires no AI models, API keys or accounts with these services. The launcher does not send them controller input, profiles, saves or statistics. Provider terms govern the author’s use of development tools. Naming a provider implies no role in publishing or endorsing this project.</p>
</details>

---

<sub>[↑ Back to 🧩 Project reference](README.md#project-reference) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
