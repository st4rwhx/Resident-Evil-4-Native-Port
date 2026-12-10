---
title: "Resident Evil 4 port for Android, iPhone and PC: native GameCube port — Nightjar"
description: "Play Resident Evil 4 (GameCube) natively on Android, iPhone and Windows, Linux coming. Nightjar is an experimental port built on the game's decompilation. Not an emulator. Bring your own disc."
---

# Resident Evil 4 port for Android, iPhone, Windows and Linux: Nightjar

**Nightjar** is an experimental open source (CC0) port of *Resident Evil 4* for the Nintendo GameCube, built on a complete decompilation of the game's code and compiled natively for your device. **It is not an emulator.** You supply your own legally dumped disc; nothing from the game is distributed here.

**[Resident Evil 4 on Android (APK)](android/)** · **[Resident Evil 4 on iPhone and iPad (IPA)](ios/)** · [Download, status and installation](../README.md) · [Source code and releases](https://github.com/st4rwhx/Resident-Evil-4-Native-Port) · [Discord](https://discord.gg/AXAzExECSv)

## Status

| Platform | State |
|---|---|
| Android 64-bit (arm64) | Latest build: [releases page](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest). Our tests are in an emulator; players use it on their phones |
| Android 32-bit | Same release. Played on a Galaxy S5+ (slow, below 30 fps). For 32-bit-only devices: do not install it on a 64-bit phone |
| iPhone / iPad | IPA on the [releases page](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest), built from the current sources, played on an iPhone 15 (work in progress) |
| Windows 64-bit | First native preview, on the [releases page](https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest) |
| Linux | In progress, no build published yet |

Discs: the native build plays the USA (G4BE08) and Europe (G4BP08) retail discs and the Debug prototype. Some parts still crash with retail discs (see the README).

What works, known problems and how to install: see the [README](../README.md).

Discussed on Reddit: [r/decomps](https://www.reddit.com/r/decomps/comments/1wtfexc/my_native_re4_gamecube_port_is_now_100_native/), [r/AndroidNativePorts](https://www.reddit.com/r/AndroidNativePorts/comments/1x0rknr/resident_evil_4_native_port/), [r/residentevil4](https://www.reddit.com/r/residentevil4/comments/1yaozfx/i_made_resident_evil_4_2005_run_natively_on/).

## Credits

The game was decompiled by the community: the complete matching decompilation is the work of [adonis-singh](https://github.com/adonis-singh/re4) (CC0), and the first decompilation work of this project (debug symbol recovery, first byte-identical matches) is by st4rwhx. Nightjar's port layer, engine and platforms are by st4rwhx. *Resident Evil* is a trademark of Capcom. This project is not affiliated with or endorsed by Capcom or Nintendo.

<script type="application/ld+json">
{"@context":"https://schema.org","@type":"SoftwareApplication","name":"Nightjar","alternateName":"Resident Evil 4 native port","description":"Native port of Resident Evil 4 (GameCube) for Android, iPhone, iPad and Windows, built from the game's decompilation. Not an emulator. Bring your own disc.","applicationCategory":"GameApplication","operatingSystem":"Android, iOS, Windows","offers":{"@type":"Offer","price":"0","priceCurrency":"USD"},"license":"https://creativecommons.org/publicdomain/zero/1.0/","url":"https://st4rwhx.github.io/Resident-Evil-4-Native-Port/","downloadUrl":"https://github.com/st4rwhx/Resident-Evil-4-Native-Port/releases/latest","author":{"@type":"Person","name":"st4rwhx"}}
</script>
