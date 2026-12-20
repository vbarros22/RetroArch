# Wii U core candidates

Research notes (Dec 2026). Cores we could add to the Aroma package, and
ideas from other PS1 emulators for pcsx_rearmed.

## 1. Easy: built for Wii U on the libretro buildbot, missing here

Source: https://buildbot.libretro.com/nightly/nintendo/wiiu/latest/ (130 cores).
These already have a Wii U target; add to the CI matrix and test.

Consoles and handhelds
- bluemsx (MSX, ColecoVision, SG-1000)
- sameboy, tgbdual, DoubleCherryGB, fixgb (Game Boy; tgbdual/DoubleCherry have link cable)
- geargrafx (PC Engine / CD)
- gearlynx (Atari Lynx)
- clownmdemu (Mega Drive)
- vbam (GBA)
- fixnes (NES)
- freechaf (Fairchild Channel F)
- potator (Watara Supervision)
- arduous, ardens (Arduboy)
- uzem (Uzebox)
- amiarcadia (Emerson Arcadia 2001)
- 81 (ZX81)
- mame2003, fbalpha2012_cps3 (CPS-3 may be slow)
- gam4980, tia, vaporspec (check what they are first)

Computers
- minivmac (classic Mac)
- np2kai, nekop2 (PC-98)
- geartowns (FM Towns)
- hatarib, hatari2014 (Atari ST)
- puae2021
- dosbox_svn
- vice_x64sc, vice_xscpu64, vice_xcbm2, vice_xcbm5x0

Games and engines
- ecwolf (Wolfenstein 3D)
- vitaquake2-rogue, vitaquake2-xatrix, vitaquake2-zaero
- superbroswar, jumpnbump, anarch, 2048, mojozork
- tic80, wasm4, uw8, lutro, chailove (fantasy consoles / engines)
- numero (TI-83), squirreljme (Java ME), oberon

## 2. Possible, needs porting work

- beetle-pcfx (NEC PC-FX): was listed for Wii U in the old GBAtemp thread
- px68k (Sharp X68000): light, made for PSP
- smsplus-gx (Master System / Game Gear)
- virtualjaguar (Atari Jaguar): likely slow in many games
- desmume2015 (Nintendo DS): its JIT is x86/ARM only, so interpreter on PPC; big project
- yabause (Saturn): too heavy in software, maybe a few 2D games
- bennugd (BennuGD games, e.g. Streets of Rage Remake):
  https://github.com/diekleinekuh/BennuGD_libretro. Already builds as a
  static core linked into RetroArch for Switch, so the Wii U model fits.
  To do: CMake for devkitPPC/wut; core/include/arrange.h only detects
  PowerPC by Apple macros, add __BIG_ENDIAN__ so .dcb files load right;
  avoid its own zlib/libpng/libressl clashing with RetroArch's; check
  endianness in the graphics/sound modules; SorR may be heavy (software
  rendering).

## 3. Not possible in this RetroArch

N64 (mupen64plus/parallel), Dreamcast (flycast), PSP (ppsspp), GameCube/Wii
(dolphin) need OpenGL or Vulkan; the Wii U RetroArch has neither, and their
software paths are far too slow for Espresso.

## 4. Other PS1 emulators: ideas for pcsx_rearmed

- WiiStation (Wii/vWii, PCSX-ReARMed based, xjsxjs197):
  - Interlaced rendering (draw even lines one frame, odd the next) is
    reported to help Bloody Roar 2 and Tekken 3. unai already has the code
    for this (config.prog_ilace / prog_ilace_flag) but nothing sets or flips
    it in our tree. Cheap; about halves GPU time, with combing in motion.
  - OpenGX hardware renderer (Wii GPU): the biggest speedup there, but
    priority/clipping issues and no framebuffer effects. Wii U analog would
    be a GX2 renderer: large project.
- WiiUStation (cassiojsl): CD fixes already ported (cdriso read window,
  dead seek on Pause). Uses P.E.Op.S. with the GPU thread on core 2.
- WiiSX / WiiSXRX: lightrec + unai, same base as ours; nothing new.
- DuckStation / SwanStation, Beetle PSX: no PPC recompiler, SIMD for
  x86/ARM; too heavy for Espresso.
