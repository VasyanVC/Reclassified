# Test history

<sub>[Reclassified](README.md#start-here) › [All guides](docs/README.md) › [📊 Testing](docs/README.md#testing)</sub>

[Current compatibility](README.md#compatibility) · [Before switching builds](docs/Installation.md#updates) · [What each check means](docs/Editions.md#how-to-read-the-results)

[Open regressions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Add a follow-up to an issue](docs/Reports.md#copy-a-follow-up-comment) · [How to verify recent changes](docs/Feedback.md#recent-improvements-to-verify) · [What still needs testing](docs/Feedback.md#known-limits-and-test-gaps)

## Test results

- **Firmware checks** · The launcher rechecks a selected file before installation. [System software verification](docs/Installation.md#4-set-up-system-software) requires an unmodified official Sony PUP. The target is 3.74 or later. This build accepts 3.74 only.
- **Radeon performance** · [Plugged-in retests](docs/Performance.md#plugged-in-retests) showed mixed results. A [separate Mission 7 test](docs/Performance.md#mission-7-repeatability) averaged 15.53 FPS across the two final runs. Neither sustained 60 FPS.

**Private development build · Windows x64 · Test snapshot of December 15, 2026**

| Area | Observed in the test build | What remains open |
| --- | --- | --- |
| Campaign | Operation 1 ran on PCSB00232 with update 1.02. A separate [Radeon test](docs/Performance.md#radeon-campaign) sampled ten mission entrances. | Completion of the full campaign |
| Editions | Verified the package files used by all eight edition and version combinations | Full playthroughs across regions |
| Input | Keyboard and mouse in a mission, DualSense detection | Physical vibration, motion input and a full controller playthrough |
| Settings | Volume, field of view and display mode persisted between the game and launcher after restart | Coverage across more displays and PCs |
| Overlay | Confirmed that an in-game binding change appeared in the launcher | Other physical controllers and custom layouts |
| Performance | Switched between five monitor views and Off | Performance across different PCs |
| Local trophies | Earned a bronze trophy and confirmed it after restarting | Every trophy condition |
| Audio | Independent mute checks for voices, effects and menu music | Listening quality throughout the game |

[Compare measurements](docs/Comparison.md) · [How to read package checks](docs/Editions.md#reading-the-table)

## 2026-12-15

### Repeatable comparisons

- [Title-screen test](docs/Performance.md#overlay-cost) with two windows per state and a separate [launcher handoff check](docs/Performance.md#launcher-measurements). See the [comparison guide](docs/Comparison.md) to repeat the checks.

### Launcher and overlay measurements

- The launcher loads four help images on demand. The desktop and compact checks included license text, navigation and startup.
- [Before and after measurements](docs/Performance.md#overlay-cost) cover CPU and resident memory on the title screen. The scene benchmark further up that page used a different build.

### Overlay and profile controls

- The launcher reflected a change to the overlay binding made in game.
- Keyboard and controller prompts reflect the saved shortcut. The default master volume is now 100% for new settings. Existing explicit volume choices are preserved.
- The compact launcher test covered shortcut capture and restore, trophy display and navigation. Software input tests checked 26 controller button slots and triggers. They do not measure physical vibration or motion sensing.
- All six runtime builds matched their packaged counterparts. These checks do not expand mission coverage to other editions.

## 2026-12-14

- **Package integrity** — six Windows executables matched their corresponding build outputs. Four dedicated executables cover 1.00. Two executables cover 1.02 for all four editions, one for the US and one shared by the remaining three.
- **Operation 1** — tested PCSB00232 1.02 with an isolated profile. Checked keyboard and mouse, the overlay shortcut and display changes.
- **Profile persistence** — verified field of view, volume and display mode across the launcher and game after a restart.
- **Sound** — captured Windows audio output while muting dialogue, effects and menu music separately. Subjective listening quality remains unassessed.
- **Monitoring** — checked FPS, Detailed, Frame pacing, System, Compact and Off. Verified that the shortcut hint cleared while the monitor stayed visible.
- **Trophies** — confirmed that a bronze trophy earned during offline play remained after restarting.
- **Practice** — 14 scripted sessions produced evidence for seven of eight tested effects. The ally protection effect was not confirmed.

This log records changes to internal builds. No public build is available yet.
