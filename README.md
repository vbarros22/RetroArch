# RetroArch for Wii U (Aroma)

An unofficial build of [RetroArch](https://github.com/libretro/RetroArch) for the Wii U running
[Aroma](https://aroma.foryour.cafe), with 72 cores and a PlayStation core tuned for the console.

| | |
|---|---|
| ![Bloody Roar 2, character select](docs/wiiu/br2-select.jpg) | ![Bloody Roar 2, fight](docs/wiiu/br2-fight.jpg) |

**[Download the latest release](https://github.com/vbarros22/RetroArch/releases)** ·
[Release notes](pkg/wiiu/RELEASE-NOTES.md) · [Setup guide (Portuguese)](pkg/wiiu/README.md)

> **Made with AI.** The code changes in this fork were written by
> [Claude](https://www.anthropic.com/claude), Anthropic's AI model, working with
> [vbarros22](https://github.com/vbarros22), who tests every build on a real Wii U and decides
> what ships. Reports and fixes are welcome; please check a problem on hardware before reporting it.

> This is not a libretro release. Report problems here, not to libretro.

## Install

1. Download `RetroArch-WiiU-Aroma.zip` from the [releases](https://github.com/vbarros22/RetroArch/releases).
2. Extract it to the root of the SD card, merging folders.
3. Put your BIOS files in `retroarch/cores/system/` (PlayStation: `scph5501.bin`).
4. Open **RetroArch** from the Wii U Menu.

Use the official Wii U Menu or launchiine: some modified launchers that check for game updates
in the background freeze the console when RetroArch switches cores.

## What this build adds over the official Wii U RetroArch

- **Runs on Aroma**, with the wut toolchain: cores as `.rpx`, switching games and cores from
  the menu, and exiting through HOME (built on
  [libretro/RetroArch#14925](https://github.com/libretro/RetroArch/pull/14925)).
- **72 cores**, among them more consoles, computers (C64, Amstrad CPC, ZX Spectrum, MSX, PC-88)
  and ports (Quake, Quake II, Cannonball, Flashback), and FinalBurn Neo with every arcade driver.
- **PlayStation** ([PCSX ReARMed fork](https://github.com/vbarros22/pcsx_rearmed/tree/wiiu-aroma)):
  - full speed in heavy games such as Bloody Roar 2: the frame goes to the GPU straight from
    PS1 video memory, with no conversion or copy;
  - right colours on lit 3D models (the green and red tints in Bloody Roar 2, Tobal 2 and
    Resident Evil);
  - no freezes in Crash Team Racing and Need for Speed III, no audio crackle;
  - `.chd` from the SD card, including `.chd` made from `.iso`, and CD and game fixes from
    [WiiUStation](https://github.com/cassiojsl/WiiUStation).
- **Sharper GamePad**: in-game, the game is drawn at the GamePad's own 854x480.
- **Box art** downloads, over https from the
  [libretro-thumbnails](https://github.com/libretro-thumbnails) repositories.
- **Online Updater**: overlays and databases download intact (a Wii U cache fix).

What changed in each version is in the [release notes](pkg/wiiu/RELEASE-NOTES.md).

## Building

The packages are built by the [Wii U (Aroma) workflow](.github/workflows/WiiU-Aroma.yml) on the
`aroma-atual` branch, with devkitPro's wut toolchain. It builds RetroArch and every core in the
matrix, links one `.rpx` per core and packs the SD card layout.

## Reporting a problem

Open an [issue](https://github.com/vbarros22/RetroArch/issues) with the game, the core and, if
you can, a UDP log: run `escutar-log.ps1` (in the zip) on a PC on the same network.

## Credits

- [libretro](https://www.libretro.com) and the [RetroArch](https://github.com/libretro/RetroArch)
  contributors, and the authors of every core in the package.
- **Quarky**, for the Wii U port of RetroArch and the Wii U memory mapping in PCSX ReARMed.
- **Ploggy**, for the Wii U builds that followed, hardware testing and many of the ideas here.
- [Maschell](https://github.com/Maschell), for Aroma; [devkitPro](https://devkitpro.org) and the
  [wut](https://github.com/devkitPro/wut) contributors, for the toolchain and Wii U libraries.
- [notaz](https://github.com/notaz/pcsx_rearmed) and the PCSX ReARMed contributors, and
  [pcercuei](https://github.com/pcercuei/lightrec) for lightrec.
- [WiiUStation](https://github.com/cassiojsl/WiiUStation), for PlayStation CD, CHD and game fixes.
- [FinalBurn Neo](https://github.com/finalburnneo/FBNeo) and the
  [libretro-thumbnails](https://github.com/libretro-thumbnails) contributors.
- Everyone who tested and reported on GBAtemp.

## License

RetroArch is licensed under the [GNU GPL v3](COPYING); each core keeps its own license.
The upstream RetroArch README is kept as [README-RetroArch.md](README-RetroArch.md).
