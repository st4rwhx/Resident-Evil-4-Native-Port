---
title: "Resident Evil 4 on Android and iPhone: Nightjar native port"
description: "Resident Evil 4 (GameCube) running natively on Android and iPhone. Nightjar is an open source port built on the game's decompilation: no emulator, no JIT. You bring your own disc."
---

# Resident Evil 4 (GameCube) on Android and iPhone

**Nightjar** is an open source (CC0) port of *Resident Evil 4* for the Nintendo GameCube. It is built on a complete decompilation of the game's code, recompiled natively for your device: **no emulator, no JIT**. You supply your own legally dumped disc; nothing from the game is distributed here.

[Source code and releases](https://github.com/st4rwhx/Resident-Evil-4-Native-Port) · [Discord](https://discord.gg/AXAzExECSv)

## Status

| Platform | State |
|---|---|
| Android (ARM32 and ARM64) | Runs the game from the title screen, with rare crashes. Reference device: a 2014 Galaxy S5+ (about 17 fps measured on 23 Nov 2026; 30 fps is the goal, not a result) |
| **iPhone (iOS)** | **Work in progress**: the game runs with image, sound and Leon on screen. The laser does not show yet; touch menus and the inventory are being worked on |
| Windows and Linux | No native build yet. The earlier 0.1.x engine builds for PC are shared on the Discord |

Discs: the Debug prototype (G4BE08, Nov 2004) is the reference. USA and Europe retail discs are recognised by the launcher but are not supported by the native core yet.

## How to try it on iPhone

1. Download the latest `.ipa` from the Releases page (when an iOS build marked as working is published).
2. Sideload it (SideStore, AltStore, LiveContainer or Xcode).
3. In the Files app, open the Nightjar folder and copy your disc images (`.iso`, `.gcm` or `.rvz`, disc 1 and disc 2).
4. Start Nightjar. The first launch extracts the discs on your device.

## Mods

A mod manager (`.njmod`) exists. Support for mods made for the 2007 PC release and the 2014 UHD release is being built: texture and file mods first, through an importer that reads your own game folder. Models and animations come later.

## Credits

The game was decompiled by the community: the complete matching decompilation is the work of [adonis-singh](https://github.com/adonis-singh/re4) (CC0), and the first decompilation work of this project (debug symbol recovery, first byte-identical matches) is by st4rwhx. Nightjar's port layer, engine and platforms are by st4rwhx. *Resident Evil* is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom or Nintendo.
