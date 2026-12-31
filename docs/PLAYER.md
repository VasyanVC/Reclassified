# Player guide

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Select a language</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../i18n/ru/docs/PLAYER.md"><img src="marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/de/docs/PLAYER.md"><img src="marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/fr/docs/PLAYER.md"><img src="marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/es/docs/PLAYER.md"><img src="marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/it/docs/PLAYER.md"><img src="marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/pl/docs/PLAYER.md"><img src="marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../i18n/ja/docs/PLAYER.md"><img src="marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#start-here"><picture><img src="marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;All guides</a> › <a href="README.md#player-settings">🎛️ Player settings</a></sub></p>

**Version 0.0.2 is in development. The latest Windows x64 download is 0.0.1.**<br>
🛠️ [Source and build instructions](../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Related topics in the launcher</strong></summary>

Open Information in the launcher and choose a section, or follow a link below to read the same topic here.

- 🎮 **<a href="guide/en.md#04-pc-game-settings">04 PC game settings</a>** — <a href="guide/en.md#pc-game-settings">PC game settings</a> · <a href="guide/en.md#keyboard-mouse-and-prompts">Keyboard, mouse and prompts</a> · <a href="guide/en.md#controller-sticks-motion-and-vibration">Controller, sticks, motion and vibration</a> · <a href="guide/en.md#hud-editor-favorites-and-presets">HUD editor, favorites and presets</a>
- 🎛️ **<a href="guide/en.md#05-in-game-overlay-and-settings">05 In-game overlay and settings</a>** — <a href="guide/en.md#opening-and-resizing-the-overlay">Opening and resizing the overlay</a>

</details>

<sub>These settings apply to the <picture><img src="windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows build. [Check platform availability](Installation.md#platforms) or [find a setting by keyword](Settings.csv).</sub>

[Overlay](#in-game-overlay) · [Graphics](#graphics-and-performance) · [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#hud-editor) · [Sound](#sound-and-timing) · [Menu music](#menu-music) · [Controls](#controls) · [Profiles and trophies](Profiles.md)

| I want to… | Where to go |
| --- | --- |
| 🎛️ Initial settings | The game starts in full screen with VSync on, a 60 FPS cap, a 90° field of view and 2× render scale. All four volume levels start at 100%. Input selection is automatic. Subtitle size in the HUD is set to 65%.<br>[First launch and personalization](Installation.md#first-launch-and-personalization) |
| 🎛️ Change the overlay shortcut | **Controls → Overlay toggle button → Open / close** · [Check the binding](#if-the-shortcut-stops-working) |
| 📈 Show frame times | **Graphics → Monitoring** in the launcher or **Display → Monitoring** in the overlay · Select *Frame pacing*. |
| 🖥️ Compare two image presets | **Graphics** · Pick a scene and drag the divider. Zoom in to inspect the same detail on both sides. |
| 🧩 Move a HUD element | [HUD editor](#hud-editor) · Select the mode and scene before changing the layout. |
| ⌨️ Navigate the home menu | Use **Up** or **Down** to select a menu item. Hovering over your profile opens the account panel. Pressing the confirm button on your controller still opens the selected item. To navigate the panel, move focus into it. |
| 🌐 Change the launcher language | Open the profile menu on the home screen. Choose a language or use the arrow to see all eight. The launcher saves your choice in the active profile. [Change the game language separately.](Editions.md#which-language-setting-should-i-change) |

## Searching the launcher guide

Open **Information** on the home screen. The guide contains **88 help topics** and **25 component notices**. [Browse them in launcher order](Information.md). You can search them offline. Following a link to a website requires an internet connection.

🔎 [Display](#display-frame-rate-and-field-of-view) · [Audio](#audio-samples-and-synchronization) · [Input](#controls) · [Play locked?](../SUPPORT.md#why-is-play-locked)

| To… | In the search box |
| --- | --- |
| Find a setting | Enter a few words from the heading or description. Each result contains all your search terms, in any order. Try `audio delay` in English. |
| Review several matches | Press <kbd>Enter</kbd> for the next result or <kbd>Shift</kbd> + <kbd>Enter</kbd> for the previous one. You can also use the on-screen arrows. The list wraps in both directions. |
| Return to the topics you opened | Clear the search box or choose **Contents**. The guide restores the sections that were open before you searched. |

Search uses the selected launcher language. [License texts](Notices.md) remain in their original languages. If you can’t find a translated term in a notice, try the component name, such as `zlib`.

## Game settings

### In-game overlay

**The overlay does not pause gameplay.** Pause first if needed. Drag the right edge to resize the panel from 70% to 140%. Double-click the edge to restore 100%. The HUD keeps its own scale.

**Controls → Overlay toggle button → Open / close**

Choose a key or controller button to open and close the overlay. Keyboard, standard controller and custom controller bindings are saved separately for each profile.

You can’t use mouse buttons, the scroll wheel or stick movements to toggle the overlay. The overlay saves changes to the active profile immediately. In the launcher, use **Save** to keep your settings or **Cancel** to revert pending edits.

| Overlay controls | Game 1.00 | Game 1.02 |
| --- | :---: | :---: |
| Display and audio output, color, master volume and audio delay | ✓ | ✓ |
| Field of view and individual audio levels | — | ✓ |

Choose the rendering GPU in the launcher before starting the game.

| Monitor view | When to use it |
| --- | --- |
| FPS | Keep a small counter visible during play. |
| Compact | Check pacing without covering a large part of the HUD. |
| Frame pacing | Look for spikes when motion feels uneven. |
| System | Compare resource use while changing graphics settings. |
| Detailed | Inspect timing and performance together in a repeatable scene. |

Select **Off** to hide the monitor. Each profile stores the panel’s position and scale.

### Graphics and performance

| If you change… | Keep this fixed | Watch for… |
| --- | --- | --- |
| 🖥️ Window size | Render scale | Clipped menus or a HUD that moves relative to the edges |
| 🔍 Render resolution | Window size and camera position | Detail in the 3D scene and changes in frame time |
| 🎛️ Overlay width | Window size and render scale | Text wrapping inside the overlay |

For a [graphics report](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), give both the output size in pixels and the render scale. The dimensions of a screenshot alone don’t tell us the internal rendering resolution.

[Check a blurry scene or clipped HUD](../SUPPORT.md#visual-checks) · [Compare two runs](Comparison.md#compare-two-runs)

Adjust [color presets](#color-presets) under **Display**. Use **Graphics** to compare rendering quality and monitor frame times.

Set the size of the performance readout to 75–150%. This setting is independent of the overlay width. To compare frame times, follow the same route twice after preparing shaders. Keep the power mode and VSync settings the same for both runs. Lower render resolution one step and repeat before changing anti-aliasing.

Use one scene as a reference. Set the frame target and window mode first. Change resolution, filtering and anti-aliasing one at a time. At 30 FPS, the time budget per frame is about 33.3 ms. At 60 FPS, it’s about 16.7 ms. The launcher shows sample values so you can position the performance readout. Measure actual performance in a mission.

**Graphics** offers five quality presets and **Custom**. The outline and heading identify the active preset. Pick a scene and two options above the image, then drag the divider over the same detail at 2× or 4× zoom. The preview leaves the active settings unchanged. Save the settings you want to use in the game.

| Setting | What to look for |
| --- | --- |
| Rendering device | Auto favors the higher-performance GPU. You can also select an integrated or discrete GPU. If <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader is available, use it for CPU rendering diagnostics. Choose the monitor separately under Display. |
| Shadows | **Minimum** and **Low** use 1024 × 1024 shadow maps. Low softens the edges. **Medium** uses 2048 × 2048 and **Maximum** uses 3072 × 3072. |
| Textures and models | Version **1.02** adds five detail levels for each. These controls are unavailable in 1.00. |
| Anisotropic filtering | Compare distant floors at the same camera angle. Filtering goes up to 16× and can be adjusted independently of <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA and <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | With <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off, compare <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA levels 1–4 on fine edges. Reduce <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS sharpening if bright outlines appear. Set it to zero to disable sharpening. |

**A practical comparison.** Pick a saved scene with dark corners and a bright sky. Move the comparison divider while adjusting gamma, shadows and highlights. Next, inspect fine edges with <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA and sharpen only as needed. Check motion in a mission with VSync and the frame-time view. The preview helps with color and composition, while the live panel shows actual timing.

### Color presets

In **Display**, use **Original** as a reference. Each profile can store up to five named presets. Changing the launcher language leaves your preset names intact. A name can be up to 64 bytes long when encoded in UTF-8. Accented letters and some other characters use more than one byte.

| To… | Choose… |
| --- | --- |
| Keep a new preset or a change to an existing one | **Save** in the toolbar or the [exit dialog](#save-cancel-and-reset). |
| Undo a rename while keeping the preceding tint adjustment | **Undo** once. Another **Undo** reverses the tint adjustment. |
| Leave without keeping a new preset | **Cancel** in the exit dialog. A slot used only by the discarded preset becomes available again. |
| Return the display settings to their defaults | **Reset** in the toolbar. Previously saved presets remain available. |

If the launcher cannot undo a change, check the active profile and reopen **Display** before editing again. Compare the stored name and colors with what you expected. A newer edit may have changed the same preset.

### <picture><img src="marks/amd.svg" width="20" height="20" align="absmiddle" alt=""/></picture>AMD FSR

**Graphics → <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR** is off by default. Turning it on selects **Native AA**. Choose [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) or [<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Both use earlier frames to reconstruct the image. This build does not generate intermediate frames.

| Mode | Approximate share of scene pixels rendered before reconstruction |
| --- | ---: |
| Native AA | 100% |
| Quality | 44% |
| Balanced | 35% |
| Performance | 25% |

The output size stays the same. These percentages describe pixel counts. Frame times depend on the scene, CPU and GPU. If moving objects leave trails, try **Quality**, **Native AA** or turn <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off.

- <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR must be off to adjust the separate <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**SMAA** and <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**CAS** controls. Anisotropic filtering remains available either way. Switching graphics presets keeps your <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR settings.
- If the launcher asks you to choose an <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR version, select one even if the effect is off. Save, then check shader readiness.
- After changing the monitor or rendering device, check shader readiness and repeat preparation only if prompted. Changing the audio output alone requires no shader preparation.

[Check a graphics issue](../SUPPORT.md#visual-checks) · [Component notices](Notices.md#interface-audio-input-and-rendering)

### HUD editor

Choose **Operations**, **Time Trials** or **Hostiles**, then select a scene. Drag an element on the preview and use the grid to refine placement. Compare both layouts before saving a preset. Changing a preview does not unlock a mission.

The star adds a favorite. The eye controls visibility. An enabled prompt still needs a matching gameplay event. Leave room for longer labels and input icons when switching languages or devices. The launcher translates built-in preset names. Your own HUD preset names stay as you entered them.

### Sound and timing

Use the master level for the whole mix. Adjust dialogue, effects and music independently. New profiles start at 100% master volume. The launcher preserves an existing profile’s saved value. If only one scene sounds different, check whether it is a movie with a premixed soundtrack.

The launcher plays a Russian voice sample in the Russian interface and an English sample in the other seven languages. The game uses the dialogue available for your edition and selected game language.

#### Menu music

The home screen has a separate player for *Black Standard* by <picture><img src="author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Its volume is independent of the game's music setting. If the player disappears, return to the home screen, close the profile menu and enlarge the window. Playback can continue while the controls are hidden.

| Control | Action |
| --- | --- |
| Record | Pause or resume playback. If loading fails, select the record again to retry from the last position. |
| Waveform | Click or drag to seek. On a touchscreen, drag with one finger and lift it to finish. A second touch should leave the preview in place. |
| Keyboard or controller | From the record button, press <kbd>Tab</kbd> to focus the waveform. Use **←** or **→** to move one second at a time. On a controller, focus the waveform and press **Confirm**. Press left or right on the D-pad to seek, then press **Confirm** or **Back** to finish. |
| Speaker | Mute or unmute. The track keeps advancing while muted. |
| Volume | Drag the slider or scroll over the control. |

Menu music fades out when you open **Sound**, minimize the launcher or start the game. If the launcher is quiet but you hear audio in a mission, first check the player and the <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows volume mixer. For dialogue or movie problems, see [Sound and movies](../SUPPORT.md#sound-and-movies).

#### Audio delay correction

Use **Sound → Audio delay correction** for a consistent timing gap. The launcher offers −100 to +100 ms in 1 ms steps. At **0 ms** the game still adjusts timing automatically.

| What you notice | What to try |
| --- | --- |
| You hear the sound before the matching movement | Increase the value to delay the sound. |
| You see the movement before you hear the sound | Decrease the value to reduce the added delay. |
| The gap grows, or sound breaks up | Leave the value unchanged and [check for drift or dropouts](../SUPPORT.md#sound-and-movies). |

Note the original value. Try a small change, select **Save** in the launcher and repeat the same moment on the same output. Restore the original value if it does not help. Check again after switching between speakers and headphones.

[Check sound and timing](../SUPPORT.md#sound-and-movies) · [Report a playback problem](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Controls

[Check detection, bindings and prompts](../SUPPORT.md#input-checks) · [Double inputs or changing prompts](../SUPPORT.md#double-inputs-and-changing-prompts) · [What was tested](#controls-in-version-001)

| Input | Behavior |
| --- | --- |
| Keyboard and mouse | Assign actions to keys, mouse buttons or wheel rotation. Scrolling in either direction uses the same binding. Middle-click is a separate input. |
| Controller | Choose <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box or <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console symbols. Check the detected device before tuning sticks or vibration. |
| Auto | Prompts follow the active input. Keyboard and controller movement do not add together. |

Layout names describe the prompts. They cannot add sensors or vibration to a device. For the skip prompt, hold the button until the ring fills. Releasing it early cancels the countdown.

## Controls in version 0.0.1

| Input | Observed behavior |
| --- | --- |
| Keyboard and mouse | Used during the Operation 1 session |
| <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Detected in a <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows test. [Check an input problem](../SUPPORT.md#controller-checks) |

> ✅ **Verified by the developer** · Vibration worked on the controllers the developer tested. Vibration can vary by manufacturer, controller model and revision, driver, and connection type.

<details><summary>Which <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense features were tested?</summary>

During a test in windowed mode on December 12, 2026, <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL reported support for the touchpad, gyroscope, and vibration on a connected <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense controller. The game used scripted events in controller mode.

| Signal | Evidence | Still unverified by this run |
| --- | --- | --- |
| Connection | <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows reported a <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | The name alone cannot identify USB or <picture><img src="marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibration | <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL accepted ten output commands | What the player felt, intensity and timing |
| Sensors | <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL reported a gyro and touchpad | Motion accuracy and touch gestures during play |

For a useful follow-up, include the connection you used and the response you observed. [Check existing reports](../SUPPORT.md#controller-checks).

</details>

These controls describe the build and may change. The controller result does not establish feature parity.

## Profiles and sound

Tests used a separate local profile. Field of view, volume and display settings were changed in the game and checked in the launcher. New launcher values were then checked after restart. Audio recordings tested menu music, effects and dialogue independently.

## If the shortcut stops working

1. Check the avatar and name of the active profile in the launcher.
2. In **Controls**, choose the key or controller button that opens and closes the overlay.
3. Start the game and check the hint. The hint disappears automatically. A visible FPS counter can remain on screen after it goes away.
4. If the prompt looks wrong, compare the selected button layout with the detected device. A layout changes symbols, while the binding changes the input.

## Launcher reference

<details open><summary><strong>🎛️ Using the overlay in a mission</strong></summary>

#### Opening and resizing the overlay

<p>When the game starts, look for the overlay hint. It shows the key or button assigned to your current input device. Use that control to open the overlay and press it again to close it. The five tabs are <strong>Trophies</strong>, <strong>Display</strong>, <strong>Audio</strong>, <strong>Controls</strong> and <strong>Cheats</strong>.</p>

<p>Gameplay continues while the panel is open. Pause the game first if needed. The header shows your avatar, nickname, language and active input device.</p>

<p>Drag the right edge to scale the panel from 70% to 140%. Double-click the edge to restore 100%. HUD size stays the same.</p>

<p>Windowed and Full screen switch display modes. Exit game asks for confirmation. Unsaved progress may be lost. Scroll with the wheel over the tab contents. Click a heading with an arrow to expand or collapse it. Try <strong>Display → Monitoring</strong>.</p>

#### Display, audio and monitoring in game

<p>Overlay changes apply immediately and are saved to the active profile. After exiting, open that profile in the launcher. No separate save is needed.</p>

<p>Use Display in the overlay for calibration and monitoring. Version 1.02 also lets you adjust the field of view here. In the launcher, Monitoring is under Graphics. Choose the rendering GPU in the launcher before starting the game.</p>

<p>In the overlay, Audio controls the output, master volume and delay. Version 1.02 adds individual channel levels. In the launcher, open Sound and select the speaker to test a channel. Reset affects only that setting. The default master level is 100%. If speech is hard to hear, lower music or effects first.</p>

<p><strong>Connected a monitor or headphones during play?</strong> Open <strong>Display</strong> or <strong>Audio</strong> and select the circular arrows beside the device list. Hover over a row to see the full name, then select the device. The choice is saved to the profile you launched with.</p>

#### How to test settings while playing

<p>Choose a quiet moment in the game. Opening the overlay does not pause the game. Change one setting, close the overlay with its assigned key or button and compare the results in the same scene.</p>

<p>For audio, choose a scene with both dialogue and music. Check the master volume before adjusting individual channels. For video, compare detail in shadows and highlights without changing the field of view.</p>

<p>Back in the launcher, open the same profile. If the values differ, check whether you saved your changes in the launcher or restored older settings from a backup.</p>

#### Save, cancel and reset

<p>In the launcher toolbar, Undo reverses the last edit. Reset restores section defaults. Use the adjacent reset icon where available for a single value.</p>

<p>The <strong>Save changes?</strong> dialog has no time limit. Choose <strong>Save</strong> to keep your edits or <strong>Cancel</strong> to restore the previous settings and leave the page. Press <kbd>Esc</kbd> or use the controller’s <strong>Back</strong> action to stay on the page. If you were typing in a number field, focus returns to that field so you can continue editing.</p>

<p>In Cheats, distinguish effect switches from progress changes. Before changing a record, check the active profile and wait for the confirmation button to become available. Export your profile before experimenting.</p>
</details>

<details open><summary><strong>🖥️ Display, graphics and frame timing</strong></summary>

#### Display, frame rate and field of view

<p><strong>Game window.</strong> Fullscreen changes how the game is presented. <strong>Auto</strong> follows the primary <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows display during play. Select a display by name to keep using it. The list shows aspect ratio, resolution and refresh rate. Monitor refresh in Hz describes display updates, while fps measures frames produced by the game. A 144 Hz display does not automatically raise a 60 fps limit.</p>

<p><strong>Frame rate and sync.</strong> 30 fps matches the original target. At 60 fps the system must prepare frames more frequently. Vertical sync coordinates presentation with display refresh and can affect input latency.</p>

<p><strong>Field of view.</strong> Compare the original and selected angles in one scene. A wider view shows more of the surroundings and makes a central object appear smaller. Check both indoor and outdoor scenes.</p>

<p><strong>Calibration.</strong> Choose a frame with both shadows and highlights. Move the comparison divider to see where detail disappears. The preview helps tune the picture but does not measure your display.</p>

#### Graphics, filtering and sharpness

<p>Choose the <a href="#graphics-and-performance">rendering device and quality preset</a> separately from the display. Start with <strong>Auto</strong>. Version 1.02 adds five detail levels each for textures and models. For temporal reconstruction, see <a href="#amd-fsr"><picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Internal resolution.</strong> The game renders the scene at the selected resolution and presents it in the window. Increasing it can improve fine detail and increase GPU work. A scale change can require shader preparation again.</p>

<p><strong>Filtering and anti-aliasing.</strong> Look at distant floor patterns when evaluating anisotropic filtering. <a href="https://github.com/iryoku/smaa"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> levels adjust processing of high-contrast edges in the rendered picture. Check thin lines and diagonals. The <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA level is not a resolution multiplier.</p>

<p><strong><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Sharpness).</strong> The filter uses the contrast-adaptive sharpening (<picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS) algorithm. Compare both halves of a single frame. If bright halos or noise appear, reduce the value. Sharpening emphasizes existing edges and cannot recover missing texture detail.</p>

<p>Filtering can be off or set to 2×, 4×, 8× or 16×. With <a href="#amd-fsr"><picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> off, choose an <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA level from 1 to 4 or turn it off. A sharpness level of 0% disables <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Shadow quality can be set independently.</p>

#### Choosing picture settings

<p><strong>Suggested order.</strong> Check the window settings and frame target first. Measure frame time in one scene. Adjust internal resolution, filtering and <a href="https://github.com/iryoku/smaa"><picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> separately, then tune sharpness. This helps distinguish changes in detail from edge contrast.</p>

<p><strong>How <picture><img src="marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA works.</strong> The algorithm detects edges from luminance differences, then uses nearby edges and lookup tables to compute blending weights. The final pass blends neighboring pixels with those weights. Applying strong sharpening afterward can emphasize edges again.</p>

<p><strong>Comparison limits.</strong> A preview frame helps examine still details. Launch a level to judge movement, latency and intermittent slowdowns. The preview shows sample values. It doesn’t measure your PC’s performance.</p>

#### Monitoring and interpreting metrics

<p><strong>Choosing a view.</strong> FPS only is useful for a persistent counter. Compact adds pacing information. System and detailed views help compare workload and timing. Frame pacing plots changes in frame time.</p>

<p><strong>Reading the values.</strong> A steady 60 fps allows about 16.7 ms per frame, and 30 fps about 33.3 ms. Spikes represent slower frames. The 1% low helps reveal occasional slowdowns hidden by an average.</p>

<p><strong>Preview and measurement.</strong> The launcher shows sample values for positioning and sizing. Actual measurements appear during gameplay. Compare the same scene under similar conditions and change one setting at a time.</p>

<p>If the counter covers your minimap, open Display in the overlay. Under Monitoring, adjust the horizontal and vertical position or set the size to 75–150%. Select Off to hide it.</p>
</details>

<details open><summary><strong>🔊 Audio channels and settings by profile</strong></summary>

#### Audio, samples and synchronization

<p><strong>Output.</strong> Auto follows the default <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows output during play. If connecting headphones changes that default, the sound switches without a restart. The icon shows the device type. To keep using one output, choose it by name. Use the arrows to refresh the list.</p>

<p><strong>Volume levels.</strong> Master volume controls the overall level. Effects, voices and music have separate controls. Raising one category cannot restore sound while the master level is zero. After unplugging headphones, check the game’s output and mute setting in <strong>Volume Mixer</strong>. Each output can have a different mute state.</p>

<p><strong>Preview.</strong> Use the speaker buttons to compare categories. The Russian interface uses a Russian voice sample. All other interface languages use the English sample. Previewing audio leaves the game language unchanged. A movie may already have speech, music and effects mixed into a single track.</p>

<p><strong>Synchronization.</strong> The offset shifts audio relative to video in milliseconds. Make small adjustments and compare the same event. Check again after changing the output device. <a href="#menu-music">Menu music</a> has its own volume. Muting the player keeps the track running.</p>

#### PC game settings

<p><strong>Display</strong> selects the screen for the window. The rendering device draws the frames. Render resolution sets the image size before it reaches the display.</p>

<p><strong>Display and graphics.</strong> Display covers window mode, frame rate, field of view and color. Graphics controls rendering resolution, texture filtering, anti-aliasing and sharpening.</p>

<p><strong>Controls.</strong> Map keyboard keys, mouse buttons and wheel input. Choose a controller layout, adjust sticks and vibration. Prompts reflect the selected device and bindings. Vibration depends on hardware and connection type.</p>

<p><strong>HUD editor.</strong> Choose a mode and scene, drag elements on the preview, resize them or change visibility. Star frequently used items and compare your layout with the original.</p>

<p><strong>Audio and monitoring.</strong> Adjust master volume and individual audio categories. Choose a simple FPS counter or detailed frame timing. Move and resize the monitor in the preview.</p>

<p><strong>Profiles.</strong> Settings, saves, local trophies and statistics are kept per player. Export your profile to move it. Gameplay modifiers can affect progress, so back up your profile first.</p>
</details>

<details open><summary><strong>🎮 Bindings and device prompts</strong></summary>

#### Overlay shortcut and input device

<p>In Controls, select the device, expand Overlay toggle button and select Open / close. Press the new key or controller button.</p>

<p>Stick axes, the wheel and mouse buttons cannot toggle the overlay. Choose an unused key or button so you don’t open the overlay by accident.</p>

<p>If the shortcut fails, check the input source. Keyboard, gamepad and custom device have separate bindings. The adjacent reset icon restores the default.</p>

#### Actions, bindings and icons

<p>Find the action by name in Controls. Keyboard and mouse, gamepad and custom device can each use a different binding. If a guide uses a different layout, follow the action name.</p>

<p>For Pause, read the icon beside the action for the selected source. Changing icon families changes prompts. Select the action to rebind it.</p>

<p>If a prompt differs, check your profile and the last device used in Auto mode. Compare Controls with the HUD. The overlay has a separate Open / close action.</p>
</details>

<details open><summary><strong>🧩 Input devices, HUD and button prompts</strong></summary>

#### Keyboard, mouse and prompts

<p><strong>Remapping.</strong> Choose an input device and action, then press the desired key or button. Rotate the wheel to bind scrolling. Both directions share one binding. Middle-click is a separate input. Check that related actions remain accessible after changes.</p>

<p><strong>Action context.</strong> A tap and a hold can trigger different actions. Reload and interaction, for instance, depend on press duration. The keyboard offers a separate prone binding.</p>

<p><strong>Labels.</strong> Prompts use the active layout. If a symbol looks unexpected, check the profile, input device and saved changes. HUD icon sizing is separate from binding an action.</p>

<p>Auto switches to the active input. Press a key or move the mouse, then press a controller button or move a stick. Watch the prompts change. Movement is not added across devices. For a nonstandard device choose Custom device and map buttons and both directions of each axis.</p>

<p>In the overlay, expand the front or rear console view and click a highlighted area to jump to its action group. To restore just one binding, right-click the modified row and select <strong>Reset binding</strong>.</p>

#### Controller, sticks, motion and vibration

<p><strong>Layout.</strong> <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box and <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console change button symbols. The connection and feature indicators use the color of the selected layout. Pressing a button highlights its assigned actions, and the diagram shows stick movement.</p>

| Symbol family | Examples |
| --- | --- |
| <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Device information.</strong> To select the active controller, the launcher uses <a href="https://github.com/libsdl-org/SDL"><picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> to read its ID, family, connection type, rumble and gyro capabilities. Diagnostics use axis values and button states. Gyro testing reads angular velocity on three axes. These readings are processed on the player’s PC.</p>

<p><strong>Input tests.</strong> In Controls, select the connected controller. Use <strong>Test sticks</strong> with the sticks at rest, then move them through their full range. If <strong>Test gyroscope</strong> is available, check the readings while the controller is still, then tilt it. Changing the button layout cannot enable a missing sensor.</p>

<p><strong>Vibration.</strong> Keep the launcher in focus. Enable vibration, choose a low strength above zero and select <strong>Test vibration</strong> once. Wait for the button to become available again. If it disappears when you switch connections, check whether the new connection reports vibration support. Compare the test with a specific in-game event and <a href="../SUPPORT.md#controller-checks">report the two results separately</a>. Strength applies to local game events. Motor and effect support depend on the controller and connection.</p>

<p>Names indicate layout families. Axes, buttons and sensors depend on <picture><img src="windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows and <picture><img src="marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL detection. The <picture><img src="wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller requires a compatible driver or adapter. A single <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> lacks a second stick. Use a pair recognized as one pad.</p>

#### HUD editor, favorites and presets

<p><strong>Scene selection.</strong> Select Operations, Time Trials or Hostiles. Choose a thumbnail or use the arrows. Comparison displays the original frame alongside your design. Changing the preview neither starts a mission nor unlocks it in the profile.</p>

<p><strong>Catalog.</strong> Search by element name. The star controls favorites and the eye controls game visibility. Removing a favorite leaves it in the full catalog with its visibility unchanged.</p>

<p>You can toggle the elimination marker separately. Move the hit marker to position both markers. The stance indicator has its own position and scale.</p>

<p><strong>Editing on the frame.</strong> Select, move and scale an element. Use the grid and fullscreen view for fine placement. Collapse the floating panel or drag its header away from the area you are editing.</p>

<p><strong>Prompts and buttons.</strong> Review button size and opacity, interaction messages and the skip prompt. Compare short and long labels. Some notices appear only when an event occurs, even with visibility enabled.</p>

<p><strong>Saving a layout.</strong> Give the layout a name, then reopen the HUD editor in the same profile. Check the preset name, favorites and the position of the floating panel. If the launcher cannot confirm a save, check the selected profile before trying again. Keep the previous preset until you know which layout is active. Before resetting, confirm which preset is selected.</p>

#### HUD events and skipping videos

<p><strong>Prompts.</strong> An action icon follows the binding in the current layout. Use the associated HUD group to position it. Leave room for long names, numbers and key symbols when scaling. Check the layout across game modes.</p>

<p><strong>Transient elements.</strong> Equipment changes, warnings and interactions follow game events. Enabling an element allows it to appear when triggered. The editor may keep a sample visible so you can position it.</p>

<p>In 1.02, the reticle or hit marker briefly turns red when the game credits you with an enemy kill. A normal hit does not trigger this flash.</p>

<p>When your stance changes, a silhouette and the assigned button appear for about a second. The silhouette shows your new stance and can vary by character.</p>

<p>When you switch weapons, both slots appear for about two seconds. The active weapon is highlighted.</p>

<p><strong>Videos.</strong> Hold the indicated button until the ring fills to skip the current sequence. Releasing it early cancels the countdown. Holding it again brings a hidden prompt back into view.</p>
</details>

## Understanding missing statistics

A dash can mean there is no recorded value. An old save may predate a counter. Importing a profile leaves missing timestamps blank. The total already includes the individual values in the breakdown.

[Read about data and networking](TECHNOLOGY.md#local-data-and-network-access) · [Report a documentation issue](../CONTRIBUTING.md)

---

[Start here](../README.md#start-here) · [Manage profiles](Profiles.md) · [Track trophies](Profiles.md#local-trophies)

[Controls and device report](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Back to 🎛️ Player settings](README.md#player-settings) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
