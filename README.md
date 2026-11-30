<div align="center">

![Nightjar — Resident Evil 4 Native Port](images/banner.jpg)

# Nightjar: Resident Evil 4 (GameCube) native port for Android and iPhone
### Source port built on the game's decompilation. No emulator, no JIT. Bring your own disc.

[![License: CC0-1.0](https://img.shields.io/badge/License-CC0_1.0-lightgrey.svg)](https://creativecommons.org/publicdomain/zero/1.0/)
[![Discord](https://img.shields.io/badge/Discord-join-7289da?logo=discord&logoColor=white)](https://discord.gg/AXAzExECSv)
[![Status](https://img.shields.io/badge/status-in%20development-orange.svg)](#-project-status-read-this-first)
[![Platforms: Android | iOS](https://img.shields.io/badge/Platforms-Android%20%7C%20iOS-blue.svg)]()
[![Architecture: ARM32 | ARM64 | x86 | x86_64](https://img.shields.io/badge/Arch-ARM32%20%7C%20ARM64%20%7C%20x86%20%7C%20x86__64-orange.svg)]()
[![Graphics: OpenGL ES](https://img.shields.io/badge/Graphics-OpenGL%20ES-green.svg)]()

<br>

| Android (ARM32 / ARM64) | Apple iOS (OpenGL ES) | PC (0.1.x engine builds, Discord) |
|:---:|:---:|:---:|
| <img src="images/platform_android.png" width="220" alt="Nightjar Android"/> | <img src="images/platform_ios.png" width="220" alt="Nightjar iOS"/> | <img src="images/platform_pc.png" width="220" alt="Nightjar PC"/> |

<br>

> **Download:** [Releases](../../releases) · **Status:** see [Project Status](#-project-status-read-this-first) · **Help / crash reports / mods:** [Discord](https://discord.gg/AXAzExECSv)

<br>

![Village Combat at 8x Internal Resolution with Wii Pointer Aiming](images/showcase_8x_wii_aiming.png)

*Village combat in 1080p (8x internal rendering resolution) with native Wii Edition 3D pointer aiming, dynamic hit markers, and cloth physics. Captured on the 0.1.x engine builds distributed on Discord; captures of the native core built from the decompiled sources are being added.*

</div>

---

**Nightjar** is a native source port and standalone C++ engine runtime for **Resident Evil 4 (Nintendo GameCube, G4BE08 / G4BP08)**, built on a complete decompilation of the game, targeting **Android** and **iOS**. There is no native Windows or Linux build yet: the earlier 0.1.x engine builds for PC are shared on the Discord. See the status table below for what works today on each platform.

**There is no emulator and no JIT.** The game code was decompiled from the GameCube PowerPC binary (a shared effort, see Credits) and is recompiled into native machine instructions (AArch64, ARMv7-A, x86_64, x86) executing directly on the host. GameCube hardware subsystems (GX graphics, AX audio DSP, DVD, OS, Pad) are re-implemented on top of modern platform APIs (OpenGL ES 3.0 / OpenGL 3.3 / OpenSL ES / AudioUnit / SDL2).

---

> [!IMPORTANT]
> ### Bring Your Own Game (BYOG) Policy
> This repository contains **NO copyrighted game assets, audio tracks, FMV cutscenes, textures, 3D models, or proprietary game binaries**. 
> 
> To play the game, users must supply their own legally dumped GameCube retail disc image (`.iso`, `.gcm`, or `.rvz`). The integrated Nightjar launcher identifies your disc by the SHA-1 of its main.dol (Debug prototype, USA, Europe) and extracts the required data locally on your device.

---

## 🔬 Reference comparison: Nightjar vs. Dolphin (8x resolution)

The reference is always the real game, as run by Dolphin. A comparison harness replays recorded GX command streams and measures the per-pixel deviation against Dolphin's output. The captures below come from the 0.1.x engine builds:

<div align="center">

![Bit-for-Bit Graphics Oracle](images/oracle_bit_for_bit.png)

*Pixel-comparison harness: a Nightjar frame against the Dolphin reference frame of the same recorded scene.*

</div>

### Panoramic Side-by-Side Comparisons at 8x Internal Resolution

<div align="center">

**1. The Lake at Night (8x Internal Resolution)**
![Nightjar vs Dolphin at Lake](images/vs_dolphin_lake_8x.png)
*Water reflection, fog blending and lighting, compared against Dolphin.*

**2. The Attaché Case Inventory (8x Internal Resolution)**
![Nightjar vs Dolphin Attaché Case](images/vs_dolphin_case_8x.png)
*3D item placement, transparency and specular highlights, compared against Dolphin.*

**3. Room 317 Interior (8x Internal Resolution)**
![Nightjar vs Dolphin Room 317](images/vs_dolphin_r317_8x.png)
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

![Lake Night Fog: Nightjar vs PC UHD Remaster](images/lake_night_vs_pc_uhd.png)

*Nightjar (left) preserves the GameCube's layered volumetric night fog and dynamic water shaders lost in Capcom's official PC HD remaster (right).*

<br>

![Leon Face Sub-Pixel Camera Matching](images/leon_face_vs_pc_uhd.png)

*Camera and projection compared against the PC HD release.*

</div>

---

## 🚀 Modern Engine Enhancements

### 1. True 16:9 Anamorphic Widescreen (Official Wii Edition Math)
Unlike emulator widescreen FOV hacks that cause object popping, broken culling on screen edges, and stretched HUDs, Nightjar implements the **official mathematical framing designed by Capcom for the Wii Edition**:

<div align="center">

![True 16:9 Widescreen Comparison](images/widescreen_comparison.png)

*Original 4:3 letterboxed GameCube presentation (top) vs. Nightjar's native anamorphic 16:9 widescreen expansion (bottom).*

<br>

![Widescreen Attaché Case](images/widescreen_attache_case.png)

*Full 16:9 expanded inventory layout maintaining authentic proportions.*

</div>

### 2. 16x Anisotropic Filtering & Runtime HD Texture Injection
Nightjar replaces bilinear texture downsampling with full 16x anisotropic filtering, keeping distant architectural surfaces crystal clear. An integrated texture replacement engine loads modern high-definition texture packs on the fly by Redump hash (0.1.x engine builds; texture packs in the native core are not wired yet):

<div align="center">

![Castle 16x Anisotropic Filtering](images/anisotropic_filtering_castle.png)

*Castle corridor rendered in 1080p with 16x anisotropic filtering, eliminating all distance blur on stone pavements.*

<br>

![HD Texture Replacement](images/hd_textures_comparison.png)

*Real-time texture replacement comparing original low-resolution GameCube surfaces (left) with modern high-definition assets (right).*

</div>

### 3. Wii Edition 3D Pointer Aiming
Mouse on PC and touch laser on mobile utilize real Wii pointer aiming logic (0.1.x engine builds; in the native core only the Wii knife controls are wired so far). Bullets hit precisely where the cursor points in 3D world space, accompanied by the Wii Edition reticle and dynamic hit markers.

---

## ⚙️ Low-Level Architecture & Fastmem Engine

The game's 32-bit pointers are used directly through a **direct pointer window** (the game's memory is mapped into a contiguous host window), so no software address translation happens at run time. The reference device is a 2014 Samsung Galaxy S5+ (ARM32), kept in its power-saving state:

<div align="center">

![Nightjar Fastmem Architecture](images/fastmem_architecture.png)

*Direct pointer window: GameCube memory mapped into a contiguous host window on 32-bit and 64-bit systems.*

</div>

- **No software MMU**: Replaces software address translation tables with direct pointer offsets mapped into a contiguous 4 GB virtual address space.
- **Performance, as measured**: the design target is about 16 Mcycles per frame (a GameCube's budget). Measured on the Galaxy S5+ on 23 November 2026 (native core, new game, room r100): about 17 frames per second, about 49 Mcycles per frame on the game thread and about 74 on the render thread. 30 fps on the S5+ is the goal of the current optimisation work, not a result.

---

## 🎮 In-Game Showcase

*These captures come from the 0.1.x engine builds (distributed on Discord). The frame rates in the table headers were measured on those builds, not on the native core.*

<div align="center">

| Native PC Windowed Execution (56.3 FPS / 60 Hz) | Real-Time Mobile Gameplay & Volumetric Fog (29.9 FPS) |
|:---:|:---:|
| ![Nightjar PC Window](images/pc_native_gameplay.png) | ![Mobile Gameplay with Fog](images/mobile_gameplay_fog.png) |
| *Official Nightjar desktop window in full native resolution with real-time over-the-shoulder laser aiming.* | *Mobile gameplay with custom volumetric fog shaders and streamlined touch controls at 30 FPS console pacing.* |

| Real-Time In-Game Wardrobe Selection | Drivable Police Car Gameplay Mod |
|:---:|:---:|
| ![In-Game Wardrobe](images/wardrobe_costumes.png) | ![Drivable Police Car Mod](images/drivable_police_car.png) |
| *Live wardrobe & character selector: Leon outfits (Jacket, Shirt, Vest, R.P.D.) and full character selection (Ashley, Ada, HUNK, Krauser with boss moves & mutant arm, Wesker, Luis).* | *Fully functional drivable police car mod with dedicated vehicle HUD, passenger seating, and health gauge.* |

| Procedural Weapon & Attachment Icons (Zero Copyrighted Assets) | Rebuilt Adaptive Touch Controls HUD (0.1.7) |
|:---:|:---:|
| ![Procedural Weapon Icons](images/procedural_weapon_icons.jpg) | ![Adaptive Mobile Touch Controls](images/adaptive_touch_hud.jpg) |
| *Procedural runtime generation: Nightjar renders every weapon and its custom attachments (scopes, stocks, silencers) on the fly directly from disc data.* | *Rebuilt 0.1.7 mobile touch HUD: aim button dynamically previews your equipped weapon with attachments, with full drag-and-drop item management.* |

| Contextual Dynamic Action Prompts | Touch Drag-and-Drop Attaché Case |
|:---:|:---:|
| ![Dynamic Action Context](images/touch_action_context.jpg) | ![Touch Inventory Management](images/touch_attache_case_drag.png) |
| *Dynamic touch action button morphing seamlessly between jumping, melee attacks, ladder climbs, and knife swipes.* | *Direct touchscreen manipulation: drag and drop weapons, ammo, and herbs directly with your fingertips.* |

<br>

### Full GameCube Engine on Mobile vs. Capcom's Official RE4 Mobile Edition

![Nightjar vs Capcom RE4 Mobile Edition](images/vs_capcom_mobile_edition.jpg)

*Capcom's official 2009 low-poly RE4 Mobile Edition (left) vs. Nightjar running the complete uncompromised GameCube console engine natively on Android (right).*

</div>

---

## 🎥 Verified Uncut Live Proofs

To demonstrate real-world performance, stability, and zero-emulation execution, full playthroughs and development sessions were streamed live without cuts or scripts. These streams show the 0.1.x engine builds, not the native core:

- 🎥 **[5h 39m Uncut Marathon Playthrough (Chapter 1 to Castle)](https://www.youtube.com/live/riJ5HuB77UI)**: Complete extended stress test with live frametime analysis and memory tracking.
- 🎥 **[2h+ Uncut Gameplay Session (Village to Chapter 2-3)](https://www.youtube.com/live/oSRXaaO4eTU)**: Continuous uninterrupted playthrough on a 0.1.x release build, with no crash during the session.
- 🎥 **[UHD 2014 Texture Integration Live Stream](https://www.youtube.com/watch?v=lgqwU87HRSY)**: Live technical integration of high-resolution textures into the native runtime.
- 🎥 **[Drivable Police Car Mod Showcase](https://www.youtube.com/watch?v=HhowBeIvdyk)**: Demonstration of custom C++ gameplay modifications running in the native engine.

---

## 📊 Emulation vs. True Native Port

*Several rows below describe the 0.1.x engine builds; the native core is catching up (see Project Status).*

| Feature | Dolphin / Traditional Emulators | Nightjar Native Port |
|---|---|---|
| **Execution Model** | CPU JIT translation / Interpreter overhead | **Native machine code compiled from the decompiled source (no emulated CPU)** |
| **Graphics Pipeline** | Full GPU state emulation & shader compilation stutters | **Direct GX $\rightarrow$ GLES 3.0 / OpenGL 3.3 translation** |
| **Frametime** | Depends on the host and on the room | **0.1.x builds on PC: 16 ms in the daytime village, 36 ms at night. Native core on the Galaxy S5+: about 60 ms per frame today, being optimised** |
| **Minimum Hardware** | Modern high-end multi-core CPU and dedicated GPU | **Developed and profiled on a 2014 Galaxy S5 (ARM32); 30 FPS is the target, measured scene by scene** |
| **Thermal Budget** | High CPU/GPU load on weak hosts | **Design target ~16 Mcycles/frame; measured today about 49 (game) + 74 (render) on the S5+** |
| **Door Transitions** | Disc-streaming delays at doors | **No disc streaming at doors (0.1.x builds)** |
| **Input System** | Generic touch overlay mapping | **Context-aware adaptive HUD + Gamepad Force Feedback** |
| **Display Support** | 4:3 pillarbox or stretched widescreen | **True native anamorphic 16:9 widescreen expansion** |
| **Audio Pipeline** | Emulated DSP LLE/HLE threads | **Multi-threaded native AX mixer with ADPCM decoding** |

---

## 📦 Version History & Milestones

All versions follow the strict **Bring Your Own Game (BYOG)** policy under the **CC0 1.0 Universal** public domain dedication. Git tags are cryptographically anchored in the commit history; pre-compiled binaries are verified and shared with the community via our official Discord.

| Version | Release Date | Platforms | Key Highlights & Milestones |
|---|---|---|---|
| [**Nightly (Latest)**](releases/tag/nightly) | November 20, 2026 | Android (iOS build outdated, Windows zip being replaced, see status) | **First public native core built from the decompilation** (Android arm32 / arm64 APKs). In the native core the wardrobe covers Leon's outfits; the other playable characters, the rebuilt touch HUD and the procedural icons are features of the 0.1.x engine builds and are being rebuilt for the native core. |
| [**v0.1.9**](tree/v0.1.9) | October 29, 2026 | iOS, PC, Android | **Apple iOS & 64-bit Core**: First iOS `.ipa` (about 26 FPS on an iPhone 15, 0.1.x engine) via the CAEAGLLayer bridge, floating virtual analog stick, extended settings menu. |
| [**v0.1.8**](tree/v0.1.8) | October 22, 2026 | PC, Android (64/32/x86) | **Unified Multi-Region & RVZ**: Automated detection of USA (`G4BE08`) and Europe (`G4BP08`), direct reading of compressed `.rvz` archives, 100% offline startup. |
| [**v0.1.7**](tree/v0.1.7) | October 21, 2026 | PC, Android (64/32/x86) | **Major Overhaul**: 0-second door transitions, 2x frametime reduction (16 ms in village), rebuilt adaptive touch HUD with real-time weapon preview, `.njmod` mod manager. |
| [**v0.1.6**](tree/v0.1.6) | October 16, 2026 | PC, Android (64/32-bit) | **Legacy 32-bit ARM**: Dedicated `armeabi-v7a` support for older devices (2014 Galaxy S5), built and profiled on the Galaxy S5+. |
| [**v0.1.1**](tree/v0.1.1) | October 13, 2026 | PC, Android (64-bit) | **Mobile Port Debut**: First native `arm64-v8a` APK via NDK, virtual touch overlay, automated dual-disc mounting without manual swapping. |
| [**v0.1.0**](tree/v0.1.0) | October 12, 2026 | Windows (x86_64) | **Initial Public Milestone**: First byte-matching native PowerPC execution on bare metal, custom GX-to-OpenGL 3.3 renderer, software AX mixer. |

> [!TIP]
> Verified release checksums (SHA-256) and standalone APK/ZIP downloads are available on our **[Official Discord Server](https://discord.gg/AXAzExECSv)** in `#builds`.

---

## 💻 Supported Architectures & Platforms

| Platform | Architecture | Status | Graphics Backend | Audio Backend | Input Methods |
|---|---|---|---|---|---|
| **Android** | `arm64-v8a` (64-bit ARM) | Testing (native core, Debug disc) | OpenGL ES 3.0 | OpenSL ES | Dynamic Touch HUD, Bluetooth Gamepads |
| **Android** | `armeabi-v7a` (32-bit ARM) | Reference device: Galaxy S5+, about 17 fps measured on 23 Nov 2026, optimisation in progress | OpenGL ES 3.0 | OpenSL ES | Dynamic Touch HUD, USB/OTG Gamepads |
| **iOS** | `arm64` (iOS 16+) | **Work in progress**: boots, shows the game and plays sound; menu input, inventory, laser/effects and character selection are being fixed. Sideload only | OpenGL ES (EAGL) | AudioUnit | Touch overlay |
| **Windows** | `x86_64` | **No native build yet.** The 0.1.x engine builds (Discord) are a different, earlier engine; the zip on Releases is being replaced | n/a | n/a | n/a |
| **Linux** | `x86_64` | **No build yet.** Not tried, not tested | n/a | n/a | n/a |

---

## 🏛️ Monorepo Architecture

```
Resident-Evil-4-Native-Port/
  ├── src/          # Byte-matching decompiled game logic (992 translation units)
  ├── include/      # Game structures, engine types, and SDK interfaces
  ├── port/         # Platform abstraction layer (OS, DVD, VI, Audio, GX/GLES hardware)
  ├── runtime/      # Nightjar engine runtime (Launcher, AX mixer, ImGui frontend)
  ├── android/      # Android NDK build system, RE4Activity, touch overlays
  ├── ios/          # iOS app shell (CMake), EAGL OpenGL ES bridge, touch overlays
  ├── recomp/       # Static analysis and recompilation engine (njrecomp)
  ├── tools/        # Decompilation tools, symbol extractors, build verification
  ├── images/       # Project banner, platform artwork, and gameplay captures
  ├── CMakeLists.txt# Unified root build configuration
  ├── BUILDING.md   # Step-by-step compilation manual
  ├── LEGAL.md      # Bring Your Own Game (BYOG) policy & CC0 license
  └── README.md     # Project overview and documentation
```

### Technical Pillars

1. **Decompilation (`src/`)** (shared work, see Credits):
   - **992 translation units** (the complete matching, by adonis-singh): 673 units in `main.dol` and 319 units across 110 dynamically loaded REL overlays match byte-for-byte against the original compiler output (GCC 2.95.3 / SN Systems ProDG & CodeWarrior).
   - **10,383 debug symbols** (st4rwhx, September 2026, before the complete matching existed): recovered directly from the unstripped GameCube Debug Prototype (November 25, 2004) via custom symbol recovery pipelines.
   - **Cross-Architectural Reference**: Cross-referenced against the PlayStation 2 Review Debug ELF (`.mdebug` section with 12,658 procedures and 701,913 local symbols) and Wii Edition call graphs.
   - **Strict Verification**: Every translation unit is compiled and verified against original disc binaries using `decomp-toolkit` and `objdiff`.

2. **Graphics Hardware Translation (`port/njgfx/`)**:
   - **Direct Hardware Translation**: Replaces Nintendo GameCube GX FIFO command lists with direct modern draw calls.
   - **Custom TEV Shader Generator**: Translates the GameCube's 16-stage Texture Environment (TEV) register combiners dynamically into optimized GLSL (OpenGL ES 3.0 / OpenGL 3.3) fragment shaders.
   - **Accurate Texture Formats**: Full native hardware decoding for GameCube CMPR (DXT1/BC1), RGB5A3, RGBA8, IA8, and I4 formats.

3. **Multi-Threaded Audio Architecture (`port/audio_port.cpp`)**:
   - Replaces the GameCube Macronix DSP with an asynchronous, multi-threaded native software mixer.
   - High-performance decoding of GameCube 4-bit ADPCM audio streams directly in C++.
   - Full support for original stereo separation and Dolby Pro Logic II surround sound downmixing.

---

## 🧭 Project Status (read this first)

Nightjar is under heavy development. What is verified today, and what is not:

| Area | State |
|---|---|
| Debug prototype disc (G4BE08, Nov 2004) | The reference: code and data match |
| USA retail disc | **Not verified with the native core.** The native code comes from the Debug prototype; retail discs differ in about one function in five. The launcher recognises the disc, nothing more is claimed |
| Europe retail disc | Accepted by the launcher; native core support just added, **untested** |
| Android | The most tested platform: the native core runs the game from the title screen (rare crashes). There is no native Windows or Linux build yet |
| iOS | Work in progress: the app starts, extracts the disc, shows the game and plays sound; menu input, inventory, laser/effects, 60 fps and character selection are known problems being fixed. The IPA attached to the nightly release is **outdated** and will be replaced |
| Speed | Galaxy S5+ (power saving left on): about 17 fps measured on 23 Nov 2026; 30 fps is the target. Other devices: not measured yet |
| Mods | `.njmod` manager exists; installing 2007 PC / 2014 UHD mods in the native core is being built (see FAQ) |

**About the history.** The development of this project took place between September and November 2026. For publication, the commit history of this repository was rebuilt as a single clean line, so the commit dates shown here do not reflect when the work was actually done. The release dates in the version table are the real ones.

---

## 🕹️ Quick Start (Playing)

**Read this first: there are two ways to play, depending on your disc.**

| Your disc | What to use | Where |
|---|---|---|
| **USA or Europe retail disc** (what most people own) | **Nightjar 0.1.9** (the earlier engine builds: PC, Android 32/64-bit and x86, iPhone) | **Discord**, not here: https://discord.gg/AXAzExECSv |
| **Debug prototype disc (G4BE08)**, or you want the experimental open-source core | **The native nightly on this page** (below) | GitHub release "nightly" |

Why two tracks: the native core in this repository is verified with the Debug prototype disc only. Retail discs are **not supported by the native core yet** (the launcher may recognise them, but the game is not expected to run correctly); this is the next big goal. The 0.1.9 builds do play USA and Europe discs, but they contain game code translated from the retail discs, so they are closed and are **not hosted on GitHub**: that is why they stay on the Discord. They will not be updated while the native core catches up. Nothing from the game is shipped in this repository: you always bring your own disc.

**The steps below are for the native nightly (Debug disc).** For a USA or Europe retail disc, use 0.1.9 from the Discord (see the table above).

1. Get a build from the [nightly release](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/tag/nightly) (no account needed):
   - **Android, recent phones (64-bit)**: `Nightjar-Native-Nightly-Android-arm64.apk`. Allow installing from this source when Android asks. If you are unsure, use this one.
   - **Android, older phones (32-bit, for example Galaxy S5+)**: `Nightjar-Native-Nightly-Android-arm32.apk`. This file is an older build: its launcher may behave differently from what is described below, and a replacement is being prepared.
   - **iOS**: the IPA on the release is **outdated** and will be replaced; sideloading (AltStore, TrollStore or Xcode) is needed and the iOS build has known problems (see the status table).
   - **Windows / Linux**: no native build yet.
2. On first launch, the app asks you to select your own GameCube disc image (`.iso`, `.gcm` or `.rvz`) with the file picker.
3. It checks the disc, extracts the data it needs into the app's private storage on your device, then starts the game. The first launch takes a little while.
4. The game crashes now and then. If it does, open an issue and say your device, the build you used and what you were doing.

Help and bug reports: open an [issue](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/issues) or join the optional [Discord](https://discord.gg/AXAzExECSv). No sign-in is required to play.

---

## 🛠️ Building from Source

[BUILDING.md](BUILDING.md) says which build targets are verified and which are only documented. A build from a clean clone by a third party has not been reproduced yet; if you try one, the result (even a failure) is useful: please open an issue.


```sh
# 1. Clone the repository
git clone https://github.com/st4rwhx/Resident-Evil-4-Native-Port.git
cd Resident-Evil-4-Native-Port

# 2. Android (ARM32), from this clone to an APK: follow BUILDING.md section 2.1
#    (engine, game code, final link, APK; checked on Windows with the NDK r26d, 24 Nov 2026)

# 4. iOS (arm64): see BUILDING.md, section 4 (macOS and Xcode toolchain, not a one-command build yet)

# 5. Verify Decompilation Accuracy
python3 configure.py && ninja
```

---

## ❓ Frequently Asked Questions (FAQ)

<details>
<summary><b>Is Nightjar an emulator?</b></summary>
<br>
No. An emulator runs a virtual PowerPC CPU and simulates GameCube registers and memory at runtime. Nightjar is a native C++ port: the game source was reconstructed by decompilation and compiles directly to native AArch64, ARMv7-A and x86_64 machine instructions. Hardware calls (GX, AX, DVD) are replaced by modern native APIs.
</details>

<details>
<summary><b>Do I need a high-end smartphone to play?</b></summary>
<br>
No. Nightjar was developed and profiled on a 2014 Samsung Galaxy S5 (32-bit ARM) with power saving left on, and the design target is the budget of a GameCube (~16 Mcycles per frame). Performance on other devices is still being measured.
</details>

<details>
<summary><b>Can I import my saves from Dolphin or a real GameCube?</b></summary>
<br>
Nightjar uses GameCube memory card raw images (<code>.raw</code>), so a Dolphin card image can be copied into the application's save folder. This works in the 0.1.x builds; the native core's save path has not been tested yet.

</details>

<details>
<summary><b>Which game versions are supported?</b></summary>
<br>
The native core is built from the decompilation of the **Debug prototype (G4BE08, 25 Nov 2004)**: with that disc, code and data match. **USA retail (G4BE08)** is recognised by the launcher but has **not been verified** with the native core: retail discs differ from the Debug prototype in about one function in five. **Europe retail (G4BP08)** is accepted by the launcher but has not been tested on the native core yet. Disc 1 and Disc 2, formats `.iso`, `.gcm`, `.rvz`.
</details>

<details>
<summary><b>Does Nightjar support mods and custom content?</b></summary>
<br>
Partly. A mod manager (`.njmod`: replacement textures by hash, replacement files) and gameplay mods written in C++ (drivable police car, playable characters) exist in the 0.1.x engine builds; installing them in the native core is not wired yet (replacement files are the first step, written but not tested in game). Support for installing mods made for the 2007 PC release and the 2014 UHD release is planned (texture and file mods first, through an importer that reads your own game folder); models and animations come later.
</details>

---

## ⚖️ Legal & Compliance

Please read [LEGAL.md](LEGAL.md) for full compliance and licensing guidelines.

- *Resident Evil* and *Biohazard* are registered trademarks of **Capcom Co., Ltd.**
- *Nintendo GameCube* is a registered trademark of **Nintendo Co., Ltd.**
- This project is an independent fan-made preservation initiative and is **not affiliated with, endorsed by, or sponsored by Capcom or Nintendo**.
- The reverse-engineered source code in this repository is dedicated to the public domain under the **Creative Commons Zero (CC0 1.0) Universal License**.

---

## 🤝 Credits & Acknowledgements

- **st4rwhx**: Project lead. Own decompilation work from 10 September 2026 (recovery of the 10,383 debug symbols from the Debug disc, Ghidra and decomp-toolkit setup, first byte-identical matches, whole-DOL reconstruction pipeline), then the native port architecture, GameCube platform abstraction layer (`port/`), Nightjar engine runtime, Android (ARM32/ARM64) and iOS (OpenGL ES) native implementations, dynamic touch controls, and initial symbol recovery pipeline.
- **Aditya "Adonis" Singh**: Author of the complete GameCube matching decompilation (992 units, 100 percent byte-identical) that this port is built on ([adonis-singh/re4](https://github.com/adonis-singh/re4)), dedicated to the public domain under CC0 1.0.
- **Capcom & Nintendo**: Original creators of Resident Evil 4 and the Nintendo GameCube console.
- **Open-Source Libraries & Community**:
  - [SDL2](https://www.libsdl.org/) (zlib license)
  - [Dear ImGui](https://github.com/ocornut/imgui) (MIT license)
  - [zstd](https://github.com/facebook/zstd) (BSD license)
  - [tomlplusplus](https://github.com/marzer/tomlplusplus) (MIT license)
  - [Dolphin Emulator](https://dolphin-emu.org/) & [YAGCD](https://www.gc-forever.com/yagcd/) community for GameCube hardware documentation.

---

## 💬 Community & Support

- **Discord**: Join our community for help, bug reports, and development discussions: [discord.gg/AXAzExECSv](https://discord.gg/AXAzExECSv)
- **Bug Tracker**: Please submit issues through GitHub Issues. **Do NOT upload, link to, or share copyrighted game files or ROMs.**
