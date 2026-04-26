# SDLPal LavaX Port Progress

## Overview

This directory contains an in-progress LavaX port of the SDLPal opening flow, adapted for a `160x128`, `4-gray` target screen.

Current focus:
- Reproduce the original SDLPal splash behavior
- Adapt visuals to the smaller LavaX screen
- Build toward the opening menu with the two choices:
  - `新的故事`
  - `旧的回忆`

## Current Status

### Working
- LavaX scaffold is set up in `games/sdlpal.app/lavax/`
- All required original game resources have been copied into this directory
- PAT palette reading works
- FBP background rendering path works
- The splash background is currently rendered from offline-decoded raw files:
  - `splash_up.raw`
  - `splash_down.raw`
- The opening animation now includes:
  - upper/lower background split scroll
  - title growth animation
  - multiple crane sprites
- Fade behavior is now configured as:
  - white overlay starts strongest
  - overlay gradually reduces
  - final image settles without title fading
- Title size has been adjusted for the smaller screen
- Crane group layering and motion have been partially adapted

### In Progress
- Main menu integration after splash
- Visual tuning of:
  - title position
  - crane positions, sizes, and depth layering
  - splash timing and fade timing
- Replacing temporary/offline asset preparation with cleaner integrated workflow where practical

### Not Yet Finished
- Final opening menu presentation matching original style
- Confirmed selection flow for:
  - `新的故事`
  - `旧的回忆`
- Pure LavaX YJ1 decompression path is still incomplete
  - host-side / offline decompression is currently used for some assets
- Cleanup of debug traces and temporary helper files

## Asset Preparation Done

The following raw assets were generated to accelerate splash/menu integration:

### Backgrounds
- `splash_up.raw`
- `splash_down.raw`
- `menu_bg.raw`

### Title / Crane
- `title.mgo.raw`
- `title_00_62x187.raw`
- `title_01_62x187.raw`
- `crane.mgo.raw`
- `crane_00_30x32.raw`
- `crane_01_30x32.raw`
- `crane_02_30x32.raw`
- `crane_03_30x32.raw`
- `crane_04_30x32.raw`
- `crane_05_30x32.raw`
- `crane_06_30x32.raw`
- `crane_07_30x32.raw`
- `crane_08_9x163.raw`

## Important Notes

### Palette / Brightness
- The grayscale polarity was corrected because the image initially appeared like a photographic negative.
- Title is intentionally excluded from the white fade overlay.
- Background and cranes still participate in the white overlay fade.

### YJ1
- Significant progress was made in tracing the YJ1 path.
- The host-side upstream implementation successfully decompresses the FBP splash chunk to `64000` bytes.
- The pure LavaX YJ1 path is very close but still diverges in the LZ offset/count portion.
- For progress on visible behavior, offline-decoded raw assets are being used for now.

## Files Of Interest
- `main.c`: current LavaX splash/menu implementation
- `Makefile`: local build helper
- `main.lav`: compiled LavaX binary
- `PORTING_PROGRESS.md`: this progress log

## Recommended Next Steps
1. Finish rendering the post-splash opening menu using `menu_bg.raw`
2. Add selectable menu interaction for `新的故事` and `旧的回忆`
3. Continue visual tuning of title placement and crane composition
4. Remove temporary debug logging once the visual behavior stabilizes
5. Optionally return to finish the pure LavaX YJ1 decompressor

## Build

Compile:

```bash
./lc "/home/netwan/myprojects/Lc-linux/games/sdlpal.app/lavax/main.c" -o "/home/netwan/myprojects/Lc-linux/games/sdlpal.app/lavax/main.lav"
```

Run:

```bash
./lvm2 -v "/home/netwan/myprojects/Lc-linux/games/sdlpal.app/lavax/main.lav"
```
