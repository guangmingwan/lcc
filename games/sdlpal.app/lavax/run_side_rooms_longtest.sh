#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT_DIR=$(CDPATH= cd -- "$SCRIPT_DIR/../../.." && pwd)
LAV_PATH="$ROOT_DIR/games/sdlpal.app/lavax/main.lav"
LOG_PATH="${TMPDIR:-/tmp}/sdlpal_lavax_side_rooms_longtest.log"

tap() {
    local key=$1
    local delay=${2:-0.12}

    xdotool key --window "$WIN_ID" "$key"
    sleep "$delay"
}

tap_many() {
    local count=$1
    local key=$2
    local delay=${3:-0.12}
    local i

    for ((i = 0; i < count; i++)); do
        tap "$key" "$delay"
    done
}

hold_key() {
    local key=$1
    local duration=${2:-0.50}
    local settle=${3:-0.20}

    xdotool keydown --window "$WIN_ID" "$key"
    sleep "$duration"
    xdotool keyup --window "$WIN_ID" "$key"
    sleep "$settle"
}

cleanup() {
    if [[ -n "${LVM_PID:-}" ]] && kill -0 "$LVM_PID" 2>/dev/null; then
        kill "$LVM_PID" 2>/dev/null || true
        wait "$LVM_PID" 2>/dev/null || true
    fi
}

trap cleanup EXIT

cd "$ROOT_DIR"
./lvm2 -v "$LAV_PATH" > "$LOG_PATH" 2>&1 &
LVM_PID=$!

WIN_ID=$(xdotool search --sync --onlyvisible --pid "$LVM_PID" | sed -n '1p')
xdotool windowactivate --sync "$WIN_ID"

printf 'log: %s\n' "$LOG_PATH"
printf 'step: wait for splash/menu\n'
sleep 17

printf 'step: start new story\n'
tap Return 1.5

printf 'step: intro 23 pages\n'
tap_many 23 Return 0.20
sleep 0.5

printf 'step: room nudge 3 pages\n'
tap_many 3 Return 0.20
sleep 0.5

printf 'step: move room -> stairs -> hall\n'
hold_key Up 1.4 0.2
for _ in 1 2 3 4 5 6; do
    tap Right 0.08
    tap Up 0.08
done
hold_key Right 1.2 0.8

printf 'step: hall mainline 12 pages\n'
tap_many 12 Return 0.20
sleep 0.5

printf 'step: hall task 2 pages\n'
tap_many 2 Return 0.20
sleep 0.8

printf 'step: enter guest room left\n'
tap_many 79 Left 0.05
tap_many 11 Up 0.05
sleep 1.0

printf 'step: return from guest room left\n'
tap_many 10 Down 0.08
sleep 1.0

printf 'step: enter guest room right\n'
tap_many 5 Right 0.05
tap_many 3 Up 0.05
tap_many 32 Right 0.05
tap_many 1 Down 0.05
tap_many 3 Right 0.05
tap_many 3 Down 0.05
sleep 1.0

printf 'step: return from guest room right\n'
tap_many 6 Down 0.08
sleep 1.0

printf 'step: enter player room\n'
tap_many 5 Right 0.05
tap_many 3 Up 0.05
tap_many 32 Right 0.05
tap_many 1 Down 0.05
tap_many 3 Right 0.05
tap_many 3 Down 0.05
sleep 1.0

printf 'step: return from player room\n'
tap_many 2 Left 0.08
tap_many 46 Down 0.08
sleep 1.0

printf 'step: enter kitchen\n'
tap_many 77 Left 0.05
sleep 1.0

printf 'step: return from kitchen\n'
tap_many 8 Right 0.08
sleep 1.0

printf 'step: exit with Escape\n'
tap Escape 1.5

wait "$LVM_PID"
trap - EXIT
