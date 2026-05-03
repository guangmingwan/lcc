#!/usr/bin/env bash

set -eu

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
DEST_DIR="/media/netwan/RETROFW/LavaXOS/PROGRAM/Lava/仙剑奇侠传.app"
DEST_LAV="$DEST_DIR/仙剑奇侠传.lav"
SRC_LAV="$SCRIPT_DIR/main.lav"

REQUIRED_FILES="
ABC.MKF
BALL.MKF
DATA.MKF
desc.dat
F.MKF
FBP.MKF
FIRE.MKF
GOP.MKF
JIANTI.FON
M.MSG
MAP.MKF
dream.p2
logo.p2
menu_bg.p2
MGO.MKF
MIDI.MKF
MUS.MKF
RGM.MKF
RNG.MKF
SETUP.DAT
splash_down.p2
splash_up.p2
SSS.MKF
story_scene.p2
story_seq.p2
room_intro_hub_big.p2
room_nudge_hub_big.p2
storage_room_big.p2
aunt_room_big.p2
corridor_room_left_big.p2
hall_reward_hub_big.p2
hall_task_hub_big.p2
hall_serve_hub_big.p2
hall_drunk_hub_big.p2
hall_shrimp_hub_big.p2
hall_linger_leader_hub_big.p2
hall_linger_lackey_hub_big.p2
hall_linger_food_hub_big.p2
story_faces.p4
story_actor.p4
kitchen_serve.p4
kitchen_serve_mask.p4
intro_overlay.p4
intro_overlay_mask.p4
nudge_overlay.p4
nudge_overlay_mask.p4
hall_overlay.p4
hall_overlay_mask.p4
task_overlay.p4
task_overlay_mask.p4
title.p4
title_mask.p4
crane_s0.p4
crane_s1.p4
crane_s2.p4
crane_s3.p4
crane_s4.p4
crane_s5.p4
crane_s6.p4
crane_s7.p4
crane_m0.p4
crane_m1.p4
crane_m2.p4
crane_m3.p4
crane_m4.p4
crane_m5.p4
crane_m6.p4
crane_m7.p4
crane_l0.p4
crane_l1.p4
crane_l2.p4
crane_l3.p4
crane_l4.p4
crane_l5.p4
crane_l6.p4
crane_l7.p4
VOC.MKF
WOR16.ASC
WOR16.FON
WORD.DAT
"

OPTIONAL_FILES="
PAT.MKF
menu_bg.raw
splash_down.raw
splash_up.raw
title_00_62x187.raw
title_01_62x187.raw
title.mgo.raw
crane.mgo.raw
crane_00_30x32.raw
crane_01_30x32.raw
crane_02_30x32.raw
crane_03_30x32.raw
crane_04_30x32.raw
crane_05_30x32.raw
crane_06_30x32.raw
crane_07_30x32.raw
crane_08_9x163.raw
"

if [ ! -f "$SRC_LAV" ]; then
    echo "Error: main.lav not found in $SCRIPT_DIR" >&2
    exit 1
fi

if ! command -v rsync >/dev/null 2>&1; then
    echo "Error: rsync is required but not installed" >&2
    exit 1
fi

for file in $REQUIRED_FILES; do
    if [ ! -f "$SCRIPT_DIR/$file" ]; then
        echo "Error: required file not found: $SCRIPT_DIR/$file" >&2
        exit 1
    fi
done

mkdir -p "$DEST_DIR"
mkdir -p "$DEST_DIR/SAVES"

rsync -a "$SRC_LAV" "$DEST_LAV"

for file in $REQUIRED_FILES $OPTIONAL_FILES; do
    if [ -f "$SCRIPT_DIR/$file" ]; then
        rsync -a "$SCRIPT_DIR/$file" "$DEST_DIR/$file"
    fi
done

if [ -d "$SCRIPT_DIR/SAVES" ]; then
    rsync -a "$SCRIPT_DIR/SAVES/" "$DEST_DIR/SAVES/"
fi

echo "Installed:"
echo "  $SRC_LAV -> $DEST_LAV"
echo "  resource files -> $DEST_DIR"
echo "  $SCRIPT_DIR/SAVES -> $DEST_DIR/SAVES"
