#!/bin/bash
# rename.sh <folder>: the project names of fnxf_xiii rewritten to fnxf_xiii_2's, in file contents and file names.
# "fnxf_xiii-2" and names that already end in _2 are left alone. Text files only.
set -euo pipefail
cd "${1:?usage: $0 <folder>}"
{ grep -rIlE --exclude-dir=.git 'fnxf_xiii|FNXF_XIII|FnxfXiii' . || true; } | tr '\n' '\0' | xargs -0 -r perl -pi -e \
    's/fnxf_xiii(?!_2|-2)/fnxf_xiii_2/g; s/FNXF_XIII(?!_2)/FNXF_XIII_2/g; s/FnxfXiii(?!2)/FnxfXiii2/g'
find . -path ./.git -prune -o -depth -name '*fnxf_xiii*' -print | while IFS= read -r p; do
    n=$(basename "$p" | perl -pe 's/fnxf_xiii(?!_2|-2)/fnxf_xiii_2/g')
    [ "$(basename "$p")" = "$n" ] || mv "$p" "$(dirname "$p")/$n"
done
