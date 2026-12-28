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

### New in 0.6 / Novidades da 0.6
- **Sharper picture on the GamePad.** In-game, the GamePad gets the game drawn at its own 854x480 instead of the TV picture shrunk. With the menu open it shows the TV picture, menu included.
  *Imagem mais nítida no GamePad. Durante o jogo, o GamePad recebe o jogo desenhado na resolução dele (854x480), em vez da imagem da TV encolhida. Com o menu aberto, mostra a imagem da TV, com o menu.*
- **Box art downloads work.** The thumbnail updater now uses https and reads the libretro-thumbnails repositories on GitHub, since thumbnails.libretro.com answers 404 for every image.
  *As capas voltaram a baixar. O atualizador de miniaturas usa https e busca nos repositórios libretro-thumbnails do GitHub, porque o thumbnails.libretro.com responde 404 para todas as imagens.*
- **PlayStation: no more flickering after changing an option.** Changing any option mid-game turned Need for Speed III's flip fix back on and its HUD flickered.
  *PlayStation: nada mais pisca depois de mudar uma opção. Mudar qualquer opção no meio do jogo religava o ajuste de troca de tela do Need for Speed III, e o painel piscava.*
- **PlayStation: no more thin lines on screens drawn in place.** Logos and loading screens that redraw the picture on screen (240p) are copied instead of handed over while being drawn.
  *PlayStation: sem linhas finas nas telas redesenhadas no lugar. Logos e telas de loading (240p) que redesenham a imagem na tela passam a ser copiados.*
- **PlayStation: the SPU thread is back on by default,** as in 0.5.
  *PlayStation: a thread de áudio volta ligada por padrão, como na 0.5.*
- **PlayStation: Need for Speed III no longer freezes during races.** A CD fix taken from another port ended a cancelled seek on Pause; it froze NFS III and is gone.
  *PlayStation: o Need for Speed III não trava mais nas corridas. Uma correção de CD vinda de outro port encerrava uma busca cancelada no Pause; ela travava o NFS III e foi removida.*
- **PlayStation: Hi-Res Downscaling makes 480i games faster.** Bloody Roar 2 emulates about 30% faster with it on, at the cost of a pixelated picture. It is off by default.
  *PlayStation: o Hi-Res Downscaling deixa os jogos 480i mais rápidos. O Bloody Roar 2 emula cerca de 30% mais rápido, com a imagem pixelada. Vem desligado.*
- **PlayStation, from WiiUStation:** CD images are read 96 sectors at a time, `.chd` files made from plain `.iso` images (2048-byte sectors) load, F1 Championship Season 2000 gets its game fix, and Lammy's audio plays in the right byte order.
  *PlayStation, vindo do WiiUStation: leitura do CD em blocos de 96 setores, `.chd` feitos de `.iso` abrem, correção para o F1 Championship Season 2000 e o áudio do Lammy na ordem de bytes certa.*
- **Arcade: the FinalBurn Neo core with all arcade drivers** is in the package (no consoles). System 16B, System 18 and PGM draw on two CPU cores.
  *Arcade: o FinalBurn Neo com todos os drivers de arcade entra no pacote (sem os consoles). System 16B, System 18 e PGM desenham em dois núcleos do processador.*

### New in 0.5 / Novidades da 0.5
- **PlayStation: lit 3D models have the right colours.** The green tint in Bloody Roar 2 and the red one in Tobal 2 and Resident Evil came from the PS1 geometry engine reading its light colour matrix in the wrong byte order on the Wii U.
  *PlayStation: os modelos 3D iluminados têm as cores certas. A tinta verde no Bloody Roar 2 e a vermelha no Tobal 2 e no Resident Evil vinham da leitura da matriz de cor da luz na ordem de bytes errada.*
- **Online Updater: Overlays and Databases download and extract.** Network data arrived with 32-byte pieces out of date (a Wii U cache issue); every download now arrives intact.
  *Atualizador online: Overlays e Databases baixam e extraem. Os dados da rede chegavam com pedaços de 32 bytes desatualizados; agora todo download chega íntegro.*
- **PlayStation: switching to the old unai renderer no longer crashes.** It does not work on the Wii U, so it stays off.
  *PlayStation: trocar para o renderizador antigo do unai não trava mais; ele não funciona no Wii U e fica desligado.*
