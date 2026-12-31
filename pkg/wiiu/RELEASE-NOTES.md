**Beta** build of RetroArch for the Wii U running **Aroma**. Unofficial: please report problems here, not to libretro.
*Versão beta do RetroArch para Wii U com Aroma. Não oficial: relate os problemas aqui, não ao libretro.*

### Install / Instalação
1. Extract `RetroArch-WiiU-Aroma.zip` to the root of the SD card (merge folders).
   *Extraia na raiz do cartão SD, mesclando as pastas.*
2. Put your BIOS files in `retroarch/cores/system/` (PlayStation: `scph5501.bin`).
   *Coloque as BIOS em `retroarch/cores/system/`.*
3. Launch **RetroArch** from the Wii U menu.
   *Abra o RetroArch pelo menu do Wii U.*

Full guide (Portuguese): `LEIA-ME-WiiU.md` in the zip.

### New in 0.7 / Novidades da 0.7
- **New core: MAME 2010** (arcade). Galaga and the like run well. Midway games with DCS sound (Mortal Kombat 3) hang: see Known issues.
  *Novo núcleo: MAME 2010 (arcade). Galaga e afins rodam bem. Jogos da Midway com som DCS (Mortal Kombat 3) travam: veja Problemas conhecidos.*
- **New core: Geolith** (Neo Geo AES/MVS and Neo Geo CD). Tested with Neo Geo CD games (`.chd` and `.cue`), with clean CD audio; NeoCD stays the recommended Neo Geo CD core. Needs the Neo Geo BIOS files in `retroarch/cores/system/`. Cartridge games need the `.neo` format, not the usual MAME `.zip` sets.
  *Novo núcleo: Geolith (Neo Geo AES/MVS e Neo Geo CD). Testado com jogos de Neo Geo CD (`.chd` e `.cue`), com áudio de CD limpo; o NeoCD continua sendo o recomendado para Neo Geo CD. Precisa das BIOS do Neo Geo em `retroarch/cores/system/`. Jogos de cartucho precisam do formato `.neo`, não dos `.zip` do MAME.*
- **New core: PUAE** (Amiga). Tested with Turrican II, which plays a little under full speed; more reports are welcome. Needs the Kickstart ROMs in `retroarch/cores/system/` (`kick34005.A500`, `kick40063.A600`, `kick40068.A1200`). Tip: set **Floppy Speed** to Turbo for faster loading.
  *Novo núcleo: PUAE (Amiga). Testado com Turrican II, que roda um pouco abaixo da velocidade cheia; mais relatos são bem-vindos. Precisa das Kickstart em `retroarch/cores/system/`. Dica: Floppy Speed em Turbo carrega mais rápido.*
