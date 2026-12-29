<div align="center">

<img src="banner.webp" alt="ShadowMount Doctor banner" width="100%">

# 🩺 ShadowMount+ Doctor

### Find out why a game folder is not showing up — and fix what can be fixed.

[![Platform](https://img.shields.io/badge/Platform-PlayStation%205-003791?style=for-the-badge&logo=playstation&logoColor=white)](https://www.playstation.com/)
[![Status](https://img.shields.io/badge/Status-BETA-orange?style=for-the-badge)](https://github.com/roughzzero/ShadowMount-Doctor/releases)
[![License](https://img.shields.io/badge/License-See%20credits-lightgrey?style=for-the-badge)](https://github.com/roughzzero/ShadowMount-Doctor)

**A PS5 homebrew diagnostic utility for ShadowMount+ game and app folders.**

[Download latest beta](https://github.com/roughzzero/ShadowMount-Doctor/releases) ·
[Report a bug](https://github.com/roughzzero/ShadowMount-Doctor/issues) ·
[Source code](https://github.com/roughzzero/ShadowMount-Doctor)

</div>

---

## Overview

A game or application folder can be present on your PS5 but still fail to appear in ShadowMount+ or refuse to start. Finding the reason can mean manually checking folder structures, files, permissions and title IDs.

**ShadowMount+ Doctor makes that process easier.**

It scans the default ShadowMount+ locations across internal, extended and USB storage, reports problems it recognizes, and offers repairs for selected issues. You can review the results on the console before deciding what to fix.

> **Important:** This is a beta release. It has not been fully tested across consoles and configurations. Review every result before applying a repair.

## Preview

<p align="center">
  <img src="preview.webp" alt="ShadowMount Doctor interface preview showing diagnostic results" width="92%">
</p>

<sub>The image above is a design preview with example results, not a screenshot captured from a PS5 console.</sub>

## What it checks

ShadowMount+ Doctor currently looks for these folder and file problems:

| Check | What it means |
|---|---|
| Missing `eboot.bin` | The game folder does not contain the expected executable. |
| Missing `sce_sys/param.json` | The expected application metadata file is missing. |
| Non-executable `eboot.bin` | The executable file does not have execute permission. |
| Incorrect folder depth | A game folder appears to be nested one directory too deep. |
| Invalid or unreadable title ID | The scanner cannot properly read or recognize the folder's title ID. |
| Duplicate title IDs | More than one scanned folder uses the same title ID. |

### Scan locations

The scanner checks the default ShadowMount+ folders on:

- Internal storage
- Extended storage
- USB storage

**Current limitations:** It does not inspect the contents of image files and does not scan custom paths. Detection is limited to the checks listed above; it is not a general-purpose file-system repair tool.

## Repairs

Some detected problems can be fixed directly from the application.

| Problem | Available action |
|---|---|
| `eboot.bin` is not executable | Set the executable permission. |
| Game folder is one level too deep | Move the folder up one level. |
| Other detected problems | Review the result and handle manually where required. |

### Safety-first behaviour

- The application asks for confirmation before applying a repair.
- You can fix the selected issue or request all available automatic fixes.
- It does **not** delete files.
- It does **not** overwrite files.
- If a repair cannot be completed, the app reports that it could not fix the issue.

Automatic repairs can still change file permissions or move a folder. Check the displayed path and result before confirming.

## Controls

| PS5 controller | Action |
|---|---|
| **✕ Cross** | Select/fix the highlighted issue. Press again to confirm. |
| **△ Triangle** | Request fixes for all automatically repairable issues. |
| **□ Square** | Run the scan again. |
| **○ Circle** | Cancel a confirmation prompt. |
| **D-pad** | Move through the results. |

Results are displayed in pages. Use the D-pad to move through the listed issues and continue to the next or previous page.

## Installation

### Requirements

Before launching ShadowMount+ Doctor, you need:

- A compatible jailbroken PlayStation 5.
- ShadowMount+ installed and available.
- An ELF loader listening on **port `9021`**.
- FTP access to the PS5 so you can copy the release file.

### Install steps

1. Open the [latest release](https://github.com/roughzzero/ShadowMount-Doctor/releases).
2. Download **`PPSA24871.ffpfsc`** from the release assets.
3. Connect to your PS5 using FTP.
4. Upload `PPSA24871.ffpfsc` to:
   ```text
   /data/homebrew/
   ```
5. Make sure your ELF loader is running on port `9021`.
6. Open **ShadowMount+ Doctor** from the PS5 home screen.

If the application remains on **“Starting the scanner…”**, check that the ELF loader is running and listening on port `9021`.

## Understanding the results

The scan summary displays:

- **Folders checked** — the number of folders the scanner examined.
- **Problems found** — the number of detected issues.
- **Issue details** — a description, the affected path and whether an automatic fix is available.

An issue marked **Auto-fix** has a repair action available. An issue marked **Manual** needs attention outside the automatic repair process.

A clean result means no problems were found by the checks currently implemented. It does not guarantee that every game folder or ShadowMount+ configuration is valid.

## Troubleshooting

<details>
<summary><strong>“Starting the scanner…” does not go away</strong></summary>

Make sure your ELF loader is running and listening on port `9021`. Then relaunch the application.
</details>

<details>
<summary><strong>No folders are found</strong></summary>

Confirm that your game folders are in the default ShadowMount+ scan locations on internal, extended or USB storage. Custom scan paths are not currently supported.
</details>

<details>
<summary><strong>An issue is marked “Manual”</strong></summary>

That issue does not have an automatic repair action. Use the displayed description and path to investigate it yourself.
</details>

<details>
<summary><strong>A repair fails</strong></summary>

The application will report that it could not complete the repair. Nothing is deleted or overwritten by the repair operation. Check the folder and permissions manually before trying again.
</details>

<details>
<summary><strong>The app reports a problem that I do not understand</strong></summary>

Open a [GitHub issue](https://github.com/roughzzero/ShadowMount-Doctor/issues) and include the issue description, affected path (redact personal information if needed), PS5 firmware, storage type and steps to reproduce it.
</details>

## Beta status and known limitations

ShadowMount+ Doctor is currently **BETA**.

- It has not been fully tested on a wide range of consoles.
- It only checks the listed file, folder and title-ID conditions.
- It scans default ShadowMount+ locations only.
- It does not inspect files inside image files.
- It does not provide custom scan paths.
- Not every detected issue can be repaired automatically.

Please treat the scan as diagnostic assistance, not a guarantee that a title will work.

## Contributing and bug reports

Bug reports, reproducible test cases and sensible feature suggestions are welcome.

When reporting an issue, include:

1. A short description of what happened.
2. The exact steps needed to reproduce it.
3. Your PS5 firmware and relevant homebrew environment details.
4. The storage device involved (internal, extended or USB).
5. The diagnostic message shown by the application.

Do not include account credentials, console identifiers or other private information in public reports.

- **Issues:** https://github.com/roughzzero/ShadowMount-Doctor/issues
- **Repository:** https://github.com/roughzzero/ShadowMount-Doctor

## Credits

ShadowMount+ Doctor builds on work from the PS5 homebrew community:

- **[ps5-homebrew-starter](https://github.com/MiladRTX/ps5-homebrew-starter)** by MiladRTX.
- **[ps5-native-app-boilerplate](https://github.com/BlackBearReloaded/ps5-native-app-boilerplate)** by BlackBearReloaded — GPL-3.0.
- **“PS4 Buttons”** by Arks — CC BY 4.0.

See the relevant upstream projects and assets for their respective license terms.

## Disclaimer

ShadowMount+ Doctor is an independent community project. It is **not affiliated with, endorsed by, or supported by Sony Interactive Entertainment or the ShadowMount+ developers**.

Use at your own risk. Always review the detected issue, affected path and proposed action before confirming a repair. Keep backups of important data.

---

<div align="center">

**ShadowMount+ Doctor**

*Know what's wrong. Understand what can be fixed.*

[⬇️ Get the latest beta](https://github.com/roughzzero/ShadowMount-Doctor/releases)

</div>