- **PlayStation: no more thin lines at the edges of the picture** with bilinear filtering on.
  *PlayStation: sem as linhas finas nas bordas da imagem com o filtro bilinear ligado.*

### New in 0.4 / Novidades da 0.4
- **PlayStation is much faster.** The frame is shown straight from the PS1's video memory, with no conversion or copy, and the core draws with the unai renderer. Bloody Roar 2 runs at 60 fps; in fast-forward the core is 17–25% faster than the earlier Aroma core (Ploggy's measurements).
  *PlayStation muito mais rápido: a imagem sai direto da memória de vídeo do PS1, sem conversão nem cópia, e o núcleo desenha com o renderizador unai.*
- **Crash Team Racing no longer freezes the console.** The CD read-ahead thread froze it on loading screens; it is now off on the Wii U.
  *O CTR não trava mais o console: a leitura antecipada do CD travava nas telas de carregamento e agora fica desligada no Wii U.*
- **PlayStation audio no longer crackles**: the AX audio buffer holds 128 ms.
  *O áudio do PlayStation não estala mais.*
- The "content loaded" notification shows the **right core name**.
  *A notificação ao abrir um jogo mostra o nome certo do núcleo.*
- PlayStation games in `.chd` are read from the SD card.
  *Jogos de PS1 em `.chd` são lidos direto do cartão.*
- **71 cores**, up from 24: Ploggy's list, with more consoles, computers (C64, Amstrad CPC, ZX Spectrum, MSX, PC-88, X1, Thomson…) and ports (Quake, Quake II, Cannonball, Flashback…).
  *71 núcleos, contra 24: mais consoles, computadores e ports.*
- Exiting through HOME saves the configuration, and a core that is missing from the card is no longer launched.
  *Sair pelo HOME salva a configuração, e um núcleo que falta no cartão não é mais aberto.*

### PlayStation tips / Dicas para PlayStation
- Use `.chd` images.
- Keep the **Dynamic Recompiler** on.
- **Fast Lighting** is on by default and keeps heavy games at 60 fps. Keep **Lighting Effects** on: turning it off saves little and breaks the picture in some games (Crash).
  *O Fast Lighting vem ligado e mantém os jogos pesados a 60 fps. Deixe o Lighting Effects ligado: desligá-lo ganha pouco e estraga a imagem em alguns jogos (Crash).*
- Leave **Skip every 2nd line** and **Frameskip** off: on the Wii U they show striped lines or cap the game at 30 fps.
  *Deixe "Skip every 2nd line" e o Frameskip desligados: mostram listras ou prendem o jogo a 30 fps.*
- **Threaded Rendering** and **CD read-ahead** are always off on the Wii U: both hang the console.

### Cores included / Núcleos incluídos (72)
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
| Neo Geo / Neo Geo CD | FinalBurn Neo (Neo-Geo), NeoCD, FB Alpha 2012 Neo Geo | ✅ FBNeo, NeoCD (recommended for Neo Geo CD) |
| Arcade | FB Alpha 2012 (+ CPS-1, CPS-2), FinalBurn Neo (arcade, CPS-1/CPS-2), MAME 2000, MAME 2003-Plus, MAME 2003 Midway | ✅ FBA 2012, MAME 2003-Plus, MAME 2003 Midway |
| Computers | VICE (C64, C128, Plus/4, VIC-20, PET), Frodo, Caprice32, CrocoDS, Fuse, 81, BK, QUASI88, X Millennium, Theodore | not yet |
| Ports and games | PrBoom, NXEngine, TyrQuake, vitaQuake 2, Cannonball, REminiscence, xrick, Mr.Boom, Gong, Game & Watch, Retro8, LowRes NX | ✅ PrBoom, NXEngine |
| Other | Game Music Emu, PocketCDG, Mu (Palm OS) | not yet |

Cores marked "not yet" build and are in the package but have not been checked on a console: reports are welcome.
*Os núcleos "not yet" estão no pacote, mas ainda não foram testados no console.*

### Known issues / Problemas conhecidos
- **Thumbnails do not download**: libretro's thumbnail server has been serving an empty index since 20 Nov 2026, for every platform. They will come back when the server does.
  *As capas não baixam: o servidor da libretro está vazio desde 20/11/2026, para todas as plataformas.*
