# RetroArch para Wii U (Aroma)

Este branch traz o suporte ao **Aroma** (o ambiente de homebrew atual do Wii U)
para o RetroArch atual. Ele parte do trabalho do PR
[libretro/RetroArch#14925](https://github.com/libretro/RetroArch/pull/14925)
(port para o toolchain **wut**, carregamento de núcleos, menu HOME, libmocha),
atualizado para o código de novembro de 2026 e testado em hardware.

> Status: testado num Wii U com Aroma. NES (FCEUmm) e SNES (Snes9x)
> funcionando com som, troca automática de núcleo, menu HOME e "Sair"
> pelo menu HOME.

---

## 1. Estrutura do cartão SD

No RetroArch, o cartão SD aparece como `sd:/`. A estrutura completa:

```
SD:\
├── wiiu\
│   └── apps\
│       └── retroarch.wuhb              ← o lançador (Salamander + assets do menu)
│
├── retroarch\
│   ├── retroarch.cfg                   ← configuração (criada no 1º uso)
│   ├── retroarch-salamander.cfg        ← último núcleo usado (o lançador lê)
│   ├── cores\
│   │   ├── *_libretro.rpx              ← NÚCLEOS (um .rpx por núcleo)
│   │   ├── info\
│   │   │   └── *_libretro.info         ← INFO DOS NÚCLEOS (obrigatório, ver §2)
│   │   ├── system\                     ← BIOS (ex.: disksys.rom, scph5501.bin)
│   │   ├── savefiles\                  ← saves da memória do cartucho (.srm)
│   │   ├── savestates\                 ← save states
│   │   ├── playlists\                  ← listas de jogos por console
│   │   ├── logs\                       ← logs (se "log em arquivo" estiver ligado)
│   │   └── temp\                       ← cache temporário
│   ├── database\
│   │   └── rdb\
│   │       └── *.rdb                   ← BANCO DE DADOS (para escanear jogos, ver §3)
│   ├── thumbnails\                     ← capas/imagens dos jogos
│   ├── config\                         ← opções por núcleo/jogo
│   │   └── remaps\                     ← remapeamento de controles
│   ├── autoconfig\                     ← perfis de controle
│   ├── overlays\
│   ├── filters\
│   ├── screenshots\
│   └── downloads\
│
└── roms\                               ← sugestão: uma pasta por console,
    ├── Nintendo - Nintendo Entertainment System\     com o nome oficial
    ├── Nintendo - Super Nintendo Entertainment System\
    └── Sony - PlayStation\
```

As pastas dentro de `retroarch\` que não existirem são criadas pelo RetroArch
no primeiro uso. As que **você** precisa colocar estão nas seções abaixo.

### Pasta das ROMs

O RetroArch abre jogos de **qualquer pasta**. O nome da pasta não afeta o
reconhecimento. Usar os nomes oficiais da libretro (como acima) é só uma
convenção que combina com os bancos de dados, as listas e as capas.

Formatos: o RetroArch abre `.zip` sozinho e passa o jogo de dentro para o
núcleo. Para PlayStation, `.chd` é o formato recomendado.

---

## 2. Arquivos de informação dos núcleos (`.info`) — obrigatório

Sem eles, o RetroArch **não sabe que extensões cada núcleo abre**: a ROM não
é associada a nenhum núcleo, e o navegador de arquivos pode esconder os jogos.

- **Origem:** <https://github.com/libretro/libretro-core-info>
- **Destino:** `SD:\retroarch\cores\info\`
- Copie um `.info` para cada núcleo `.rpx` instalado (mesmo nome:
  `snes9x_libretro.rpx` ↔ `snes9x_libretro.info`).

O script de empacotamento já faz isso se você passar `INFO_DIR` (ver §5).

> Depois de adicionar ou trocar `.info`, se algo não aparecer, apague
> `SD:\retroarch\cores\info\core_info.cache`. O RetroArch recria o cache.

---

## 3. Banco de dados (`.rdb`) — para escanear e listar os jogos

Usado por **Importar Conteúdo → Escanear Pasta**: o RetroArch compara cada
ROM com o banco e monta uma lista por console, com o nome certo do jogo e as
capas.

- **Origem:** <https://github.com/libretro/libretro-database/tree/master/rdb>
- **Destino:** `SD:\retroarch\database\rdb\`
- Baixe só os consoles que você usa. No PowerShell:

```powershell
$base = "https://raw.githubusercontent.com/libretro/libretro-database/master/rdb"
foreach ($n in "Nintendo - Nintendo Entertainment System",
               "Nintendo - Super Nintendo Entertainment System",
               "Sony - PlayStation") {
  Invoke-WebRequest "$base/$([uri]::EscapeDataString($n)).rdb" -OutFile "$n.rdb"
}
```

Hacks e traduções (ROMs modificadas) não estão no banco: não entram nas
listas, mas abrem normalmente por **Carregar Conteúdo**.

---

## 4. BIOS

Vão em `SD:\retroarch\cores\system\`. Exemplos:

| Console | Arquivo | Necessário? |
|---|---|---|
| Famicom Disk System (FCEUmm) | `disksys.rom` | só para jogos de disquete |
| PlayStation (PCSX ReARMed) | `scph5501.bin` (EUA) | recomendado |

---

## 5. Como compilar (Windows)

### Requisitos

- [devkitPro](https://devkitpro.org/wiki/Getting_Started) com **devkitPPC**,
  **wut** e **wut-tools** (testado com devkitPPC r50 / GCC 16.1, wut 1.9.1).
- git.

As compilações rodam no shell MSYS2 do devkitPro. No PowerShell, use
`C:\devkitPro\msys2\usr\bin\bash.exe -lc "<comando>"`.

### Correções nos núcleos

- **PCSX ReARMed** (repositório separado, mudanças locais ainda não enviadas
  ao projeto oficial):
  - `libpcsxcore/lightrec/mem_wiiu.c`: o recompilador (Lightrec) grava o
    código gerado na área oficial de *codegen* do Cafe OS (`0x01800000`,
    32 MiB, núcleo 1), alternando escrita/execução com
    `OSSwitchSecCodeGenMode` (`lightrec_wiiu_code_write` em
    `deps/lightrec/lightrec.c`). O endereço antigo (`0x00802000`) colidia com
    o Aroma: dava `ISI: Bad execute` e travava na troca de jogo. Casts
    explícitos para o GCC ≥ 14.
  - `libpcsxcore/gte.c`: `gteMVMVA` lia as matrizes na ordem errada em
    big-endian (polígonos faltando e linhas gigantes na tela).
  - `plugins/gpulib/gpu_async.c` (Threaded Rendering): barreira `sync` no
    PowerPC e registros `ex_regs` convertidos para little-endian.
  - `Makefile.libretro`: threads do Cafe OS (`rthreads`) para o desenho em
    segundo plano (núcleo 2) e para o som (*Threaded SPU*, núcleo 0;
    `plugins/dfsound/spu.c` usa `OSSemaphore` no lugar dos semáforos POSIX).

### Passos

```sh
# 1. Núcleos: compile cada um com platform=wiiu (gera <nome>_libretro_wiiu.a)
cd libretro-fceumm && make -f Makefile.libretro platform=wiiu -j$(nproc)
cd snes9x/libretro && make platform=wiiu -j$(nproc)
cd pcsx_rearmed && make -f Makefile.libretro platform=wiiu -j$(nproc)

# 2. Copie os .a para RetroArch/dist-scripts/ e baixe os assets do menu:
#    https://buildbot.libretro.com/assets/frontend/assets.zip  -> dist-scripts/assets.zip

# 3. Empacote (Salamander + .wuhb + um .rpx por núcleo + .info)
cd RetroArch/dist-scripts
INFO_DIR=/caminho/para/libretro-core-info sh ./wiiu-cores.sh
```

Resultado em `RetroArch/pkg/wiiu/`, já na estrutura do cartão SD:
`wiiu/apps/retroarch.wuhb` e `retroarch/cores/*.rpx` + `retroarch/cores/info/*.info`.

Para testar só a compilação do RetroArch, sem núcleo:

```sh
powerpc-eabi-ar rc libretro_wiiu.a        # arquivo de núcleo vazio
make -f Makefile.wiiu SALAMANDER_BUILD=1
make -f Makefile.wiiu HAVE_STATIC_DUMMY=1
```

---

### Compilação automática (GitHub Actions)

O workflow `.github/workflows/WiiU-Aroma.yml` faz tudo isso na nuvem, sem
precisar de um PC com o devkitPro. Ele roda a cada push no branch
`aroma-atual`, ou manualmente em **Actions → Wii U (Aroma) → Run workflow**.

- Usa a imagem Docker `devkitpro/devkitppc` (devkitPPC + wut).
- Baixa o PCSX do fork (branch `wiiu-aroma`), o FCEUmm e o Snes9x
  oficiais, os `.info`, os `assets.zip` do menu e os `.rdb`.
- O resultado fica em **Artifacts**: `RetroArch-WiiU-Aroma.zip`, já na
  estrutura do cartão SD (sem BIOS nem ROMs), mais os `.elf` de cada núcleo.
- Uma tag `wiiu-aroma-*` (por exemplo `wiiu-aroma-0.1`) publica o `.zip`
  como *release* de teste (pré-lançamento).

---

## 6. Log e depuração

O RetroArch manda o log **pela rede (UDP, porta 4405)**, através do módulo de
log do Aroma. O log chega mesmo se o console travar, o que não acontece com o
log em arquivo.

1. Wii U e PC na mesma rede.
2. No PC, rode `pkg/wiiu/escutar-log.ps1`. Ele salva tudo em `udp-log.txt` e
   mostra na tela. Permita o acesso no Firewall do Windows.
3. Para mais detalhe, no `retroarch.cfg`: `frontend_log_level = "0"` (debug).
4. Deixe `log_to_file = "false"`. Com o log em arquivo ligado, nada sai pela
   rede.

> O log em arquivo (`cores\logs\retroarch.log`) fica com **0 bytes** se o
> console travar: no cartão FAT, o tamanho do arquivo só é gravado quando o
> arquivo é fechado.

---

## 6b. Compatibilidade testada

| Sistema | Núcleo | Jogo | Resultado |
|---|---|---|---|
| PlayStation | PCSX ReARMed | Crash Team Racing | Perfeito (travava o console nas telas de carregamento com a leitura antecipada do CD, agora desligada no Wii U) |
| PlayStation | PCSX ReARMed | Tekken 3, Castlevania: Symphony of the Night, NASCAR Rumble | Perfeito |
| PlayStation | PCSX ReARMed | Bloody Roar 2 | 60 fps com o Fast Lighting ligado (padrão) e o frameskip desligado |
| PlayStation | PCSX ReARMed | Resident Evil (Director's Cut) | Perfeito, abertura em vídeo incluída |
| PlayStation | PCSX ReARMed | Need for Speed III | Funciona; a tela de carregamento pode piscar |
| WonderSwan | Beetle Cygne | Mega Man & Bass, Digimon Tamers | Perfeito (a faixa de seleção do menu saía do lugar depois de jogos com tela girada; corrigido no `gx2_gfx.c`) |
| Neo Geo Pocket | Beetle NeoPop | Fatal Fury First Contact, Metal Slug 1st Mission | Perfeito |
| GBA | VBA Next | Pokémon Emerald | Perfeito |
| GBA / Game Boy / Color | mGBA | Pokémon Emerald, Pokémon Crystal | Perfeito |
| Game Boy Color | Gambatte, Gearboy | Pokémon Crystal | Perfeito |
| Mega Drive | Genesis Plus GX, PicoDrive | Super Monaco GP, Streets of Rage 2 | Perfeito |
| Mega Drive / Mega-CD | Genesis Plus GX Wide | Sonic 2, Garou Densetsu Special | Os ajustes de tela larga vêm ligados e causam falhas gráficas (Sonic 2, menus do Garou); no Game Gear não amplia |
| ColecoVision | Gearcoleco | Donkey Kong | Perfeito (BIOS `colecovision.rom`) |
| Vectrex | vecx | Pole Position, Mine Storm | Fora do pacote: Pole Position a 37 fps e o Mine Storm não começa |
| Odyssey² | O2EM | Alien Invaders | Perfeito |
| Pokémon Mini | PokeMini | Pokémon Shock Tetris | Perfeito |
| Arcade | MAME 2003 Midway | Mortal Kombat | Perfeito |
| Master System | Genesis Plus GX, PicoDrive | Alex Kidd in Miracle World | Perfeito |
| 32X | PicoDrive | Knuckles' Chaotix | Perfeito |
| Mega-CD | Genesis Plus GX, PicoDrive | Garou Densetsu Special (CHD) | Perfeito. O Genesis Plus GX abre na hora; o PicoDrive demora mais para ler o CHD. Sair pelo HOME travava no Genesis Plus GX, que deixava a imagem do CD aberta; corrigido em `core-patches/genesis_plus_gx.patch` |
| Famicom Disk System | Nestopia | Dracula II | Perfeito (no FCEUmm, `ERR 07` ao virar o disco: use Controle de disco → Ejetar, troque o lado, Inserir) |
| MSX / MSX2 | blueMSX | Vampire Killer, Metal Gear 1 e 2 | Perfeito (precisa de `Machines` e `Databases` em `system/`, que já vão no pacote) |
| Arcade | FB Alpha 2012 | Marvel Super Heroes | Perfeito |
| Arcade | MAME 2003-Plus | Mortal Kombat | Perfeito |
| Arcade | MAME 2003-Plus | Killer Instinct | Pede arquivos que faltam: precisa do CHD do disco rígido e do romset 0.78 |
| Arcade | FBNeo (completo) | — | Trava ao carregar (124 MB, grande demais para o Wii U); substituído pelas versões abaixo |
| Neo Geo | FBNeo (Neo-Geo) | Metal Slug 2 | Perfeito |
| CPS-1 / CPS-2 | FBNeo (CPS-1 / CPS-2) | — | Abre (o teste usou o romset errado) |
| Neo Geo CD | FBNeo (Neo-Geo) | Metal Slug | Funciona com `.cue` (a música de CD saía estourada; corrigido em `core-patches/fbneo_neogeo.patch`). Não abre `.chd`. Sangue branco e a metralhadora pesada não varre ao trocar de direção |
| Neo Geo CD | NeoCD | Metal Slug (CHD e CUE) | Perfeito, sangue vermelho. **Recomendado para Neo Geo CD.** Fixado na versão de abril de 2026: a reescrita de agosto quebrou texto e cores em big-endian. BIOS em `system/neocd/` |
| PC Engine | Beetle PCE Fast | Out Run, Rondo of Blood | Perfeito (os sprites saíam espelhados; corrigido em `core-patches/mednafen_pce_fast.patch`) |
| SNES | Snes9x | Top Gear 2, The Lion King | Perfeito |
| SNES | Snes9x 2010 | The Lion King | Sem música de fundo; fora do pacote (o Snes9x roda Star Fox e Yoshi's Island a 60 fps) |
| Game Boy | Gearboy | Pokémon Yellow | Perfeito |
| Virtual Boy | Beetle VB | — | Perfeito (teste do Ploggy) |
| Atari 2600 | Stella 2014 | Pitfall! | Perfeito (teste do Ploggy) |
| Atari Lynx | Handy | — | Perfeito (teste do Ploggy; precisa do `lynxboot.img` em `system/`) |
| DOOM | PrBoom | Doom shareware, Freedoom | Perfeito. Abra o `.wad` do jogo; o `prboom.wad` é arquivo de suporte e fica em `system/` |
| Cave Story | NXEngine | Cave Story | Perfeito (abra o `Doukutsu.exe`) |

---

## 7. Limitações conhecidas

- **Threads desligadas** (`HAVE_THREADS ?= 0` no `Makefile.wiiu`), como no PR
  original. Com threads ligadas, o áudio ficava mudo e o console reiniciava na
  troca de núcleo e no HOME, porque havia threads ainda vivas na saída do
  processo. Sem threads não há **sincronização na nuvem** nem o pipeline de
  áudio em thread.
- **Não use "Atualizar Núcleos"** no menu online. Ele baixa os núcleos do
  build oficial, que são para o Tiramisu, não para esta build.
- **PlayStation: "Threaded Rendering" e "CD read-ahead" ficam sempre
  desligados no Wii U**, qualquer que seja a opção. O desenho em outra thread
  travou o console no núcleo 2 e no núcleo 0 (CTR), e a leitura antecipada do CD (uma thread que lê o CHD à
  frente do jogo) travava o console inteiro no CTR, nas telas de
  carregamento. Com as leituras na thread da emulação, o CTR rodou 20 minutos
  sem travar.
- **PlayStation: dicas de desempenho.** Deixe o recompilador ligado
  (`pcsx_rearmed_drc = "enabled"`, padrão) e o frameskip desligado (o modo
  automático derrubava o Bloody Roar 2 para 7–16 quadros por segundo). O
  **Fast Lighting** vem ligado e mantém os jogos pesados a 60 fps. Desligar o
  **Lighting Effects** ganha pouco (~1 ms por quadro no Bloody Roar 2) e
  deixa alguns jogos, como o Crash, com a imagem errada. Um shader desliga a
  imagem sem cópia e pesa.
- **Áudio do PlayStation.** O som só engasga quando o emulador não consegue
  manter 60 fps (o gargalo é o processador). O que ajuda, já como padrão
  nesta build:
  - **Threaded SPU** (opção do núcleo, ligada por padrão no Wii U): a
    mixagem do som roda no núcleo 0 do Wii U, longe da emulação.
  - Controle dinâmico de taxa ligado (`audio_rate_control = "true"`): o PS1
    (~59,83 Hz) e a TV (59,94 Hz) não andam juntos sem ele.
  - Caminho de áudio em inteiros (`audio_fastpath_s16 = "true"`).
  - O driver AX não informa mais `frames_consumed`: a estimativa de taxa da
    saída (*Sink*) lia um jogo lento como saída lenta (−70% no Tekken 3) e
    piorava os cortes.
  - Use `audio_out_rate = "44100"` e `audio_resampler = "cc"`.
  - Desligar o reverb do SPU alivia mais o processador, ao custo de um som
    mais "seco".
- **HD externo:** só partição **FAT32** é lida para ROMs. A partição no
  formato do Wii U não é lida.

---

## 8. Diferenças em relação ao RetroArch oficial

Além do PR #14925 (port para wut/Aroma), este branch inclui:

| Área | Mudança |
|---|---|
| Inicialização | `memory.c` usa `__init_wut_thread` (wut ≥ 1.9 removeu `__init_wut_malloc_lock`) |
| Threads | Desligadas no Wii U; `newlib_locks.c` fora do build (o wut já fornece as travas do newlib) |
| TLS | Cache por thread do `data_transfer.c` desligado no Wii U (o formato RPX não aceita relocações TLS) |
| Áudio (AX) | `wait_writable` não devolve mais 0 com a voz parada (isso deixava o pipeline em thread em silêncio) |
| Vídeo (GX2) | Só espera a GPU (`GX2DrawDone`) em primeiro plano: "Sair" pelo HOME travava o console |
| Botões | A confirma e B volta por padrão (layout Nintendo) |
| Opção HOME | "Allow Wii U HOME menu" no formato novo de opções (`settings/settings_def_input_wiiu_hbm.h`) |
| Cloud sync | Só é ativada quando há threads (antes era ligada pelo sistema que compila) |
| Áudio (AX) | Aceita taxas de 22050 a 48000 Hz: o DSP converte (`AXSetMultiVoiceSrcRatio`); sem `frames_consumed` (estimativa de taxa) |
| Áudio (padrões) | No Wii U, controle de taxa e caminho s16 ligados por padrão (`config.def.h`) |
| Vídeo (GX2) | Os quadros do menu usam uma matriz sem rotação: a faixa de seleção saía do lugar depois de jogos com tela girada |
| Vídeo (GX2) | O driver desenha todos os vértices de um bloco (cursor em 9 pedaços, retângulos agrupados): o Ozone perdia as caixas de seleção e mostrava um "[" no canto |
| Laço principal | Checa a fila de tarefas a cada quadro: "Fechar conteúdo" travava até apertar botões |
| Miniaturas | O erro de download mostra o código HTTP |
| CHD | O RetroArch lê CHD (`HAVE_CHD`/`HAVE_RCHD` no `Makefile.wiiu`): sem isso, a busca ignorava os jogos de PS1, Mega-CD e PC Engine CD em `.chd` |
| Genesis Plus GX | Fecha a imagem do CD ao descarregar o jogo: sair pelo HOME depois de um jogo de Mega-CD travava o console (`core-patches/genesis_plus_gx.patch`) |
| Empacotamento | `wiiu-cores.sh` inclui os `.info` (`INFO_DIR`), usa `bsdtar` se faltar `unzip` e guarda o `.elf` de cada núcleo em `dist-scripts/elf/` (símbolos para ler endereços de travamentos) |
