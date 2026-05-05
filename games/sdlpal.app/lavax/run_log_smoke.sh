#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT_DIR=$(CDPATH= cd -- "$SCRIPT_DIR/../../.." && pwd)
LAV_PATH="$ROOT_DIR/games/sdlpal.app/lavax/main.lav"
LOG_PATH="${TMPDIR:-/tmp}/sdlpal_lavax_log_smoke.log"

tap() {
    local key=$1
    local delay=${2:-0.20}

    xdotool key --window "$WIN_ID" "$key"
    sleep "$delay"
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
sleep 23

printf 'step: start new story\n'
tap space 1.0
tap space 1.0
tap space 1.0
tap space 1.0
tap space 1.0
tap space 1.0
tap space 1.0
tap space 1.5

printf 'step: intro first 3 pages\n'
tap space 1.0
tap space 0.8
tap space 0.8

printf 'step: exit with Escape\n'
tap Escape 1.0

wait "$LVM_PID"
trap - EXIT