- PlayStation: shaders turn off the zero-copy path and cost speed.
- Modified launchers that check for game updates in the background (some launchiine builds) can freeze the console when RetroArch switches games or cores. Opening RetroArch from the official Wii U Menu works.
  *Launchers modificados que verificam atualizações de jogos em segundo plano (algumas versões do launchiine) podem travar o console na troca de jogo ou núcleo. Abrir o RetroArch pelo menu oficial do Wii U funciona.*
- PlayStation: the Need for Speed III loading screens do not show completely on the Wii U (cosmetic; the game runs fine). Some 480i logo screens can show thin lines.
  *PlayStation: as telas de loading do Need for Speed III não aparecem inteiras no Wii U (só visual; o jogo roda bem). Algumas telas de logo em 480i podem mostrar linhas finas.*
- Sound can stutter when a PlayStation game drops below 60 fps. Bloody Roar 2 sits at 57–60 fps in fights (480i), the limit of drawing on the emulation core.
- Sound can hiccup for a moment when a core starts (seen in mGBA and Tactics Ogre).
- Savestate thumbnails can show odd colours (this also happens on PC).
- Bloody Roar 2 can still show a thin black line for a moment on some logos (Hudson).
- Hacks and translations are not added by the automatic scan (they are not in the database): use **Manual Scan**.
  *Hacks e traduções não entram pela busca automática: use a Busca manual.*
- **Arcade: FinalBurn Neo and MAME 2003-Plus are slow** in heavier games; Slipstream and Demon Front do not run. The arcade cores are straight ports, with no Wii U optimisations yet.
  *Arcade: FinalBurn Neo e MAME 2003-Plus ficam lentos nos jogos mais pesados; Slipstream e Demon Front não rodam.*
- PicoDrive takes longer than Genesis Plus GX to open Mega-CD games in CHD.
- Do **not** use the online Core Updater: official cores are not built for this version.
- External drives: FAT32 only.

### Next steps / Próximos passos
- PlayStation: a faster software renderer for the Wii U CPU, so heavy 480i games (Bloody Roar 2) hold 60 fps.
- Shaders: a precompiled shader pack, and zero-copy video with shaders on.
- Arcade: more Wii U optimisations for FinalBurn Neo and MAME 2003-Plus.
- Amiga: the PUAE core.
- Audio: the hiccup when a core starts.
- Upstream: send the Wii U fixes to PCSX ReARMed and the Aroma port to libretro.

*PS1 mais rápido nos jogos 480i, pacote de shaders, FinalBurn Neo completo e otimizações de arcade, Amiga (PUAE), o soluço de áudio ao abrir um núcleo e o envio das correções ao PCSX ReARMed e ao libretro.*

### Thanks / Agradecimentos
- **Quarky**, for the Wii U port of RetroArch and the Wii U memory mapping in PCSX ReARMed that this build stands on.
- **Ploggy**, for keeping the Wii U builds going after that, the testing on real hardware, and the ideas behind this release (AX audio, xBGR1555, the list of cores).
- **WiiUStation**, for the PlayStation CD, CHD and game fixes ported in 0.6.
- **Maschell**, for Aroma and its memory mapping module, and **devkitPro** and the **wut** contributors, for the toolchain and the Wii U libraries.
- **notaz** and the PCSX ReARMed contributors, **pcercuei** for lightrec, and **jcorrea** for the big-endian GTE fix upstream.
- The **libretro** team and the authors of every core in the package.
- Everyone who tested and reported on GBAtemp, among them **september796**, **jul16ares**, **Rrhapsody** and **NestorM**.

*Obrigado a todos: Quarky pelo port do RetroArch para o Wii U, Ploggy pelos builds seguintes, testes e ideias, Maschell pelo Aroma, devkitPro e wut pelas ferramentas, notaz, pcercuei e jcorrea pelo PCSX ReARMed e o lightrec, a equipe libretro e os autores dos núcleos, e quem testou e relatou no GBAtemp.*

### Report a problem / Relatar problema
Open an issue with the game, the core and, if possible, a UDP log (`escutar-log.ps1` in the zip; see the guide).
