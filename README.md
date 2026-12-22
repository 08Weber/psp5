# psp5

**A PS5-style home screen for the PSP.** Made by 08Weber.

![psp5's home screen: a row of game tiles at the top and the selected game's artwork filling the screen](docs/screenshots/home.png)

I love the PSP, but going back to the XMB after using a PS5 always feels a bit dated. psp5 is a launcher that
brings the PS5's look and feel to a 480×272 screen from 2004: a row of game tiles at the top, the selected
game's artwork filling the screen behind it, and clean, dark settings pages.

It runs on top of the **ARK-4 or ARK-5** custom firmware. You can start it like any other homebrew, or let it
replace ARK's launcher so your PSP boots straight into it. The normal XMB is always one button away.

Everything on screen is drawn by psp5 itself, and every sound is synthesized in code. No logos, icons, sounds
or other assets from Sony are used.

**[Download](../../releases)** · **[Install guide](INSTALL.md)** · **[Buttons](#buttons)** · **[Help](#if-something-goes-wrong)**

## Will it run on my PSP?

| PSP | ARK-5 | ARK-4 |
|---|---|---|
| PSP-1000, 2000, 3000 | Yes | Yes |
| PSP Go (internal storage and Memory Stick Micro) | Yes | Yes |
| PS Vita | No | No |

Each combination has its own zip. [INSTALL.md](INSTALL.md) shows which one to pick and how to copy it over in
three steps. psp5 adapts its settings to your model and ARK version. For example, the PSP-1000 has no extra
memory or USB charging, and ARK-4 has fewer CPU speeds.

## New in 2.2.0

- **Classic (2.0) layout.** Prefer the 2.0 menu? *Settings → Theme → Menu layout → Classic (2.0)* brings back
  its tabs. See [Classic layout](#classic-layout).
- **A bigger launch.** The game's tile grows to fill the whole screen and stays there for a moment before the
  game starts, like on a PS5.
- **Brightness in the Control Center.** HOME, then the sun, steps through the PSP's four brightness levels.
- **More Music.** Browse by artist, a full-screen Now playing with large album art, repeat (off, all, one track)
  and the headphone remote.
- **SensMe channels** in Media, and fan-translated games no longer freeze on their first loading screen.

The full list is on the [Releases](../../releases) page.

## A tour

### Games and the Library

The top bar works like the PS5's: **Games** and **Media** on the left, **Search** and **Settings** as icons on
the right. L and R step through them.

**Games** shows a row of your pinned games, followed by the ones you played most recently. The selected tile is
large, and its artwork (PIC1) fades in behind everything with the game's logo (PIC0) underneath. A UMD in the
drive shows up first, as soon as you put it in.

Press □ on a game to **pin it to the front** so it always stays in the row, or to **move** your pinned games
into your own order. Want every game in the row? Turn on *Settings → psp5 → All games on Games screen*.

Pressing ✕ starts the game the same way ARK's own menu does, so updates, patched ISOs and PS1 games all work.
Before the game starts, psp5 shuts itself down and frees all of its memory, so the game gets the whole PSP.

The last tile in the Games row opens the **Library**: every PSP game (ISO, CSO, ZSO and DAX), PSN and PS1
title and homebrew you have, in a grid. Press □ to pin a game to the Games row, or to sort by name or by what
you added most recently.

Games in folders become **categories**: put them in `ISO/<folder>/` or `PSP/GAME/<folder>/<game>/` and press
SELECT to pick one (for example `PSP/GAME/GBA` for GBA games packed as EBOOTs). A `bg.png` in the folder is shown
behind it in the picker.

<img src="docs/screenshots/launch.png" width="49%" alt="A game's tile filling the whole screen as the game starts"> <img src="docs/screenshots/library.png" width="49%" alt="The Game Library: every game as a grid of tiles">

### Search and Media

**Search** has an on-screen keyboard on the left and the matching games on the right. The results update as
you type.

**Media** has four tiles:

- **Music** plays the MP3 and M4A (AAC) files in `MUSIC` and its folders, and keeps playing while you browse
  your games.
- **Pictures** shows your JPEG and PNG pictures. ✕ shows one full screen.
- **Videos** plays PMF videos from `VIDEO`. MP4 videos and UMD Video movies are listed too, but ✕ hands them to
  the XMB, because psp5 can't play them itself.
- **SensMe channels** opens the XMB, where the channels live under Music.

<img src="docs/screenshots/search.png" width="49%" alt="Search: an on-screen keyboard next to a list of matching games"> <img src="docs/screenshots/media.png" width="49%" alt="The Media row with Music, Pictures, Videos and SensMe">

### Music

In **Music**, △ switches between tracks, albums and artists. START opens **Now playing**, with large album art
taken from the file itself or from a `cover.jpg` or `folder.jpg` in the album folder. In Now playing, △ switches
repeat between off, all tracks and one track, and holding ← or → seeks (the longer you hold, the faster it
goes). The headphone remote (PSP-S120 and S140) plays, pauses and skips tracks anywhere in psp5, even with the
screen off.

<img src="docs/screenshots/music.png" width="49%" alt="Music: the track list with a Now playing panel"> <img src="docs/screenshots/now-playing.png" width="49%" alt="Now playing: large album art with a progress bar">

### Control Center and file manager

**HOME** opens a PS5-style panel at the bottom of the screen with music, screenshot, screen brightness, sleep,
USB, the file manager, settings, the XMB, restart and power off.

The brightness button steps through the same four levels as the PSP's own screen button: 1, 2, 3, 4 and back to
1. Level 4 needs the AC adaptor.

The **file manager** (the folder in the Control Center, or *Settings → Power and USB → File manager*) browses
the Memory Stick and, on a PSP Go, the internal storage. Mark files with □, then copy, move, rename or delete
them from the △ menu. Copying can be cancelled with ○, and deleting always asks first.

<img src="docs/screenshots/control-center.png" width="49%" alt="The Control Center: a row of round buttons at the bottom of the screen"> <img src="docs/screenshots/files.png" width="49%" alt="The file manager">

### Settings and themes

**Settings** is laid out like the PS5's settings pages. From there you can change ARK's options (CPU speed,
extra memory, caches, USB charging and more), turn plugins on and off, connect over USB, restart, shut down,
jump to the XMB or open ARK's recovery menu.

*Settings → Theme* has the colours of the PS5 console covers (Midnight Black, Cosmic Red, Nova Pink, Starlight
Blue, Galactic Purple, Volcanic Red, Cobalt Blue, Sterling Silver and the Chroma colours). It also has the look
of the PS1, PS2, PS3 and PS4: the grey console with its button symbols, the dark towers and glowing orbs, the XMB
wave and the blue PS4 waves. Highlight a theme to preview it, and press ✕ to use it.

To always see the theme, turn off *Game art in the background*. You can also pick any JPEG or PNG in `PICTURE`
as a **wallpaper**.

<img src="docs/screenshots/settings.png" width="49%" alt="Settings: categories on the left and options on the right"> <img src="docs/screenshots/theme.png" width="49%" alt="Theme settings: game art in the background, menu layout, wallpaper and the themes">

<img src="docs/screenshots/theme-ps1.png" width="32%" alt="The PS1 theme"> <img src="docs/screenshots/theme-ps3.png" width="32%" alt="The PS3 theme"> <img src="docs/screenshots/theme-ps4.png" width="32%" alt="The PS4 theme">

### Classic layout

For everyone who liked 2.0 best: *Settings → Theme → Menu layout → Classic (2.0)* brings back its text tabs,
**Games · Apps · Library · Music · Media**, with Search and Settings still as icons on the right. L and R step
through all seven.

- **Games** and **Apps** each show every game or app. Homebrew goes to Apps, unless its category folder starts
  with `g_`. A folder starting with `s_` puts everything in it under Apps.
- □ → *Move to Apps* or *Move to Games* moves a single tile, and psp5 remembers it.
- **Media** then has Pictures, Videos and SensMe, and ○ in Music goes back to the tab you came from.

The change applies right away, and you can switch back at any time.

<img src="docs/screenshots/classic-games.png" width="49%" alt="The Classic layout's Games tab, with text tabs at the top"> <img src="docs/screenshots/classic.png" width="49%" alt="The Library in the Classic layout">

### Startup screen

psp5 starts the way a PS5 does: its logo on black, a short health notice over deep blue light, then golden dust
under a warm spotlight with "Welcome back", over a soft, airy sound. It plays when the PSP starts and when it
wakes from sleep, but not when you come back from a game. Any button skips it, and you can turn it off in
settings.

<img src="docs/screenshots/boot-dust.png" width="49%" alt="The startup screen: golden dust under a spotlight and the words Welcome back">

### And also

- **It's quick.** Only the tiles near your selection are loaded, and all artwork is cached as small ready-made
  textures, so after the first start psp5 opens almost instantly.
- **It has sounds.** Soft ticks when you move around, a swipe between tabs and a little chord when a game starts.
  You can listen to them in [`docs/sounds/`](docs/sounds), or turn them off in settings.
- **It speaks your language.** psp5 follows the PSP's system language: English, German, French, Spanish,
  Italian, Dutch, Portuguese, Russian and Japanese. Swedish is there too, under *Settings → psp5 → Language*.
- **It can preview games like the XMB.** With *Settings → psp5 → Game previews* on, a game's short video
  (ICON1.PMF) plays inside its tile and its music (SND0.AT3) plays behind it. This is off by default.
- **It keeps the list tidy.** The same game twice (same game ID and title, for example as both ISO and CSO)
  shows up once. Turn off *Hide duplicates* to see every copy.
- **It shows the volume and battery.** The volume buttons slide in a PS5-style bar. While the PSP charges, the
  battery icon fills up in a loop, and *Settings → psp5 → Battery* can show the percentage or the time left.
- **It saves power.** *Settings → Power and USB* can turn the screen off and put the PSP to sleep after a while
  without a button press (not while music is playing).
- **It remembers where you were.** After a game, psp5 opens on the same tab, category and game.
- **It never touches flash0.**

## Buttons

**Everywhere**

| Button | What it does |
|---|---|
| L / R | Switch between Games, Media, Search and Settings (Classic layout: Games, Apps, Library, Music, Media, Search, Settings) |
| ○ | Back |
| HOME | Control Center |
| ♪ or L + R + START | Take a screenshot (saved as a PNG in `PICTURE/PSP5`) |
| Any button | Skip the startup screen |

**Games and Library**

| Button | What it does |
|---|---|
| ← → or the analog stick | Move between games. Hold to go faster: holding stops at the end, a new press wraps around |
| ↑ ↓ | Move between rows in the Library |
| ✕ or START | Start the selected game |
| □ | Options: pin to front, move, *Move to Apps / Games* (Classic layout), sort (Library) |
| △ | Settings |
| SELECT | Categories |

**Music**

| Button | What it does |
|---|---|
| ✕ | Play the selected track, or pause it |
| ← → | Previous or next track. Hold to seek |
| □ | Shuffle |
| △ | Tracks, albums or artists. In Now playing: repeat off, all or one |
| START | Open or close Now playing |

**Search:** ✕ types the selected letter (or starts the selected game in the list), □ deletes a letter and → moves
over to the results.

## Customising

- **Covers.** psp5 uses each game's own icon and artwork automatically. For your own covers, a small tool for
  your computer prepares them. See [Covers in INSTALL.md](INSTALL.md#covers).
- **Categories.** Folders in `ISO` and `PSP/GAME` become categories (see [Games and the Library](#games-and-the-library)). A folder
  with a single game isn't a category unless its name starts with `g_` or `s_`. The prefix isn't shown. Folders with
  the same name count as one category, wherever they are: `ISO`, `PSP/GAME`, memory stick or PSP Go storage.
- **Wallpaper.** Any JPEG or PNG in `PICTURE`, under *Settings → Theme → Wallpaper*. You can also press ✕ on a
  picture in the file manager, and ✕ again to make it your wallpaper.
- **Boot straight into psp5.** Replace ARK's Custom Launcher with psp5, as described in [INSTALL.md](INSTALL.md).

## If something goes wrong

- **Hold SELECT while the PSP starts.** ARK then skips its settings and you land in the normal XMB.
- **psp5 looks after itself.** If a start doesn't finish (the PSP froze or was switched off while psp5 was
  starting), the next start is a *safe start* without the startup screen, music and UMD. If that doesn't finish
  either and your PSP boots straight into psp5, psp5 sends it to the XMB, so it can't get stuck.
- **L + R + START + ↓** always quits a game. That one is built into ARK.
- For a HOME menu that doesn't respond inside a game, a missing game, wrong pictures and more, see *Help!* in
  [INSTALL.md](INSTALL.md).

## Status

I use psp5 on my own **PSP-2000 with ARK-5**, where launching games, artwork, covers and music all work. ARK-4,
the PSP-1000 and 3000 and the newest features (brightness, the headphone remote) haven't been tried on every
combination yet. PSP Go support is the newest and hasn't been tested on real hardware. If something behaves
oddly, please [open an issue](../../issues).

## Building it yourself

psp5 is written in C and built with the [pspdev](https://github.com/pspdev/pspdev) toolchain plus
[psp-cfw-sdk](https://github.com/pspdev/psp-cfw-sdk), which provides ARK's headers and libraries. With pspdev
installed:

```sh
make          # ARK-5: dist/PSP/GAME/PSP5/EBOOT.PBP
make ARK=4    # ARK-4
```

Both builds also run on the PSP Go. On Windows I build inside WSL: `tools/setup-wsl.sh` installs the toolchain,
and `tools/build.sh` (or `tools/build.sh ark4`) builds it.

## Thanks

- The [ARK-5](https://github.com/PSP-Arkfive) and [ARK-4](https://github.com/PSP-Archive/ARK-4) teams. psp5
  starts games and stores settings the same way their arkMenu does, and uses ARK's libraries through
  psp-cfw-sdk.
- [pspdev](https://github.com/pspdev) for the toolchain, PSPSDK and packages.
- intraFont, libpng, zlib, LZ4 and libcisoread.

## License

GPL-3.0. See [LICENSE](LICENSE).

psp5 is an unofficial fan project by 08Weber. It is not affiliated with or endorsed by Sony Interactive
Entertainment. "PSP", "PS5" and "PlayStation" are trademarks of Sony Interactive Entertainment Inc.
The game artwork in the screenshots belongs to its owners and only shows how psp5 looks with your own games;
none of it ships with psp5.
