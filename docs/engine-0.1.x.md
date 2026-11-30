# The earlier 0.1.x engine builds

> [!WARNING]
> **This page does not describe the source code in this repository.** It keeps the screenshots, comparisons and videos of the earlier **0.1.x engine builds**, a different engine that is shared on the Discord and is not hosted on GitHub. Frame rates, features and characters shown here are not those of the native build. For the native build, see the [README](../README.md).

## 🔬 Reference comparison: Nightjar vs. Dolphin (8x resolution)

The reference is always the real game, as run by Dolphin. A comparison harness replays recorded GX command streams and measures the per-pixel deviation against Dolphin's output. The captures below come from the 0.1.x engine builds:

<div align="center">

![Bit-for-Bit Graphics Oracle](../images/oracle_bit_for_bit.png)

*Pixel-comparison harness: a Nightjar frame against the Dolphin reference frame of the same recorded scene.*

</div>

### Panoramic Side-by-Side Comparisons at 8x Internal Resolution

<div align="center">

**1. The Lake at Night (8x Internal Resolution)**
![Nightjar vs Dolphin at Lake](../images/vs_dolphin_lake_8x.png)
*Water reflection, fog blending and lighting, compared against Dolphin.*

**2. The Attaché Case Inventory (8x Internal Resolution)**
![Nightjar vs Dolphin Attaché Case](../images/vs_dolphin_case_8x.png)
*3D item placement, transparency and specular highlights, compared against Dolphin.*

**3. Room 317 Interior (8x Internal Resolution)**
![Nightjar vs Dolphin Room 317](../images/vs_dolphin_r317_8x.png)
*Shadows, depth ordering and torch lighting, compared against Dolphin.*

</div>

- **Reference-driven rendering**: the GX state (TEV combiners, vertex formats, blending) is implemented from the hardware documentation and checked against Dolphin; remaining differences are tracked and fixed scene by scene.
- **Shader hitches**: shaders are generated from the GX state the game actually uses; caching and pre-warming them is ongoing work.
- **Door transitions**: the data is extracted once to local storage, so the GameCube's disc-streaming delay at doors is removed (measured on the 0.1.x builds; the native core is still being measured).

---

## 🌫️ Restoring the Atmosphere: Nightjar vs. Capcom's PC HD Remaster

When Capcom released *Resident Evil 4 Ultimate HD Edition* on PC in 2014, several critical GameCube visual systems were notoriously broken: water reflection shaders were disabled, volumetric night fog was replaced with flat grey overlays, and character specular lighting was degraded.

Nightjar renders the **original GameCube graphics pipeline at full 4K / UHD resolution**, restoring the true gothic atmosphere intended by the original creators:

<div align="center">

![Lake Night Fog: Nightjar vs PC UHD Remaster](../images/lake_night_vs_pc_uhd.png)

*Nightjar (left) preserves the GameCube's layered volumetric night fog and dynamic water shaders lost in Capcom's official PC HD remaster (right).*

<br>

![Leon Face Sub-Pixel Camera Matching](../images/leon_face_vs_pc_uhd.png)

*Camera and projection compared against the PC HD release.*

</div>

---

## 🚀 Modern Engine Enhancements

### 1. True 16:9 Anamorphic Widescreen (Official Wii Edition Math)
Unlike emulator widescreen FOV hacks that cause object popping, broken culling on screen edges, and stretched HUDs, Nightjar implements the **official mathematical framing designed by Capcom for the Wii Edition**:

<div align="center">

![True 16:9 Widescreen Comparison](../images/widescreen_comparison.png)

*Original 4:3 letterboxed GameCube presentation (top) vs. Nightjar's native anamorphic 16:9 widescreen expansion (bottom).*

<br>

![Widescreen Attaché Case](../images/widescreen_attache_case.png)

*Full 16:9 expanded inventory layout maintaining authentic proportions.*

</div>

### 2. 16x Anisotropic Filtering & Runtime HD Texture Injection
Nightjar replaces bilinear texture downsampling with full 16x anisotropic filtering, keeping distant architectural surfaces crystal clear. An integrated texture replacement engine loads modern high-definition texture packs on the fly by Redump hash (0.1.x engine builds; texture packs in the native core are not wired yet):

<div align="center">

![Castle 16x Anisotropic Filtering](../images/anisotropic_filtering_castle.png)

*Castle corridor rendered in 1080p with 16x anisotropic filtering, eliminating all distance blur on stone pavements.*

<br>