- **New core: BennuGD** (games made with the BennuGD engine). Tested with Streets of Rage Remake v5.2, which plays at full speed with sound and saves (heavy moments, like a boss's slow-motion fall, can slow down briefly); other BennuGD games may work, feedback welcome. Copy the whole game folder, including `mod` (with `music`) and `palettes`.
  *Novo núcleo: BennuGD (jogos feitos com o motor BennuGD). Testado com o Streets of Rage Remake v5.2, que roda na velocidade cheia com som e save (momentos pesados, como a queda em câmera lenta de um chefe, podem ficar lentos por um instante); outros jogos BennuGD podem funcionar. Copie a pasta inteira do jogo, com `mod` (e `music`) e `palettes`.*
- **XMB Ribbon menu background fixed.** Ribbon drew a broken picture and slowed the menu down; it now draws the Simplified Ribbon, and the menu stays smooth.
  *Fundo Ribbon do XMB corrigido. O Ribbon desenhava uma imagem quebrada e deixava o menu lento; agora desenha o Ribbon simplificado, e o menu fica fluido.*
- **Arcade: vertical games show the right shape on the GamePad** (1942 and other rotated games were squashed).
  *Arcade: jogos verticais aparecem na proporção certa no GamePad (1942 e outros jogos girados ficavam achatados).*
- **The shaders folder now points to the SD card** (`retroarch/cores/shaders`), and the Online Updater no longer offers the Slang shader pack, which the Wii U cannot run.
  *A pasta de shaders agora aponta para o cartão SD, e o Atualizador Online não oferece mais o pacote de shaders Slang, que o Wii U não roda.*
- The GitHub page explains the GamePad picture and the **Optimize for Wii U GamePad** option (leave it off).
  *A página do GitHub explica a imagem do GamePad e a opção Optimize for Wii U GamePad (deixe desligada).*

### PlayStation tips / Dicas para PlayStation
- Use `.chd` images.
- Keep the **Dynamic Recompiler** on.
- **Fast Lighting** is on by default and keeps heavy games at full speed. Keep **Lighting Effects** on: turning it off saves little and breaks the picture in some games (Crash).
  *O Fast Lighting vem ligado e mantém os jogos pesados na velocidade cheia. Deixe o Lighting Effects ligado: desligá-lo ganha pouco e estraga a imagem em alguns jogos (Crash).*
- Leave **Skip every 2nd line** and **Frameskip** off: on the Wii U they show striped lines or halve the game's speed.
  *Deixe "Skip every 2nd line" e o Frameskip desligados: mostram listras ou deixam o jogo pela metade da velocidade.*
- **Hi-Res Downscaling** makes high-resolution games (480i) faster, at the cost of a less sharp picture. Turn it on if one of them runs slow.
  *O Hi-Res Downscaling deixa os jogos em alta resolução (480i) mais rápidos, com a imagem menos nítida. Ligue se algum deles ficar lento.*
- **Threaded Rendering** and **CD read-ahead** are always off on the Wii U: both hang the console.

### Cores included / Núcleos incluídos (76)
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
*Os núcleos "not yet" estão no pacote, mas ainda não foram testados no console.*

### Known issues / Problemas conhecidos
- PlayStation: shaders turn off the zero-copy path and cost speed.
- A modified launchiine build can freeze the console when RetroArch switches games or cores, opens the HOME Menu, or quits (including a game's own Exit option). The issue is in that launchiine build, not in RetroArch, and is under investigation. Opening RetroArch from the official Wii U Menu works.
  *Uma versão modificada do launchiine pode travar o console na troca de jogo ou núcleo, ao abrir o menu HOME ou ao sair do RetroArch (inclusive pela opção Sair de um jogo). O problema está nessa versão do launchiine, não no RetroArch, e está sendo investigado. Abrir o RetroArch pelo menu oficial do Wii U funciona.*
- Sound can stutter when a PlayStation game slows down. Bloody Roar 2 slows slightly in fights (480i), the limit of drawing on the emulation core.
- Sound can hiccup for a moment when a core starts (seen in mGBA and Tactics Ogre).
- Savestate thumbnails can show odd colours (this also happens on PC).
- Bloody Roar 2 can still show a thin black line for a moment on some logos (Hudson).
- Hacks and translations are not added by the automatic scan (they are not in the database): use **Manual Scan**.
  *Hacks e traduções não entram pela busca automática: use a Busca manual.*
- **Arcade: FinalBurn Neo and MAME 2003-Plus are slow** in heavier games (Slipstream). The arcade cores are straight ports, with no Wii U optimisations yet.
  *Arcade: FinalBurn Neo e MAME 2003-Plus ficam lentos nos jogos mais pesados (Slipstream).*
- **MAME 2010: Midway games with DCS sound hang** (Mortal Kombat 3, and likely the others on that sound board). Use MAME 2003 Midway for them: Mortal Kombat 3 plays well there, with its MAME 0.78 romset (`mk3.zip`), though its sound is quiet.
  *MAME 2010: jogos da Midway com som DCS travam (Mortal Kombat 3). Use o MAME 2003 Midway para eles: o Mortal Kombat 3 roda bem nele, com o romset do MAME 0.78 (`mk3.zip`), mas com o som baixo.*
- **BennuGD:** Reset does nothing (the core does not support it): use **Close Content** and load the game again. Savestates are not supported; the game's own save works. Streets of Rage Remake's extra video modes render at 640x480 and run slowly: keep the default, and restart the game after trying one.
  *BennuGD: o Reset não faz nada (o núcleo não suporta): use Fechar Conteúdo e abra de novo. Sem savestates; o save do próprio jogo funciona. Os modos de vídeo extras do Streets of Rage Remake desenham em 640x480 e ficam lentos: deixe o padrão e reinicie o jogo depois de testar um.*
- PicoDrive takes longer than Genesis Plus GX to open Mega-CD games in CHD.
- Do **not** use the online Core Updater: official cores are not built for this version.
- External drives: FAT32 only.

### Next steps / Próximos passos
- GamePad: the menu drawn sharp on the GamePad too, without softening the TV, so the Optimize for Wii U GamePad option is no longer needed.
- Fix the freeze when the video drivers restart (seen when a BennuGD game changed resolution; worked around in that core).
- PlayStation: a core option to turn off the zero-copy video path, for games that show thin lines (Mortal Kombat Trilogy).
- PlayStation: a faster software renderer for the Wii U CPU, so heavy 480i games (Bloody Roar 2) hold full speed.
- Shaders: a precompiled shader pack, and zero-copy video with shaders on.
- Arcade: more Wii U optimisations for FinalBurn Neo and MAME 2003-Plus.
- Upstream: send the Wii U fixes to PCSX ReARMed and the Aroma port to libretro.

*Menu nítido também no GamePad, sem perder nitidez na TV; correção do travamento quando os drivers de vídeo reiniciam; opção no PS1 para desligar o envio direto do vídeo (linhas finas no MK Trilogy); PS1 mais rápido nos jogos 480i; pacote de shaders; otimizações de arcade; e o envio das correções ao PCSX ReARMed e ao libretro.*

### Thanks / Agradecimentos
- **Quarky**, for the Wii U port of RetroArch and the Wii U memory mapping in PCSX ReARMed that this build stands on.
- **Ploggy**, for keeping the Wii U builds going after that, the testing on real hardware, and the ideas behind these builds (AX audio, xBGR1555, the list of cores).
- **WiiUStation**, for the PlayStation CD, CHD and game fixes ported in 0.6.
- **diekleinekuh**, for the BennuGD libretro core, and the authors of MAME 2010, Geolith and PUAE.
- **Maschell**, for Aroma and its memory mapping module, and **devkitPro** and the **wut** contributors, for the toolchain and the Wii U libraries.
- **notaz** and the PCSX ReARMed contributors, **pcercuei** for lightrec, and **jcorrea** for the big-endian GTE fix upstream.
- The **libretro** team and the authors of every core in the package.
- Everyone who tested and reported on GBAtemp, among them **september796**, **jul16ares**, **Rrhapsody**, **NestorM**, **azy77** and **eae_animator**.

*Obrigado a todos: Quarky pelo port do RetroArch para o Wii U, Ploggy pelos builds seguintes, testes e ideias, Maschell pelo Aroma, devkitPro e wut pelas ferramentas, notaz, pcercuei e jcorrea pelo PCSX ReARMed e o lightrec, a equipe libretro e os autores dos núcleos, e quem testou e relatou no GBAtemp.*

### Report a problem / Relatar problema
Open an issue with the game, the core and, if possible, a UDP log (`escutar-log.ps1` in the zip; see the guide).
