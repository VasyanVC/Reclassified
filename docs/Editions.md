# Edition guide

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🎮 First launch](README.md#first-launch)</sub>

Match the title ID on the card or in the application metadata. Start with your own legally purchased copy of the original 1.00 game. For version 1.02, add the update with the same ID. Both paths require [official, unmodified PS Vita system software](Installation.md#4-set-up-system-software). The target is 3.74 or later. This build accepts 3.74 only.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Start with the exact version checklist](Setup.md) · [Why the runtime changes](TECHNOLOGY.md#launch-diagram)

## Find a game language

Choose a language, confirm the title ID on your copy and open the checklist for your version. A patch must match the base game even when two editions share a language.

| Game languages | Title ID | Setup by version |
| --- | --- | --- |
| English (UK), French, German, Italian, Spanish | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| English (US) | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| Japanese | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| Polish, Russian | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

<details><summary>Why does the launcher sound different from the game?</summary>

The launcher language controls the voice preview, local trophy notifications and the skip prompt. Game text, dialogue and movies depend on the files in your edition. Changing the launcher language does not replace those files.

For example, the launcher can display German while a US copy uses English. If dialogue is silent, [check the audio settings](../SUPPORT.md#sound-and-movies) before changing editions.

</details>

**Launcher languages** · English, Russian, German, French, Spanish, Italian, Polish and Japanese.

[Report a language problem](Feedback.md#report-a-language-problem) · [Request another language](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Search the test records

Open [Compatibility.csv](Compatibility.csv). Search for **English** to compare the US and UK language options, **1.02** for updated editions or **Operation 1** for the recorded mission. The runtime group identifies the executable used by the package. Editions marked **Shared update** still require their own region's patch.

Select a version in the [edition checklist](Setup.md#choose-your-copy) for report links specific to your copy. To reference a table row, select its number on GitHub and copy the address. Include the title ID and version too, since rows can move.

## How to read the results

[Compare all editions and versions](Setup.md#choose-your-copy) · [Choose a test stage](Community.md#which-test-stage-should-i-choose)

**Package verified** means the local build and its packaged runtime matched the expected edition selection. **Mission observed** means a recorded test reached gameplay for that exact combination. An empty mission record means unknown coverage. Completing the full campaign is a separate test.

[Test another build of this edition](Comparison.md) · [See the recorded test history](../CHANGELOG.md)

## PCSB00232

**Russia and Poland** · Russian, Polish

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSB00232 base | Package verified |
| 1.02 | PCSB00232 base and PCSB00232 patch | Package verified. Operation 1 observed |

Use this edition for Russian or Polish. The [Operation 1 record](../CHANGELOG.md#test-results) applies to version 1.02.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSE00097

**United States** · English (US)

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSE00097 base | Package verified |
| 1.02 | PCSE00097 base and PCSE00097 patch | Package verified |

The US update has its own runtime. The European patch cannot substitute for it.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSB00213

**Europe** · English (UK), German, French, Italian, Spanish

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSB00213 base | Package verified |
| 1.02 | PCSB00213 base and PCSB00213 patch | Package verified |

The other European edition, [PCSB00232](#pcsb00232), uses different language files. Keep the two installations separate.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## PCSG00135

**Japan** · Japanese

| Game version | Required game files | Test coverage |
| --- | --- | --- |
| 1.00 | PCSG00135 base | Package verified |
| 1.02 | PCSG00135 base and PCSG00135 patch | Package verified |

The launcher can display English while the game stays in Japanese. The interface language does not replace dialogue or movies.

[Prepare this copy](Installation.md) · [Storage figures](Performance.md#local-storage) · [Report a test](Community.md#report-template)

## Switching editions

Back up the active profile before switching. Select the new title ID, verify the files, then check shader readiness. Use separate profiles for independent saves. Keep source packages and profile backups private.

[Start here](../README.md#start-here) · [Why there are six executables](#reading-the-table)

## Reading the table

Look for your title ID and game version together. An update can change executable code even within the same edition. A package match checks the contents of the local test package against the build output. A mission test additionally demonstrates an observed session for that exact combination. The compatibility table lists supported combinations. The test log separately records which editions were played.

**Why six executables cover eight combinations.** Each 1.00 edition has a dedicated build. On 1.02 the US edition uses one executable and the other three share a second executable with region-specific files. All four title IDs support both versions. Use the update for your exact title ID.

[Return to compatibility](../README.md#compatibility)
