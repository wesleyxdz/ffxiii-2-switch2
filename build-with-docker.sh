#!/bin/bash
# Your disc and title update in, the folder for the SD card out. Needs Docker, and about 60 GB of free space.
#   ./build-with-docker.sh            uses put-your-game-here/ and writes for-your-sd-card/
#   JOBS=2 ./build-with-docker.sh     fewer compile jobs, for a PC with little memory
set -euo pipefail
cd "$(dirname "$0")"
. ./kit.txt
echo "FF XIII-2 recomp $VERSION  -  by recomp-nx, RAMIEL and wesleyxdz"
echo "Bring your own game. Read INSTRUCTIONS.txt first."
docker info >/dev/null 2>&1 || { echo "Docker is not running (or needs sudo)." >&2; exit 1; }
mkdir -p for-your-sd-card
echo "Making the tools (long the first time, seconds after that)..."
docker build -t ffxiii2-switch2-kit -f switch2/docker/Dockerfile .
docker run --rm ${JOBS:+-e JOBS="$JOBS"} -e KIT_ANY_CODE -v "$PWD/put-your-game-here:/game:ro" -v "$PWD/for-your-sd-card:/out" \
    -v ffxiii2-switch2-work:/work ffxiii2-switch2-kit
