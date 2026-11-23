# Building Nightjar from source

**Read this first.** This repository has three build targets. They do not have the same level of verification, and
this page says which is which instead of promising a one-command build.

| Target | What it produces | State |
|---|---|---|
| Decompilation check (section 1) | Byte-identical match report against your own Debug disc | Works as in the upstream decompilation project |
| Native core (section 2) | The game compiled from `src/` plus the platform layer `port/` (a static or shared library) | Built by the maintainers with the scripts listed below; **not yet reproduced from a clean clone by a third party** |
| App shell (section 3) | The Nightjar launcher and engine runtime (`runtime/`, `android/`, `ios/`) that load the native core | Same as above |

If you try a build and it fails, please open an issue with the exact command and the first error: a failed build from
a clean clone is exactly the information we need.

No game data is in this repository. Every step that touches the game needs **your own** dump of the disc.

---

## 1. Decompilation check (matching)

This verifies that the C/C++ in `src/` compiles to the same bytes as the original Debug prototype
(`G4BE08`, 25 November 2004).

1. Put your own dump of the Debug prototype in `orig/G4BE08/` (disc 1 and disc 2, `.iso`).
2. Install Python 3.9+ and Ninja.
3. Run:
   ```bash
   python3 configure.py
   ninja
   ```
4. The result is compared with the SHA-1 values in `config/G4BE08/build.sha1`.

Notes:
- On Windows and macOS (case-insensitive file systems) the Tools module sources are in `src/Tools/` and the shared
  tool sources are in `src/tools_lc/`. They were one folder name apart (`src/tools` and `src/Tools`) in the original
  layout, which cannot exist on those file systems.
- The compilers (Metrowerks / SN Systems / GCC 2.95.3) come from the decompilation toolchain; see `configure.py`.

---

## 2. Native core (game code + platform layer)

The native core is `src/` compiled with `-DRE4_PORT`, plus the platform layer in `port/` (OS, DVD, VI, GX to OpenGL
ES, audio, pad). The SDK sources under `src/lib/` are not compiled: `port/` replaces them.

Scripts, in the order they are used:

- `port/build_game.py`: compiles the DOL units and the platform layer, with a cache keyed on sources and options.
  `NDK=<ndk root> python port/build_game.py [--jobs N] [--link]`
- `port/build_rel.py`: compiles the REL modules (reads the objects of the DOL to know what is already defined).
- `port/pc_build.sh <x86|x86_64|arm|arm64> [apk-tag]`: the full chain for an Android ABI (core, bridge, link).

**Verified on a clean clone (23 November 2026, Windows, Android NDK r26d, Python 3.14, branch of this repository, default ARM32 target):**
- `NDK=C:/android/android-ndk-r26d python port/build_game.py --jobs 8`: 371 units compiled, 0 failures.
- `NDK=C:/android/android-ndk-r26d python port/build_rel.py --jobs 8`: 363 module objects, 110 modules ready, 0 failures (about 1.5 minutes).
- Not reproduced from a clean clone: the link step and the APK (they need the engine libraries of section 3).
- Do not start two builds in the same folder at once: overlapping runs gave failures with an empty error text (probably because they overwrite each other's objects).

**Known limits of these scripts today:**

- They were written for the maintainers' machines: several paths (`C:/re4n/...`) and the engine static libraries
  (`libnjruntime.a`, `libnj_imgui.a`, SDL2) are expected to be built beforehand, for the ABI you target.
- You need the Android NDK r26d for the Android targets.
- The core is built from the Debug prototype sources (`VERSION_G4BE08`). USA and Europe retail discs are read with
  version-specific fixes selected at run time; see the status table in the README.

---

## 3. App shell

### 3.1 Engine runtime (CMake)

`runtime/` (launcher, mixer, Dear ImGui front end) builds with CMake 3.20+ and a C++20 compiler. SDL2, Dear ImGui,
zstd and tomlplusplus are fetched or vendored. The top-level `CMakeLists.txt` builds the runtime and the recompiler
(`recomp/`).

### 3.2 Android

`android/build_apk.sh <abi>` assembles the APK without Gradle (CMake with the NDK, javac, d8, aapt2, zipalign,
apksigner). It needs the Android SDK (platform 34, build-tools 35), NDK r26d and JDK 17 or 21, and reads the core
library produced in section 2 (`PREBUILT=1`). Several default paths are the maintainers'; override them with
`ANDROID_HOME`, `ANDROID_NDK` and `NJ_EXPORT_DIR`.

### 3.3 iOS

There is **no Xcode project** in this repository. `ios/CMakeLists.txt` builds the app shell for `arm64-apple-ios`
(macOS, Xcode command line tools, CMake and Ninja). For the native core the shell links `libnjnatif.a` (the core,
built for iOS and packed with `port/outils/macho_lien.py`) with `-DNJ_NATIVE_CORE=ON -DNJ_NATIVE_LIB=<path>
-DNJ_NATIVE_SRC=<repo root>`. The result is an app bundle to be signed and installed by sideloading (AltStore,
TrollStore, Xcode). This path is documented from the maintainers' build scripts (`port/outils/ios/`) and has not been
run from a clean clone by someone else.

---

## 4. Running

On first launch the app asks for your disc image (`.iso`, `.gcm` or `.rvz`), recognises the version by the SHA-1 of its
`main.dol` (Debug prototype, USA, Europe) and extracts the data to the app's private storage. Nothing is downloaded.
