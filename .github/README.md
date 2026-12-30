# FF XIII-2 recomp

**Final Fantasy XIII-2 on the Nintendo Switch 2** · version 1.1 · by recomp-nx, RAMIEL and wesleyxdz

*[Nederlands](README.nl.md)*

**[FNXF XIII-2](https://github.com/recomp-nx/fnxf_xiii-2) by recomp-nx** combined with the Switch 2 layer of
**[Gungnir](https://github.com/RAM-1EL/gungnir) by RAMIEL**: the Xbox 360 release of Final Fantasy XIII-2, statically
recompiled to native ARM64 code, running on the Switch 2 under [kaiHEN](https://github.com/ouncebrew/kaihen).

> [!WARNING]
> **This is an early release. Expect bugs.** It was tested by one person, on one console, and only in the first part of the game.
> - The game can **crash, freeze or stop loading**, also in places where it worked before.
> - You may see **graphics or sound errors, slowdowns and stutter**. **Cutscenes can stutter and show screen tearing.**
> - Later areas, DLC and a full playthrough are **untested**. You could get stuck.
> - **Save often, in more than one slot**, and copy `/switch/fnxf_xiii-2/User/` to your PC now and then. A save can be lost or damaged.
> - Something wrong? Copy `boot.txt`, `log` and `logs` **before you start the game again**, and open an issue here. Please do not report it
>   to recomp-nx or RAMIEL. This is a hobby project: a fix may take time, or may not come.

> **This project stands on two others.** recomp-nx recompiled the game and made it run on the Switch: the renderer, the
> settings menu, the shader lists and the game's fixes are theirs. RAMIEL worked out how such a port runs on the
> Switch 2. What was done here is joining the two and making them fit. If you like it, star *their* repositories.
>
> This is an independent project with a name of its own, *FF XIII-2 recomp*. FNXF XIII-2 and Gungnir are the names of their projects; they did
> not make, check or approve this build, and are not responsible for it. To recomp-nx, RAMIEL and everyone in the [credits](#credits): if you
> want something changed, in the name, the credits or anything else, open an issue and it will be done.

> **No game files are included. Bring your own game.** You need your **own**, legally obtained Xbox 360 copy of Final Fantasy XIII-2 and its
> Title Update 6. No game files are hosted here or in any repository this page links to, and there is no NRO: you build your own from your copy.
> We do not support piracy: do not ask for, share or link to game files, ISOs or NROs here.

> **Experimental. Use it at your own risk.** Homebrew on the Switch 2 is unofficial and carries risks, up to bricking or
> banning the console. There is no warranty of any kind (see [LICENSE](../LICENSE)).

**Jump to:** [the easy way](#the-easy-way) · [by hand](#by-hand-what-you-need) · [rebuild the merge](#rebuild-the-merge-yourself) · [saves and updating](#your-saves-back-up-and-update) · [settings](#settings) · [how it was made](#how-it-was-made) · [credits](#credits)

## Status

**Version 1.1, 31 December 2026: a lot faster** ([what changed](../CHANGELOG.md)). Tested by one person, on one console:

| | |
| --- | --- |
| Boot, settings menu, shader compilation | works |
| Title screen, New Game | works |
| Picture and colours | correct |
| Speed | 60 fps in the opening of the game, on a TV, with a few small drops. In the rain of Bresha Ruins about 48-58 fps (1.0: about 38-42) |
| The beach of New Bodhum with Serah | runs smoothly. FNXF XIII-2 names the first time outside with her as the heaviest place for the CPU: 10-20 fps on a Switch 1 at stock clocks |
| Saving and loading | works |
| Boss fight | Gogmagog beaten without a problem |
| Played so far | from the opening to Bresha Ruins |
| Later areas, DLC, a full playthrough | not reported yet |

The build that was tested uses profile-guided optimisation, with the recording in `pgo/`. Your build uses the same one.

**The console it was tested on:**

| | Version |
| --- | --- |
| Switch 2 firmware | 23.0.1 |
| [Civ-Autoloader](https://github.com/SeanHeuc/civ-autoloader) by SeanHeuc | 1.5, on an ESP32-WROOM |
| [kaiHEN](https://github.com/SeanHeuc/kaihen/releases/tag/20261208.1), SeanHeuc's fork of [ouncebrew's](https://github.com/ouncebrew/kaihen) | 20261208.1 |
| SD card | microSD Express, 256 GB, exFAT |

Other versions may work just as well; they have not been tried. This page does not cover setting these up: follow their own guides, and do not update
the console's firmware for this.

## The easy way

1. Download this repository (**Code**, then **Download ZIP**) and unpack it.
2. Put **your own** `.iso` and Title Update 6 in the folder `put-your-game-here`.
3. Install and start [Docker Desktop](https://www.docker.com/products/docker-desktop/), then double-click **`build-with-docker.bat`** (on
   Linux: `./build-with-docker.sh`).
4. Copy the `switch` folder from `for-your-sd-card` to your SD card.

**[INSTRUCTIONS.txt](../INSTRUCTIONS.txt)** explains every step, with the complete folder structure for the PC and the SD card, the settings,
and what to do when something goes wrong.

> **1.1:** the game itself was built and played, but the full run of this kit from an empty start is still being tested. If it stops, please open an issue with the last lines you see.
>
> **1.0:** the kit was run from start to finish, and the game it built was played on a Switch 2: it starts, and a save loads. The route [by hand](#by-hand-what-you-need) was followed from an empty Ubuntu machine to a
> finished build on 29 December 2026, in about 40 minutes. If the kit gives you trouble, use that one, and please open an issue.

The rest of this page does the same by hand, without the kit.

## By hand: what you need

- **A Switch 2** that starts [kaiHEN](https://github.com/ouncebrew/kaihen) and
  [hbmenu](https://github.com/ouncebrew/ounce-hbmenu), and about 12 GB free on its SD card (exFAT in the test). If you can open
  hbmenu, you are ready; if not, set that up first with kaiHEN's own guide.
- **Your own Final Fantasy XIII-2 Xbox 360 disc**, as an `.iso` file: Title ID `53510806`, Media ID `02E81F15`.
- **Its Title Update 6** (version 0.0.6.11). On an Xbox 360's storage it is the file whose name starts with `tu` in
  `Content/0000000000000000/53510806/000B0000/`. The port does not work without it.
- **A PC** with Windows 10 or 11 (through WSL) or with Ubuntu 24.04, about 40 GB free and 16 GB of memory. 8 GB is enough on Linux.

There is no NRO to download: it holds code translated from the game, so everyone builds their own. Allow an evening the first
time; most of it is waiting.

## Step 0: Ubuntu (Windows only)

In PowerShell as administrator:

```
wsl --install -d Ubuntu-24.04
```

Restart if it asks to, open **Ubuntu 24.04** from the Start menu, and choose a user name and password. Everything below is typed in
that window. Your Windows drives are in `/mnt`: `C:\Users\you\Downloads` is `/mnt/c/Users/you/Downloads`.

## Step 1: the source and your game files

```
sudo apt update && sudo apt install -y git python3
cd ~
git clone https://github.com/wesleyxdz/ffxiii-2-switch2.git
cd ffxiii-2-switch2
```

**Every command from here on is run in this folder, unless it says otherwise.** Now unpack your disc and the title update into a
folder called `game`. Replace the two paths with your own:

```
python3 -I switch2/tools/xiso_extract.py game "/mnt/c/Users/you/Downloads/FFXIII-2.iso"
python3 -I switch2/tools/stfs_extract.py "/mnt/c/Users/you/Downloads/tu0000000b_00000000" game
```

Check that you have exactly the right version:

```
(cd game && md5sum -c ../assets/fnxf_xiii_2_hashes.txt)
```

All 60 lines must say `OK`. If a line says `FAILED`, or a file is missing, it is another release or another title update, and the port will not
work with it. `game` then holds 92 files, 8.2 GB. Git ignores the folder.

## Step 2: the tools

**2.1 Packages**

```
sudo apt install -y curl file cmake ninja-build build-essential clang-20 libclang-20-dev lld-20 python3-venv pipx \
    python3-mako python3-yaml python3-packaging flex bison pkg-config zstd libzstd-dev zlib1g-dev libexpat1-dev \
    libdrm-dev spirv-tools docker.io
pipx install "meson>=1.7"
pipx inject meson mako pyyaml packaging
pipx ensurepath
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y --profile minimal
```

Close the Ubuntu window, open it again, go back with `cd ~/ffxiii-2-switch2`, and check that everything is found. Each line must show a
path:

```
for t in clang-20 clang++-20 cmake ninja meson rustup cargo flex bison docker; do command -v $t || echo "MISSING: $t"; done
```

**2.2 The Switch 2 compiler**: devkitPro with [ounce-devkit](https://github.com/ouncebrew/ounce-devkit), taken from the Docker image its
README describes. This puts it in `/opt/devkitpro`:

```
git clone -b devkit-20261117 https://github.com/ouncebrew/ounce-devkit ~/ounce-devkit
sudo service docker start
sudo docker build -t ounce-devkit ~/ounce-devkit
sudo docker run --rm ounce-devkit tar -C /opt -cf - devkitpro | sudo tar -C /opt -xpf -
ls /opt/devkitpro/libounce/switch.specs /opt/devkitpro/tools/bin/elf2nro
```

The last line must show both files. If you already have devkitPro in `/opt/devkitpro`, follow ounce-devkit's `install.sh` instead.

**2.3 The Switch 2 libraries**: drako3d, uam2 and glslang, at the versions this port was built with and with Gungnir's patches.

```
switch2/tools/build-libs.sh
```

It must end with `build-libs: done`. The libraries go to `~/kaihen-ports`. For another place, give the folder to this script and to
the one in step 3: `build-libs.sh <folder>` and `build.sh game <folder>`.

## Step 3: build

```
switch2/tools/build.sh game
```

The script checks your files, translates the game's code (about 15 minutes) and compiles it (about 15 minutes). It must end with
`build: done`. If it stops with `Killed`, there was too little memory: run it again as `JOBS=3 switch2/tools/build.sh game`. What was
finished is kept.

The translated code stays on your machine (`app/generated/` is ignored by git). Do not share it, or the NRO.

## Step 4: put it on the Switch 2

1. Add your game files to the folder the build made:
   ```
   cp -r game/. out/sd/switch/fnxf_xiii-2/assets/
   ```
2. Open it in Windows:
   ```
   explorer.exe "$(wslpath -w out/sd)"
   ```
   (On Linux, open `out/sd` in your file manager.)
3. Copy the `switch` folder to the root of the SD card. If the card already has a `switch` folder, let them merge. Eject the card
   safely.
4. Start kaiHEN and hbmenu, and choose **FF XIII-2 recomp**.

The result (note the hyphen in the folder's name):

```
sdmc:/switch/fnxf_xiii-2/
├── fnxf_xiii-2.nro
├── assets/            your disc and title update: default.xex, default.xexp, z0070.xex, ..., alba_data/
├── dlcs/              DLC, optional
├── lang/              language packs, optional
└── shaders/           fnxf_xiii_2_uam_paths_release.txt, fnxf_xiii_2_variants_release.txt, pipeline_list_release.txt
```

The first start shows the settings menu ([what to choose](#settings)), then compiles the game's shaders behind a progress screen. On a fast
**microSD Express** card, the type made for the Switch 2, that takes **about 20 minutes** on average. On an older,
slower SD card it can take longer, and the game itself may run less smoothly. It happens once; keep the console on its charger. If it fails or stays on the same number, delete `shaders/` and put the three
`.txt` files back.

Saves go to `sdmc:/switch/fnxf_xiii-2/User/`. The DLC list and folder layout are in [FNXF XIII-2's README](../README.md).
FNXF XIII-2 and Gungnir each have their own folder, so both games can be on the card.

## Your saves: back up and update

Everything you saved is in one folder: **`/switch/fnxf_xiii-2/User/`** on the SD card. A new version never needs it to be emptied. Saves made
with 1.0 work in 1.1.

**Back up (do this first)**

1. Close the game. Then turn the console off and put the SD card in your PC, or use an FTP program on the console.
2. Copy the **whole** `User` folder to your PC, with everything in it, not only the files you recognise. Put the date in the name, for example `FFXIII-2 saves 2026-12-31`.
3. Check that the copy has as many files as the folder on the card.

**Update to a new version**

1. Make the backup above.
2. Replace only `/switch/fnxf_xiii-2/fnxf_xiii-2.nro` with the new one. Leave `User/`, `shaders/`, `assets/` and `fnxf_xiii_2_settings.ini` where they are.
3. Start the game and load your save.

**Do not delete or replace the whole `fnxf_xiii-2` folder.** Your saves are in it. On a Mac, dragging a folder over one with the same name replaces it.

**Starting with a new folder or another SD card?** Set up the new version, but do not start it yet. Copy your `User` folder into
`/switch/fnxf_xiii-2/`, so that you get `/switch/fnxf_xiii-2/User/` and not `User/User/`. Copy `fnxf_xiii_2_settings.ini` too if you want to keep your settings.

**Putting a backup back:** close the game, rename the `User` folder on the card (keep it until you know the backup works), and copy the backup in its place under the name `User`.

## Settings

The menu opens by itself at the first start. After that, hold **A, L or R** while the game starts. Handheld and docked have their
own page.

**These are the settings this port was tested with**, docked on a TV: 60 fps in the opening, and smooth on the beach of New Bodhum.

| Page | Setting | Value |
| --- | --- | --- |
| Docked settings | Frame interval | **1** (60 fps) |
| | Resolution | **1920x1080** |
| | Dynamic resolution | **70%** |
| Shared graphics settings | Anti-aliasing | **MSAA 2x** |
| | Upscaler | **FSR 1** |

For handheld, start with the same settings at **1280x720**, as Gungnir recommends. Handheld play has not been reported yet.

If it does not hold 60 fps, lower the dynamic resolution to 50%, or set the frame interval to 2: 30 fps, the game's original speed.
The percentage is how far the resolution may drop in busy scenes; in quiet ones it stays at 100%.

**L3 + R3** shows a performance counter: frames per second, average and longest frame.

## Known limits

- Tested on one console. Areas after Bresha Ruins, DLC and a full playthrough are not confirmed.
- Gameplay speed at 60 fps looked right in that session; it has not been compared with the original side by side.
- Cutscenes can stutter and show screen tearing (a horizontal break in the picture).
- Very short slowdowns happen now and then when the game needs a shader it has not met before (seen in the first battle, as in
  Gungnir). It is kept for the next time.
- The first start compiles all shaders, once: about 20 minutes on average on a fast microSD Express card.

## Reporting a bug

Open an issue here, not with recomp-nx or RAMIEL: this is not their build. There is no help for copies you do not own. Say what you were doing, where, handheld or docked,
and with which settings. **After a crash, do not start the game again before copying the logs**: a new start can replace them.
Attach `boot.txt` and the `log` and `logs` folders from `sdmc:/switch/fnxf_xiii-2/`.

## Safety

Every build runs Gungnir's `switch2/check-elf.sh` before an NRO is written:

- no linked function that writes to the console's internal storage or system settings;
- no read of `cntvct_el0` (kaiHEN ends the process on it).

The port writes to the SD card only. It has no updater and does not use the network, except a developer log that is off by default.

## How it was made

The whole port, from the idea to the first battle, was made in one night: 29 December 2026.

### The idea

Gungnir ran Final Fantasy XIII on the Switch 2 without a hitch. The sequel had only been recompiled for the first Switch, where its
own author measured 10 to 20 fps in the heaviest places at stock clocks. So the plan was one sentence long: *combine FNXF XIII-2 with
Gungnir, with everything Gungnir does well*.

### Why it could work

Reading both repositories gave the answer. Gungnir is not a separate program: it is
[fnxf_xiii](https://github.com/recomp-nx/fnxf_xiii), the first game's port, plus 32 commits for the Switch 2. FNXF XIII-2 is by the same
author and grew from the same code. Two branches of one tree can be merged.

The difficulty is that they are different *games*. Such a port is full of addresses: this function draws the menu, that thread
mixes the sound. Every one of them is different in the second game.

### The merge

1. Three versions were put side by side: fnxf_xiii as the common ancestor, Gungnir as one side and FNXF XIII-2 as the other, with
   the project names of the first two rewritten to the second game's.
2. Git merged nearly all of Gungnir's 112 changed files (about 5,000 lines) by itself. **Eight files had conflicts.**
3. In those eight, the game's own code and addresses were kept and only the Switch 2 part of Gungnir's was taken. Fixes that Gungnir
   ties to functions of the first game were left out.
4. Every added line was then searched for addresses of the wrong game. That found leftovers from a third one: Gungnir's layer began in a
   Metal Gear Rising port, and a stall report still read an address of that game. It is off here.

### The code Gungnir had never seen

A merge without conflicts proves little. FNXF XIII-2 has code of its own that had never run on a Switch 2, and that is where the real
work was.

- **Memory.** The Xbox 360 sees its physical memory at several addresses at once. The Switch 1 port copies that by mapping the memory
  several times. kaiHEN cannot do that, so Gungnir keeps one 3 GB block and folds the `0xC0000000` and `0xE0000000` addresses onto it. All
  hand-written code must do the same, or it reads something else entirely; in Gungnir that was once heard as crackling sound. A small
  script rewrote **106 places**, and each changed line was read afterwards.
- **Threads.** Gungnir spreads the work over six cores by naming threads by their entry point. Those are other addresses in this
  game, so the same layout was applied to this game's threads: the main thread on core 0, rendering on 1, the game's workers on 2 to 5.
- **The memory pool.** FNXF XIII-2 reserves a pool of 1.9 GB, tuned to the Switch 1's memory allocator. The Switch 2 has another one, and the
  figures the pool relies on do not exist there. It is off, and memory is reserved the way Gungnir does it.
- **Showing the picture.** A helper thread that saves time on the first Switch depends on its system library. It is off too.
- **Five programs in one.** The second game loads parts of its code while you play, all at the same address. Gungnir never had to deal with
  that, so the loading code was read line by line to see that each part starts from clean memory.

### The review

Before anything was compiled, a second AI (Codex) reviewed the merge in three separate rounds: memory addresses, Switch 1
leftovers and merge mistakes. It found **two raw addresses** that had been missed, and that are in the original code as well
(`sdk/include/rex/system/xfile.h` and `sdk/src/core/ppc_exact_log.cpp`). Both are fixed here.

### Three builds

The game's code was generated from the disc and the title update, after checking them against recomp-nx's MD5 list, in 13 minutes.

| Build | Result |
| --- | --- |
| 1 | 840 of 845 steps succeeded. Five files missed the same `#include`. |
| 2 | Everything compiled. The linker missed two names: GCC 15 hides `extern "C"` variables inside an unnamed namespace. |
| 3 | **An NRO**, 66 MB, and it passed Gungnir's safety checks. |

### The first start

It was expected to fail somewhere: first versions of ports usually show a black screen. Instead the settings menu appeared, the
shaders compiled, and then the title screen came up with everything in place. New Game started, and the counter said **60 FPS, 16.7 ms**.

The real test was the beach of New Bodhum, the first time you are outside with Serah. It is the place FNXF XIII-2's own page warns about. It ran
smoothly. The first battle had a few very short slowdowns while new shaders were made, the same as in Gungnir.

### What could come next

- A locked 60 fps in the heaviest places. (A build with profile-guided optimisation, first on this list, came with 1.1.)
- Shader lists that include what is found while playing, so new players have fewer of those short slowdowns.
- Testing the rest of the game.

## Rebuild the merge yourself

The source in this repository is already merged: to play, you only need [steps 0 to 4](#by-hand-what-you-need). This section is for
those who want to check the work, or do the same with another game.

One script makes the merged source again from the three original projects, and checks that every file is identical to the version that
was built and played. (This repository adds the kit and leaves out the Polish language pack.)

```
switch2/merge/reproduce.sh
```

It works in a new folder `merge-work` (or the one you name; it must not exist yet), takes about a minute, and ends with `identical to the version that was built and played`. What it does, by hand:

1. **Get the three projects** at these commits:

   | Role | Project | Commit |
   | --- | --- | --- |
   | base, the common ancestor | recomp-nx/fnxf_xiii | `132ef3f` |
   | theirs, the Switch 2 layer | RAM-1EL/gungnir (0.1.2) | `cae9cae` |
   | ours, the second game | recomp-nx/fnxf_xiii-2 | `447c959` |

2. **Rewrite the names** in the first two (`fnxf_xiii` becomes `fnxf_xiii_2`), or git sees no file in common:
   `switch2/merge/rename.sh <folder>`.
3. **Merge**, keeping the second game's code where both changed the same lines:
   ```
   git checkout ours && git merge -X ours theirs
   ```
4. **Apply the changes made by hand**: [`switch2/merge/hand-changes.patch`](../switch2/merge/hand-changes.patch), 32 files. Without them the
   result does not compile, or reads the wrong memory:

   | Change | Where | Why |
   | --- | --- | --- |
   | `base + address` becomes `rex::memory::GuestPtr(base, address)` | 18 files in `app/src/cpu`, `xfile.h`, `ppc_exact_log.cpp` | the 360's memory views are folded onto one block |
   | thread entry points `82BB9BF0:4, 82886E58:3C, 82BE4790:3D` | `sdk/src/system/xthread.cpp` | Gungnir's core layout, on this game's threads |
   | audio output on cores 1 and 5 | `switch_audio_system.cpp` | the Switch 1 mask only knows three cores |
   | common pool off, texture reserve 192 MB | `thread_alloc.cpp`, `fnxf_xiii_2_renut_tuning.cpp` | written for the Switch 1's allocator |
   | asynchronous present off | `fnxf_xiii_2_renut_tuning.cpp` | relies on libnx |
   | heap map answers with libounce's figures | `memory_report.cpp` | newlib's do not exist here |
   | stall report does not read `0x83664BF0` | `xobject.cpp` | an address of another game |
   | two `extern "C"` names moved to file scope | `draw.cpp`, `switch_audio_system.cpp` | GCC 15 hides them otherwise |
   | the SD card folder is `fnxf_xiii-2` | `make-release.sh` (left out of this repository: it packs an NRO) | this game's folder |

**For another game** the same recipe applies when its port descends from the same code: change the three commits and the names, merge,
then look for (1) hand-written `base + address`, (2) thread entry points, (3) addresses of the wrong game, and (4) code that counts on three
cores, newlib or libnx. The compiler finds none of the first three for you.

## Credits

**The two projects this is made of**
- **[recomp-nx](https://github.com/recomp-nx)**: [FNXF XIII-2](https://github.com/recomp-nx/fnxf_xiii-2) and
  [FNXF XIII](https://github.com/recomp-nx/fnxf_xiii), the recompilations themselves.
- **[RAMIEL (RAM-1EL)](https://github.com/RAM-1EL)**: [Gungnir](https://github.com/RAM-1EL/gungnir), the Switch 2 port of
  FNXF XIII, and [Murasama](https://github.com/RAM-1EL/murasama), where much of that Switch 2 layer began.

**The Switch 2 side**
- Pyro1992: Murasama's drako3d renderer, which Gungnir's builds on.
- [fincs](https://github.com/fincs) and [PalindromicBreadLoaf](https://github.com/PalindromicBreadLoaf):
  [drako3d](https://github.com/ouncebrew/drako3d) and [uam2](https://github.com/ouncebrew/uam2).
- [ouncebrew](https://github.com/ouncebrew) and its contributors: kaiHEN, libounce, ounce-devkit and drakotools.
- [SeanHeuc](https://github.com/SeanHeuc): Civ-Autoloader and the kaiHEN fork it was tested with.
- Trishula (the Asura's Wrath port), whose memory layout for kaiHEN Gungnir uses.

**The recompilation and the renderer**
- [masterspike52](https://github.com/masterspike52): [reNut](https://github.com/masterspike52/reNut), the project FNXF started from,
  and its renderer.
- [ChanseyIsTheBest](https://github.com/ChanseyIsTheBest):
  [renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base) and sa2-nx, source of many optimisation passes.
- Tom Clay and the contributors of the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk).
- [StevenSND](https://github.com/StevensND): the Horizon layer of the ReXGlue fork.
- The [Xenia](https://github.com/xenia-project/xenia) and [Xenia Canary](https://github.com/xenia-canary/xenia-canary) teams.
- [hedge-dev](https://github.com/hedge-dev): [XenosRecomp](https://github.com/hedge-dev/XenosRecomp) and XenonRecomp, and reblue's fork
  of XenosRecomp.
- [renderbag](https://github.com/renderbag): [plume](https://github.com/renderbag/plume).
- [tuancapoo](https://github.com/tuancapoo): mgr-nx-deko, the port Murasama is built on.
- The ports whose work is credited in the code: mf2_nx, MarathonRecomp-NX, UnleashedRecomp-NX, skate3recomp-nx and blur-nx.

**Tools and libraries**
- [devkitPro](https://github.com/devkitPro) and switchbrew: devkitA64, libnx, deko3d and uam. Mesa's GLSL compiler and NAK.
- Khronos: glslang and SPIRV-Tools. AMD: FidelityFX Super Resolution 1.0 and 3.1.
- The libraries listed under [Third-party code](../README.md#third-party-code). Each keeps its own licence in its folder.

**Translation and artwork**
- The CosmoFF group ([balamb.pl](https://www.balamb.pl)): Em and Robin, tests by Em, Arf, Noel, Papa Belzemond and korni, with
  technical help from Albeoris and Jindrich "Kruci" Tomek, for the Polish translation. It is not included here; FNXF XIII-2 has it.
- `switch2/tools/stfs_extract.py` comes from Murasama.
- goodvet: the icon, from FNXF XIII-2.

**This merge**: [wesleyxdz](https://github.com/wesleyxdz), idea, direction and testing. The code was written with Claude
(Anthropic) and reviewed with Codex (OpenAI).

Someone missing or credited wrongly? Please open an issue.

## Licence

GPL-3.0, like FNXF XIII-2 and Gungnir: see [LICENSE](../LICENSE).

*An unofficial fan project, not affiliated with or endorsed by SQUARE ENIX, Microsoft or Nintendo. No game files are included. FINAL FANTASY
XIII-2 is © SQUARE ENIX. All trademarks belong to their owners.*
