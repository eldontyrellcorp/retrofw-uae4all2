# UAE4ALL2 for RetroFW

An Amiga emulator for RetroFW handhelds (RG300, RS-97, LDK and other JZ4760B devices). It is a port of [uae4all2](https://github.com/lubomyr/uae4all2) and adds an **Amiga model** setting with A500, A600 and A1200 presets.

- OCS / ECS / AGA chipsets, 68000 / 68020 CPU
- Chip, slow and fast memory settings
- Hard-disk folders and files, WHDLoad
- Savestates, virtual keyboard, joystick and mouse modes

> **Status:** early release. It is built and tested on a desktop build of the same code, but not yet confirmed on real hardware. Reports are welcome in the Issues.

## Install

1. Download `uae4all2-retrofw-*.ipk` from the [Releases](../../releases) page.
2. Copy it to your SD card and install it like any other RetroFW `.ipk` package.
3. The emulator appears in gmenu2x under **Emulators** as *UAE4ALL2*.

It installs to `/home/retrofw/emus/uae4all2/`, next to the old uae4all, which is left untouched.

## Kickstart ROMs

Kickstart ROMs are copyrighted and **not included**. Put your own ROM files in
`/home/retrofw/emus/uae4all2/kickstarts/` and use these exact file names:

| File name | Kickstart | Used by |
|---|---|---|
| `kick12.rom` | 1.2 | (manual choice) |
| `kick13.rom` | 1.3 | A500, A500 1MB |
| `kick20.rom` | 2.04 / 2.05 | A500 Plus, A600 |
| `kick31.rom` | 3.1 (A1200) | A1200, A1200 4MB |
| `aros-amiga-m68k-rom.bin` + `aros-amiga-m68k-ext.bin` | AROS (free replacement) | fallback |

If the ROM for the model you pick is missing, the emulator uses another installed one that works with that model. For the A1200 that can be the free AROS ROM, which can be found in `AndroidData/aros20160413.zip` in this repository. AROS boots, but many games need the real Kickstart.

Disk images (`.adf`, `.adz`, `.zip`) are read from `/home/retrofw/roms/amiga/` if that folder exists, otherwise from `/home/retrofw/emus/uae4all2/roms/`.

## Amiga models

Choose the model in the main menu with **left/right** on *Amiga model*:

| Model | Kickstart | Chipset | CPU | Memory |
|---|---|---|---|---|
| A500 | 1.3 | OCS | 68000 | 512K chip + 512K slow |
| A500 1MB | 1.3 | OCS | 68000 | 1MB chip |
| A500 Plus | 2.04 | ECS | 68000 | 1MB chip |
| A600 | 2.05 | ECS | 68000 | 1MB chip |
| A1200 | 3.1 | AGA | 68020 | 2MB chip |
| A1200 4MB | 3.1 | AGA | 68020 | 2MB chip + 4MB fast |

- **A500** is the best first choice for most floppy games: 512K chip + 512K slow is the setup they were written for.
- Use **A500 1MB** or **A500 Plus / A600** for games and demos that need 1MB of chip memory or Kickstart 2.
- Use **A1200** for AGA games, and **A1200 4MB** for WHDLoad.

To fine-tune, change memory in *Harddisk and Memory Options* and CPU, chipset or Kickstart in *More Options*. The model then shows **Custom**. Use *Save Config for current game* to keep settings per game.

## Buttons

| Button | In game | In the menu |
|---|---|---|
| D-pad | joystick / mouse | move |
| A | fire / left click | select |
| B | 2nd fire / right click | more options |
| X | autofire | select |
| Y | space (configurable) | custom controls |
| L | configurable | display and sound |
| R | configurable | reset |
| SELECT | open the emulator menu | |
| START | switch joystick / mouse | resume the game |
| SELECT + START | virtual keyboard | |

The A/B/X/Y roles can be changed under *Custom Control Config*.

## Limitations

- **Screen:** the RetroFW framebuffer is 320×240. PAL games lose the bottom 16 lines of overscan, and the hires (640) display mode is not available.
- **Speed:** A500/A600 games run well on the 528 MHz JZ4760B. AGA (A1200) games are demanding: use frameskip, and expect slowdowns in heavier titles.

## Building

The build makes one fully static MIPS binary (musl libc + SDL 1.2), so it doesn't depend on the libraries installed in the firmware. [zig](https://ziglang.org) is used as the cross compiler, so the old RetroFW buildroot toolchain is not needed.

Requirements: Linux, `python3`, `git`, `autoconf`/`automake`/`libtool`, `make`, and zig (`pip install ziglang`).

```sh
git clone https://github.com/eldontyrellcorp/retrofw-uae4all2
cd retrofw-uae4all2
git clone --depth 1 https://github.com/retrofw/buildroot ../retrofw-buildroot   # for RetroFW's SDL patches

# 1. Build the static libraries once (SDL 1.2.15 with RetroFW patches, SDL_image, SDL_ttf, libpng, freetype, zlib)
sh retrofw/build-deps.sh "$PWD/retrofw-deps" ../retrofw-buildroot

# 2. Build the emulator and the package
make -f Makefile.retrofw -j8
make -f Makefile.retrofw ipk VERSION=$(date +%Y%m%d)
```

The output is `build-retrofw/uae4all2.dge` (the binary) and `build-retrofw/uae4all2.ipk` (the package).

### Where things are

| Path | Contents |
|---|---|
| `Makefile.retrofw` | RetroFW build and `.ipk` packaging |
| `retrofw/` | package metadata, gmenu2x links, icon, `build-deps.sh` |
| `src/retrofw/` | RetroFW button mapping and Android-API stubs |
| `src/gp2x/menu/menu_main.cpp` | Amiga model presets (`system_presets`) |

### Desktop test build

Building with `-DRETROFW_SELFTEST` adds a hook that replays a button script from the `RETROFW_SCRIPT` environment variable and can save screenshots. That lets you test the menus and boot on a PC with `SDL_VIDEODRIVER=dummy`, for example:

```sh
RETROFW_SCRIPT="wait:1500,tap:A,wait:2500,shot:/tmp/menu.bmp,quit" ./uae4all2.dge
```

## Credits and licence

uae4all2 by Chui, john4p, TomB, notaz, Bernd Schneider, Toni Wilen, Pickle, smoku, AnotherGuest, finkel, Lubomyr, pelya and others. See [`Readme-upstream.txt`](Readme-upstream.txt) for the original readme.

Released under the GNU General Public License v2, see [`copying`](copying).
