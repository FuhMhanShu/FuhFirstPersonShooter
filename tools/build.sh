#!/bin/sh
# Use a dedicated checkout and never overwrite uncommitted Engine edits.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
engine=${FUHGAME_ENGINE_DIR:-"$root/../FuhGameEngine"}
pin=$(cat "$root/engine.commit")
[ -d "$engine/.git" ] || git clone https://github.com/FuhMhanShu/FuhGameEngine.git "$engine"
if [ "$(git -C "$engine" status --porcelain)" != "" ]; then
    echo "Engine checkout contains local changes; use a dedicated FUHGAME_ENGINE_DIR." >&2
    exit 1
fi
git -C "$engine" fetch -q origin
git -C "$engine" checkout -q --detach "$pin"
cmake -S "$root" -B "$root/build" -DCMAKE_BUILD_TYPE=Release -DFUHGAME_ENGINE_DIR="$engine" "$@"
cmake --build "$root/build" --parallel 4 --target fuh_first_person_shooter pulse_device_test
