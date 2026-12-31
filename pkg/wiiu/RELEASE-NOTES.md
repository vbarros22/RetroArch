**Beta** build of RetroArch for the Wii U running **Aroma**. Unofficial: please report problems here, not to libretro.

### Install
1. Extract `RetroArch-WiiU-Aroma.zip` to the root of the SD card (merge folders).
2. Put your BIOS files in `retroarch/cores/system/` (PlayStation: `scph5501.bin`).
3. Launch **RetroArch** from the Wii U menu.

Full guide (Portuguese): `LEIA-ME-WiiU.md` in the zip.

### New in 0.7
- **New core: MAME 2010** (arcade). Tested with Galaga, which plays well; more reports are welcome. Midway games with DCS sound (Mortal Kombat 3) hang: see Known issues.
- **New core: Geolith** (Neo Geo AES/MVS and Neo Geo CD). Tested with Neo Geo CD games (`.chd` and `.cue`), with clean CD audio; NeoCD stays the recommended Neo Geo CD core. Needs the Neo Geo BIOS files in `retroarch/cores/system/`. Cartridge games need the `.neo` format, not the usual MAME `.zip` sets; `.neo` games have not been tested yet, so reports are welcome.
- **New core: PUAE** (Amiga). Tested with Turrican II, which plays at almost full speed; more reports are welcome. Needs the Kickstart ROMs in `retroarch/cores/system/` (`kick34005.A500`, `kick40063.A600`, `kick40068.A1200`). Tip: set **Floppy Speed** to Turbo for faster loading.
- **New core: BennuGD.** BennuGD is an engine for 2D games, not a console: the core runs games made with BennuGD 1.x (a `.dcb` file, sometimes under another name, plus the game's data folders), as long as they only use the engine modules the core includes. Tested with Streets of Rage Remake v5.2, which plays with sound and saves. Most other BennuGD games are indie and fan games; they should work too, but have not been tested on the Wii U: reports are welcome. Copy the whole game folder; for Streets of Rage Remake that includes `mod` (with `music`) and `palettes`.
- **XMB Ribbon menu background fixed.** Ribbon drew a broken picture and slowed the menu down; it now draws the Simplified Ribbon, and the menu stays smooth.
- **Arcade: vertical games show the right shape on the GamePad** (1942 and other rotated games were squashed).
- **The shaders folder now points to the SD card** (`retroarch/cores/shaders`), and the Online Updater no longer offers the Slang shader pack, which the Wii U cannot run.
- The GitHub page explains the GamePad picture and the **Optimize for Wii U GamePad** option (leave it off).

### Cores included (76)
| System | Cores | Tested on hardware |
|---|---|---|
| PlayStation | PCSX ReARMed (Lightrec) | ✅ CTR, Tekken 3, Bloody Roar 2, RE1, Castlevania SOTN, NFS3, NASCAR Rumble |
| NES / Famicom Disk System | FCEUmm, Nestopia, QuickNES | ✅ FCEUmm, Nestopia (FDS: use Nestopia) |
| SNES | Snes9x, Snes9x 2005 Plus, ChimeraSNES | ✅ Snes9x |
| Mega Drive / Master System / 32X / Mega-CD / Game Gear | Genesis Plus GX, Genesis Plus GX Wide, PicoDrive, Gearsystem | ✅ (GPGX Wide: widescreen hacks cause glitches) |
| Game Boy / Color / Advance | Gambatte, Gearboy, mGBA, VBA Next, gpSP | ✅ Gambatte, Gearboy, mGBA, VBA Next |
| PC Engine / CD / SuperGrafx | Beetle PCE Fast, Beetle SuperGrafx | ✅ PCE Fast |
| WonderSwan / Neo Geo Pocket / Virtual Boy | Beetle Cygne, Beetle NeoPop, Beetle VB | ✅ |
| Lynx | Handy, Beetle Lynx | ✅ Handy (needs `lynxboot.img`) |
| Atari 2600 / 5200 / 7800 / 8-bit | Stella 2014, a5200, ProSystem, Atari800 | ✅ Stella 2014 |
| ColecoVision / Odyssey² / Pokémon Mini | Gearcoleco, O2EM, PokeMini | ✅ |
| MSX / MSX2 | blueMSX, fMSX | ✅ blueMSX |
| Neo Geo / Neo Geo CD | FinalBurn Neo (Neo-Geo), NeoCD, Geolith, FB Alpha 2012 Neo Geo | ✅ FBNeo, NeoCD (recommended for Neo Geo CD), Geolith (Neo Geo CD; carts need `.neo`) |
| Arcade | FB Alpha 2012 (+ CPS-1, CPS-2), FinalBurn Neo (arcade, CPS-1/CPS-2), MAME 2000, MAME 2003-Plus, MAME 2003 Midway, MAME 2010 | ✅ FBA 2012, FBNeo, MAME 2003-Plus, MAME 2003 Midway, MAME 2010 (Galaga) |
| Amiga | PUAE | ✅ Turrican II (feedback welcome) |
| Computers | VICE (C64, C128, Plus/4, VIC-20, PET), Frodo, Caprice32, CrocoDS, Fuse, 81, BK, QUASI88, X Millennium, Theodore | not yet |
| Ports and games | PrBoom, NXEngine, TyrQuake, vitaQuake 2, Cannonball, REminiscence, xrick, Mr.Boom, Gong, Game & Watch, Retro8, LowRes NX, BennuGD | ✅ PrBoom, NXEngine, BennuGD (Streets of Rage Remake) |
| Other | Game Music Emu, PocketCDG, Mu (Palm OS) | not yet |

Cores marked "not yet" build and are in the package but have not been checked on a console: reports are welcome.

### Known issues
- **MAME 2010: Midway games with DCS sound hang** (Mortal Kombat 3, and likely the others on that sound board). Use MAME 2003 Midway for them: Mortal Kombat 3 plays well there, with its MAME 0.78 romset (`mk3.zip`), though its sound is quiet.
- **BennuGD:** Reset does nothing (the core does not support it): use **Close Content** and load the game again. Savestates are not supported; the game's own save works. Streets of Rage Remake's extra video modes render at 640x480 and run slowly: keep the default, and restart the game after trying one.

### Next steps
- GamePad: the menu drawn sharp on the GamePad too, without softening the TV, so the Optimize for Wii U GamePad option is no longer needed.
- Fix the freeze when the video drivers restart (seen when a BennuGD game changed resolution; worked around in that core).
- PlayStation: a core option to turn off the zero-copy video path, for games that show thin lines (Mortal Kombat Trilogy).
- PlayStation: a faster software renderer for the Wii U CPU, so heavy 480i games (Bloody Roar 2) hold full speed.
- Shaders: a precompiled shader pack, and zero-copy video with shaders on.
- Arcade: more Wii U optimisations for FinalBurn Neo and MAME 2003-Plus.
- Upstream: send the Wii U fixes to PCSX ReARMed and the Aroma port to libretro.

### Thanks
- **Quarky**, for the Wii U port of RetroArch and the Wii U memory mapping in PCSX ReARMed that this build stands on.
- **Ploggy**, for keeping the Wii U builds going after that, the testing on real hardware, and the ideas behind these builds (AX audio, xBGR1555, the list of cores).
- **WiiUStation**, for the PlayStation CD, CHD and game fixes ported in 0.6.
- **diekleinekuh**, for the BennuGD libretro core, and the authors of MAME 2010, Geolith and PUAE.
- **Maschell**, for Aroma and its memory mapping module, and **devkitPro** and the **wut** contributors, for the toolchain and the Wii U libraries.
- **notaz** and the PCSX ReARMed contributors, **pcercuei** for lightrec, and **jcorrea** for the big-endian GTE fix upstream.
- The **libretro** team and the authors of every core in the package.
- Everyone who tested and reported on GBAtemp, among them **september796**, **jul16ares**, **Rrhapsody**, **NestorM**, **azy77** and **eae_animator**.

### Report a problem
Open an issue with the game, the core and, if possible, a UDP log (`escutar-log.ps1` in the zip; see the guide).
