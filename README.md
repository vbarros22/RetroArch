# RetroArch for Wii U (Aroma)

An unofficial build of [RetroArch](https://github.com/libretro/RetroArch) for the Wii U running
[Aroma](https://aroma.foryour.cafe), with 76 cores and a PlayStation core tuned for the console.

**[Download the latest release](https://github.com/vbarros22/RetroArch/releases)** ·
[Release notes](pkg/wiiu/RELEASE-NOTES.md) · [Setup guide (Portuguese)](pkg/wiiu/README.md)

> **Made with AI.** The code changes in this fork were written by
> [Claude](https://www.anthropic.com/claude), Anthropic's AI model, working with
> [vbarros22](https://github.com/vbarros22), who tests every build on a real Wii U and decides
> what ships. Reports and fixes are welcome.

> This is not a libretro release. Report problems here, not to libretro.

## Install

1. Download `RetroArch-WiiU-Aroma.zip` from the [releases](https://github.com/vbarros22/RetroArch/releases).
2. Extract it to the root of the SD card, merging folders.
3. Put your BIOS files in `retroarch/cores/system/` (PlayStation: `scph5501.bin`).
4. Open **RetroArch** from the Wii U Menu.

If the console freezes on a black screen when RetroArch switches games or cores, try disabling
extra Aroma plugins. It was seen with a set of third-party plugins installed (among them
re_nsyshid and launchiine_helper) and went away without them, whichever launcher was used.

## GamePad picture

In-game, the TV is drawn at its own resolution and the GamePad gets its own picture at 854x480,
so both screens are sharp. With the menu open, the GamePad shows the TV picture.

Leave **Settings > Video > Output > Optimize for Wii U GamePad** off. That older option draws a single
1708x960 picture for both screens: the GamePad looks good, but the TV picture is scaled up and
softer, and the GamePad's own picture is turned off. It only helps if you play on the GamePad
alone and want the menu sharper there.

## PlayStation tips

- Use `.chd` images.
- Keep the **Dynamic Recompiler** on.
- **Fast Lighting** is on by default and keeps heavy games at full speed. Keep **Lighting Effects** on: turning it off saves little and breaks the picture in some games (Crash).
- Leave **Skip every 2nd line** and **Frameskip** off: on the Wii U they show striped lines or halve the game's speed.
- **Hi-Res Downscaling** makes high-resolution games (480i) faster, at the cost of a less sharp picture. Turn it on if one of them runs slow.
- **Threaded Rendering** and **CD read-ahead** are always off on the Wii U: both hang the console.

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
- The [libretro-thumbnails](https://github.com/libretro-thumbnails) contributors, for the box art.
- Everyone who tested and reported on GBAtemp.

## License

RetroArch is licensed under the [GNU GPL v3](COPYING); each core keeps its own license.
The upstream RetroArch README is kept as [README-RetroArch.md](README-RetroArch.md).
