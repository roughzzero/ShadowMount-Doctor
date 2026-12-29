# 🩺 ShadowMount Doctor (BETA)

![ShadowMount Doctor](banner.webp)

**A PS5 homebrew app that tells you why your game or app folder isn't showing up or won't start in ShadowMount+, and fixes some of it for you.**

![Design preview](preview.webp)
*Design preview with example results, not a console screenshot.*

## ⬇️ Download
**Get the latest beta from the [Releases tab](https://github.com/roughzzero/ShadowMount-Doctor/releases).** Open the newest release and download `PPSA24871.ffpfsc` under **Assets**.

## What it checks
- Missing `eboot.bin` or `sce_sys/param.json`
- `eboot.bin` not executable
- A folder buried one level too deep
- A damaged or unreadable title ID
- Two folders with the same title ID

It looks in the default ShadowMount+ folders on internal, extended and USB storage. It does **not** check inside image files or custom scan paths.

## Auto-fix
It can set the execute permission, or move a too-deep folder up one level. It asks first, and never deletes or overwrites anything.

## Controls
| Button | Action |
|---|---|
| ✕ | Fix selected (✕ again to confirm) |
| △ | Fix all |
| □ | Scan again |
| ○ | Cancel |
| D-pad | Move |

## Install
You need a jailbroken PS5 with **ShadowMount+** and an **ELF loader on port 9021**.
1. Download `PPSA24871.ffpfsc` from [Releases](https://github.com/roughzzero/ShadowMount-Doctor/releases), then FTP it to `/data/homebrew/`.
2. Open **ShadowMount Doctor** from the home screen.

## Beta warning
Not fully tested on consoles. Check the results before using Fix. Use at your own risk.

## Source and credits
- Source: https://github.com/roughzzero/ShadowMount-Doctor
- Built with [ps5-homebrew-starter](https://github.com/MiladRTX/ps5-homebrew-starter) by MiladRTX, using ps5-native-app-boilerplate by BlackBearReloaded (GPL-3.0)
- Button icons: "PS4 Buttons" by Arks (CC BY 4.0)
- Not affiliated with ShadowMount+ or Sony
