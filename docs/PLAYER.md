# Player guide

<sub>[Reclassified](../README.md#start-here) › [All guides](README.md) › [🎛️ Player settings](README.md#player-settings)</sub>

<sub>These settings apply to the internal Windows build. [Check platform availability](Installation.md#platforms) or [find a setting by keyword](Settings.csv).</sub>

[Overlay](#in-game-overlay) · [Graphics](#graphics-and-performance) · [HUD](#hud-editor) · [Sound](#sound-and-timing) · [Controls](#controls) · [Profiles and trophies](Profiles.md)

| I want to… | Where to go |
| --- | --- |
| 🎛️ Change the overlay shortcut | **Controls → Overlay toggle button → Open / close** · [Check the binding](#if-the-shortcut-stops-working) |
| 📈 Show frame times | **Graphics → Monitoring** in the launcher or **Display → Monitoring** in the overlay · Select *Frame pacing*. |
| 🧩 Move a HUD element | [HUD editor](#hud-editor) · Select the mode and scene before changing the layout. |

## Game settings

### In-game overlay

**The overlay does not pause gameplay.** Pause first if needed. Drag the right edge to resize the panel from 70% to 140%. Double-click the edge to restore 100%. The HUD keeps its own scale.

**Controls → Overlay toggle button → Open / close**

Choose a key or controller button to open and close the overlay. Keyboard, standard controller and custom controller bindings are saved separately for each profile.

Mouse buttons, the scroll wheel and stick axes cannot toggle it. Overlay changes save immediately to the active profile. In the launcher, use **Save** to keep ordinary settings or **Cancel** to revert pending edits.

| Monitor view | When to use it |
| --- | --- |
| FPS | Keep a small counter visible during play. |
| Compact | Check pacing without covering a large part of the HUD. |
| Frame pacing | Look for spikes when motion feels uneven. |
| System | Compare resource use while changing graphics settings. |
| Detailed | Inspect timing and performance together in a repeatable scene. |

Select **Off** to hide the monitor. The panel position and scale belong to the profile.

### Graphics and performance

| If you change… | Keep this fixed | Watch for… |
| --- | --- | --- |
| 🖥️ Window size | Render scale | Clipped menus or a HUD that moves relative to the edges |
| 🔍 Render resolution | Window size and camera position | Detail in the 3D scene and changes in frame time |
| 🎛️ Overlay width | Window size and render scale | Text wrapping inside the overlay |

For a [graphics report](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), give both the output size in pixels and the render scale. A screenshot's dimensions alone cannot tell us the internal rendering resolution.

[Check a blurry scene or clipped HUD](../SUPPORT.md#visual-checks) · [Compare two runs](Comparison.md#compare-two-runs)

Set the size of the performance readout to 75–150%. This setting is independent of the overlay width. To compare frame times, repeat a route twice after shader preparation with the same power mode and VSync. Lower render resolution one step and repeat before changing anti-aliasing.

Use one scene as a reference. Set the frame target and window mode first. Change resolution, filtering and anti-aliasing one at a time. At 30 FPS a frame has about 33.3 ms. At 60 FPS the budget is about 16.7 ms. The launcher shows sample numbers for arranging the monitor. Measure actual performance in a mission.

The current menu offers filtering up to 16×, SMAA up to 4× and CAS sharpening. Set sharpening to zero to disable it. Reduce it if bright outlines form along edges.

**A practical comparison.** Pick a saved scene with dark corners and a bright sky. Move the comparison divider while adjusting gamma, shadows and highlights. Next, inspect fine edges with SMAA and sharpen only as needed. Check motion in a mission with VSync and the frame-time view. The preview helps with color and composition, while the live panel shows actual timing.

### HUD editor

Choose **Operations**, **Time Trials** or **Hostiles**, then select a scene. Drag an element on the preview and use the grid to refine placement. Compare both layouts before saving a preset. Changing a preview does not unlock a mission.

The star adds a favorite. The eye controls visibility. An enabled prompt still needs a matching gameplay event. Leave room for longer labels and input icons when switching languages or devices.

### Sound and timing

Use the master level for the whole mix. Adjust dialogue, effects and music independently. New profiles start at 100% master volume. The launcher preserves an existing profile’s saved value. If only one scene sounds different, check whether it is a movie with a premixed soundtrack.

The menu voice sample follows the launcher language. In-game dialogue depends on the selected edition.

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

[Check detection, bindings and prompts](../SUPPORT.md#input-checks) · [Double inputs or changing prompts](../SUPPORT.md#double-inputs-and-changing-prompts) · [What was tested](#controls-in-the-test-build)

| Input | Behavior |
| --- | --- |
| Keyboard and mouse | Assign actions to keys, mouse buttons or wheel directions. A wheel click and a scroll are separate bindings. |
| Controller | Choose Gaming Station, Play Box or Portable Console symbols. Check the detected device before tuning sticks or vibration. |
| Auto | Prompts follow the active input. Keyboard and controller movement do not add together. |

Layout names describe the prompts. They cannot add sensors or vibration to a device. For the skip prompt, hold the button until the ring fills. Releasing it early cancels the countdown.

## Controls in the test build

| Input | Observed behavior |
| --- | --- |
| Keyboard and mouse | Used during the Operation 1 session |
| DualSense | Detected in a Windows test. [Check an input problem](../SUPPORT.md#controller-checks) |

<details><summary>Which DualSense features were tested?</summary>

During a test in windowed mode on December 12, 2026, SDL reported support for the touchpad, gyroscope, and vibration on a connected DualSense controller. The game used scripted events in controller mode.

| Signal | Evidence | Still unverified by this run |
| --- | --- | --- |
| Connection | Windows reported a DualSense Wireless Controller | The name alone cannot identify USB or Bluetooth |
| Vibration | SDL accepted ten output commands | What the player felt, intensity and timing |
| Sensors | SDL reported a gyro and touchpad | Motion accuracy and touch gestures during play |

For a useful follow-up, include the connection you used and the response you observed. [Check existing reports](../SUPPORT.md#controller-checks).

</details>

These controls describe the internal build and may change. The controller result does not establish feature parity.

## Profiles and sound

Tests used a separate local profile. Field of view, volume and display settings were changed in the game and checked in the launcher. New launcher values were then checked after restart. Audio recordings tested menu music, effects and dialogue independently.

## If the shortcut stops working

1. Check the avatar and name of the active profile in the launcher.
2. In **Controls**, choose the key or controller button that opens and closes the overlay.
3. Start the game and check the hint. The hint disappears automatically. A visible FPS counter can remain on screen after it goes away.
4. If the prompt looks wrong, compare the selected button layout with the detected device. A layout changes symbols, while the binding changes the input.

## Launcher reference

<details><summary><strong>🎛️ Using the overlay in a mission</strong></summary>

#### Opening and resizing the overlay

<p>At launch, find the Open overlay prompt. Its icon shows the current binding for the input device. Repeat the action to close the panel.</p>

<p>Gameplay continues while the panel is open. Pause the game first if needed. The header shows your avatar, nickname, language and active input device.</p>

<p>Drag the right edge to scale the panel from 70% to 140%. Double-click the edge to restore 100%. HUD size stays the same.</p>

<p>Windowed and Full screen switch display modes. Exit game asks for confirmation. Unsaved progress may be lost.</p>

#### Display, audio and monitoring in game

<p>Overlay changes apply immediately and are saved to the active profile. After exiting, open that profile in the launcher. No separate save is needed.</p>

<p>Use Display to adjust FOV and calibration in the current scene. Expand Monitoring at the bottom. In the launcher, Monitoring is under Graphics with rendering options.</p>

<p>In Audio, use the speaker to test a channel. Reset on the right affects only that setting. Master volume defaults to 100%. Lower music or effects if voices are hard to hear.</p>

#### Checking changes in game

<p>Use a safe scene. The overlay does not pause play. Change one value, close the panel with its assigned control and compare.</p>

<p>Check master volume before individual channels. Compare shadows and highlights at a fixed field of view.</p>

<p>Return to the same launcher profile. Check saved settings and any backup you restored.</p>

#### Save, cancel and reset

<p>In the launcher toolbar, Undo reverses the last edit. Reset restores section defaults. Use the adjacent reset icon where available for a single value.</p>

<p>The Save changes dialog has no timer. Save keeps edits. Cancel restores the previous settings and leaves your profile intact.</p>

<p>In Cheats, distinguish effect switches from progress changes. If confirmation is disabled, wait for the countdown and review the action. Export your profile before experimenting.</p>
</details>

<details><summary><strong>🖥️ Display, graphics and frame timing</strong></summary>

#### Display, frame rate and field of view

<p><strong>Game window.</strong> Fullscreen changes how the game is presented. Automatic detection shows display properties. Monitor refresh in Hz describes display updates, while fps measures frames produced by the game. A 144 Hz display does not automatically raise a 60 fps limit.</p>

<p><strong>Frame rate and sync.</strong> 30 fps matches the original target. At 60 fps the system must prepare frames more frequently. Vertical sync coordinates presentation with display refresh and can affect input latency.</p>

<p><strong>Field of view.</strong> Compare the original and selected angles in one scene. A wider view shows more of the surroundings and makes a central object appear smaller. Check both indoor and outdoor scenes.</p>

<p><strong>Calibration.</strong> Choose a frame with both shadows and highlights. Move the comparison divider to see where detail disappears. The preview helps tune the picture but does not measure your display.</p>

#### Graphics, filtering and sharpness

<p><strong>Internal resolution.</strong> The game renders the scene at the selected resolution and presents it in the window. Increasing it can improve fine detail and increase GPU work. A scale change can require shader preparation again.</p>

<p><strong>Filtering and anti-aliasing.</strong> Look at distant floor patterns when evaluating anisotropic filtering. <a href="https://github.com/iryoku/smaa">SMAA</a> levels adjust processing of high-contrast edges in the rendered picture. Check thin lines and diagonals. The SMAA level is not a resolution multiplier.</p>

<p><strong><a href="https://gpuopen.com/fidelityfx-cas/">AMD FidelityFX</a> (Sharpness).</strong> The filter uses the contrast-adaptive sharpening (CAS) algorithm. Compare both halves of a single frame. If bright halos or noise appear, reduce the value. Sharpening emphasizes existing edges and cannot recover missing texture detail.</p>

<p>Filtering can be off, x2, x4, x8 or x16. Smoothing can be off or 1xSMAA through 4xSMAA. At 0% sharpness AMD FidelityFX CAS is off. Shadows and lighting are preset.</p>

#### Choosing picture settings

<p><strong>Suggested order.</strong> Check the window settings and frame target first. Measure frame time in one scene. Adjust internal resolution, filtering and <a href="https://github.com/iryoku/smaa">SMAA</a> separately, then tune sharpness. This helps distinguish changes in detail from edge contrast.</p>

<p><strong>How SMAA works.</strong> The algorithm detects edges from luminance differences, then uses nearby edges and lookup tables to compute blending weights. The final pass blends neighboring pixels with those weights. Applying strong sharpening afterward can emphasize edges again.</p>

<p><strong>Comparison limits.</strong> A preview frame helps examine still details. Launch a level to judge movement, latency and intermittent slowdowns. The preview monitor numbers do not measure your PC.</p>

#### Monitoring and interpreting metrics

<p><strong>Choosing a view.</strong> FPS only is useful for a persistent counter. Compact adds pacing information. System and detailed views help compare workload and timing. Frame pacing plots changes in frame time.</p>

<p><strong>Reading the values.</strong> A steady 60 fps allows about 16.7 ms per frame, and 30 fps about 33.3 ms. Spikes represent slower frames. The 1% low helps reveal occasional slowdowns hidden by an average.</p>

<p><strong>Preview and measurement.</strong> The launcher shows sample values for positioning and sizing. Actual measurements appear during gameplay. Compare the same scene under similar conditions and change one setting at a time.</p>

<p>If the counter covers your minimap, open Display in the overlay. Under Monitoring, adjust the horizontal and vertical position or set the size to 75–150%. Select Off to hide it.</p>
</details>

<details><summary><strong>🔊 Audio channels and settings by profile</strong></summary>

#### Audio, samples and synchronization

<p><strong>Volume levels.</strong> Master volume controls the overall level. Effects, voices and music have separate controls. Raising one category cannot restore sound while the master level is zero.</p>

<p><strong>Preview.</strong> Use short samples to compare categories. The voice sample follows the launcher language without changing game language. A movie soundtrack may already mix speech, music and effects together.</p>

<p><strong>Synchronization.</strong> The offset shifts audio relative to video in milliseconds. Make small adjustments and compare the same event. Check again after changing the output device.</p>

#### PC game settings

<p><strong>Display and graphics.</strong> Display covers window mode, frame rate, field of view and color. Graphics controls rendering resolution, texture filtering, anti-aliasing and sharpening.</p>

<p><strong>Controls.</strong> Map keyboard keys, mouse buttons and wheel input. Choose a controller layout, adjust sticks and vibration. Prompts reflect the selected device and bindings. Vibration depends on hardware and connection type.</p>

<p><strong>HUD editor.</strong> Choose a mode and scene, drag elements on the preview, resize them or change visibility. Star frequently used items and compare your layout with the original.</p>

<p><strong>Audio and monitoring.</strong> Adjust master volume and individual audio categories. Choose a simple FPS counter or detailed frame timing. Move and resize the monitor in the preview.</p>

<p><strong>Profiles.</strong> Settings, saves, local trophies and statistics are kept per player. Export your profile to move it. Gameplay modifiers can affect progress, so back up your profile first.</p>
</details>

<details><summary><strong>🎮 Bindings and device prompts</strong></summary>

#### Overlay shortcut and input device

<p>In Controls, select the device, expand Overlay toggle button and select Open / close. Press the new key or controller button.</p>

<p>Stick axes, the wheel and mouse buttons cannot toggle the overlay. Choose an unused button to avoid opening it during play.</p>

<p>If the shortcut fails, check the input source. Keyboard, gamepad and custom device have separate bindings. The adjacent reset icon restores the default.</p>

#### Actions, bindings and icons

<p>Find the action by name in Controls. Keyboard and mouse, gamepad and custom device can each use a different binding. Match guide instructions by action.</p>

<p>For Pause, read the icon beside the action for the selected source. Changing icon families changes prompts. Select the action to rebind it.</p>

<p>If a prompt differs, check your profile and the last device used in Auto mode. Compare Controls with the HUD. The overlay has a separate Open / close action.</p>
</details>

<details><summary><strong>🧩 Input devices, HUD and button prompts</strong></summary>

#### Keyboard, mouse and prompts

<p><strong>Remapping.</strong> Choose an input device and action, then press the desired key or button. Rotate the wheel to bind scrolling. Wheel rotation and a middle click are different inputs. Check that related actions remain accessible after changes.</p>

<p><strong>Action context.</strong> A tap and a hold can trigger different actions. Reload and interaction, for instance, depend on press duration. The keyboard offers a separate prone binding.</p>

<p><strong>Labels.</strong> Prompts use the active layout. If a symbol looks unexpected, check the profile, input device and saved changes. HUD icon sizing is separate from binding an action.</p>

<p>Auto switches to the active input. Try a key or mouse movement, then a pad button or stick. Watch the prompts change. Movement is not added across devices. For a nonstandard device choose Custom device and map buttons and both directions of each axis.</p>

#### Controller, sticks, motion and vibration

<p><strong>Layout.</strong> Gaming Station, Play Box and Portable Console change button symbols. The selected color identifies connectivity and available features. Pressing a button highlights its assigned actions, and the diagram shows stick movement.</p>

<p><strong>Device information.</strong> To select the active controller, the launcher uses <a href="https://github.com/libsdl-org/SDL">SDL</a> to read its ID, family, connection type, rumble and gyro capabilities. Diagnostics use axis values and button states. Gyro testing reads angular velocity on three axes. These readings are processed on the player’s PC.</p>

<p><strong>Input tests.</strong> Use stick and gyro tests before changing sensitivity. Observe the resting state and then move the device. Changing the icon layout cannot supply missing sensor input.</p>

<p><strong>Feedback.</strong> Vibration enablement and strength apply to local gameplay events. Motors and effect support vary. If there is no response, check the selected controller and vibration setting.</p>

<p>Names indicate layout families. Axes, buttons and sensors depend on Windows and SDL detection. Wii U requires a compatible driver or adapter. A single <a href="https://www.nintendo.com/us/gaming-systems/switch/">Joy-Con</a> lacks a second stick. Use a pair recognized as one pad.</p>

#### HUD editor, favorites and presets

<p><strong>Scene selection.</strong> Select Operations, Time Trials or Hostiles. Choose a thumbnail or use the arrows. Comparison displays the original frame alongside your design. Changing the preview neither starts a mission nor unlocks it in the profile.</p>

<p><strong>Catalog.</strong> Search by element name. The star controls favorites and the eye controls game visibility. Removing a favorite leaves it in the full catalog with its visibility unchanged.</p>

<p><strong>Editing on the frame.</strong> Select, move and scale an element. Use the grid and fullscreen view for fine placement. Collapse the floating panel or drag its header away from the area you are editing.</p>

<p><strong>Prompts and buttons.</strong> Review button size and opacity, interaction messages and the skip prompt. Compare short and long labels. Some notices appear only when an event occurs, even with visibility enabled.</p>

<p><strong>Saving.</strong> Save a named preset in your profile for an alternative arrangement. Verify the selected preset before resetting. The editor controls layout and appearance while game events determine when an element appears.</p>

#### HUD events and skipping videos

<p><strong>Prompts.</strong> An action icon follows the binding in the current layout. Use the associated HUD group to position it. Leave room for long names, numbers and key symbols when scaling. Check the layout across game modes.</p>

<p><strong>Transient elements.</strong> Equipment changes, warnings and interactions follow game events. Enabling an element allows it to appear when triggered. The editor may keep a sample visible so you can position it.</p>

<p><strong>Videos.</strong> Hold the indicated button until the ring fills to skip the current sequence. Releasing it early cancels the countdown. Holding it again brings a hidden prompt back into view.</p>
</details>

## Understanding missing statistics

A dash can mean there is no recorded value. An old save may predate a counter. A missing timestamp is not replaced with the import date. Do not add a breakdown to the total it describes.

[Read about data and networking](TECHNOLOGY.md#local-data-and-network-access) · [Report a documentation issue](../CONTRIBUTING.md)

---

[Start here](../README.md#start-here) · [Manage profiles](Profiles.md) · [Track trophies](Profiles.md#local-trophies)

[Controls and device report](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Back to 🎛️ Player settings](README.md#player-settings) · [All guides](README.md) · [Get help](../SUPPORT.md#troubleshoot-by-symptom)</sub>
