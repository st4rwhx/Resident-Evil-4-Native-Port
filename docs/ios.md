---
title: "Resident Evil 4 on iPhone and iPad: native iOS port (IPA) — Nightjar"
description: "Play Resident Evil 4 (2005, GameCube version) on iPhone and iPad with Nightjar, a native iOS port built from the game's decompilation. Free IPA to sideload, no emulator, no JIT. Bring your own disc."
permalink: /ios/
---

# Resident Evil 4 on iPhone and iPad: native iOS port

**Nightjar** runs *Resident Evil 4* (the 2005 GameCube version) natively on **iPhone and iPad**. It is a source port built from the game's decompilation: the game code is compiled for your iPhone's ARM processor. **It is not an emulator and needs no JIT.** It is free and open source (CC0). You bring your own disc.

[Download the iOS IPA](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest/download/Nightjar-Native-Nightly-iOS.ipa) · [Release notes](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest) · [Android version](../android/) · [Home](../)

## Status on iOS

**Work in progress.** Native builds have been played on an **iPhone 15** (iOS 26.3) with the Europe disc: the app extracts the disc, the game starts, shows the picture and plays sound. Known problems: menu input, inventory, some effects, and a crash at the binoculars in the village. Other iPhones and iPads have not been measured yet.

## Requirements

- iPhone or iPad with iOS 16 or newer (64-bit).
- Your own Resident Evil 4 GameCube disc image: USA (G4BE08), Europe (G4BP08) or the Debug prototype, as `.iso`, `.gcm` or `.rvz`.
- About 1.4 GB free per disc.

## How to install the IPA

Nightjar is not on the App Store: the IPA is installed by **sideloading**.

1. Download [Nightjar-Native-Nightly-iOS.ipa](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest/download/Nightjar-Native-Nightly-iOS.ipa) on your iPhone.
2. Install it with a sideloading tool such as SideStore, AltStore or LiveContainer (our iPhone 15 tests use LiveContainer).
3. Copy your disc image to the iPhone (Files app), open Nightjar and pick the disc.
4. The app extracts what it needs, then starts the game.

## FAQ

**Is this the official Resident Evil 4 for iOS?** No. Capcom's iOS game is the 2023 remake. Nightjar is the original 2005 game (GameCube version), ported natively by the community.

**Is it an emulator like Dolphin?** No. Emulators on iOS need JIT to be fast. Nightjar's code is already native ARM code, so it runs without JIT.

**Do I need a jailbreak?** No. Sideloading is enough.

**Can I download the game here?** No. Nothing from the game is distributed: you need your own disc.

---

*Resident Evil* is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom, Nintendo or Apple.