![HD Texture Replacement](../images/hd_textures_comparison.png)

*Real-time texture replacement comparing original low-resolution GameCube surfaces (left) with modern high-definition assets (right).*

</div>

### 3. Wii Edition 3D Pointer Aiming
Mouse on PC and touch laser on mobile utilize real Wii pointer aiming logic (0.1.x engine builds; in the native core only the Wii knife controls are wired so far). Bullets hit precisely where the cursor points in 3D world space, accompanied by the Wii Edition reticle and dynamic hit markers.

---

## 🎮 In-Game Showcase

*These captures come from the 0.1.x engine builds (distributed on Discord). The frame rates in the table headers were measured on those builds, not on the native core.*

<div align="center">

| Native PC Windowed Execution (56.3 FPS / 60 Hz) | Real-Time Mobile Gameplay & Volumetric Fog (29.9 FPS) |
|:---:|:---:|
| ![Nightjar PC Window](../images/pc_native_gameplay.png) | ![Mobile Gameplay with Fog](../images/mobile_gameplay_fog.png) |
| *Official Nightjar desktop window in full native resolution with real-time over-the-shoulder laser aiming.* | *Mobile gameplay with custom volumetric fog shaders and streamlined touch controls at 30 FPS console pacing.* |

| Real-Time In-Game Wardrobe Selection | Drivable Police Car Gameplay Mod |
|:---:|:---:|
| ![In-Game Wardrobe](../images/wardrobe_costumes.png) | ![Drivable Police Car Mod](../images/drivable_police_car.png) |
| *Live wardrobe & character selector: Leon outfits (Jacket, Shirt, Vest, R.P.D.) and full character selection (Ashley, Ada, HUNK, Krauser with boss moves & mutant arm, Wesker, Luis).* | *Fully functional drivable police car mod with dedicated vehicle HUD, passenger seating, and health gauge.* |

| Procedural Weapon & Attachment Icons (Zero Copyrighted Assets) | Rebuilt Adaptive Touch Controls HUD (0.1.7) |
|:---:|:---:|
| ![Procedural Weapon Icons](../images/procedural_weapon_icons.jpg) | ![Adaptive Mobile Touch Controls](../images/adaptive_touch_hud.jpg) |
| *Procedural runtime generation: Nightjar renders every weapon and its custom attachments (scopes, stocks, silencers) on the fly directly from disc data.* | *Rebuilt 0.1.7 mobile touch HUD: aim button dynamically previews your equipped weapon with attachments, with full drag-and-drop item management.* |

| Contextual Dynamic Action Prompts | Touch Drag-and-Drop Attaché Case |
|:---:|:---:|
| ![Dynamic Action Context](../images/touch_action_context.jpg) | ![Touch Inventory Management](../images/touch_attache_case_drag.png) |
| *Dynamic touch action button morphing seamlessly between jumping, melee attacks, ladder climbs, and knife swipes.* | *Direct touchscreen manipulation: drag and drop weapons, ammo, and herbs directly with your fingertips.* |

<br>

### Full GameCube Engine on Mobile vs. Capcom's Official RE4 Mobile Edition

![Nightjar vs Capcom RE4 Mobile Edition](../images/vs_capcom_mobile_edition.jpg)

*Capcom's official 2009 low-poly RE4 Mobile Edition (left) vs. Nightjar running the complete uncompromised GameCube console engine natively on Android (right).*

</div>

---

## 🎥 Verified Uncut Live Proofs

To demonstrate real-world performance, stability, and zero-emulation execution, full playthroughs and development sessions were streamed live without cuts or scripts. These streams show the 0.1.x engine builds, not the native core:

- 🎥 **[5h 39m Uncut Marathon Playthrough (Chapter 1 to Castle)](https://www.youtube.com/live/riJ5HuB77UI)**: Complete extended stress test with live frametime analysis and memory tracking.
- 🎥 **[2h+ Uncut Gameplay Session (Village to Chapter 2-3)](https://www.youtube.com/live/oSRXaaO4eTU)**: Continuous uninterrupted playthrough on a 0.1.x release build, with no crash during the session.
- 🎥 **[UHD 2014 Texture Integration Live Stream](https://www.youtube.com/watch?v=lgqwU87HRSY)**: Live technical integration of high-resolution textures into the native runtime.
- 🎥 **[Drivable Police Car Mod Showcase](https://www.youtube.com/watch?v=HhowBeIvdyk)**: Demonstration of custom C++ gameplay modifications running in the native engine.
