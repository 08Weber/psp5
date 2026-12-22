# Installing psp5

*psp5 – made by 08Weber*

**You need:** a PSP with **ARK-4 or ARK-5** (PSP-1000, 2000, 3000 or PSP Go) and a **USB cable**.

## 1. Pick your zip

Not sure which ARK you have? In the XMB, press **SELECT**. ARK's menu shows *ARK 4.x* or *ARK 5.x*.

| Your PSP | Download this |
|---|---|
| PSP-1000, 2000 or 3000 with **ARK-5** | `psp5-v2.2.1-ARK5.zip` |
| PSP-1000, 2000 or 3000 with **ARK-4** | `psp5-v2.2.1-ARK4.zip` |
| **PSP Go** with **ARK-5** | `psp5-v2.2.1-PSPGo-ARK5.zip` |
| **PSP Go** with **ARK-4** | `psp5-v2.2.1-PSPGo-ARK4.zip` |

You'll find them under [Releases](../../releases). Unzip the one you downloaded.

## 2. Copy it to the PSP

1. On the PSP, open *Settings → USB Connection* and plug in the cable. The PSP shows up as a drive on your
   computer (for example `E:`).
2. Copy the **`PSP` folder** from the zip onto that drive. If your computer asks, say yes to merging folders.
3. Eject the drive, unplug the cable and press ○ on the PSP.

## 3. Start psp5

- **PSP-1000, 2000 or 3000:** *Game → Memory Stick → psp5*
- **PSP Go:** *Game → System Storage → psp5*

That's it! The first start takes a moment while psp5 finds your games. After that it opens fast.

## Optional: replace ARK's Custom Launcher with psp5

Then *Custom Launcher* in the XMB opens psp5, and your PSP can start straight into psp5.

1. Connect the PSP with USB and open `PSP/SAVEDATA/ARK_01234/`.
2. Rename the `VBOOT.PBP` that's there to `VBOOT_ARKMENU.PBP`. That keeps ARK's own menu as a backup. No
   `VBOOT.PBP`? That's normal if ARK was installed without its own menu, for example with *ARK_UPDATE*. Go on to step 3.
3. Copy `VBOOT.PBP` from the zip's `ARK_LAUNCHER` folder into `ARK_01234`.
4. In psp5, press △ → *psp5* → turn on *Boot into psp5*, then restart the PSP.

To get to the XMB from there: △ → *Power and USB* → *Exit to XMB*.

## Where your games go

| What | Folder |
|---|---|
| PSP games (`.iso`, `.cso`, `.zso`, `.dax`) | `ISO` |
| Homebrew, PSN and PS1 games | `PSP/GAME` |
| Music (`.mp3`, `.m4a`) | `MUSIC` (sub-folders are fine) |
| UMD Video movies (`.iso`) | `ISO/VIDEO` |

On a PSP Go, psp5 looks in these folders on both the internal storage and a Memory Stick Micro.

## Buttons

✕ starts a game, ○ goes back, L and R switch tabs, △ opens Settings and HOME opens the Control Center.
Every button, sorted by screen, is in the [README](README.md#buttons).

## File manager

*Settings → Power and USB → File manager* lets you manage files right on the PSP. ✕ opens a folder, □ marks
files, △ shows what you can do (copy, move, paste, rename, delete, new folder) and ○ goes back. ✕ on a JPEG or
PNG shows the picture, and ✕ again makes it your wallpaper.

## Covers

psp5 uses each game's own icon and artwork. To use your own pictures instead, prepare them on your computer
with `tools/covers.py` from the source code (it needs Python with `pillow` and `lz4`):

1. Put your pictures in `tools/covers-src/`, named after the game ID or the title: `ULUS10041.jpg` or
   `My Game.png` for the tile, and `ULUS10041_bg.jpg` for the background. They're cropped to fit.
2. Connect the PSP with USB and run `python tools/covers.py E:\` (use your PSP's drive letter or path).

The tool only writes to `PSP5/covers` on the PSP. `--force` redoes every cover, `--clean` removes covers for games
that are gone and `--dry-run` only shows what it would do.

## Updating

Do steps 1 and 2 again with the new zip. Your settings and covers stay.
If you replaced ARK's Custom Launcher with psp5 (see above), copy `ARK_LAUNCHER/VBOOT.PBP` again too.

## Help!

- **Stuck, or something is broken?** Hold **SELECT** while you turn on the PSP. You'll land in the normal XMB.
- **A game is missing?** Check that it's in the right folder (see *Where your games go*). ISO files can be one
  sub-folder deep, not more.
- **Wrong or missing pictures?** △ → *psp5* → *Clear image cache*.
- **A setting didn't change anything?** CPU speed, plugins and other ARK settings need a restart.
- **psp5 says "Safe start"?** The last start didn't finish, for example because the PSP froze. psp5 then starts
  without the startup screen and music. If that fails as well and your PSP boots straight into psp5, it goes to the
  XMB, so it can't get stuck.
- **The HOME menu doesn't react in a game?** That menu belongs to the PSP and ARK, not psp5. Turn your plugins off
  (△ → *Plugins*) and restart. To leave a game anyway, press **L + R + START + ↓** together.
- **Want ARK's own menu back?** In `PSP/SAVEDATA/ARK_01234/`, delete `VBOOT.PBP` and rename
  `VBOOT_ARKMENU.PBP` back to `VBOOT.PBP`.

## Uninstall

1. If psp5 is ARK's launcher, put ARK's menu back (see *Help!*).
2. Delete the folders `PSP/GAME/PSP5` and `PSP5`.
