<div align="center">

![Nightjar — Resident Evil 4 Native Port](images/banner.jpg)

# Nightjar: native port of Resident Evil 4 (GameCube)

**Built from the game's decompilation. Not an emulator. Bring your own disc.**

**Experimental, in development.** Android is the platform being worked on.

[**Download**](#-download) · [What works](#-what-works-today) · [Install](#-install) · [Report a bug](#-report-a-bug) · [Build from source](#-build-from-source)

</div>

---

## ⬇️ Download

**First, which disc do you have?**

| Your disc | What to use |
|---|---|
| **USA or Europe retail disc** (what most people own) | **Not this project yet.** Use the older **Nightjar 0.1.9** builds, shared on the [Discord](https://discord.gg/AXAzExECSv) |
| **Debug prototype disc (G4BE08, 25 November 2004)** | The native build below |

**Then, which device?**

| Device | File |
|---|---|
| **Android, 64-bit (arm64)**, Android 7.0 or newer | [**nightly 2026-11-30**](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/tag/nightly-20261130): `Nightjar-Native-Nightly-Android-arm64.apk`. **This is the current build.** |
| Android, 32-bit | No current build. The 32-bit file of the older [`nightly`](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/tag/nightly) release does not have the latest crash fixes |
| iPhone / iPad | No current build. The IPA of the older release is outdated |
| Windows, Linux | No native build |

> [!NOTE]
> The current build is marked **Pre-release** on GitHub. The older `nightly` release still carries the **Latest** label: it is not the newest one.

---

## 🧭 What works today

For the **2026-11-30 arm64 build** with the debug prototype disc. It has only been tested in an Android emulator on a PC, **not on a physical phone yet**.

| | State |
|---|---|
| Disc extraction (both discs) | Works in the emulator |
| New game, first village area, inventory, first Ganado cutscene | Works in the emulator |
| Playable characters | **Leon, Ashley, HUNK, Wesker** (chosen in the Wardrobe; applied at a new game or when a room loads) |
| Ada, Krauser, Luis | Hidden for now: they crash or freeze |
| Saving and loading, later chapters | Not tested with this build |
| USA and Europe retail discs | **Not supported by this build yet** |
| Speed | Not measured on this build. Last measure, 23 November 2026, on a 2014 Galaxy S5+ (32-bit, power saving left on): about 17 fps. The goal is 30 fps |

The known problems of each build are listed on its release page.

---

## 📲 Install

1. Download the APK from the [current release](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/tag/nightly-20261130). No account is needed.
2. Install it. Android will ask you to allow installing from this source.
3. If an earlier nightly is installed, install over it. **Do not uninstall first**: that erases your data.
4. On first launch, pick your own disc image (`.iso`, `.gcm` or `.rvz`) with the file picker.
5. The app extracts what it needs, then starts the game. Keep about **1.4 GB free per disc** (about 2.7 GB for both), in addition to the disc images themselves.

> [!IMPORTANT]
> **Bring your own game.** This repository contains **no copyrighted game assets, audio, videos, textures, 3D models or game binaries**. You need your own legally dumped GameCube disc image. The launcher identifies the disc by the SHA-1 of its `main.dol`, and the data is extracted on your device.

---

## 🐛 Report a bug

Open an [issue](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/issues) or join the optional [Discord](https://discord.gg/AXAzExECSv). Please give:

- your device and Android version;
- the exact build (the release name);
- your disc (debug prototype, USA or Europe) and its format;
- what you were doing, and when it happens (during extraction, at launch, in game);
- the crash report text if you have it.

**Do not upload, link to, or share copyrighted game files or ROMs.**

---

## ❓ FAQ

<details>
<summary><b>Is Nightjar an emulator?</b></summary>
<br>
No. An emulator runs a virtual PowerPC CPU at run time. Here the game code was reconstructed by decompilation and is compiled to native machine code. The GameCube hardware calls (graphics, audio, disc, controller) are re-implemented on modern APIs.
</details>

<details>
<summary><b>Why can't I use my USA or Europe disc?</b></summary>
<br>
The native code comes from the debug prototype, and retail discs differ from it in about one function in five. Supporting them is a goal. Until then, use the 0.1.9 builds from the Discord.
</details>

<details>
<summary><b>What are the 0.1.x builds?</b></summary>
<br>
An earlier, different engine. It plays retail discs but contains game code translated from them, so it is not open source and is not hosted on GitHub. See <a href="docs/engine-0.1.x.md">the 0.1.x page</a> for its screenshots and videos. What is shown there is <b>not</b> what the source code in this repository does today.
</details>

<details>
<summary><b>Can I use my Dolphin or GameCube saves?</b></summary>
<br>
This has not been tested with the native build yet.
</details>

<details>
<summary><b>Are mods supported?</b></summary>
<br>
Not in the native build yet. A mod manager exists in the 0.1.x builds.
</details>

---

## 🛠️ Build from source

Follow [BUILDING.md](BUILDING.md). It says which build targets are verified and which are only documented. A build from a clean clone by someone else has not been reproduced yet: if you try, please open an issue with the result, even a failure.

> The source changes made for the 2026-11-30 build are **not pushed to this repository yet**.

| Folder | Content |
|---|---|
| `src/`, `include/` | Decompiled game code and headers |
| `port/` | GameCube hardware layer (system, disc, video, audio, graphics) |
| `runtime/` | Nightjar engine and launcher |
| `android/`, `ios/` | App shells |
| `config/`, `tools/`, `configure.py` | Matching decompilation tools |
| `docs/` | Notes and research |

**About the history.** The development of this project took place between September and November 2026. For publication, the commit history of this repository was rebuilt as a single clean line, so the commit dates shown here do not reflect when the work was actually done.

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
