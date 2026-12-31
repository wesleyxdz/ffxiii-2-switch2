# Making a new version of the kit

What a version changes is in few places; two tools keep them together.

| What | Where |
| --- | --- |
| Version and profile | `kit.txt` (the scripts and the build read it) |
| Natives made from the player's own game | `app/native13_recipes/` |
| The names those natives use, and the check sums of the tested code | made by `tools/kit_refresh.py` |
| What is new | `CHANGELOG.md` |

1. Change the source, build it and **test it in the game**. Keep that source folder, with its `app/generated`.
2. Put the changed source in the kit. For a new or changed native that holds translated game code: a recipe in
   `app/native13_recipes/`, never the file itself.
3. Run `python3 tools/kit_refresh.py --tested <that folder> --version 1.2 --profile <folder>/run_123.fxpg`
   (without a new profile or version, leave those two out).
4. Write the changes in `CHANGELOG.md`.
5. Build with the kit from an empty work volume. It stops by itself when:
   - the files of the kit do not fit together (at once);
   - the generated code is not that of the tested build (after the code generation, a few minutes);
   - the compiler did not find the profile (at the end).

`python3 tools/kit_check.py` does the first check on its own. To build with changes of your own that were not tested
yet, set `KIT_ANY_CODE=1`: the second check is skipped.
