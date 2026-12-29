#!/bin/bash
# Inside the kit's container: /game holds the user's .iso and title update package (or the files already extracted),
# /out receives the folder for the SD card. /work keeps what was done, so a second run goes on from there.
set -euo pipefail
G=/work/game
stop() { echo; echo "STOPPED: $*" >&2; exit 1; }
mkdir -p "$G"
echo "== 1/4 your game files"
if [ -f /game/default.xex ]; then
    G=/game
else
    # What is in the folder now: name, size and time of every file, except the note that comes with the kit. It is kept
    # in .extracted, so another .iso or title update is never skipped because of an earlier build.
    NOW=$(find /game -type f ! -name 'PUT-*' -printf '%P|%s|%Ts\n' | LC_ALL=C sort)
    if [ -z "$NOW" ] && [ -f "$G/.extracted" ]; then
        echo "The folder is empty: going on with the game files of your earlier build."
    elif [ -f "$G/.extracted" ] && [ "$NOW" = "$(cat "$G/.extracted")" ]; then
        echo "The same files as in your earlier build: already extracted."
    else
        mapfile -d '' ISO < <(find /game -iname '*.iso' -type f -print0)
        [ "${#ISO[@]}" = 1 ] || stop "put exactly one .iso of Final Fantasy XIII-2 in the folder (found ${#ISO[@]})"
        TU=
        while IFS= read -r -d '' f; do
            case "$(head -c 4 "$f" | tr -d '\0')" in LIVE|PIRS|"CON ")
                [ -z "$TU" ] || stop "more than one title update package in the folder: leave only Title Update 6 for Media ID 02E81F15"
                TU=$f;;
            esac
        done < <(find /game -type f ! -iname '*.iso' -size -200M -print0)
        [ -n "$TU" ] || stop "no title update package in the folder (a file whose name starts with tu, not a zip)"
        find /work/game -mindepth 1 -delete  # an earlier extraction, in the kit's own volume; /game is read-only
        python3 -I /port/switch2/tools/xiso_extract.py "$G" "${ISO[0]}"
        python3 -I /port/switch2/tools/stfs_extract.py "$TU" "$G"
        printf '%s\n' "$NOW" > "$G/.extracted"
    fi
fi
echo "== 2/4 checking them"
if ! (cd "$G" && md5sum --quiet -c /port/assets/fnxf_xiii_2_hashes.txt); then
    [ "$G" = /game ] || rm -f "$G/.extracted"
    stop "these are not the files this port needs: Title ID 53510806, Media ID 02E81F15, with Title Update 6"
fi
echo "== 3/4 building (about half an hour the first time)"
mkdir -p /work/app-generated /work/out
rm -rf /port/app/generated /port/out
ln -s /work/app-generated /port/app/generated
ln -s /work/out /port/out
if [ -z "${JOBS:-}" ]; then  # one compile job for about each 1.2 GB of memory
    MEM=$(awk '/MemAvailable/ {print int($2 / 1200000)}' /proc/meminfo); CPU=$(nproc)
    JOBS=$(( MEM < CPU ? MEM : CPU )); [ "$JOBS" -ge 1 ] || JOBS=1
fi
export JOBS
/port/switch2/tools/build.sh "$G" /libs || stop "the build failed (above). With little memory, try again with JOBS=2"
echo "== 4/4 the folder for the SD card"
mkdir -p /out/switch
cp -r /port/out/sd/switch/fnxf_xiii-2 /out/switch/
find "$G" -mindepth 1 -maxdepth 1 ! -name '.extracted' ! -iname '*.iso' ! -name 'PUT-*' -exec cp -r -t /out/switch/fnxf_xiii-2/assets/ {} +
cp /port/INSTRUCTIONS.txt /out/
echo
echo "READY. Copy the folder 'switch' from 'for-your-sd-card' to the root of your SD card."
