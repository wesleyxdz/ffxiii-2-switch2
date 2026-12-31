# Changelog: FF XIII-2 recomp

## 1.1 (31 December 2026)

A lot faster. Measured by eye on the built-in counter, by one person, docked at 1080p with MSAA 2x, FSR 1 and dynamic resolution at 70%:

| Place | 1.0 | 1.1 |
| --- | --- | --- |
| Bresha Ruins, in the rain | about 38-42 fps | about 48-58 fps |
| New Game, the opening fight with Bahamut | 60 fps in the opening | 60 fps, with a few small drops |

It is not a locked 60 fps everywhere yet.

**Faster**

- 152 of the game's busiest functions now run as native code. They come in eight groups with a switch each (`fnxf_xiii_2_native13_a` to `fnxf_xiii_2_native13_h`), so a problem can be narrowed down.
- Profile-guided optimisation: the compiler uses a recording of real play (`pgo/`) to decide what to make fast.
- The threads get in each other's way less. The random generator of the effects gives a thread 16 numbers at once (`fnxf_xiii_2_random_batch`), the job queue no longer takes its lock to see that it is empty (`fnxf_xiii_2_native_job_queue`), and the main thread waits for the job workers by reading only (`fnxf_xiii_2_native_job_wait`).
- The job workers and effect threads are spread over cores 2-5. They all preferred core 5 before, beside the shader compiles.

**Movies**

- The game's own movie format (Bink) is recognised and gets a steady 30 fps pace. Needs dynamic resolution on; `fnxf_xiii_2_bink_movies = false` turns it off. It does not fix the screen tearing.

**The kit**

- 93 of the native functions still follow the game's own code in places. That code is not in this repository: the kit makes those files on your PC from your own game (`tools/native13_make.py`, `app/native13_recipes`) and checks that each is identical to the tested one.
- Fixed after the release, on 31 December 2026: the first 1.1 kit did not use the recording of real play, and made slightly different code than the build that was played. It built a working but slower game. If you downloaded 1.1 before this fix, download it again and build again. Your saves stay as they are.
- The kit checks itself: it stops when its files do not fit together, when the code it made is not that of the tested build, or when the recording was not used (`tools/kit_check.py`). How to make a next version is in `tools/NEW-VERSION.md`.
- The guide explains how to back up your saves and take them to the new version.

**Known problems**

- Small drops remain, possibly from shaders that are compiled the first time they are seen.
- Cutscenes can stutter and show screen tearing.
- Tested for 15 minutes without a freeze: a save in Bresha Ruins, a New Game with the Bahamut fight, and the area after it. Later areas, DLC and a full playthrough are untested.

## 1.0 (29 December 2026)

First version. FNXF XIII-2 1.0.2 by recomp-nx with the Switch 2 layer of Gungnir 0.1.2 by RAMIEL.

- Runs on the Switch 2 under kaiHEN: 60 fps docked in the opening, smooth on the beach of New Bodhum.
- All of Gungnir's Switch 2 work: drako3d renderer, six cores, sound fixes, 1080p output, performance counter (L3 + R3).
- This game's own code adapted to the Switch 2: guest memory, threads, memory pools.
- The kit: your own disc and title update in, the folder for the SD card out.
- Not included: game files, NRO, language packs.
