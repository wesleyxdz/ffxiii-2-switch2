#!/bin/bash
# Makes this port's source again from the three projects it comes from, and checks that the result is the same.
#
#   switch2/merge/reproduce.sh [work folder]      default: ./merge-work (must not exist yet)
#
#   base     recomp-nx/fnxf_xiii     132ef3f   the first game's port, the common ancestor
#   theirs   RAM-1EL/gungnir         cae9cae   fnxf_xiii + the Switch 2 layer (Gungnir 0.1.2)
#   ours     recomp-nx/fnxf_xiii-2   447c959   the second game's port
#
#   1. the names in base and theirs are rewritten to the second game's (rename.sh)
#   2. a three-way merge; where the two sides conflict, the second game's code is kept (-X ours)
#   3. hand-changes.patch: everything that was done by hand after that
#   4. the tree is compared with the one that was built and played
# Needs git, perl, grep, tar and the usual command line tools. Set FNXF_XIII, GUNGNIR or FNXF_XIII_2 to use a clone you already have.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
W=${1:-merge-work}
EXPECTED_TREE=e45087a20a712c27f66096d7f82c0d37998f9226
[ ! -e "$W" ] || { echo "reproduce: $W exists already" >&2; exit 1; }
mkdir -p "$W"; W=$(cd "$W" && pwd)
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_SYSTEM=/dev/null

get() {  # name url commit [existing clone]
    git clone -q --no-checkout "${4:-$2}" "$W/$1"
    git -C "$W/$1" cat-file -e "$3^{commit}"
}
echo "== the three projects"
get fnxf_xiii https://github.com/recomp-nx/fnxf_xiii 132ef3f "${FNXF_XIII:-}"
get gungnir https://github.com/RAM-1EL/gungnir cae9cae "${GUNGNIR:-}"
get fnxf_xiii-2 https://github.com/recomp-nx/fnxf_xiii-2 447c959 "${FNXF_XIII_2:-}"

M=$W/merged
git init -q -b base "$M"; cd "$M"
git config user.name merge; git config user.email merge@localhost
git config core.autocrlf false; git config merge.renames true; git config merge.conflictStyle merge
put() {  # branch project commit rename?
    git rm -rqf --ignore-unmatch . >/dev/null
    git -C "$W/$2" archive "$3" | tar x
    [ "$4" = 1 ] && "$HERE/rename.sh" "$M"
    git add -A -f; git commit -qm "$1"
}
echo "== names"
put base fnxf_xiii 132ef3f 1
git checkout -q -b theirs; put theirs gungnir cae9cae 1
git checkout -q -b ours base; put ours fnxf_xiii-2 447c959 0
echo "== merge"
git diff --shortstat base theirs
git merge -q --no-edit -X ours theirs
echo "== changes made by hand"
git apply --index --whitespace=nowarn "$HERE/hand-changes.patch"
git commit -qm "Changes made by hand"
git diff --shortstat HEAD~1 HEAD
T=$(git rev-parse 'HEAD^{tree}')
if [ "$T" = "$EXPECTED_TREE" ]; then
    echo "reproduce: identical to the version that was built and played (tree $T)"
else
    echo "reproduce: DIFFERENT: tree $T, expected $EXPECTED_TREE" >&2; exit 1
fi
