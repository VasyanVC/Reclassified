# Contributing to Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="i18n/ru/CONTRIBUTING.md"><img src="docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/de/CONTRIBUTING.md"><img src="docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/fr/CONTRIBUTING.md"><img src="docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/es/CONTRIBUTING.md"><img src="docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/it/CONTRIBUTING.md"><img src="docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/pl/CONTRIBUTING.md"><img src="docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="i18n/ja/CONTRIBUTING.md"><img src="docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#start-here"><picture><img src="docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;All guides</a> › <a href="docs/README.md#project-reference">🛠️ Contributing</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Files and build steps

Local tests covered all four regional selections, invalid inputs, profile separation and a launch of PCSB00232 with update 1.02. These tests used SDK arguments. Catalog installation has not been tested.

Include a short description, the affected version, steps to reproduce the issue and the results of relevant tests. Keep generated files, profiles, credentials and game data out of patches.

The launcher, recompiler and runtime sources are in src. A full build requires separate dependencies and local inputs. The repository excludes the game, firmware and keys.

To build the 0.0.2 desktop preview, you also need the original Windows ZIP for 0.0.1. It supplies resources and precompiled players.

In [RecompLauncher](https://recomplauncher.com/sdk), open **Easy Setup** for Reclassified 0.0.2 and select the base game folder. You can also supply a separate 1.02 update folder for the same region and official PS Vita system software 3.74, either as an original PUP file or a verified system folder.

RecompLauncher imports the selected files once during preparation. Wait for confirmation, then select **Play** to open Reclassified. If you skipped system software, add it in Reclassified. Prepare shaders, then start the game.

You can open Reclassified.exe directly without installing RecompLauncher. For a direct launch or after choosing **Skip Easy Setup**, import the files manually in Game setup. Reclassified never asks you to locate the RecompLauncher installation folder.

Once the import is confirmed, the game is saved in the library. You no longer need the original copy to play. You can delete the source files or game image outside the installation. Keep a backup for reinstallation.

Keep the entire Reclassified installation, including `Data` for direct launches and `recompdata` for launches through [RecompLauncher](https://recomplauncher.com/sdk). Profiles do not transfer automatically between these folders.

**For developers testing a local build only.** In RecompLauncher, enable Developer tools under Settings → Developers. Use Add a build to select the output folder containing Reclassified.exe and recomplauncher.json.

A [RecompLauncher](https://recomplauncher.com/sdk) catalog listing has yet to be confirmed.

Original Reclassified code and documentation automation are licensed under [GPL-3.0-only](LICENSE). Third-party components retain their own licenses. This grants no rights to the game, firmware, artwork or trademarks.

📄 [recomplauncher.json](src/recomplauncher.json) · [src/NOTICE.txt](src/NOTICE.txt)

<details>
<summary><picture><img src="docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🚀 **<a href="docs/guide/en.md#01-overview-and-first-steps">01 Overview and first steps</a>** — <a href="docs/guide/en.md#troubleshooting-and-reporting-bugs">Troubleshooting and reporting bugs</a>
- ⚖️ **<a href="docs/guide/en.md#09-rights-and-terms">09 Rights and terms</a>** — <a href="docs/guide/en.md#ways-to-contribute">Ways to contribute</a> · <a href="docs/guide/en.md#reports-videos-and-add-ons">Reports, videos and add-ons</a>

</details>

[Overview](README.md) · [Test history](CHANGELOG.md)

## How to help

📝 [Documentation feedback](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Security policy](SECURITY.md) · 🗺️ [Development roadmap](docs/ROADMAP.md)

Use **Issues → New issue** for a missing explanation, incorrect compatibility entry or broken link. Please write in English. Search existing reports first.

> [!CAUTION]
> 🔒 For a security issue, ask the maintainer for a private channel first. Keep sensitive details out of public issues and discussions. [Payment safety](SECURITY.md#payment-safety)

Link to the affected section, explain the problem, and suggest a correction. For compatibility questions, the title ID and game version are the only details we need to identify your edition. Do not upload game files, keys, firmware, profiles, screenshots containing personal information or unredacted logs.

When preparing a documentation pull request, use relative links and keep the summary and roadmap in sync. Check the README on both a phone and a desktop computer. Keep observed results separate from planned support.

## Confirm a bug without writing code

**Portable build 0.0.1 · December 31, 2026** · Compare a first launch in a new folder with a second launch using the same profile. After moving the folder, check that your language, avatar and game progress are intact.

📦 [Installation steps](docs/Installation.md) · 🛟 [Startup help](SUPPORT.md)

Start with [open bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). If you have authorized access to a build, check the original report for the exact edition, version and scene. Skip any step that risks data loss. Post your result in the original thread using one of the options below.

| Outcome | What to add |
| --- | --- |
| Observed | Build, title ID, game version, attempts and first visible difference |
| Not observed | Same details plus any differences in settings or hardware |
| Unable to test | Mention a blocker only if you can clarify the report |

If you can’t reproduce a bug on your first attempt, it may still be present. When proposing a documentation change or a patch, include the issue number in the pull request. [Reporting guide](docs/Reports.md).

## Triage reports and suggestions

Use **bug** for unexpected behavior, **enhancement** for new capabilities and **documentation** for guides. Check [all issues](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) before merging duplicates. A proposal with many comments is not automatically scheduled. When a fix lands, record the affected build and test conditions in the [test history](CHANGELOG.md).

<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub groups merged pull requests by their own labels for generated release notes. Apply the relevant label to the pull request as well as the issue. If a change spans categories, use the primary user impact. Keep private test results separate from public release claims.

## Prepare the issue filters

<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub only applies labels that already exist. On the default branch, a maintainer can open **Actions → Prepare issue labels → Run workflow** and leave **Preview** selected. The summary lists existing and missing labels. Preview has read access only.

Choose **Create missing** in a separate manual run to add missing labels. This mode needs permission to write issues. It never renames, recolors or removes existing labels and does not change older issues. If a run stops partway through, preview again before retrying. No workflow runs on a player submission.

If Actions is unavailable, create the missing names manually from the [label list](.github/labels.py). Without these labels, players can still search the [tracker by title or symptom](docs/Reports.md#find-an-existing-report).

## Check a documentation change

| Review in <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | What to verify |
| --- | --- |
| 📝 **Files changed** | Check the wording and scope. For a generated checklist, review the [generator](.github/setup_cards.py) alongside the output. |
| 👁️ **Rendered Markdown** | Open the file on the proposed branch. Expand each edited section and check that tables, lists, and code blocks end where intended. |
| 🔗 **Reader navigation** | Start at [All guides](docs/README.md), follow the edited link, then return via the link at the top. For an issue form, verify the linked guide and the exact option names. |
| 🌐 **Launcher translations** | Match the [Information topic](docs/Information.md#sections) by its section and purpose. Check all eight languages for the same prerequisites, warnings, version numbers and steps. Update all eight guides and use the menu labels shown in each language. |

For a fix that depends on a particular view, describe the page, section, and screen width you checked. Avoid including private screenshots.

Open the pull request’s **Checks** tab and inspect **Documentation checks**. The job checks relative paths, headings and component notice targets. It also checks the stated firmware requirements, issue form links and all 24 offline setup kits with their <picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 manifests. Maintainers can also run it from **Actions** on the default branch. A passing check cannot confirm gameplay, external websites or license terms.

## Maintain the searchable tables

Keep [Compatibility.csv](docs/Compatibility.csv) in README edition order with the base version first. Update the [edition guide](docs/Editions.md) alongside each evidence change. Keep the **Package**, **Launcher test** and **Gameplay evidence** columns independent. Record a launch only after checking the selected executable, the game session and the return to the same profile. Record a mission only after observing gameplay. The documentation workflow compares the eight rows against the guides and checks the six runtime groups.

For [Settings.csv](docs/Settings.csv), use one task per row. Include the terms a player might search for, the menu and one concrete action. Quote fields containing commas. The workflow rejects duplicate keys, incomplete rows and spreadsheet formula prefixes. Verify the actual setting in the launcher before changing its description.

## Keep setup instructions in sync

The [eight checklists](docs/Setup.md) come from the compatibility table and the [checklist generator](.github/setup_cards.py). After reviewing a change to the source records, run the following from the repository root and include the updated guide in the same pull request.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

The documentation job rejects an outdated guide. The [manual workflow](.github/workflows/setup.yml) takes a title ID, version and import format. For archives, an optional unpacked byte count adds a [temporary space estimate](docs/Installation.md#archive-space-check) to the summary and checklist. Keep the 8 GiB limit and 256 MiB reserve in sync with the importer. The artifact contains exactly four files and requests seven days of retention. Its <picture><img src="docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 values apply to the unedited files inside the ZIP. Neither job needs a game, firmware or user profile.

## Discussion forms

The [community guide](docs/Community.md) links to three <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions categories. To activate the forms, enable Discussions with **Q&A** in the question and answer format and **Ideas** and **Show and tell** as open discussions. Their URL slugs must match the template filenames on the default branch. The templates do not create categories.

If the repository name or category slugs change, update the links and the issue chooser together. The documentation check verifies local targets. Confirm the live forms in <picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub after publication.

## Community

[Report formats](docs/Community.md) · [Benchmark methodology](docs/Performance.md)

Search <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a> for similar reports before opening a new one. Include the launcher and game versions, title ID, steps to reproduce the issue, and the expected and actual results. Keep saves, personal details, keys and game files private.

### Support on Boosty

Support is optional. [Subscriptions](https://boosty.to/vasyanvc) and [one-time donations](https://boosty.to/vasyanvc/donate) have no effect on access to features, updates or builds. The list is public. Choose a nickname you’re comfortable sharing. Keep receipts and payment details private. Check <picture><img src="docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty for current prices.

🔐 **Who updates the list** · Anyone can view and download the list. Only the owner of the developer account can edit the original. [<picture><img src="docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Official list · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Supporter board](docs/Projects.md#supporter-board) · [<picture><img src="docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monthly subscription ↗](https://boosty.to/vasyanvc) · [₽ One-time donation ↗](https://boosty.to/vasyanvc/donate) · [Payment safety](SECURITY.md#payment-safety)

## Sources and AI assistance

Credit any material you reused and link to its source and terms. If AI helped, name the tool, identify the affected files and describe what you checked yourself. Include any untested steps. Omit private prompts, credentials and game data. See [contribution guidance](docs/AI.md#contributing-with-ai).
