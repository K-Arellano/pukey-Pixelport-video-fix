# PUKEY GODDESS SHOT TRICK — PixelPort / CrossOver Video Fix

> Fork of [Litehubs/pukey-crossover-video-fix](https://github.com/Litehubs/pukey-crossover-video-fix) that adds **Pixel Port** support to the installer. All credit for the fix itself goes to the original project.

Fixes missing videos (Femme Soule disappearing and the game stopping after the first drink) in **PUKEY GODDESS SHOT TRICK** on Mac via Pixel Port (or CrossOver).

[Download this fork as a ZIP](https://github.com/K-Arellano/pukey-crossover-video-fix/archive/refs/heads/main.zip) · [Original releases](https://github.com/Litehubs/pukey-crossover-video-fix/releases) · [Инструкция на русском](README.ru.md)

**v0.3.0 pre-release** includes beiwater’s fix for resolution changes and adds checks for missing frame dimensions. In-game verification of this build is pending. To upgrade from v0.2.0, close the game and run the new installer once. Use the new uninstaller for rollback.

You need the game installed through Pixel Port (its Windows Steam, the `free-steam` prefix) or in Windows Steam inside a CrossOver bottle, and Python 3 on your Mac. The installer checks Pixel Port first, then CrossOver.

In Pixel Port, v0.2.0 of the fix was verified on an M4 Pro (Pixel Port 0.5.2, Wine 10, game build 27263398): the first-drink video plays. v0.3.0 has not been tested in Pixel Port yet.

## Quick Setup

1. Download and unzip the ZIP above.
2. Quit the game and double-click **`Install Fix.command`** in the extracted folder.
3. Launch the game from Steam in Pixel Port (or CrossOver).

To run the installer in Terminal, open the extracted folder in Terminal and run `bash "Install Fix.command"`.

## Uninstall

Quit the game and double-click **`Uninstall Fix.command`** if you used the installer. If you installed the fix manually, select the game's shipping EXE in **Wine Configuration → Applications** and remove the `version` override you added under **Libraries**, or restore its previous value. Remove the two DLLs you copied beside that EXE.

The installer saves the game's previous `version` setting so the uninstaller can restore it. Uninstall uses the record from the original installation and respects later edits to the setting.

---

*If Steam updates or verifies the game files later, just run `Install Fix.command` again.*  
*Based on [MacGameFix](https://github.com/MathiasKowoll/MacGameFix) and [ue5-media-wine-fix](https://github.com/makabaka1880/ue5-media-wine-fix) · [GPL-3.0](LICENSE)*
