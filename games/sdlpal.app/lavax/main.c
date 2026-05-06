#ifdef __LAVA__
#width 160
#height 128
#color 4
#bigram
#encoding utf8
#endif

#ifndef LAVA_FILE_HANDLE
#define LAVA_FILE_HANDLE addr
#endif

#if defined(LAVA_NATIVE_COMPILED)
#define LAVAX_INREF
#define LAVAX_CSTR(v) ((char *)(v))
#else
#define LAVAX_INREF &
#define LAVAX_CSTR(v) (v)
#endif

#define SCREEN_W 160
#define SCREEN_H 128
#define FBP_W 320
#define FBP_H 200
#define TITLE_W 62
#define TITLE_H 187
#define CRANE_W 30
#define CRANE_H 32
#define TITLE_SCALE_NUM 1
#define TITLE_SCALE_DEN 3
#define CRANE_SCALE_NUM 1
#define CRANE_SCALE_DEN 2
#define KEY_B 0x1B
#define KEY_ENTER 0x0D
#define KEY_SELECT 0x1C
#define KEY_UP 0x14
#define KEY_DOWN 0x15
#define KEY_RIGHT 0x16
#define KEY_LEFT 0x17
#define MENU_PALETTE_CHUNK 0
#define SPLASH_PALETTE_CHUNK 1
#define SPLASH_UP_CHUNK 0x26
#define MENU_FONT_H 12
#define MENU_NEW_W 48
#define MENU_OLD_W 48
#define MENU_ARROW_W 6
#define MENU_MASK_CAPTURE_W 48
#define MENU_MASK_CAPTURE_BYTES (((MENU_MASK_CAPTURE_W + 1) / 2) * MENU_FONT_H)
#define MENU_TEXT_X ((125 * SCREEN_W / FBP_W) + 10)
#define MENU_TEXT_Y0 ((95 * SCREEN_H / FBP_H) - 32)
#define MENU_TEXT_Y1 (((112 * SCREEN_H / FBP_H) + 2) - 32)
#define MENU_COLOR_SELECTED 3
#define MENU_COLOR_NORMAL 12
#define MENU_BLINK_STEPS 6
#define MENU_BLINK_FRAME_HOLD 2
#define PHASE_LOGO 0
#define PHASE_SPLASH 1
#define PHASE_MENU 2
#define PHASE_DREAM 3
#define PHASE_STORY_INTRO 4
#define PHASE_INN_HUB 5
#define PHASE_STORY_NUDGE 6
#define PHASE_STORY_HALL 7
#define PHASE_STORY_TASK 8
#define PHASE_STORY_SERVE 9
#define PHASE_STORY_DRUNK 10
#define PHASE_STORY_SHRIMP 11
#define PHASE_STORY_LINGER 12
#define PHASE_LOAD_SLOT 13
#define PHASE_LOAD_NOTICE 14
#define PHASE_GUEST_ROOM_LEFT_DIALOG 15
#define PHASE_GUEST_ROOM_RIGHT_DIALOG 16
#define PHASE_KITCHEN_AUNT_DIALOG 17
#define PHASE_SAVE_SLOT 18
#define PHASE_SAVE_NOTICE 19
#define CHUNK_BUF_KIND_NONE 0
#define CHUNK_BUF_KIND_SPLASH_UP 1
#define CHUNK_BUF_KIND_MENU_BG 2
#define CHUNK_BUF_KIND_STORY_BRANCH 3
#define LOAD_NOTICE_NONE 0

#define LOAD_NOTICE_NO_SAVE 1

#define LOAD_NOTICE_NO_COMPAT 2

#define SAVE_NOTICE_NONE 0

#define SAVE_NOTICE_OK 1

#define SAVE_NOTICE_FAIL 2
#define SAVE_SLOT_MAX 50
#define STORY_HINT_BOX_Y 84
#define SCREEN_BYTES (SCREEN_W * SCREEN_H / 2)
#define SCREEN_BYTES_P2 (SCREEN_W * SCREEN_H / 4)
#define SCREEN_STRIDE (SCREEN_W / 2)
#define TITLE_P4_W 37
#define TITLE_P4_H 112
#define TITLE_P4_STRIDE 19
#define TITLE_P4_BYTES (TITLE_P4_STRIDE * TITLE_P4_H)
#define LOGO_FRAMES 54
#define LOGO_FPS 12
#define LOGO_HOLD_FRAMES 12
#define LOGO_FRAME_DELAY_MS (1000 / LOGO_FPS)
#define DREAM_FRAMES 12
#define DREAM_FPS 10
#define DREAM_FRAME_DELAY_MS (1000 / DREAM_FPS)
#define SPLASH_FPS 24
#define MENU_FPS 10
#define SPLASH_FRAME_DELAY_MS (1000 / SPLASH_FPS)
#define MENU_FRAME_DELAY_MS (1000 / MENU_FPS)
#define SPLASH_BG_FADEOUT_FRAMES (SPLASH_FPS * 3)
#define SPLASH_WHITE_HOLD_FRAMES (SPLASH_FPS * 3)
#define SPLASH_READY_HOLD_FRAMES (SPLASH_FPS * 3)
#define STORY_NUDGE_IDLE_FRAMES 30
#define CRANE_SMALL_W 10
#define CRANE_SMALL_H 10
#define CRANE_SMALL_STRIDE 5
#define CRANE_SMALL_BYTES (CRANE_SMALL_STRIDE * CRANE_SMALL_H)
#define CRANE_MID_W 12
#define CRANE_MID_H 12
#define CRANE_MID_STRIDE 6
#define CRANE_MID_BYTES (CRANE_MID_STRIDE * CRANE_MID_H)
#define CRANE_LARGE_W 15
#define CRANE_LARGE_H 16
#define CRANE_LARGE_STRIDE 8
#define CRANE_LARGE_BYTES (CRANE_LARGE_STRIDE * CRANE_LARGE_H)
#define SPLASH_CRANE_SMALL_OFFSET 0
#define SPLASH_CRANE_MID_OFFSET (SPLASH_CRANE_SMALL_OFFSET + 8 * CRANE_SMALL_BYTES)
#define SPLASH_CRANE_LARGE_OFFSET (SPLASH_CRANE_MID_OFFSET + 8 * CRANE_MID_BYTES)
#define SPLASH_CRANE_CACHE_BYTES (SPLASH_CRANE_LARGE_OFFSET + 8 * CRANE_LARGE_BYTES)
#define STORY_FACE_W 48
#define STORY_FACE_H 52
#define STORY_FACE_STRIDE 24
#define STORY_FACE_BYTES (STORY_FACE_STRIDE * STORY_FACE_H)
#define STORY_FACE_MAX_COUNT 16
#define STORY_ACTOR_W 13
#define STORY_ACTOR_H 35
#define STORY_ACTOR_STRIDE 7
#define STORY_ACTOR_BYTES (STORY_ACTOR_STRIDE * STORY_ACTOR_H)
#define STORY_ACTOR_FRAME_COUNT 12
#define STORY_ACTOR_ANCHOR_X 0
#define STORY_ACTOR_ANCHOR_Y 1
#define KITCHEN_SERVE_W 20
#define KITCHEN_SERVE_H 12
#define KITCHEN_SERVE_STRIDE 10
#define KITCHEN_SERVE_BYTES (KITCHEN_SERVE_STRIDE * KITCHEN_SERVE_H)
#define INN_NPC_W 31
#define INN_NPC_H 40
#define INN_NPC_STRIDE 16
#define INN_NPC_BYTES (INN_NPC_STRIDE * INN_NPC_H)
#define INN_NPC_AUNT_OFFSET 0
#define INN_NPC_LEADER_OFFSET 12
#define INN_NPC_LACKEY_OFFSET 24
#define INN_NPC_FOOD_LACKEY_OFFSET 36
#define INN_NPC_DRUNK_OFFSET 48
#define INN_NPC_FRAME_COUNT 51
#define ROOM_PAN_MAX_W 400
#define ROOM_PAN_MAX_H 304
#define ROOM_PAN_MAX_STRIDE ((ROOM_PAN_MAX_W + 1) / 2)
#define ROOM_PAN_MAX_BYTES (ROOM_PAN_MAX_STRIDE * ROOM_PAN_MAX_H)
#define HALL_PAN_MAX_W 704
#define HALL_PAN_MAX_H 768
#define HALL_PAN_MAX_STRIDE ((HALL_PAN_MAX_W + 1) / 2)
#define HALL_PAN_MAX_BYTES (HALL_PAN_MAX_STRIDE * HALL_PAN_MAX_H)
/* 当前最大的 walk mask 是 hall 主区域 512x975 bit = 62400 byte。 */
#define SCENE_WALK_MASK_MAX_BYTES 62400
#define ENABLE_DEBUG_LOG 1
#define INN_AREA_ROOM 0
#define INN_AREA_CORRIDOR 1
#define INN_AREA_STAIRS 2
#define INN_AREA_HALL 3
#define INN_AREA_STORAGE_ROOM 4
#define INN_AREA_AUNT_ROOM 5
#define INN_AREA_CORRIDOR_ROOM_LEFT 6
#define INN_AREA_CORRIDOR_ROOM_RIGHT 7
#define INN_AREA_KITCHEN 8
#define INN_AREA_OUTSIDE 9
#define INN_OBJECT_COUNT 5
#define INN_WALK_SPEED 4
#define INN_WALK_RISE 2
#define INN_ROOM_INTRO_VIEW_X 1184
#define INN_ROOM_INTRO_VIEW_Y 176
#define INN_ROOM_NUDGE_VIEW_X 1200
#define INN_ROOM_NUDGE_VIEW_Y 168
#define INN_ROOM_WORLD_X 1344
#define INN_ROOM_WORLD_Y 288
#define INN_ROOM_DOOR_WORLD_X 1152
#define INN_ROOM_DOOR_WORLD_Y 384
/* 房门切到大厅入口时，主角在 scene 3 里的承接出生点。 */
#define INN_CORRIDOR_DOOR_WORLD_X 1628
#define INN_CORRIDOR_DOOR_WORLD_Y 1490
/* 大厅入口阶段的下一触发点：走到这里触发李大娘和苗人对话。 */
#define INN_CORRIDOR_HALL_WORLD_X 1268
#define INN_CORRIDOR_HALL_WORLD_Y 1366
#define INN_HALL_WORLD_X 1568
#define INN_HALL_WORLD_Y 1504
#define INN_STAIRS_WORLD_X 1264
#define INN_STAIRS_WORLD_Y 1456
#define INN_AUNT_WORLD_X 1264
#define INN_AUNT_WORLD_Y 1352
#define INN_LEADER_WORLD_X 1216
#define INN_LEADER_WORLD_Y 1344
#define INN_LACKEY_WORLD_X 1184
#define INN_LACKEY_WORLD_Y 1312
#define INN_FOOD_LACKEY_WORLD_X 1152
#define INN_FOOD_LACKEY_WORLD_Y 1344
#define INN_DRUNK_WORLD_X 1024
#define INN_DRUNK_WORLD_Y 1682
#define INN_DRUNK_TALK_WORLD_X 1044
#define INN_DRUNK_TALK_WORLD_Y 1676
#define INN_GUEST_ROOM_LEFT_DOOR_WORLD_X 1296
#define INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y 1324
#define INN_GUEST_ROOM_LEFT_LEADER_WORLD_X 528
#define INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y 296
#define INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X 1456
#define INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y 1404
#define INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X 1264
#define INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y 1096
#define INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X 1272
#define INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y 1028
#define INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X 1416
#define INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y 1084
#define INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_X 1336
#define INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_Y 1060
#define INN_GUEST_ROOM_RIGHT_TABLE_WORLD_X 1360
#define INN_GUEST_ROOM_RIGHT_TABLE_WORLD_Y 1056
#define INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_X 1320
#define INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_Y 1048
#define INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_X 1392
#define INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_Y 1072
#define INN_KITCHEN_DOOR_WORLD_X 1024
#define INN_KITCHEN_DOOR_WORLD_Y 1472
#define INN_PLAYER_ROOM_DOOR_WORLD_X 1616
#define INN_PLAYER_ROOM_DOOR_WORLD_Y 1484
#define INN_STORAGE_ROOM_WORLD_X 464
#define INN_STORAGE_ROOM_WORLD_Y 376
#define INN_AUNT_ROOM_WORLD_X 1248
#define INN_AUNT_ROOM_WORLD_Y 1104
#define INN_CORRIDOR_ROOM_LEFT_WORLD_X 1344
#define INN_CORRIDOR_ROOM_LEFT_WORLD_Y 288
#define INN_KITCHEN_WORLD_X 656
#define INN_KITCHEN_WORLD_Y 1272
#define INN_KITCHEN_AUNT_WORLD_X 576
#define INN_KITCHEN_AUNT_WORLD_Y 1088
#define INN_KITCHEN_TABLE_WORLD_X 656
#define INN_KITCHEN_TABLE_WORLD_Y 1132
#define INN_STORAGE_ROOM_EXIT_WORLD_X 416
#define INN_STORAGE_ROOM_EXIT_WORLD_Y 400
#define INN_AUNT_ROOM_EXIT_WORLD_X 1200
#define INN_AUNT_ROOM_EXIT_WORLD_Y 1128
#define INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_X 1152
#define INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_Y 384
#define INN_KITCHEN_EXIT_WORLD_X 688
#define INN_KITCHEN_EXIT_WORLD_Y 1288
#define INN_STORAGE_HALL_RETURN_WORLD_X 1296
#define INN_STORAGE_HALL_RETURN_WORLD_Y 1340
#define INN_AUNT_ROOM_HALL_RETURN_WORLD_X 1456
#define INN_AUNT_ROOM_HALL_RETURN_WORLD_Y 1404
/* 李逍遥卧室当前先稳定回到大厅安全锚点，避免门口承接仍残留的卡死问题。 */
#define INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_X INN_HALL_WORLD_X
#define INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_Y INN_HALL_WORLD_Y
#define INN_KITCHEN_HALL_RETURN_WORLD_X 1024
#define INN_KITCHEN_HALL_RETURN_WORLD_Y 1488
#define INN_AUNT_WAIT_WORLD_X 1104
#define INN_AUNT_WAIT_WORLD_Y 1626
#define INN_AUNT_DOOR_WORLD_X 1360
#define INN_AUNT_DOOR_WORLD_Y 1448
#define INN_UPSTAIRS_STAIR_WORLD_X 1168
#define INN_UPSTAIRS_STAIR_WORLD_Y 1372
#define INN_DOWNSTAIRS_STAIR_WORLD_X 1264
#define INN_DOWNSTAIRS_STAIR_WORLD_Y 1456
#define INN_DRUNK_DOOR_WORLD_X 1088
#define INN_DRUNK_DOOR_WORLD_Y 1576
#define INN_HALL_OUTSIDE_TRIGGER_WORLD_X 1008
#define INN_HALL_OUTSIDE_TRIGGER_WORLD_Y 1680
#define INN_OUTSIDE_WORLD_X 992
#define INN_OUTSIDE_WORLD_Y 1680
#define INN_OUTSIDE_INN_DOOR_WORLD_X 992
#define INN_OUTSIDE_INN_DOOR_WORLD_Y 1680
#define INN_ROOM_POS_X 34
#define INN_ROOM_POS_Y 64
#define INN_CORRIDOR_POS_X 80
#define INN_CORRIDOR_POS_Y 72
#define INN_STAIRS_POS_X 78
#define INN_STAIRS_POS_Y 64
#define INN_HALL_POS_X 120
#define INN_HALL_POS_Y 72
#define INN_STAIRS_AREA_DIST 56
#define INN_PLAYER_MOVE_REPEAT 4
#define INN_SIDE_ROOM_TRIGGER_DIST 24
#define INN_INTERACT_RADIUS_X 10
#define INN_INTERACT_RADIUS_Y 8
#define INN_COLLIDE_RADIUS_X 7
#define INN_COLLIDE_RADIUS_Y 7
#define STORY_FLAG_NUDGE_DONE 0x0001
#define STORY_FLAG_HALL_DONE 0x0002
#define STORY_FLAG_TASK_DONE 0x0004
#define STORY_FLAG_SERVE_PROMPT_DONE 0x0008
#define STORY_FLAG_SERVE_LEADER_DONE 0x0010
#define STORY_FLAG_SERVE_ROOM_DONE 0x0020
#define STORY_FLAG_SERVE_DONE 0x0040
#define STORY_FLAG_DRUNK_DONE 0x0080
#define STORY_FLAG_SHRIMP_DONE 0x0100
#define STORY_FLAG_LINGER_DONE 0x0200
#define STORY_FLAG_KITCHEN_HELP_READY 0x0400
#define STORY_FLAG_SERVE_TABLE_READY 0x0800
#define TASK_ITEM_WINE 0x01
#define TASK_ITEM_SHRIMP 0x02
#define INN_OBJECT_AUNT 0
#define INN_OBJECT_LEADER 1
#define INN_OBJECT_LACKEY 2
#define INN_OBJECT_FOOD_LACKEY 3
#define INN_OBJECT_DRUNK 4
#define INN_SEGMENT_NUDGE 0
#define INN_SEGMENT_HALL 1
#define INN_SEGMENT_TASK 2
#define INN_SEGMENT_SERVE 3
#define INN_SEGMENT_DRUNK 4
#define INN_SEGMENT_SHRIMP 5
#define INN_SEGMENT_LINGER 6
#define INN_SCRIPT_END 0
#define INN_SCRIPT_IF_FLAG 1
#define INN_SCRIPT_SET_FLAG 2
#define INN_SCRIPT_SET_OBJECT_VISIBLE 3
#define INN_SCRIPT_SET_OBJECT_DIR 4
#define INN_SCRIPT_SET_AREA 5
#define INN_SCRIPT_START_SEGMENT 6
#define INN_SCRIPT_SET_TASK_ITEM 7
#define INN_SCRIPT_SET_TASK_CASH 8
#define INN_SCRIPT_START_DIALOG_SOURCE 9
#define INN_SCRIPT_START_DRUNK_REPEAT 10
#define INN_SCRIPT_ID_RESET 0
#define INN_SCRIPT_ID_TRIGGER_ROOM 1
#define INN_SCRIPT_ID_TRIGGER_HALL 2
#define INN_SCRIPT_ID_FINISH_HALL 3
#define INN_SCRIPT_ID_FINISH_TASK 4
#define INN_SCRIPT_ID_FINISH_SERVE 5
#define INN_SCRIPT_ID_FINISH_DRUNK 6
#define INN_SCRIPT_ID_FINISH_SHRIMP 7
#define INN_SCRIPT_ID_FINISH_LINGER 8
#define INN_SCRIPT_ID_TRIGGER_STORAGE 9
#define INN_SCRIPT_ID_TRIGGER_KITCHEN 10
#define INN_SCRIPT_ID_TRIGGER_AUNT 11
#define INN_SCRIPT_COUNT_RESET 27
#define INN_SCRIPT_COUNT_TRIGGER_ROOM 4
#define INN_SCRIPT_COUNT_TRIGGER_HALL 28
#define INN_SCRIPT_COUNT_FINISH_HALL 13
#define INN_SCRIPT_COUNT_FINISH_TASK 3
#define INN_SCRIPT_COUNT_FINISH_SERVE 19
#define INN_SCRIPT_COUNT_FINISH_DRUNK 5
#define INN_SCRIPT_COUNT_FINISH_SHRIMP 8
#define INN_SCRIPT_COUNT_FINISH_LINGER 7
#define INN_SCRIPT_COUNT_TRIGGER_STORAGE 7
#define INN_SCRIPT_COUNT_TRIGGER_KITCHEN 7
#define INN_SCRIPT_COUNT_TRIGGER_AUNT 7
#define PAL_SCENE_COUNT 10
#define PAL_SCENE_ROOM_INTRO 0
#define PAL_SCENE_ROOM_NUDGE 1
#define PAL_SCENE_STORAGE_ROOM 2
#define PAL_SCENE_AUNT_ROOM 3
#define PAL_SCENE_PLAYER_ROOM 4
#define PAL_SCENE_KITCHEN 5
#define PAL_SCENE_CORRIDOR 6
#define PAL_SCENE_STAIRS 7
#define PAL_SCENE_HALL 8
#define PAL_SCENE_OUTSIDE 9
#define PAL_HALL_VARIANT_COUNT 17
#define PAL_HALL_VARIANT_NORMAL_0 0
#define PAL_HALL_VARIANT_WEST_0 8
#define PAL_HALL_VARIANT_OUTSIDE 16
#define PAL_SAVE_SCENE_NONE -1
#define PAL_SCRIPT_NONE -1
#define PAL_ENTER_SCRIPT_NONE 0
#define PAL_ENTER_SCRIPT_CUSTOM 1
#define PAL_ENTER_SCRIPT_ORIGINAL 2
#define PAL_SCENE_WALK_ROOM 0
#define PAL_SCENE_WALK_HALL 1
#define PAL_ROOM_ASSET_INTRO 0
#define PAL_ROOM_ASSET_NUDGE 1
#define PAL_ROOM_ASSET_STORAGE 2
#define PAL_ROOM_ASSET_AUNT 3
#define PAL_ROOM_ASSET_KITCHEN 4
#define PAL_RES_NONE 0
#define PAL_RES_SPLASH_UP 1
#define PAL_RES_SPLASH_DOWN 2
#define PAL_RES_MENU_BG 3
#define PAL_RES_TITLE 4
#define PAL_RES_TITLE_MASK 5
#define PAL_RES_KITCHEN_SERVE 6
#define PAL_RES_KITCHEN_SERVE_MASK 7
#define PAL_RES_STORY_FACES 8
#define PAL_RES_STORY_FACES_MASK 9
#define PAL_RES_STORY_ACTOR 10
#define PAL_RES_STORY_ACTOR_MASK 11
#define PAL_RES_STORY_ACTOR_193 12
#define PAL_RES_STORY_ACTOR_193_MASK 13
#define PAL_RES_STORY_ACTOR_627 14
#define PAL_RES_STORY_ACTOR_627_MASK 15
#define PAL_RES_INN_NPC 16
#define PAL_RES_INN_NPC_MASK 17
#define PAL_RES_ROOM_INTRO_PAN 18
#define PAL_RES_ROOM_NUDGE_PAN 19
#define PAL_RES_STORAGE_ROOM_PAN 20
#define PAL_RES_AUNT_ROOM_PAN 21
#define PAL_RES_CORRIDOR_ROOM_LEFT_PAN 22
#define PAL_RES_OUTSIDE_PAN 23
#define PAL_RES_HALL_REWARD_PAN 24
#define PAL_RES_HALL_REWARD_WEST_PAN 25
#define PAL_RES_HALL_TASK_PAN 26
#define PAL_RES_HALL_TASK_WEST_PAN 27
#define PAL_RES_HALL_SERVE_PAN 28
#define PAL_RES_HALL_SERVE_WEST_PAN 29
#define PAL_RES_HALL_DRUNK_PAN 30
#define PAL_RES_HALL_DRUNK_WEST_PAN 31
#define PAL_RES_HALL_SHRIMP_PAN 32
#define PAL_RES_HALL_SHRIMP_WEST_PAN 33
#define PAL_RES_HALL_LINGER_LEADER_PAN 34
#define PAL_RES_HALL_LINGER_LEADER_WEST_PAN 35
#define PAL_RES_HALL_LINGER_LACKEY_PAN 36
#define PAL_RES_HALL_LINGER_LACKEY_WEST_PAN 37
#define PAL_RES_HALL_LINGER_FOOD_PAN 38
#define PAL_RES_HALL_LINGER_FOOD_WEST_PAN 39
#define PAL_RES_ROOM_INTRO_WALK_MASK 40
#define PAL_RES_ROOM_NUDGE_WALK_MASK 41
#define PAL_RES_STORAGE_ROOM_WALK_MASK 42
#define PAL_RES_AUNT_ROOM_WALK_MASK 43
#define PAL_RES_CORRIDOR_ROOM_LEFT_WALK_MASK 44
#define PAL_RES_HALL_WALK_MASK 45
#define PAL_RES_HALL_WEST_WALK_MASK 46
#define PAL_RES_OUTSIDE_WALK_MASK 47
#define PAL_RES_STORY_SEQ 48
#define PAL_RES_INTRO_OVERLAY 49
#define PAL_RES_INTRO_OVERLAY_MASK 50
#define PAL_RES_NUDGE_OVERLAY 51
#define PAL_RES_NUDGE_OVERLAY_MASK 52
#define PAL_RES_HALL_OVERLAY 53
#define PAL_RES_HALL_OVERLAY_MASK 54
#define PAL_RES_TASK_OVERLAY 55
#define PAL_RES_TASK_OVERLAY_MASK 56
#define PAL_RES_COUNT 57
#define PAL_SCENE_TRANSFER_COUNT 11
#define PAL_TRANSFER_HIT_RECT 0
#define PAL_TRANSFER_HIT_DIST2 1
#define PAL_TRANSFER_TARGET_ANCHOR 0
#define PAL_TRANSFER_TARGET_WORLD 1
#define PAL_TRANSFER_KEEP_DIR -1
#define PAL_SCENE_AUTO_TRIGGER_COUNT 2
#define PAL_AUTO_ACTION_START_NEXT_STORY 0
#define PAL_TRIGGER_TARGET_COUNT 21
#define PAL_TRIGGER_AREA_ANY_HALL -2
#define PAL_TRIGGER_SPACE_ROOM 0
#define PAL_TRIGGER_SPACE_HALL 1
#define PAL_TRIGGER_TARGET_POINT 0
#define PAL_TRIGGER_TARGET_OBJECT 1
#define PAL_TRIGGER_TARGET_AUNT_DYNAMIC 2
#define PAL_TRIGGER_LABEL_BED 0
#define PAL_TRIGGER_LABEL_ROOM_DOOR 1
#define PAL_TRIGGER_LABEL_STAIRS 2
#define PAL_TRIGGER_LABEL_AUNT 3
#define PAL_TRIGGER_LABEL_DRUNK 4
#define PAL_TRIGGER_LABEL_KITCHEN 5
#define PAL_TRIGGER_LABEL_LEADER 6
#define PAL_TRIGGER_LABEL_LACKEY 7
#define PAL_TRIGGER_LABEL_STORAGE_DOOR 8
#define PAL_TRIGGER_LABEL_AUNT_ROOM_INSIDE 9
#define PAL_TRIGGER_LABEL_AUNT_ROOM_DOOR 10
#define PAL_TRIGGER_LABEL_PLAYER_ROOM_DOOR 11
#define PAL_TRIGGER_LABEL_KITCHEN_DOOR 12
#define PAL_TRIGGER_LABEL_KITCHEN_AUNT 13
#define PAL_TRIGGER_LABEL_KITCHEN_TABLE 14
#define PAL_TRIGGER_LABEL_INN_DOOR 15
#define PAL_TRIGGER_LABEL_OUTSIDE 16
#define PAL_TRIGGER_LABEL_LACKEY_A 17
#define PAL_TRIGGER_LABEL_LACKEY_B 18
#define PAL_RES_KIND_NONE 0
#define PAL_RES_KIND_P2_SCREEN 1
#define PAL_RES_KIND_P2_SURFACE 2
#define PAL_RES_KIND_RAW 3
#define PAL_RES_KIND_BITMASK 4
#define PAL_RESOURCE_DESC_LIST(X) \
    X(PAL_RES_NONE, "", PAL_RES_KIND_NONE, 0, 0, 0) \
    X(PAL_RES_SPLASH_UP, "splash_up.p2", PAL_RES_KIND_P2_SCREEN, SCREEN_W, SCREEN_H, SCREEN_BYTES_P2) \
    X(PAL_RES_SPLASH_DOWN, "splash_down.p2", PAL_RES_KIND_P2_SCREEN, SCREEN_W, SCREEN_H, SCREEN_BYTES_P2) \
    X(PAL_RES_MENU_BG, "menu_bg.p2", PAL_RES_KIND_P2_SCREEN, SCREEN_W, SCREEN_H, SCREEN_BYTES_P2) \
    X(PAL_RES_TITLE, "title.p4", PAL_RES_KIND_RAW, TITLE_P4_W, TITLE_P4_H, TITLE_P4_BYTES) \
    X(PAL_RES_TITLE_MASK, "title_mask.p4", PAL_RES_KIND_RAW, TITLE_P4_W, TITLE_P4_H, TITLE_P4_BYTES) \
    X(PAL_RES_KITCHEN_SERVE, "kitchen_serve.p4", PAL_RES_KIND_RAW, KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_BYTES) \
    X(PAL_RES_KITCHEN_SERVE_MASK, "kitchen_serve_mask.p4", PAL_RES_KIND_RAW, KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_BYTES) \
    X(PAL_RES_STORY_FACES, "story_faces.p4", PAL_RES_KIND_RAW, STORY_FACE_W, STORY_FACE_H, STORY_FACE_BYTES) \
    X(PAL_RES_STORY_FACES_MASK, "story_faces_mask.p4", PAL_RES_KIND_RAW, STORY_FACE_W, STORY_FACE_H, STORY_FACE_BYTES) \
    X(PAL_RES_STORY_ACTOR, "story_actor.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_STORY_ACTOR_MASK, "story_actor_mask.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_STORY_ACTOR_193, "story_actor_193.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_STORY_ACTOR_193_MASK, "story_actor_193_mask.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_STORY_ACTOR_627, "story_actor_627.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_STORY_ACTOR_627_MASK, "story_actor_627_mask.p4", PAL_RES_KIND_RAW, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_BYTES) \
    X(PAL_RES_INN_NPC, "inn_npc.p4", PAL_RES_KIND_RAW, INN_NPC_W, INN_NPC_H, INN_NPC_BYTES) \
    X(PAL_RES_INN_NPC_MASK, "inn_npc_mask.p4", PAL_RES_KIND_RAW, INN_NPC_W, INN_NPC_H, INN_NPC_BYTES) \
    X(PAL_RES_ROOM_INTRO_PAN, "room_intro_hub_big.p2", PAL_RES_KIND_P2_SURFACE, ROOM_INTRO_PAN_W, ROOM_INTRO_PAN_H, ((ROOM_INTRO_PAN_W + 3) / 4) * ROOM_INTRO_PAN_H) \
    X(PAL_RES_ROOM_NUDGE_PAN, "room_nudge_hub_big.p2", PAL_RES_KIND_P2_SURFACE, ROOM_NUDGE_PAN_W, ROOM_NUDGE_PAN_H, ((ROOM_NUDGE_PAN_W + 3) / 4) * ROOM_NUDGE_PAN_H) \
    X(PAL_RES_STORAGE_ROOM_PAN, "storage_room_big.p2", PAL_RES_KIND_P2_SURFACE, STORAGE_ROOM_PAN_W, STORAGE_ROOM_PAN_H, ((STORAGE_ROOM_PAN_W + 3) / 4) * STORAGE_ROOM_PAN_H) \
    X(PAL_RES_AUNT_ROOM_PAN, "aunt_room_big.p2", PAL_RES_KIND_P2_SURFACE, AUNT_ROOM_PAN_W, AUNT_ROOM_PAN_H, ((AUNT_ROOM_PAN_W + 3) / 4) * AUNT_ROOM_PAN_H) \
    X(PAL_RES_CORRIDOR_ROOM_LEFT_PAN, "corridor_room_left_big.p2", PAL_RES_KIND_P2_SURFACE, CORRIDOR_ROOM_LEFT_PAN_W, CORRIDOR_ROOM_LEFT_PAN_H, ((CORRIDOR_ROOM_LEFT_PAN_W + 3) / 4) * CORRIDOR_ROOM_LEFT_PAN_H) \
    X(PAL_RES_OUTSIDE_PAN, "outside_hub_big.p2", PAL_RES_KIND_P2_SURFACE, OUTSIDE_PAN_W, OUTSIDE_PAN_H, ((OUTSIDE_PAN_W + 3) / 4) * OUTSIDE_PAN_H) \
    X(PAL_RES_HALL_REWARD_PAN, "hall_reward_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_REWARD_WEST_PAN, "hall_reward_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_TASK_PAN, "hall_task_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_TASK_WEST_PAN, "hall_task_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_SERVE_PAN, "hall_serve_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_SERVE_WEST_PAN, "hall_serve_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_DRUNK_PAN, "hall_drunk_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_DRUNK_WEST_PAN, "hall_drunk_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_SHRIMP_PAN, "hall_shrimp_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_SHRIMP_WEST_PAN, "hall_shrimp_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_LINGER_LEADER_PAN, "hall_linger_leader_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_LINGER_LEADER_WEST_PAN, "hall_linger_leader_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_LINGER_LACKEY_PAN, "hall_linger_lackey_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_LINGER_LACKEY_WEST_PAN, "hall_linger_lackey_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_HALL_LINGER_FOOD_PAN, "hall_linger_food_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_PAN_W, HALL_PAN_H, ((HALL_PAN_W + 3) / 4) * HALL_PAN_H) \
    X(PAL_RES_HALL_LINGER_FOOD_WEST_PAN, "hall_linger_food_west_hub_big.p2", PAL_RES_KIND_P2_SURFACE, HALL_WEST_PAN_W, HALL_WEST_PAN_H, ((HALL_WEST_PAN_W + 3) / 4) * HALL_WEST_PAN_H) \
    X(PAL_RES_ROOM_INTRO_WALK_MASK, "room_intro_walk_mask.bin", PAL_RES_KIND_BITMASK, ROOM_INTRO_MASK_W, ROOM_INTRO_MASK_H, (long)((ROOM_INTRO_MASK_W * ROOM_INTRO_MASK_H + 7) / 8)) \
    X(PAL_RES_ROOM_NUDGE_WALK_MASK, "room_nudge_walk_mask.bin", PAL_RES_KIND_BITMASK, ROOM_NUDGE_MASK_W, ROOM_NUDGE_MASK_H, (long)((ROOM_NUDGE_MASK_W * ROOM_NUDGE_MASK_H + 7) / 8)) \
    X(PAL_RES_STORAGE_ROOM_WALK_MASK, "storage_room_walk_mask.bin", PAL_RES_KIND_BITMASK, STORAGE_ROOM_MASK_W, STORAGE_ROOM_MASK_H, (long)((STORAGE_ROOM_MASK_W * STORAGE_ROOM_MASK_H + 7) / 8)) \
    X(PAL_RES_AUNT_ROOM_WALK_MASK, "aunt_room_walk_mask.bin", PAL_RES_KIND_BITMASK, AUNT_ROOM_MASK_W, AUNT_ROOM_MASK_H, (long)((AUNT_ROOM_MASK_W * AUNT_ROOM_MASK_H + 7) / 8)) \
    X(PAL_RES_CORRIDOR_ROOM_LEFT_WALK_MASK, "corridor_room_left_walk_mask.bin", PAL_RES_KIND_BITMASK, CORRIDOR_ROOM_LEFT_MASK_W, CORRIDOR_ROOM_LEFT_MASK_H, (long)((CORRIDOR_ROOM_LEFT_MASK_W * CORRIDOR_ROOM_LEFT_MASK_H + 7) / 8)) \
    X(PAL_RES_HALL_WALK_MASK, "hall_walk_mask.bin", PAL_RES_KIND_BITMASK, HALL_MASK_W, HALL_MASK_H, (long)((HALL_MASK_W * HALL_MASK_H + 7) / 8)) \
    X(PAL_RES_HALL_WEST_WALK_MASK, "hall_west_walk_mask.bin", PAL_RES_KIND_BITMASK, HALL_WEST_MASK_W, HALL_WEST_MASK_H, (long)((HALL_WEST_MASK_W * HALL_WEST_MASK_H + 7) / 8)) \
    X(PAL_RES_OUTSIDE_WALK_MASK, "outside_walk_mask.bin", PAL_RES_KIND_BITMASK, OUTSIDE_MASK_W, OUTSIDE_MASK_H, (long)((OUTSIDE_MASK_W * OUTSIDE_MASK_H + 7) / 8)) \
    X(PAL_RES_STORY_SEQ, "story_seq.p2", PAL_RES_KIND_P2_SCREEN, SCREEN_W, SCREEN_H, SCREEN_BYTES_P2) \
    X(PAL_RES_INTRO_OVERLAY, "intro_overlay.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_INTRO_OVERLAY_MASK, "intro_overlay_mask.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_NUDGE_OVERLAY, "nudge_overlay.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_NUDGE_OVERLAY_MASK, "nudge_overlay_mask.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_HALL_OVERLAY, "hall_overlay.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_HALL_OVERLAY_MASK, "hall_overlay_mask.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_TASK_OVERLAY, "task_overlay.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES) \
    X(PAL_RES_TASK_OVERLAY_MASK, "task_overlay_mask.p4", PAL_RES_KIND_RAW, SCREEN_W, SCREEN_H, SCREEN_BYTES)
struct AppState
{
    int running;
    int frame;
    int image_ready;
    int image_error;
    int phase;
    int img_pos;
    int title_height;
    int fade_level;
    long decode_len;
    int sample0;
    int sample1;
    int sample2;
    char start_ms;
    int debug_loop_once;
    int debug_count_once;
    int lit0;
    int lit1;
    int lit2;
    int lit3;
    int crane_x[9];
    int crane_y[9];
    int crane_f[9];
    int crane_scale_num[9];
    int crane_scale_den[9];
    int crane_speed[9];
    int menu_sel;
    int logo_frame;
    int logo_hold;
    int branch_sel;
    int branch_fade;
    int dream_frame;
    int story_frame;
};

struct SaveHeader
{
    int slot;
    int saved_times;
    int view_x;
    int view_y;
    int party_members;
    int scene_num;
    int palette_offset;
};

/* 当前先把客栈运行时里最常变的场景/主角/自动移动状态集中起来，
 * 后续再继续把对象、脚本和 scene 数据逐步抽离。 */
struct PalRuntime
{
    int area;
    int pos_x;
    int pos_y;
    int world_x;
    int world_y;
    int actor_dir;
    int actor_frame;
    int actor_moving;
    int stair_auto_steps;
    int stair_auto_dir;
    int stair_trigger_lock;
    int stair_start_x;
    int stair_start_y;
    int stair_target_x;
    int stair_target_y;
    int auto_walk_active;
    int auto_walk_target_x;
    int auto_walk_target_y;
    int auto_walk_final_dir;
    int loaded_hall_pan_key;
    int loaded_scene_walk_mask_key;
    int scene_transition_lock;
};

#define PAL_SCRIPT_DONE        0
#define PAL_SCRIPT_CONTINUE    1
#define PAL_SCRIPT_WAIT_FRAME  2
#define PAL_SCRIPT_WAIT_DIALOG 3
#define PAL_SCRIPT_UNSUPPORTED 4

#define PAL_DIALOG_RENDER_BRANCH   0
#define PAL_DIALOG_RENDER_IN_PLACE 1
#define PAL_DIALOG_RENDER_SERVE_ROOM 2
#define PAL_DIALOG_RENDER_KITCHEN  3

#define PALMSG_PAGE_BUF_BYTES 512

#define PAL_READY_SCAN_TRANSFER 0
#define PAL_READY_SCAN_AUTO     1

#define PAL_DIALOG_SOURCE_GUEST_LEFT   100
#define PAL_DIALOG_SOURCE_GUEST_RIGHT  101
#define PAL_DIALOG_SOURCE_KITCHEN_AUNT 102
#define PAL_DIALOG_SOURCE_INTRO        103

/* 客栈验证阶段先收束最小事件对象运行时状态。
 * 当前只覆盖显隐、朝向、位置和入退场运动，后续再补 trigger / auto script pc。 */
#define NPC_PATH_MAX 32

struct PalEventObject
{
    int visible;
    int direction;
    int x;
    int y;
    int target_x;
    int target_y;
    int path_wx[NPC_PATH_MAX];
    int path_wy[NPC_PATH_MAX];
    int path_len;
    int path_idx;
    int motion_dir;
    int trigger_pc;
    int auto_pc;
    int idle_trigger;
    int idle_auto;
};

struct PalScriptEntry
{
    int opcode;
    int a;
    int b;
    int c;
};

struct PalScene
{
    int save_scene_num;
    int area;
    int enter_script_kind;
    int enter_script_id;
    int trigger_script_id;
    int object_begin;
    int object_count;
    int anchor_pos_x;
    int anchor_pos_y;
    int anchor_world_x;
    int anchor_world_y;
    int view_min_x;
    int view_max_x;
    int view_min_y;
    int view_max_y;
    int fallback_world_x;
    int fallback_world_y;
    int walk_domain;
    int room_asset_kind;
    int mask_min_x;
    int mask_min_y;
    int mask_w;
    int mask_h;
    int walk_mask_res_id;
    int pan_view_x;
    int pan_view_y;
    int pan_w;
    int pan_h;
    int pan_res_id;
};

struct PalHallPanVariant
{
    int cache_key;
    int pan_view_x;
    int pan_view_y;
    int pan_w;
    int pan_h;
    int pan_res_id;
};

struct PalSceneTransfer
{
    int from_area;
    int hit_kind;
    int trigger_x;
    int trigger_y;
    int hit_arg0;
    int hit_arg1;
    int required_flags_set;
    int required_flags_clear;
    int to_area;
    int target_mode;
    int target_world_x;
    int target_world_y;
    int actor_dir;
};

struct PalSceneAutoTrigger
{
    int area;
    int hit_kind;
    int trigger_x;
    int trigger_y;
    int hit_arg0;
    int hit_arg1;
    int required_flags_set;
    int required_flags_clear;
    int action;
};

struct PalTriggerTarget
{
    int area_match;
    int required_flags_set;
    int required_flags_clear;
    int target_kind;
    int target_space;
    int target_a;
    int target_b;
    int label_id;
};

struct PalDialogState
{
    int active;
    int render_mode;
    int source_segment;
    int step;
    int variant;
    int last_step;
    int key_lock;
    int frame_idx;
    int overlay_res_id;
    int overlay_mask_res_id;
    int overlay_index;
    int top;
    int face_id;
    addr speaker;
    addr line0;
    addr line1;
    addr line2;
    addr line3;
};

struct AppState g_app;
struct PalRuntime g_pal_runtime;
struct PalDialogState g_pal_dialog;
struct PalEventObject g_pal_event_objects[INN_OBJECT_COUNT];
struct PalScene g_pal_scenes[PAL_SCENE_COUNT];
struct PalHallPanVariant g_pal_hall_pan_variants[PAL_HALL_VARIANT_COUNT];
struct PalSceneTransfer g_pal_scene_transfers[PAL_SCENE_TRANSFER_COUNT];
struct PalSceneAutoTrigger g_pal_scene_auto_triggers[PAL_SCENE_AUTO_TRIGGER_COUNT];
struct PalTriggerTarget g_pal_trigger_targets[PAL_TRIGGER_TARGET_COUNT];
struct PalScriptEntry g_inn_script_reset[INN_SCRIPT_COUNT_RESET];
struct PalScriptEntry g_inn_script_trigger_room[INN_SCRIPT_COUNT_TRIGGER_ROOM];
struct PalScriptEntry g_inn_script_trigger_hall[INN_SCRIPT_COUNT_TRIGGER_HALL];
struct PalScriptEntry g_inn_script_finish_hall[INN_SCRIPT_COUNT_FINISH_HALL];
struct PalScriptEntry g_inn_script_finish_task[INN_SCRIPT_COUNT_FINISH_TASK];
struct PalScriptEntry g_inn_script_finish_serve[INN_SCRIPT_COUNT_FINISH_SERVE];
struct PalScriptEntry g_inn_script_finish_drunk[INN_SCRIPT_COUNT_FINISH_DRUNK];
struct PalScriptEntry g_inn_script_finish_shrimp[INN_SCRIPT_COUNT_FINISH_SHRIMP];
struct PalScriptEntry g_inn_script_finish_linger[INN_SCRIPT_COUNT_FINISH_LINGER];
struct PalScriptEntry g_inn_script_trigger_storage[INN_SCRIPT_COUNT_TRIGGER_STORAGE];
struct PalScriptEntry g_inn_script_trigger_kitchen[INN_SCRIPT_COUNT_TRIGGER_KITCHEN];
struct PalScriptEntry g_inn_script_trigger_aunt[INN_SCRIPT_COUNT_TRIGGER_AUNT];
char g_palette_buf[1536];
char g_gray_palette[256];
char g_menu_gray_palette[256];
/* 故事分支帧当前已经展开成单屏 4bpp，实际只需一屏缓冲。 */
char g_chunk_buf[SCREEN_BYTES];
char g_fade_table[16 * 256];
char g_fade_white_table[16 * 256];
char g_fbp_down_buf[SCREEN_BYTES];
char g_screen_buf[SCREEN_BYTES];
char g_story_face_buf[STORY_FACE_BYTES];
char g_story_face_mask_buf[STORY_FACE_BYTES];
char g_story_actor_buf[STORY_ACTOR_BYTES];
char g_story_actor_mask_buf[STORY_ACTOR_BYTES];
char g_kitchen_serve_buf[KITCHEN_SERVE_BYTES];
char g_kitchen_serve_mask_buf[KITCHEN_SERVE_BYTES];
char g_story_overlay_buf[SCREEN_BYTES];
char g_story_overlay_mask_buf[SCREEN_BYTES];
char g_inn_npc_buf[INN_OBJECT_COUNT * INN_NPC_BYTES];
char g_inn_npc_mask_buf[INN_OBJECT_COUNT * INN_NPC_BYTES];
char g_palmsg_page_buf[PALMSG_PAGE_BUF_BYTES];
char g_scene_pan_buf[HALL_PAN_MAX_BYTES];
char g_scene_walk_mask_buf[SCENE_WALK_MASK_MAX_BYTES];
char g_menu_new_mask[MENU_NEW_W * MENU_FONT_H];
char g_menu_old_mask[MENU_OLD_W * MENU_FONT_H];
char g_menu_arrow_mask[MENU_ARROW_W * MENU_FONT_H];
char g_menu_mask_capture_bg[MENU_MASK_CAPTURE_BYTES];
int g_yj1_left[321];
int g_yj1_right[321];
char g_yj1_value[321];
char g_yj1_leaf[321];
int g_story_hub_key_lock;
int g_intro_anim_key_lock;
int g_inn_nav_key_lock;
int g_inn_help_toggle_lock;
int g_inn_help_hidden;
int g_story_anim_start_frame;
int g_story_idle_frames;
int g_story_flags;
int g_task_items;
int g_task_cash;
int g_last_logged_phase;
int g_logged_source_palspr;
int g_logged_source_palmap;
int g_logged_source_palfbp;
int g_logged_source_palmsg;
int g_logged_source_palscr;
int g_scene_pan_content_h;
int g_logged_fallback_palmap;
int g_splash_fadeout_frame;
int g_splash_white_hold_frame;
int g_splash_ready_hold_frame;
int g_load_slot_sel;
int g_load_slot_key_lock;
int g_load_notice_code;
int g_load_notice_key_lock;
int g_save_notice_code;
int g_save_notice_key_lock;
int g_story_face_loaded_face_id;
int g_inn_npc_cache_frame_idx[INN_OBJECT_COUNT];
int g_chunk_buf_kind;

#define g_inn_area g_pal_runtime.area
#define g_inn_pos_x g_pal_runtime.pos_x
#define g_inn_pos_y g_pal_runtime.pos_y
#define g_inn_world_x g_pal_runtime.world_x
#define g_inn_world_y g_pal_runtime.world_y
#define g_inn_actor_dir g_pal_runtime.actor_dir
#define g_inn_actor_frame g_pal_runtime.actor_frame
#define g_inn_actor_moving g_pal_runtime.actor_moving
#define g_inn_stair_auto_steps g_pal_runtime.stair_auto_steps
#define g_inn_stair_auto_dir g_pal_runtime.stair_auto_dir
#define g_inn_stair_trigger_lock g_pal_runtime.stair_trigger_lock
#define g_inn_stair_start_x g_pal_runtime.stair_start_x
#define g_inn_stair_start_y g_pal_runtime.stair_start_y
#define g_inn_stair_target_x g_pal_runtime.stair_target_x
#define g_inn_stair_target_y g_pal_runtime.stair_target_y
#define g_inn_auto_walk_active g_pal_runtime.auto_walk_active
#define g_inn_auto_walk_target_x g_pal_runtime.auto_walk_target_x
#define g_inn_auto_walk_target_y g_pal_runtime.auto_walk_target_y
#define g_inn_auto_walk_final_dir g_pal_runtime.auto_walk_final_dir
#define g_loaded_hall_pan_key g_pal_runtime.loaded_hall_pan_key
#define g_loaded_scene_walk_mask_key g_pal_runtime.loaded_scene_walk_mask_key
#define g_inn_scene_transition_lock g_pal_runtime.scene_transition_lock
#define INN_OBJ(i) g_pal_event_objects[(i)]

#define LAVAX_U16(v) ((v) < 0 ? (v) + 65536 : (v))

/* 在屏幕缓冲区写入单个像素 */
void put_screen_pixel(int x, int y, int color);
/* 在屏幕缓冲区填充矩形区域 */
void fill_screen_rect(int x0, int y0, int x1, int y1, int color);
/* 在屏幕缓冲区填充一个 45 度菱形 */
void fill_screen_diamond(int cx, int cy, int radius_x, int radius_y, int color);
/* 用指定颜色清空屏幕缓冲区 */
void clear_screen_buf(int color);
/* 将打包格式的屏幕数据复制到屏幕缓冲 */
void copy_packed_screen(char *srcbuf);
/* 构建淡入淡出查找表 */
void build_fade_byte_table();
/* 加载所有预处理素材资源 */
int load_prebaked_assets();
/* 检查文件是否存在（可读） */
int check_file_exists(char *filename);
/* 通过 resource id 获取当前资源文件名 */
char *pal_resource_filename(int res_id);
/* 统一资源描述：类型、尺寸、每单元字节数 */
int pal_resource_kind(int res_id);
int pal_resource_width(int res_id);
int pal_resource_height(int res_id);
long pal_resource_unit_bytes(int res_id);
/* 检查 resource id 对应文件是否存在 */
int check_resource_exists(int res_id);
/* 加载 P2 格式全屏图片（精确屏幕尺寸） */
int load_raw_p2_exact(char *filename, char *dst);
/* 从文件精确读取指定字节数到缓冲区；bytes 可能超过 16 位 int */
int load_raw_exact(char *filename, char *dst, long bytes);
/* 加载 P2 格式图片到指定大小的表面 */
int load_raw_p2_surface(char *filename, char *dst, int width, int height);
/* 从文件指定偏移精确读取固定字节数 */
int load_raw_exact_offset(char *filename, long offset, char *dst, long bytes);
/* 从当前文件读取一个 little-endian 32 位值 */
long read_file_le32(LAVA_FILE_HANDLE fp);
/* 在固定记录的 .IDX 中查找一个资源 */
int pal_asset_find_in_index(char *idx_name, int asset_id, long *offset, long *length);
/* 从 PALSPR 包按 unit 读取一段固定尺寸资源 */
int load_palspr_asset_unit_index(int asset_id, int unit_idx, char *dst, long bytes);
int palspr_asset_id_for_res(int res_id);
int load_palmap_asset_p2_surface(int asset_id, char *dst, int width, int height);
int palmap_pan_asset_id_for_res(int res_id);
int load_palmap_asset_exact(int asset_id, char *dst, long bytes);
int palmap_walk_asset_id_for_res(int res_id);
int palfbp_asset_id_for_res(int res_id);
int load_palfbp_asset_p2_screen_unit(int asset_id, int unit_idx, char *dst);
int load_palfbp_screen_frame(int asset_id, int frame, int invert);
int check_palfbp_asset_exists(int asset_id);
int read_file_le16(LAVA_FILE_HANDLE fp);
int read_file_u16_into(LAVA_FILE_HANDLE fp, int *out);
int run_palscr_sequence_asset(char *tag, int asset_id, int count);
int read_palscr_instruction_asset(int asset_id, int pc, int *op, int *a, int *b, int *c);
int pal_run_autoscript_instruction(int obj_id, int op, int a, int b, int c);
int load_palmsg_dialog_asset(int asset_id, struct PalDialogState *dialog);
int palmsg_asset_id_for_segment_step(int segment, int step);
/* 把当前 story actor resource id 映射到资源包 asset id */
int current_story_actor_asset_id();
int current_story_actor_mask_asset_id();
/* 通过 resource id 读取完整资源 / 局部切片 / p2 大图 */
int load_resource_p2_exact(int res_id, char *dst);
int load_resource_exact(int res_id, char *dst, long bytes);
int load_resource_exact_offset(int res_id, long offset, char *dst, long bytes);
int load_resource_p2_surface(int res_id, char *dst, int width, int height);
/* 按统一资源描述读取整资源、指定单元或 surface */
int load_resource_unit(int res_id, char *dst);
int load_resource_unit_index(int res_id, int unit_idx, char *dst);
int load_resource_surface_auto(int res_id, char *dst);
/* 从底部扫描大图的有效内容高度 */
int scan_pan_content_height(char *src, int width, int height);
/* 加载 Logo 动画的指定帧 */
int load_logo_frame(int frame);
/* 绘制 Logo 动画画面 */
void draw_logo_screen();
/* 加载梦境动画的指定帧 */
int load_dream_frame(int frame);
/* 绘制梦境动画画面 */
void draw_dream_screen();
/* 检测开场动画的跳过按键（回车） */
int intro_anim_skip_pressed();
/* 加载故事分支画面的指定帧 */
int load_story_branch_frame(int frame);
/* 加载指定页的全屏 overlay 资源 */
int load_story_overlay_frame(int res_id, int frame, char *dst);
/* 解析当前故事 overlay 帧号（用于首幕页内动画） */
int resolve_story_overlay_frame(int frame);
/* 解析故事分支帧号（处理特殊动画帧替换） */
int resolve_story_branch_frame(int frame);
/* 获取当前主角走出动画的帧索引 */
int current_intro_walkout_frame();
/* 获取当前婶婶走出动画的帧索引 */
int current_intro_aunt_walkout_frame();
/* 设置当前故事分支画面帧 */
void set_story_branch_frame(int frame);
/* 确保主菜单背景已加载到共享单屏缓存 */
int ensure_menu_bg_loaded();
/* Splash 阶段从共享 NPC 缓冲中取 crane 帧 */
char *splash_crane_small_ptr(int frame_idx);
char *splash_crane_mid_ptr(int frame_idx);
char *splash_crane_large_ptr(int frame_idx);
/* 绘制故事分支画面（带淡入淡出） */
void draw_story_branch_screen();
/* 在当前故事画面上叠加一张全屏 overlay/mask */
void draw_story_overlay_screen(int overlay_res_id, int mask_res_id, int frame);
/* 绘制故事对白框（支持头像、居中、上下位置） */
void draw_story_dialog_box(int top, int face_id, char *speaker, char *line0, char *line1, char *line2, char *line3);
/* 返回当前 intro 对话页编号 */
int current_intro_dialog_step();
/* 根据原版 enter 对话状态装入当前 intro 对话页；否则回退到 generated 版本 */
void load_story_intro_dialog_page();
/* 只为 scene1 首段对白提供一个很小的 msg id -> 文本查表，避免把 generated 函数体撑太大 */
char *scene1_dialog0_msg_text(int msg_id);
/* 绘制厨房桌上的酒菜小素材 */
void draw_kitchen_serve_sprite();
/* 绘制客房二桌上的酒菜小素材 */
void draw_aunt_room_serve_sprite();
/* 绘制操作提示框 */
void draw_story_hint_box(char *line0, char *line1);
/* 绘制当前区域名称标签 */
void draw_inn_area_badge(char *name);
/* 绘制任务状态信息框（物品和金钱） */
void draw_task_state_box();
/* 绘制事件触发提示框 */
void draw_inn_trigger_box();
void draw_inn_trigger_debug_box();
void draw_autoscript_objects();
void draw_inn_compass();
/* 切换客栈自由移动界面的辅助信息显示 */
void toggle_inn_help_overlay();
/* 绘制客栈主角精灵 */
void draw_inn_actor();
/* 绘制可行走区域覆盖层（预留空函数） */
void draw_inn_walkable_overlay();
/* 根据移动方向增量设置主角朝向 */
void set_inn_actor_dir_from_delta(int move_x, int move_y);
/* 从位打包缓冲区中读取指定位 */
int get_packed_bit(char *buf, long bit_index);
/* 获取当前场景 walk mask 的缓存 key */
int current_walk_mask_cache_key();
/* 获取当前场景 walk mask 的 resource id */
int current_walk_mask_res_id();
/* 当前 walk mask 是否采用 tile-half 编码 */
int current_walk_mask_uses_tile_half();
/* 获取当前场景 walk mask 的世界范围 */
void current_walk_mask_bounds(int *min_x, int *min_y, int *width, int *height);
/* 计算当前场景 walk mask 的字节数 */
long current_walk_mask_bytes();
/* 将世界坐标映射到原版 tile/half 单元 */
void world_to_tile_cell(int world_x, int world_y, int *tile_x, int *tile_y, int *half);
/* 确保当前场景 walk mask 已加载到共享缓冲 */
int ensure_current_walk_mask_loaded();
/* 获取当前房间的可行走遮罩 */
char *current_room_walk_mask();
/* 获取当前房间背景共用缓存的 key */
int current_room_pan_cache_key();
/* 获取当前房间背景资源 resource id */
int current_room_pan_res_id();
/* 获取当前房间的背景大图缓冲区 */
char *current_room_pan_buf();
/* 获取当前房间背景大图的有效内容高度 */
int current_room_pan_content_h();
/* 确保当前需要的房间背景已加载 */
int ensure_room_pan_loaded();
/* 计算当前应加载的大厅背景索引 */
int current_hall_pan_key();
int current_hall_story_pan_key();
int current_hall_linger_pan_key();
/* 确保当前需要的大厅背景已加载 */
int ensure_hall_pan_loaded();
/* 判断当前是否处于房间模式（大厅剧情未完成） */
int room_hub_mode();
/* 根据当前 area 取最小 scene 元数据索引；无对应项返回 -1 */
int pal_scene_idx_for_area(int area);
/* 获取当前房间类子场景的 PalScene 索引 */
int current_room_scene_idx();
/* 判断当前是否处于房门外走廊模式 */
int corridor_hub_mode();
/* 判断当前是否处于柴房模式 */
int storage_room_mode();
/* 判断当前是否处于李大娘卧室模式 */
int aunt_room_mode();
/* 判断当前是否处于李逍遥卧室模式 */
int player_room_mode();
/* 判断当前是否处于厨房模式 */
int kitchen_room_mode();
/* 判断当前是否处于客栈外模式 */
int outside_mode();
/* 判断当前是否处于任一室内房间模式 */
int indoor_room_mode();
/* 计算当前房间视口 X 坐标（世界坐标，含边界裁剪） */
int current_room_view_x();
/* 计算当前房间视口 Y 坐标（世界坐标，含边界裁剪） */
int current_room_view_y();
/* 将世界坐标转换为房间菱形瓦片坐标 */
void room_world_to_tile(int world_x, int world_y, int *tile_x, int *tile_y, int *half);
/* 检测主角是否站在房门触发区域 */
int room_door_trigger_hit();
/* 将房间世界坐标 X 转换为屏幕坐标 */
int room_world_to_screen_x(int world_x);
/* 将房间世界坐标 Y 转换为屏幕坐标 */
int room_world_to_screen_y(int world_y);
/* 检测房间世界坐标是否可行走 */
int room_walkable_world(int world_x, int world_y);
/* 绘制房间背景大图 */
void draw_room_pan_background();
/* 计算当前大厅视口 X 坐标（世界坐标，含边界裁剪） */
int current_hall_view_x();
/* 获取当前大厅类子场景的 PalScene 索引 */
int current_hall_scene_idx();
/* 获取当前场景的统一 PalScene 索引 */
int current_scene_idx();
/* 获取当前场景默认触发脚本 ID；无则返回 PAL_SCRIPT_NONE */
int current_scene_trigger_script_id();
/* 获取当前场景进入脚本 ID；无则返回 PAL_SCRIPT_NONE */
int current_scene_enter_script_id();
/* 获取当前场景进入脚本种类 */
int current_scene_enter_script_kind();
/* 获取当前场景对象范围起点 */
int current_scene_object_begin();
/* 获取当前场景对象范围数量 */
int current_scene_object_count();
/* 计算当前大厅视口 Y 坐标（世界坐标，含边界裁剪） */
int current_hall_view_y();
/* 判断当前大厅是否处于西侧扩展视口 */
int hall_west_mode();
/* 获取当前大厅背景资源的起始视口 X */
int current_hall_pan_view_x();
/* 获取当前大厅背景资源的起始视口 Y */
int current_hall_pan_view_y();
/* 获取当前大厅背景资源宽度 */
int current_hall_pan_width();
/* 将大厅世界坐标 X 转换为屏幕坐标 */
int hall_world_to_screen_x(int world_x);
/* 将大厅世界坐标 Y 转换为屏幕坐标 */
int hall_world_to_screen_y(int world_y);
/* 检测大厅世界坐标是否可行走 */
int hall_walkable_world(int world_x, int world_y);
/* 绘制大厅背景大图 */
void draw_hall_pan_background();
/* 计算对白文本的像素宽度 */
int text_width_dialog(char *text);
/* 在行宽度限制下追加文本到目标缓冲区，返回已消耗的源字符数 */
int append_dialog_wrapped(char *dst, int dst_size, int *width, char *src, int max_width);
/* 将多段对白文本按宽度限制排版为最多 5 行 */
int build_dialog_lines(char lines[5][80], char *speaker, char *line0, char *line1, char *line2, char *line3, int max_width, int keep_source_breaks);
void log_line(char *s);
void log_long(char *prefix, long value);
void log_phase_change_if_needed();
void log_current_dialog_page();
void log_asset_source_once(int *flag, char *source_name);
void log_asset_fallback_once(int *flag, char *source_name);
/* 绘制客栈交互界面（背景+UI） */
void draw_inn_interact_screen();
/* 重置所有剧情进度和状态 */
void reset_story_progress();
/* 进入客栈自由探索模式 */
void enter_inn_hub();
/* 触发下一段剧情 */
void start_next_inn_story();
/* 房间一/房间二的送酒菜 target 直达入口 */
int start_indoor_serve_target_story_if_any();
/* 大厅后半段 target=17/18/19 的直达剧情入口 */
int start_hall_target_story_if_any();
/* 运行当前 scene 绑定的 trigger script（若存在） */
void run_current_scene_trigger_script_if_any();
/* 打开大厅里的道士 repeat-only 对白 */
void begin_drunk_repeat_dialog();
/* 清空当前通用对白状态 */
void pal_dialog_clear();
/* 一次性写入当前对白页的 top/face/文本字段 */
void pal_dialog_set_page_fields(int top, int face_id, addr speaker, addr line0, addr line1, addr line2, addr line3);
/* 当前对白是否正处于指定 source/segment */
int pal_dialog_matches_source(int source);
/* 根据主线 segment 返回对应 phase；无效则返回 -1 */
int story_segment_phase(int segment);
/* 根据主线 segment 返回最后一页 step；无效则返回 -1 */
int story_segment_last_step(int segment);
/* 根据当前主线 phase 返回对应 segment；无效则返回 -1 */
int current_story_phase_segment();
/* 根据当前 phase 返回段末收尾脚本；无则返回 PAL_SCRIPT_NONE */
int finish_script_for_phase(int phase);
/* 用 generated fill function 装载主线对白段页面 */
int fill_generated_dialog_segment(int segment, int step, struct PalDialogState *dialog);
/* 清理 source 型对白页的 frame/overlay 状态 */
void pal_dialog_prepare_source_page(int render_mode);
/* 装载 intro / guest / kitchen 这类 source 型对白页 */
void pal_dialog_load_source_page();
/* 根据 source_segment + step 装载当前对白页内容 */
void pal_dialog_load_current_page();
/* 启动一个通用对白段 */
void pal_dialog_begin_segment(int segment, int phase, int last_step);
/* 启动一个带初始 step/variant 的通用对白段 */
void pal_dialog_begin_segment_state(int segment, int phase, int last_step, int step, int variant);
/* 启动一个带初始 variant 的通用对白段 */
void pal_dialog_begin_segment_variant(int segment, int phase, int last_step, int variant);
void fill_story_intro_page(int step, struct PalDialogState *dialog);
void fill_story_task_page(int step, struct PalDialogState *dialog);
/* 用统一状态绘制一页对白 */
void draw_pal_dialog_state(struct PalDialogState LAVAX_INREF dialog);
/* 处理回车翻页，最后一页后恢复脚本/段落 */
void update_pal_dialog_state();
/* 结束侧房内的临时对白并回到房间探索 */
void finish_guest_room_dialog();
/* 启动送菜任务流程 */
void start_serve_flow();
/* 获取送菜任务流程的最后一页步数 */
int serve_flow_last_page();
/* 获取送菜任务的当前阶段 */
int serve_flow_stage();
/* 当前客房二动态对话目标对象（两个苗人随从之一） */
int current_dynamic_aunt_target_object();
/* 当前客房二动态对话目标世界坐标 */
int current_dynamic_aunt_target_world(int *world_x, int *world_y, int fallback_x, int fallback_y);
/* 当前客房二动态对话目标名称 */
char *current_dynamic_aunt_target_name();
/* 把当前 trigger target 条目的 world 坐标写出 */
int resolve_trigger_target_world(struct PalTriggerTarget LAVAX_INREF target, int *world_x, int *world_y);
/* 把当前 trigger target 条目的名字解析成文本 */
char *resolve_trigger_target_name(struct PalTriggerTarget LAVAX_INREF target);
/* 检测是否有方向键按下 */
int inn_nav_key_down();
/* 检测屏幕坐标是否在可行走区域（旧版硬编码） */
int inn_walkable_pos(int x, int y);
/* 根据当前世界坐标同步判定所在区域 */
void sync_inn_area_from_pos();
/* 根据区域设置主角的锚点世界坐标和屏幕位置 */
void set_inn_anchor_for_area(int area);
/* 只切换当前 area，不重置 world 锚点 */
void set_inn_area_only(int area);
/* 清空主角当前自动移动/楼梯移动状态 */
void clear_inn_motion_state();
/* 按 scene 默认锚点切换场景并设置朝向 */
void pal_change_scene_anchor(int area, int actor_dir);
/* 按指定世界坐标切换场景并设置朝向 */
void pal_change_scene_world(int area, int world_x, int world_y, int actor_dir);
/* 启动楼梯自动移动（记录起点，沿整段直线推进） */
void begin_inn_stair_auto(int dir, int target_x, int target_y);
/* 启动大厅里的自动走位（用于大厅对白结束后的定点落位） */
void begin_inn_auto_walk(int target_x, int target_y, int final_dir);
/* 统一的门口场景切换触发判定 */
int scene_transfer_trigger_hit(int world_x, int world_y, int trigger_x, int trigger_y);
/* 统一的场景命中判定：支持 RECT / DIST2 两类 */
int scene_hit_ready(int hit_kind, int world_x, int world_y, int trigger_x, int trigger_y, int arg0, int arg1);
/* 初始化统一场景切换表 */
void init_pal_scene_transfers();
/* 判断一条场景切换元数据当前是否命中 */
int scene_transfer_ready(struct PalSceneTransfer LAVAX_INREF transfer);
/* 返回当前命中的首条场景切换元数据索引；无则返回 -1 */
int current_scene_transfer_idx();
/* 应用一条场景切换元数据 */
void apply_scene_transfer(int transfer_idx);
/* 判断一条自动剧情触发元数据当前是否命中 */
int scene_auto_trigger_ready(struct PalSceneAutoTrigger LAVAX_INREF trigger);
/* 返回当前命中的首条自动剧情触发元数据索引；无则返回 -1 */
int current_scene_auto_trigger_idx();
/* 扫描统一场景元数据表，返回第一条命中的 transfer/auto trigger */
int first_ready_scene_scan_idx(int scan_kind);
/* 应用一条自动剧情触发元数据 */
void apply_scene_auto_trigger(int trigger_idx);
/* 判断一条提示目标元数据当前是否命中 */
int trigger_target_match(struct PalTriggerTarget LAVAX_INREF target);
/* 返回当前命中的首条提示目标元数据索引；无则返回 -1 */
int current_trigger_target_idx();
/* 解析当前提示目标的世界坐标和空间；失败返回 0 */
int current_trigger_target_world(int *world_x, int *world_y, int *space_kind);
/* 获取当前提示目标的中文名称 */
char *current_trigger_target_name();
/* 判断苗人首领是否已切到客房一 */
int inn_object_in_storage_room(int object_id);
/* 判断苗人随从是否已切到客房二 */
int inn_object_in_aunt_room(int object_id);
/* 判断李大娘是否已切到厨房 */
int inn_object_in_kitchen(int object_id);
/* 判断 NPC 是否当前处于某个室内子场景 */
int inn_object_in_indoor_scene(int object_id);
/* 获取客房二当前最近的可对话随从 */
int nearest_aunt_room_talk_object();
/* 获取客房二当前可触发对话的随从 */
int aunt_room_talk_object();
/* 根据按键移动主角并处理碰撞 */
void move_inn_actor();
/* 判断坐标是否在目标点的矩形范围内 */
int inn_near_pos(int x, int y, int target_x, int target_y, int radius_x, int radius_y);
/* 检测主角是否被 NPC 阻挡 */
int inn_actor_blocked_by_object(int x, int y);
/* 获取指定 NPC 的基础世界坐标 X */
int inn_object_base_x(int object_id);
/* 获取指定 NPC 的基础世界坐标 Y */
int inn_object_base_y(int object_id);
/* 获取指定 NPC 巡逻范围最小 Y 值 */
int inn_object_patrol_min(int object_id);
/* 获取指定 NPC 巡逻范围最大 Y 值 */
int inn_object_patrol_max(int object_id);
/* 获取指定 NPC 巡逻步长 */
int inn_object_patrol_step(int object_id);
/* 同步指定 NPC 的状态（位置和运动方向） */
void sync_inn_object_state(int object_id);
/* 同步所有 NPC 的状态 */
void sync_all_inn_objects();
void pal_autoscript_reset();
void pal_autoscript_dispatch();
/* 更新所有 NPC 的运动状态（预留空函数） */
void update_inn_objects();
/* 获取当前事件触发点的屏幕 X 坐标 */
int current_inn_trigger_x();
/* 获取当前事件触发点的屏幕 Y 坐标 */
int current_inn_trigger_y();
/* 获取当前事件触发点的中文名称 */
char *current_inn_trigger_name();
/* 判断主角是否在可触发剧情的位置 */
int player_can_trigger_story();
/* 计算厨房里李大娘提示点是否可触发 */
int player_can_trigger_kitchen_aunt();
/* 启动李大娘从楼上梯口下楼去厨房的路线 */
void begin_aunt_descend_to_kitchen();
/* 读取剧情标志位 */
int story_flag(int flag);
/* 设置剧情标志位 */
void set_story_flag(int flag, int value);
/* 判断是否拥有指定任务物品 */
int has_task_item(int item);
/* 设置任务物品的拥有状态 */
void set_task_item(int item, int value);
/* 设置金钱数量 */
void set_task_cash(int value);
/* 设置 NPC 可见性并同步状态 */
void set_inn_object_visible(int object_id, int visible);
/* 设置 NPC 朝向 */
void set_inn_object_dir(int object_id, int direction);
/* 获取 NPC 可见性 */
int inn_object_visible(int object_id);
/* 获取 NPC 朝向 */
int inn_object_dir(int object_id);
/* 获取大厅 NPC 预烘焙帧索引 */
int inn_object_frame_idx(int object_id);
/* 根据当前剧情阶段判断 NPC 是否应显示 */
int inn_object_should_be_visible(int object_id);
/* 获取 NPC 静止时应恢复的朝向 */
int inn_object_idle_dir(int object_id);
/* 判断 NPC 是否需要走“楼上梯口->楼下梯口”的下楼路径 */
int inn_object_uses_stairs_route(int object_id);
/* 判断主角是否靠近二楼楼梯口 */
int player_near_upstairs_stair();
/* 判断主角是否靠近一楼楼梯口 */
int player_near_downstairs_stair();
/* 获取 NPC 进场时应从哪里切入大厅 */
void inn_object_entry_target(int object_id, int *x, int *y);
/* 获取 NPC 退场时应前往的出口坐标 */
void inn_object_exit_target(int object_id, int *x, int *y);
/* 获取大厅 NPC 精灵数据指针 */
char *inn_object_sprite_ptr(int object_id);
/* 获取大厅 NPC 遮罩数据指针 */
char *inn_object_mask_ptr(int object_id);
/* 解释执行客栈脚本 */
void run_inn_script(int script_id);
/* 执行 generated 的原版 scene enter 长序列（含 prelude / 对话 / 等待） */
int pal_interpret_instruction(int op, int a, int b, int c);
int pal_run_autoscript_step(int obj_id, int *ops, int count, int pc);
void run_generated_original_sequence(char *tag, int *ops, int count);
/* 重置最小运行时队伍基线 */
void reset_runtime_party_baseline();
/* 把原版脚本记录下来的队伍状态同步到最小运行时队伍基线 */
void sync_runtime_party_from_original();
/* 执行原版 scene enter 脚本入口的最小桥接器 */
void run_original_scene_enter_script(int entry_id);
/* 把原版脚本计算出的 scene view 反投影回当前最小运行时 world 坐标 */
void apply_original_scene_view_to_runtime();
/* 判断一个 scene 脚本 id 当前是否是自定义客栈脚本层可执行的 id */
int is_inn_custom_script_id(int script_id);
/* 执行最小 scene 进入入口（当前只做对象同步和脚本预留，不自动跑新脚本） */
void pal_scene_enter(int area);
/* 初始化客栈最小脚本表（按 LavaX 支持的逐字段赋值方式填表） */
void init_inn_script_tables();
/* 初始化当前已支持的客栈场景元数据表 */
void init_pal_scenes();
/* 初始化大厅 pan variant 元数据表 */
void init_pal_hall_pan_variants();
/* 初始化当前已支持自动剧情触发表 */
void init_pal_scene_auto_triggers();
/* 初始化当前提示目标表 */
void init_pal_trigger_targets();
/* 获取当前大厅背景 variant 索引 */
int current_hall_pan_variant_idx();
/* 获取当前大厅背景应使用的资源 resource id */
int current_hall_pan_res_id();
/* 判断一个旧档视口是否落在指定场景元数据范围内 */
int pal_scene_matches_view(struct PalScene LAVAX_INREF scene, int save_scene_num, int view_x, int view_y);
/* 根据旧档 scene_num + view 定位当前支持的最小场景条目 */
int pal_find_save_scene(int save_scene_num, int view_x, int view_y);
/* 向脚本表写入一条结构化脚本项 */
void set_inn_script_entry(struct PalScriptEntry *entry, int opcode, int a, int b, int c);
/* 获取指定脚本的操作数量 */
int inn_script_count(int script_id);
/* 读取一条结构化脚本项 */
void read_inn_script_entry(int script_id, int pc, struct PalScriptEntry *entry);
/* 启动指定剧情片段 */
void start_story_segment(int segment);
/* 结束当前剧情阶段并执行对应完成脚本 */
void finish_current_story_phase();
/* 获取当前大厅场景应使用的预烘焙帧号 */
int current_inn_hall_frame();
/* 从打包像素格式中读取指定坐标的像素值 */
int get_packed_pixel(char *src, int stride, int x, int y);
/* 绘制打包格式精灵（带淡入淡出） */
void blit_packed_sprite_fade(char *src, int src_w, int src_h, int stride, int dx, int dy);
/* 绘制打包格式精灵（带高度裁剪，无淡入淡出） */
void blit_packed_sprite_clip_h_nofade(char *src, int src_w, int src_h, int stride, int draw_h, int dx, int dy);
/* 获取指定帧的主角遮罩数据指针 */
char *story_actor_mask_ptr(int frame_idx);
/* 获取指定帧的主角精灵数据指针 */
char *story_actor_ptr(int frame_idx);
/* 获取当前应使用的主角 sprite 编号（原版脚本可覆盖） */
int current_story_actor_sprite_num();
/* 获取当前主角 variant 对应的资源 resource id */
int current_story_actor_data_res_id();
int current_story_actor_mask_res_id();
/* 确保当前主角帧已按需加载到单帧缓存 */
int ensure_story_actor_loaded(int frame_idx);
/* 获取指定角色头像遮罩的数据指针 */
char *story_face_mask_ptr(int face_id);
/* 获取指定角色头像的数据指针 */
char *story_face_ptr(int face_id);
/* 绘制角色头像 */
void draw_story_face(int top, int face_id, int box_y);
/* 计算文本的像素宽度（区分中英文） */
int text_width_small(char *text);
/* 渲染文本并捕获为遮罩位图 */
void capture_text_small_mask(char *dst, int width, char *text, int color);
/* 将文本遮罩以指定颜色绘制到屏幕缓冲区 */
void blit_text_small_mask(int dx, int dy, char *mask, int width, int color);
/* 预渲染菜单选项的文本遮罩 */
void prepare_menu_masks();
/* 读取指定 slot 的 .rpg 头部信息 */
int read_save_header(int slot, struct SaveHeader *header);
/* 判断旧档是否落在当前已支持的客栈范围内 */
int save_header_supported(struct SaveHeader LAVAX_INREF header);
/* 按当前最小实现映射并载入一个兼容旧档 */
int apply_compatible_save(struct SaveHeader LAVAX_INREF header);
/* 读取指定记录槽位 */
int load_selected_save_slot(int slot);
/* 写入指定记录槽位 */
int save_game(int slot);
/* 读取 LavaX 扩展存档并完整恢复 */
int load_game_full(int slot);
/* 绘制旧档记录槽位菜单 */
void draw_load_slot_screen();
/* 绘制保存记录槽位菜单 */
void draw_save_slot_screen();
/* 计算旧档槽位选中项的当前高亮色 */
int load_slot_selected_color();
/* 判断旧档槽位页当前帧是否显示箭头 */
int load_slot_arrow_visible();
/* 进入旧档提示页 */
void set_load_notice(int code);
/* 绘制旧档提示页 */
void draw_load_notice_screen();
/* 根据当前阶段返回帧间隔毫秒数 */
int frame_delay_ms();
/* 计算菜单选中项的当前闪烁颜色值 */
int menu_selected_color();
/* 更新 Logo 阶段 */
void update_logo_phase();
/* 更新 Splash 阶段 */
void update_splash_phase();
/* 更新主菜单阶段 */
void update_menu_phase();
/* 更新梦境阶段 */
void update_dream_phase();
/* 更新开场房间对白阶段 */
void update_story_intro_phase();
/* 更新客栈枢纽交互阶段 */
void update_inn_hub_phase();
/* 更新客栈各段固定对白阶段 */
void update_story_segment_phase();
/* 更新送菜主线对白阶段（含掉菜自动走位特例） */
void update_serve_story_segment_phase();
/* 更新道士主线对白阶段（含 repeat-only 特例） */
void update_drunk_story_segment_phase();
/* 更新旧档记录槽位菜单 */
void update_load_slot_phase();
/* 更新旧档提示页 */
void update_load_notice_phase();
/* 更新保存记录槽位菜单 */
void update_save_slot_phase();
/* 更新保存提示页 */
void update_save_notice_phase();
/* 根据当前 phase 分发到对应更新函数 */
void update_current_phase();
/* 单页对白 source 映射到运行 phase */
int pal_dialog_source_phase(int source);
/* 获取单页对白 source 的初始 variant */
int pal_dialog_source_variant(int source);
/* 启动单页对白 source */
void pal_dialog_begin_source(int source, int last_step);
/* 更新一个单页对白 source 的当前 phase */
void update_source_dialog_phase(int source);
/* 将当前 phase 反查到单页对白 source；无则返回 -1 */
int current_phase_dialog_source();

#include "generated_scene_meta.inc"
#include "generated_original_script.inc"
#include "generated_walk_masks.inc"
#include "generated_autoscript_data.inc"
#include "generated_story_pages.inc"
#include "pal_asset_ids.inc"

void pal_dialog_clear()
{
    g_pal_dialog.active = 0;
    g_pal_dialog.render_mode = PAL_DIALOG_RENDER_BRANCH;
    g_pal_dialog.source_segment = -1;
    g_pal_dialog.step = 0;
    g_pal_dialog.variant = 0;
    g_pal_dialog.last_step = 0;
    g_pal_dialog.key_lock = 0;
    g_pal_dialog.frame_idx = 0;
    g_pal_dialog.overlay_res_id = 0;
    g_pal_dialog.overlay_mask_res_id = 0;
    g_pal_dialog.overlay_index = 0;
    g_pal_dialog.top = 0;
    g_pal_dialog.face_id = 0;
    g_pal_dialog.speaker = 0;
    g_pal_dialog.line0 = 0;
    g_pal_dialog.line1 = 0;
    g_pal_dialog.line2 = 0;
    g_pal_dialog.line3 = 0;
}

void pal_dialog_set_page_fields(int top, int face_id, addr speaker, addr line0, addr line1, addr line2, addr line3)
{
    g_pal_dialog.top = top;
    g_pal_dialog.face_id = face_id;
    g_pal_dialog.speaker = speaker;
    g_pal_dialog.line0 = line0;
    g_pal_dialog.line1 = line1;
    g_pal_dialog.line2 = line2;
    g_pal_dialog.line3 = line3;
}

int pal_dialog_matches_source(int source)
{
    return g_pal_dialog.active && g_pal_dialog.source_segment == source;
}

int pal_dialog_source_phase(int source)
{
    if (source == PAL_DIALOG_SOURCE_INTRO) return PHASE_STORY_INTRO;
    if (source >= PAL_DIALOG_SOURCE_GUEST_LEFT && source <= PAL_DIALOG_SOURCE_KITCHEN_AUNT)
    {
        return PHASE_GUEST_ROOM_LEFT_DIALOG + (source - PAL_DIALOG_SOURCE_GUEST_LEFT);
    }
    return -1;
}

int pal_dialog_source_variant(int source)
{
    int target;
    char line[48];

    if (source != PAL_DIALOG_SOURCE_GUEST_RIGHT)
    {
        return 0;
    }
    target = aunt_room_talk_object();
    if (target < 0)
    {
        target = current_dynamic_aunt_target_object();
    }
    if (target < 0)
    {
        target = INN_OBJECT_LACKEY;
    }
    sprintf(line, "guest-right target=%d", target);
    log_line(line);
    return target;
}

void pal_dialog_begin_source(int source, int last_step)
{
    int phase;
    int variant;

    phase = pal_dialog_source_phase(source);
    if (phase < 0)
    {
        return;
    }
    variant = pal_dialog_source_variant(source);
    pal_dialog_begin_segment_variant(source, phase, last_step, variant);
}

int fill_generated_dialog_segment(int segment, int step, struct PalDialogState *dialog)
{
    if (segment == INN_SEGMENT_NUDGE)
    {
        fill_story_nudge_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_HALL)
    {
        fill_story_hall_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_TASK)
    {
        fill_story_task_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_SERVE)
    {
        fill_story_serve_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_DRUNK)
    {
        fill_story_drunk_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_SHRIMP)
    {
        fill_story_shrimp_page(step, dialog);
        return 1;
    }
    if (segment == INN_SEGMENT_LINGER)
    {
        fill_story_linger_page(step, dialog);
        return 1;
    }
    return 0;
}

void pal_dialog_prepare_source_page(int render_mode)
{
    g_pal_dialog.render_mode = render_mode;
    g_pal_dialog.frame_idx = 0;
    g_pal_dialog.overlay_res_id = 0;
    g_pal_dialog.overlay_mask_res_id = 0;
    g_pal_dialog.overlay_index = 0;
}

void pal_dialog_load_source_page()
{
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_INTRO)
    {
        load_story_intro_dialog_page();
        log_current_dialog_page();
        return;
    }
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_GUEST_LEFT)
    {
        pal_dialog_prepare_source_page(PAL_DIALOG_RENDER_IN_PLACE);
        if (load_palmsg_dialog_asset(PAL_ASSET_MSG_GRLEFT_00, &g_pal_dialog) != 0)
        {
            pal_dialog_set_page_fields(1, 59,
                (addr)"苗人：", (addr)"呵～累了，想早点休息", 0, 0, 0);
        }
        log_current_dialog_page();
        return;
    }
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_GUEST_RIGHT)
    {
        pal_dialog_prepare_source_page(PAL_DIALOG_RENDER_IN_PLACE);
        if (g_pal_dialog.variant == INN_OBJECT_FOOD_LACKEY)
        {
            if (load_palmsg_dialog_asset(PAL_ASSET_MSG_GRRIGHTB_00, &g_pal_dialog) != 0)
            {
                pal_dialog_set_page_fields(1, 60,
                    (addr)"苗人随从乙：",
                    (addr)"喂！店小二，大爷们饿了",
                    (addr)"快点把酒菜送上来", 0, 0);
            }
        }
        else
        {
            if (load_palmsg_dialog_asset(PAL_ASSET_MSG_GRRIGHTA_00, &g_pal_dialog) != 0)
            {
                pal_dialog_set_page_fields(1, 60,
                    (addr)"苗人随从甲：", (addr)"呵．．累了，想早点睡", 0, 0, 0);
            }
        }
        log_current_dialog_page();
        return;
    }
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_KITCHEN_AUNT)
    {
        pal_dialog_prepare_source_page(PAL_DIALOG_RENDER_KITCHEN);
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY))
        {
            if (load_palmsg_dialog_asset(PAL_ASSET_MSG_KITCHB_00, &g_pal_dialog) != 0)
            {
                pal_dialog_set_page_fields(1, 55,
                    (addr)"李大娘：", (addr)"逍遥！快把桌上的酒菜端上楼去！", 0, 0, 0);
            }
        }
        else
        {
            if (load_palmsg_dialog_asset(PAL_ASSET_MSG_KITCHA_00, &g_pal_dialog) != 0)
            {
                pal_dialog_set_page_fields(1, 55,
                    (addr)"李大娘：", (addr)"门口那个乞丐赶走了没有？", 0, 0, 0);
            }
        }
        log_current_dialog_page();
        return;
    }
    pal_dialog_clear();
}

void pal_dialog_load_current_page()
{
    int msg_asset_id;

    if (!g_pal_dialog.active)
    {
        return;
    }
    if (fill_generated_dialog_segment(g_pal_dialog.source_segment, g_pal_dialog.step, &g_pal_dialog))
    {
        if (g_pal_dialog.source_segment == INN_SEGMENT_SERVE)
        {
            if (g_pal_dialog.step == 0 || g_pal_dialog.step == 1)
            {
                g_pal_dialog.render_mode = PAL_DIALOG_RENDER_IN_PLACE;
            }
            else if (g_pal_dialog.step >= 2 && g_pal_dialog.step <= 9)
            {
                g_pal_dialog.render_mode = PAL_DIALOG_RENDER_SERVE_ROOM;
            }
            else
            {
                g_pal_dialog.render_mode = PAL_DIALOG_RENDER_BRANCH;
            }
        }
        msg_asset_id = palmsg_asset_id_for_segment_step(g_pal_dialog.source_segment, g_pal_dialog.step);
        if (msg_asset_id != 0)
        {
            load_palmsg_dialog_asset(msg_asset_id, &g_pal_dialog);
        }
        log_current_dialog_page();
        return;
    }
    pal_dialog_load_source_page();
}

void pal_dialog_begin_segment_state(int segment, int phase, int last_step, int step, int variant)
{
    char line[96];

    pal_dialog_clear();
    g_pal_dialog.active = 1;
    g_pal_dialog.render_mode = PAL_DIALOG_RENDER_BRANCH;
    g_pal_dialog.source_segment = segment;
    g_pal_dialog.step = step;
    g_pal_dialog.variant = variant;
    g_pal_dialog.last_step = last_step;
    g_pal_dialog.key_lock = 1;
    g_app.phase = phase;
    sprintf(line, "dialog-begin seg=%d phase=%d last=%d", segment, phase, last_step);
    log_line(line);
    pal_dialog_load_current_page();
}

void pal_dialog_begin_segment_variant(int segment, int phase, int last_step, int variant)
{
    pal_dialog_begin_segment_state(segment, phase, last_step, 0, variant);
}

void pal_dialog_begin_segment(int segment, int phase, int last_step)
{
    pal_dialog_begin_segment_state(segment, phase, last_step, 0, 0);
}

void draw_pal_dialog_state(struct PalDialogState LAVAX_INREF dialog)
{
    if (dialog.render_mode == PAL_DIALOG_RENDER_IN_PLACE)
    {
        if (indoor_room_mode())
        {
            draw_room_pan_background();
        }
        else
        {
            draw_hall_pan_background();
        }
        draw_inn_actor();
        draw_autoscript_objects();
    }
    else if (dialog.render_mode == PAL_DIALOG_RENDER_SERVE_ROOM)
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        if (dialog.step >= 4)
        {
            draw_aunt_room_serve_sprite();
        }
        draw_inn_actor();
        draw_autoscript_objects();
    }
    else if (dialog.render_mode == PAL_DIALOG_RENDER_KITCHEN)
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_autoscript_objects();
    }
    else
    {
        set_story_branch_frame(dialog.frame_idx);
        draw_story_branch_screen();
        if (dialog.overlay_res_id != 0 && dialog.overlay_mask_res_id != 0)
        {
            draw_story_overlay_screen(dialog.overlay_res_id, dialog.overlay_mask_res_id, dialog.overlay_index);
        }
    }
    draw_story_dialog_box(dialog.top, dialog.face_id,
        LAVAX_CSTR(dialog.speaker), LAVAX_CSTR(dialog.line0), LAVAX_CSTR(dialog.line1),
        LAVAX_CSTR(dialog.line2), LAVAX_CSTR(dialog.line3));
}

void update_pal_dialog_state()
{
    char line[96];

    if (!g_pal_dialog.active)
    {
        return;
    }
    if (g_pal_dialog.key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_pal_dialog.key_lock = 0;
        }
        return;
    }
    if (!CheckKey(KEY_ENTER))
    {
        return;
    }
    g_pal_dialog.key_lock = 1;
    if (g_pal_dialog.source_segment == INN_SEGMENT_DRUNK && g_pal_dialog.variant == 1)
    {
        if (g_pal_dialog.step < 9)
        {
            g_pal_dialog.step = g_pal_dialog.step + 1;
            pal_dialog_load_current_page();
        }
        else
        {
            set_story_flag(STORY_FLAG_KITCHEN_HELP_READY, 1);
            begin_aunt_descend_to_kitchen();
            pal_dialog_clear();
            finish_guest_room_dialog();
        }
        return;
    }
    if (g_pal_dialog.source_segment == INN_SEGMENT_SERVE && g_pal_dialog.step == 3)
    {
        g_pal_dialog.step = 4;
        g_pal_dialog.key_lock = 1;
        g_pal_dialog.variant = 1;
        begin_inn_auto_walk(INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_X,
            INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_Y, 2);
        pal_dialog_load_current_page();
        return;
    }
    if (g_pal_dialog.step < g_pal_dialog.last_step)
    {
        g_pal_dialog.step = g_pal_dialog.step + 1;
        if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_INTRO)
        {
            sprintf(line, "intro-step=%d/%d", g_pal_dialog.step, g_pal_dialog.last_step);
            log_line(line);
            g_story_anim_start_frame = g_app.frame;
        }
        sprintf(line, "dialog-step seg=%d step=%d/%d", g_pal_dialog.source_segment, g_pal_dialog.step, g_pal_dialog.last_step);
        log_line(line);
        pal_dialog_load_current_page();
        return;
    }
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_GUEST_LEFT ||
        g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_GUEST_RIGHT)
    {
        pal_dialog_clear();
        finish_guest_room_dialog();
        return;
    }
    if (g_pal_dialog.source_segment == PAL_DIALOG_SOURCE_KITCHEN_AUNT)
    {
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_TABLE_READY))
        {
            set_story_flag(STORY_FLAG_SERVE_TABLE_READY, 1);
        }
        pal_dialog_clear();
        finish_guest_room_dialog();
        return;
    }
    pal_dialog_clear();
    finish_current_story_phase();
}

struct PalOriginalDialogBlock
{
    int top;
    int face;
    int msg_count;
    int msg_ids[8];
};

struct PalOriginalScene1Shadow
{
    int state[STORY_SCENE1_EVENT_COUNT];
    int direction[STORY_SCENE1_EVENT_COUNT];
    int frame[STORY_SCENE1_EVENT_COUNT];
    int x[STORY_SCENE1_EVENT_COUNT];
    int y[STORY_SCENE1_EVENT_COUNT];
};

struct PalRuntimePartyBaseline
{
    int count;
    int roles[3];
};

struct PalOriginalRuntime
{
    int music_num;
    int battle_music_num;
    int scene_view_x;
    int scene_view_y;
    int player_sprite_num;
    int party_direction;
    int party_frame;
    int party_count;
    int party_roles[3];
    int wait_frames_total;
    int dialog_block_count;
    struct PalOriginalDialogBlock dialog_current;
    struct PalOriginalDialogBlock dialog0;
    struct PalOriginalDialogBlock dialog1;
    struct PalOriginalDialogBlock dialog2;
    struct PalRuntimePartyBaseline runtime_party;
    struct PalOriginalScene1Shadow scene1;
    int actor_loaded_sprite_num;
    int actor_loaded_frame_idx;
    int autoscript_pcs[PAL_AUTOSCRIPT_OBJECT_COUNT];
    int autoscript_idles[PAL_AUTOSCRIPT_OBJECT_COUNT];
};

struct PalOriginalRuntime g_original_rt;

#define g_original_music_num g_original_rt.music_num
#define g_original_battle_music_num g_original_rt.battle_music_num
#define g_original_scene_view_x g_original_rt.scene_view_x
#define g_original_scene_view_y g_original_rt.scene_view_y
#define g_original_player_sprite_num g_original_rt.player_sprite_num
#define g_original_party_direction g_original_rt.party_direction
#define g_original_party_frame g_original_rt.party_frame
#define g_original_party_count g_original_rt.party_count
#define g_original_party_roles g_original_rt.party_roles
#define g_runtime_party_count g_original_rt.runtime_party.count
#define g_runtime_party_roles g_original_rt.runtime_party.roles
#define g_original_wait_frames_total g_original_rt.wait_frames_total
#define g_original_dialog_block_count g_original_rt.dialog_block_count
#define g_original_dialog_top g_original_rt.dialog_current.top
#define g_original_dialog_face g_original_rt.dialog_current.face
#define g_original_dialog_msg_count g_original_rt.dialog_current.msg_count
#define g_original_dialog_msg_ids g_original_rt.dialog_current.msg_ids
#define g_original_dialog0_top g_original_rt.dialog0.top
#define g_original_dialog0_face g_original_rt.dialog0.face
#define g_original_dialog0_msg_count g_original_rt.dialog0.msg_count
#define g_original_dialog0_msg_ids g_original_rt.dialog0.msg_ids
#define g_original_dialog1_top g_original_rt.dialog1.top
#define g_original_dialog1_face g_original_rt.dialog1.face
#define g_original_dialog1_msg_count g_original_rt.dialog1.msg_count
#define g_original_dialog1_msg_ids g_original_rt.dialog1.msg_ids
#define g_original_dialog2_top g_original_rt.dialog2.top
#define g_original_dialog2_face g_original_rt.dialog2.face
#define g_original_dialog2_msg_count g_original_rt.dialog2.msg_count
#define g_original_dialog2_msg_ids g_original_rt.dialog2.msg_ids
#define g_original_scene1_event_state g_original_rt.scene1.state
#define g_original_scene1_event_dir g_original_rt.scene1.direction
#define g_original_scene1_event_frame g_original_rt.scene1.frame
#define g_original_scene1_event_x g_original_rt.scene1.x
#define g_original_scene1_event_y g_original_rt.scene1.y
#define g_story_actor_loaded_sprite_num g_original_rt.actor_loaded_sprite_num
#define g_story_actor_loaded_frame_idx g_original_rt.actor_loaded_frame_idx
#define g_pal_autoscript_pcs g_original_rt.autoscript_pcs
#define g_pal_autoscript_idles g_original_rt.autoscript_idles

/* 重置 scene1 原版事件对象影子状态。 */
void reset_original_scene1_event_state()
{
    int i;

    for (i = 0; i < STORY_SCENE1_EVENT_COUNT; i++)
    {
        g_original_scene1_event_state[i] = g_story_scene1_event_state_init[i];
        g_original_scene1_event_dir[i] = g_story_scene1_event_dir_init[i];
        g_original_scene1_event_frame[i] = g_story_scene1_event_frame_init[i];
        g_original_scene1_event_x[i] = g_story_scene1_event_x_init[i];
        g_original_scene1_event_y[i] = g_story_scene1_event_y_init[i];
    }
}

/* 只覆盖 scene1 第一段对白的 5 条消息，避免再生成大体量 lookup。 */
char *scene1_dialog0_msg_text(int msg_id)
{
    if (msg_id == 1898) return "李大娘：";
    if (msg_id == 1899) return "李逍遥！你皮痒啊？";
    if (msg_id == 1900) return "敢说老娘是什么鬼婆！";
    if (msg_id == 1901) return "李逍遥：";
    if (msg_id == 1902) return "哎呦～疼啊！";
    if (msg_id == 1903) return "李大娘：";
    if (msg_id == 1904) return "又在作白日梦了！你也老大不";
    if (msg_id == 1905) return "小了，整天疯疯癫癫地，也不学";
    if (msg_id == 1906) return "学做正经事！";
    return 0;
}

int current_intro_dialog_step()
{
    if (pal_dialog_matches_source(PAL_DIALOG_SOURCE_INTRO))
    {
        return g_pal_dialog.step;
    }
    return 0;
}

/* 对 scene1 enter 的前三页对白，优先使用原版脚本执行阶段记录下来的 top/face/msg snapshot；
 * 其余页继续复用 host 侧生成的文本与分镜资源。 */
void load_story_intro_dialog_page()
{
    int step;
    char *speaker0;
    char *line0_0;
    char *line1_0;
    char *speaker1;
    char *line1_1;

    step = current_intro_dialog_step();
    g_pal_dialog.render_mode = PAL_DIALOG_RENDER_BRANCH;

    if (step == 0 && g_original_dialog0_msg_count > 0)
    {
        speaker0 = g_story_scene1_dialog0_speaker;
        line0_0 = g_story_scene1_dialog0_line0;
        line1_0 = g_story_scene1_dialog0_line1;
        if (load_palmsg_dialog_asset(PAL_ASSET_MSG_INTRO_00, &g_pal_dialog) == 0)
        {
            speaker0 = LAVAX_CSTR(g_pal_dialog.speaker);
            line0_0 = LAVAX_CSTR(g_pal_dialog.line0);
            line1_0 = LAVAX_CSTR(g_pal_dialog.line1);
        }
        if (g_original_dialog0_msg_count > 0 && scene1_dialog0_msg_text(g_original_dialog0_msg_ids[0]) != 0)
        {
            speaker0 = scene1_dialog0_msg_text(g_original_dialog0_msg_ids[0]);
        }
        if (g_original_dialog0_msg_count > 1 && scene1_dialog0_msg_text(g_original_dialog0_msg_ids[1]) != 0)
        {
            line0_0 = scene1_dialog0_msg_text(g_original_dialog0_msg_ids[1]);
        }
        if (g_original_dialog0_msg_count > 2 && scene1_dialog0_msg_text(g_original_dialog0_msg_ids[2]) != 0)
        {
            line1_0 = scene1_dialog0_msg_text(g_original_dialog0_msg_ids[2]);
        }
        g_pal_dialog.frame_idx = STORY_SCENE1_DIALOG0_FRAME;
        g_pal_dialog.overlay_res_id = PAL_RES_INTRO_OVERLAY;
        g_pal_dialog.overlay_mask_res_id = PAL_RES_INTRO_OVERLAY_MASK;
        g_pal_dialog.overlay_index = STORY_SCENE1_DIALOG0_OVERLAY;
        pal_dialog_set_page_fields(g_original_dialog0_top, g_original_dialog0_face,
            (addr)speaker0, (addr)line0_0, (addr)line1_0,
            (addr)g_story_scene1_dialog0_line2, (addr)g_story_scene1_dialog0_line3);
        return;
    }
    if (step == 1 && g_original_dialog1_msg_count > 0)
    {
        speaker1 = "李逍遥：";
        line1_1 = "哎呦～疼啊！";
        if (load_palmsg_dialog_asset(PAL_ASSET_MSG_INTRO_01, &g_pal_dialog) == 0)
        {
            speaker1 = LAVAX_CSTR(g_pal_dialog.speaker);
            line1_1 = LAVAX_CSTR(g_pal_dialog.line0);
        }
        if (g_original_dialog1_msg_count > 0 && scene1_dialog0_msg_text(g_original_dialog1_msg_ids[0]) != 0)
        {
            speaker1 = scene1_dialog0_msg_text(g_original_dialog1_msg_ids[0]);
        }
        if (g_original_dialog1_msg_count > 1 && scene1_dialog0_msg_text(g_original_dialog1_msg_ids[1]) != 0)
        {
            line1_1 = scene1_dialog0_msg_text(g_original_dialog1_msg_ids[1]);
        }
        g_pal_dialog.frame_idx = 38;
        g_pal_dialog.overlay_res_id = PAL_RES_INTRO_OVERLAY;
        g_pal_dialog.overlay_mask_res_id = PAL_RES_INTRO_OVERLAY_MASK;
        g_pal_dialog.overlay_index = 1;
        pal_dialog_set_page_fields(g_original_dialog1_top, g_original_dialog1_face,
            (addr)speaker1, (addr)line1_1, 0, 0, 0);
        return;
    }
    if (step == 2 && g_original_dialog2_msg_count > 0)
    {
        char *speaker2;
        char *line2_0;
        char *line2_1;
        char *line2_2;

        speaker2 = "李大娘：";
        line2_0 = "又在作白日梦了！你也老大不";
        line2_1 = "小了，整天疯疯癫癫地，也不学";
        line2_2 = "学做正经事！";
        if (load_palmsg_dialog_asset(PAL_ASSET_MSG_INTRO_02, &g_pal_dialog) == 0)
        {
            speaker2 = LAVAX_CSTR(g_pal_dialog.speaker);
            line2_0 = LAVAX_CSTR(g_pal_dialog.line0);
            line2_1 = LAVAX_CSTR(g_pal_dialog.line1);
            line2_2 = LAVAX_CSTR(g_pal_dialog.line2);
        }
        if (g_original_dialog2_msg_count > 0 && scene1_dialog0_msg_text(g_original_dialog2_msg_ids[0]) != 0)
        {
            speaker2 = scene1_dialog0_msg_text(g_original_dialog2_msg_ids[0]);
        }
        if (g_original_dialog2_msg_count > 1 && scene1_dialog0_msg_text(g_original_dialog2_msg_ids[1]) != 0)
        {
            line2_0 = scene1_dialog0_msg_text(g_original_dialog2_msg_ids[1]);
        }
        if (g_original_dialog2_msg_count > 2 && scene1_dialog0_msg_text(g_original_dialog2_msg_ids[2]) != 0)
        {
            line2_1 = scene1_dialog0_msg_text(g_original_dialog2_msg_ids[2]);
        }
        if (g_original_dialog2_msg_count > 3 && scene1_dialog0_msg_text(g_original_dialog2_msg_ids[3]) != 0)
        {
            line2_2 = scene1_dialog0_msg_text(g_original_dialog2_msg_ids[3]);
        }
        g_pal_dialog.frame_idx = 38;
        g_pal_dialog.overlay_res_id = PAL_RES_INTRO_OVERLAY;
        g_pal_dialog.overlay_mask_res_id = PAL_RES_INTRO_OVERLAY_MASK;
        g_pal_dialog.overlay_index = 2;
        pal_dialog_set_page_fields(g_original_dialog2_top, g_original_dialog2_face,
            (addr)speaker2, (addr)line2_0, (addr)line2_1, (addr)line2_2, 0);
        return;
    }
    fill_story_intro_page(step, &g_pal_dialog);
    if (load_palmsg_dialog_asset(PAL_ASSET_MSG_INTRO_00 + step, &g_pal_dialog) != 0)
    {
        fill_story_intro_page(step, &g_pal_dialog);
    }
}

/* 厨房接到送菜差事后，桌上会出现一份待端走的酒菜。 */
void draw_kitchen_serve_sprite()
{
    int dish_x;
    int dish_y;

    dish_x = room_world_to_screen_x(INN_KITCHEN_TABLE_WORLD_X) - KITCHEN_SERVE_W / 2;
    dish_y = room_world_to_screen_y(INN_KITCHEN_TABLE_WORLD_Y) - KITCHEN_SERVE_H;
    blit_packed_sprite_clip_h_nofade(g_kitchen_serve_mask_buf,
        KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_STRIDE, KITCHEN_SERVE_H,
        dish_x, dish_y);
    blit_packed_sprite_clip_h_nofade(g_kitchen_serve_buf,
        KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_STRIDE, KITCHEN_SERVE_H,
        dish_x, dish_y);
}

/* 客房二桌上的摆盘位置。 */
void draw_aunt_room_serve_sprite()
{
    int dish_x;
    int dish_y;

    dish_x = room_world_to_screen_x(INN_GUEST_ROOM_RIGHT_TABLE_WORLD_X) - KITCHEN_SERVE_W / 2;
    dish_y = room_world_to_screen_y(INN_GUEST_ROOM_RIGHT_TABLE_WORLD_Y) - KITCHEN_SERVE_H;
    blit_packed_sprite_clip_h_nofade(g_kitchen_serve_mask_buf,
        KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_STRIDE, KITCHEN_SERVE_H,
        dish_x, dish_y);
    blit_packed_sprite_clip_h_nofade(g_kitchen_serve_buf,
        KITCHEN_SERVE_W, KITCHEN_SERVE_H, KITCHEN_SERVE_STRIDE, KITCHEN_SERVE_H,
        dish_x, dish_y);
}

/* 输出一行调试日志（仅当 ENABLE_DEBUG_LOG 启用时生效） */
void log_line(char *s)
{
    if (ENABLE_DEBUG_LOG)
    {
        printf("%s\n", s);
    }
}

/* 输出一个 long 值的调试日志（高低位分开显示） */
void log_long(char *prefix, long value)
{
    char line0[64];
    char line1[64];
    sprintf(line0, "%s hi=%d", prefix, (int)(value / 10000));
    sprintf(line1, "%s lo=%d", prefix, (int)(value % 10000));
    log_line(line0);
    log_line(line1);
}

void log_phase_change_if_needed()
{
    char line[64];

    if (g_last_logged_phase == g_app.phase)
    {
        return;
    }
    sprintf(line, "phase=%d", g_app.phase);
    log_line(line);
    g_last_logged_phase = g_app.phase;
}

void log_current_dialog_page()
{
    char line[96];

    if (!g_pal_dialog.active)
    {
        return;
    }
    sprintf(line, "dialog-load seg=%d step=%d/%d top=%d face=%d",
        g_pal_dialog.source_segment,
        g_pal_dialog.step,
        g_pal_dialog.last_step,
        g_pal_dialog.top,
        g_pal_dialog.face_id);
    log_line(line);
}

void log_asset_source_once(int *flag, char *source_name)
{
    char line[64];

    if (*flag)
    {
        return;
    }
    sprintf(line, "asset-source=%s", source_name);
    log_line(line);
    *flag = 1;
}

void log_asset_fallback_once(int *flag, char *source_name)
{
    char line[64];

    if (*flag)
    {
        return;
    }
    sprintf(line, "asset-fallback=%s", source_name);
    log_line(line);
    *flag = 1;
}

/* 从文件流读取 32 位小端序无符号整数 */
long read_u32_le(LAVA_FILE_HANDLE fp)
{
    long b0;
    long b1;
    long b2;
    long b3;

    b0 = getc(fp);
    b1 = getc(fp);
    b2 = getc(fp);
    b3 = getc(fp);
    if (b0 < 0 || b1 < 0 || b2 < 0 || b3 < 0)
    {
        return -1;
    }

    return (b0 & 255) |
        ((b1 & 255) << 8) |
        ((b2 & 255) << 16) |
        ((b3 & 255) << 24);
}

/* 从内存缓冲区读取 16 位小端序无符号整数 */
int read_u16_le(char *p)
{
    return (p[0] & 255) | ((p[1] & 255) << 8);
}

void write_u16_le(char *p, int v)
{
    p[0] = v & 255;
    p[1] = (v >> 8) & 255;
}

/* 从内存缓冲区读取 32 位小端序无符号整数 */
long read_mem_u32_le(char *p)
{
    return (p[0] & 255) |
        ((p[1] & 255) << 8) |
        ((p[2] & 255) << 16) |
        ((p[3] & 255) << 24);
}

/* 获取 MKF 文件的分块数量 */
int mkf_chunk_count(LAVA_FILE_HANDLE fp)
{
    long offset0;

    fseek(fp, 0, SEEK_SET);
    offset0 = read_u32_le(fp);
    if (offset0 < 4)
    {
        return 0;
    }
    return (int)(offset0 / 4 - 1);
}

/* 获取 MKF 文件指定分块的字节大小 */
long mkf_chunk_size(LAVA_FILE_HANDLE fp, int chunk_num)
{
    int count;
    long offset0;
    long offset1;

    count = mkf_chunk_count(fp);
    if (chunk_num < 0 || chunk_num >= count)
    {
        return -1;
    }

    fseek(fp, chunk_num * 4, SEEK_SET);
    offset0 = read_u32_le(fp);
    offset1 = read_u32_le(fp);
    if (offset0 < 0 || offset1 < 0 || offset1 < offset0)
    {
        return -1;
    }

    return offset1 - offset0;
}

/* 从 MKF 文件读取指定分块到缓冲区，返回实际读取长度 */
long mkf_read_chunk(LAVA_FILE_HANDLE fp, int chunk_num, char *buf, long buf_size)
{
    int count;
    long offset0;
    long offset1;
    long chunk_len;
    long i;
    int c;

    count = mkf_chunk_count(fp);
    if (chunk_num < 0 || chunk_num >= count)
    {
        return -1;
    }

    fseek(fp, chunk_num * 4, SEEK_SET);
    offset0 = read_u32_le(fp);
    offset1 = read_u32_le(fp);
    if (offset0 < 0 || offset1 < 0 || offset1 < offset0)
    {
        return -1;
    }

    chunk_len = offset1 - offset0;
    if (chunk_len > buf_size)
    {
        return -2;
    }

    fseek(fp, offset0, SEEK_SET);
    i = 0;
    while (i < chunk_len)
    {
        c = getc(fp);
        if (c < 0)
        {
            return -1;
        }
        buf[i] = c;
        i = i + 1;
    }

    return chunk_len;
}

/* 在 YJ1 压缩数据中从指定位偏移读取若干位 */
int yj1_get_bits_at(char *base, long base_idx, int *bitptr, int count)
{
    long temp_idx;
    int bptr;
    long mask;
    long word0;
    long word1;

    temp_idx = base_idx + (((*bitptr >> 4) << 1));
    bptr = *bitptr & 0xf;
    *bitptr = *bitptr + count;
    word0 = (base[temp_idx] & 255) | ((base[temp_idx + 1] & 255) << 8);
    word1 = (base[temp_idx + 2] & 255) | ((base[temp_idx + 3] & 255) << 8);
    if (count > 16 - bptr)
    {
        count = count + bptr - 16;
        mask = 0xffff >> bptr;
        return (int)(((word0 & mask) << count) |
            (word1 >> (16 - count)));
    }
    return (int)((((word0 << bptr) & 0xffff) >> (16 - count)));
}

/* 在 YJ1 压缩数据中读取循环次数 */
int yj1_get_loop_at(char *base, long base_idx, long header_idx, int *bitptr)
{
    int temp;
    int first;
    int len_bits;
    int value;

    first = yj1_get_bits_at(base, base_idx, bitptr, 1);
    if (first)
    {
        value = base[header_idx + 0x13] & 255;
        if (g_app.debug_loop_once == 0)
        {
            g_app.debug_loop_once = 1;
            log_long("loop first", first);
            log_long("loop temp", -1);
            log_long("loop len", -1);
            log_long("loop val", value);
            log_long("loop bp", *bitptr);
        }
        return value;
    }

    temp = yj1_get_bits_at(base, base_idx, bitptr, 2);
    if (temp)
    {
        len_bits = base[header_idx + 0x10 + temp] & 255;
        value = yj1_get_bits_at(base, base_idx, bitptr, len_bits);
        if (g_app.debug_loop_once == 0)
        {
            g_app.debug_loop_once = 1;
            log_long("loop first", first);
            log_long("loop temp", temp);
            log_long("loop len", len_bits);
            log_long("loop val", value);
            log_long("loop bp", *bitptr);
        }
        return value;
    }
    value = base[header_idx + 0x14] & 255;
    if (g_app.debug_loop_once == 0)
    {
        g_app.debug_loop_once = 1;
        log_long("loop first", first);
        log_long("loop temp", temp);
        log_long("loop len", 0);
        log_long("loop val", value);
        log_long("loop bp", *bitptr);
    }
    return value;
}

/* 在 YJ1 压缩数据中读取 LZ 匹配计数值 */
int yj1_get_count_at(char *base, long base_idx, long header_idx, int *bitptr)
{
    int temp;
    int first;
    int len_bits;
    int value;

    temp = yj1_get_bits_at(base, base_idx, bitptr, 2);
    if (temp != 0)
    {
        first = yj1_get_bits_at(base, base_idx, bitptr, 1);
        if (first)
        {
            len_bits = base[header_idx + 0x0f + temp] & 255;
            value = yj1_get_bits_at(base, base_idx, bitptr, len_bits);
            if (g_app.debug_count_once == 0)
            {
                g_app.debug_count_once = 1;
                log_long("cnt temp", temp);
                log_long("cnt fst", first);
                log_long("cnt len", len_bits);
                log_long("cnt val", value);
                log_long("cnt bp", *bitptr);
            }
            return value;
        }
        value = read_u16_le(base + header_idx + 4 + temp * 2);
        if (g_app.debug_count_once == 0)
        {
            g_app.debug_count_once = 1;
            log_long("cnt temp", temp);
            log_long("cnt fst", first);
            log_long("cnt len", -1);
            log_long("cnt val", value);
            log_long("cnt bp", *bitptr);
        }
        return value;
    }
    value = read_u16_le(base + header_idx + 4);
    if (g_app.debug_count_once == 0)
    {
        g_app.debug_count_once = 1;
        log_long("cnt temp", temp);
        log_long("cnt fst", -1);
        log_long("cnt len", 0);
        log_long("cnt val", value);
        log_long("cnt bp", *bitptr);
    }
    return value;
}

/* 构建 YJ1 解码用的霍夫曼树 */
void yj1_build_tree(char *src, int tree_len)
{
    int i;
    int bitptr;
    char *flag;

    bitptr = 0;
    flag = src + 16 + tree_len;

    g_yj1_leaf[0] = 0;
    g_yj1_value[0] = 0;
    g_yj1_left[0] = 1;
    g_yj1_right[0] = 2;

    for (i = 1; i <= tree_len; i++)
    {
        g_yj1_leaf[i] = yj1_get_bits_at(flag, 0, &bitptr, 1) ? 0 : 1;
        g_yj1_value[i] = src[15 + i];
        if (g_yj1_leaf[i])
        {
            g_yj1_left[i] = 0;
            g_yj1_right[i] = 0;
        }
        else
        {
            g_yj1_left[i] = (g_yj1_value[i] & 255) * 2 + 1;
            g_yj1_right[i] = g_yj1_left[i] + 1;
        }
    }

    log_long("tree v1", g_yj1_value[1] & 255);
    log_long("tree l1", g_yj1_leaf[1] & 255);
    log_long("tree v2", g_yj1_value[2] & 255);
    log_long("tree l2", g_yj1_leaf[2] & 255);
}

/* YJ1 解压缩主函数，将压缩数据解压到目标缓冲区 */
long yj1_decompress(char *src, char *dst, long dst_size)
{
    long unpack_len;
    int block_count;
    int tree_len;
    int i;
    long dst_ptr;
    int src_advance;
    int bitptr;
    int loop;
    int node;
    int count;
    int pos_sel;
    int pos;
    long src_idx;
    long header_idx;
    int dbg_bitptr;
    int dbg_a;
    int dbg_b;
    int dbg_c;

    if (read_mem_u32_le(src) != 0x315f4a59)
    {
        log_line("YJ1 bad signature");
        return -1;
    }

    unpack_len = read_mem_u32_le(src + 4);
    log_long("YJ1 unpack", unpack_len);
    if (unpack_len > dst_size)
    {
        log_line("YJ1 unpack too large");
        return -1;
    }

    block_count = read_u16_le(src + 12);
    tree_len = (src[15] & 255) * 2;
    log_long("YJ1 blocks", block_count);
    log_long("YJ1 tree", tree_len);
    yj1_build_tree(src, tree_len);

    src_idx = 16 + tree_len + ((((tree_len & 0xf) ? (tree_len >> 4) + 1 : (tree_len >> 4)) << 1));
    log_long("YJ1 data", src_idx);
    dst_ptr = 0;

    for (i = 0; i < block_count; i++)
    {
        if (i < 3)
        {
            log_long("YJ1 block", i);
            log_long("hdr idx", src_idx);
            log_long("hdr unc", read_u16_le(src + src_idx));
            log_long("hdr cmp", read_u16_le(src + src_idx + 2));
            log_long("rep0", read_u16_le(src + src_idx + 4));
            log_long("rep1", read_u16_le(src + src_idx + 6));
            log_long("rep2", read_u16_le(src + src_idx + 8));
            log_long("rep3", read_u16_le(src + src_idx + 10));
            log_long("off0", src[src_idx + 12] & 255);
            log_long("off1", src[src_idx + 13] & 255);
            log_long("off2", src[src_idx + 14] & 255);
            log_long("off3", src[src_idx + 15] & 255);
            log_long("rc0", src[src_idx + 16] & 255);
            log_long("rc1", src[src_idx + 17] & 255);
            log_long("rc2", src[src_idx + 18] & 255);
            log_long("cc0", src[src_idx + 19] & 255);
            log_long("cc1", src[src_idx + 20] & 255);
            log_long("cc2", src[src_idx + 21] & 255);
            log_long("ct0", src[src_idx + 22] & 255);
            log_long("ct1", src[src_idx + 23] & 255);
        }
        header_idx = src_idx;
        src_idx = src_idx + 4;
        if (read_u16_le(src + header_idx + 2) == 0)
        {
            int hul;
            hul = read_u16_le(src + header_idx + 0);
            while (hul--)
            {
                dst[dst_ptr++] = src[src_idx++];
            }
            continue;
        }

        src_idx = src_idx + 20;
        bitptr = 0;
        for (;;)
        {
            if (i == 0 && dst_ptr == 0)
            {
                dbg_bitptr = 0;
                dbg_a = yj1_get_bits_at(src, src_idx, &dbg_bitptr, 1);
                dbg_b = yj1_get_bits_at(src, src_idx, &dbg_bitptr, 2);
                dbg_c = yj1_get_bits_at(src, src_idx, &dbg_bitptr, 6);
                log_long("dbg a", dbg_a);
                log_long("dbg b", dbg_b);
                log_long("dbg c", dbg_c);
                log_long("dbg bp", dbg_bitptr);
                log_long("loop h22", src[header_idx + 22] & 255);
                log_long("loop h23", src[header_idx + 23] & 255);
                log_long("loop h20", src[header_idx + 20] & 255);
            }
            loop = yj1_get_loop_at(src, src_idx, header_idx, &bitptr);
            if (i == 0 && dst_ptr == 0)
            {
                log_long("lit loop", loop);
                log_long("lit bit0", bitptr);
            }
            if (loop > 2048)
            {
                log_long("YJ1 bad loop1", loop);
                return -1;
            }
            if (loop == 0)
            {
                break;
            }

            while (loop--)
            {
                node = 0;
                while (!g_yj1_leaf[node])
                {
                    if (yj1_get_bits_at(src, src_idx, &bitptr, 1))
                    {
                        node = g_yj1_right[node];
                    }
                    else
                    {
                        node = g_yj1_left[node];
                    }
                }
                if (i == 0 && dst_ptr == 0) g_app.lit0 = g_yj1_value[node] & 255;
                if (i == 0 && dst_ptr == 1) g_app.lit1 = g_yj1_value[node] & 255;
                if (i == 0 && dst_ptr == 2) g_app.lit2 = g_yj1_value[node] & 255;
                if (i == 0 && dst_ptr == 3) g_app.lit3 = g_yj1_value[node] & 255;
                dst[dst_ptr++] = g_yj1_value[node];
            }

            if (i == 0 && g_app.lit3 != 0)
            {
                log_long("lit1 bp", bitptr);
                log_long("lit1 a", g_app.lit0);
                log_long("lit1 b", g_app.lit1);
                log_long("lit1 c", g_app.lit2);
                log_long("lit1 d", g_app.lit3);
            }

            loop = yj1_get_loop_at(src, src_idx, header_idx, &bitptr);
            if (loop > 2048)
            {
                log_long("YJ1 bad loop2", loop);
                return -1;
            }
            if (loop == 0)
            {
                break;
            }

            while (loop--)
            {
                count = yj1_get_count_at(src, src_idx, header_idx, &bitptr);
                pos_sel = yj1_get_bits_at(src, src_idx, &bitptr, 2);
                if (i == 0 && dst_ptr < 128)
                {
                    log_long("lz olen", src[header_idx + 12 + pos_sel] & 255);
                }
                pos = yj1_get_bits_at(src, src_idx, &bitptr, src[header_idx + 12 + pos_sel] & 255);
                if (i == 0 && dst_ptr < 128)
                {
                    log_long("lz bit", bitptr);
                    log_long("lz count", count);
                    log_long("lz psel", pos_sel);
                    log_long("lz pos", pos);
                }
                if (count > 4096)
                {
                    log_long("YJ1 bad count", count);
                    return -1;
                }
                if (pos <= 0 || pos > dst_ptr)
                {
                    log_long("YJ1 bad pos", pos);
                    log_long("YJ1 dst", dst_ptr);
                    return -1;
                }
                while (count--)
                {
                    dst[dst_ptr] = dst[dst_ptr - pos];
                    dst_ptr = dst_ptr + 1;
                    if (dst_ptr > dst_size)
                    {
                        log_line("YJ1 dst overflow");
                        return -1;
                    }
                }
            }
        }

        src_advance = read_u16_le(src + header_idx + 2);
        src_idx = header_idx + src_advance;
    }

    return unpack_len;
}

/* 根据调色板数据构建 256 色到 16 级灰度的映射表 */
void build_gray_palette(char *dst_gray_palette)
{
    int i;
    int r;
    int g;
    int b;
    int gray;

    for (i = 0; i < 256; i++)
    {
        r = (g_palette_buf[i * 3] & 255) << 2;
        g = (g_palette_buf[i * 3 + 1] & 255) << 2;
        b = (g_palette_buf[i * 3 + 2] & 255) << 2;
        gray = (r * 30 + g * 59 + b * 11) / 100;
        gray = gray >> 4;
        if (gray > 15)
        {
            gray = 15;
        }
        dst_gray_palette[i] = 15 - gray;
    }
}

/* 从 PAT.MKF 加载指定调色板分块并转为灰度映射表 */
int load_palette_chunk(int chunk_num, char *dst_gray_palette)
{
    LAVA_FILE_HANDLE fp;
    long read_len;

    fp = fopen("PAT.MKF", "rb");
    if (fp == 0)
    {
        log_line("PAT.MKF open failed");
        return -1;
    }

    read_len = mkf_read_chunk(fp, chunk_num, g_palette_buf, 1536);
    fclose(fp);
    log_long("PAT read", read_len);
    if (read_len < 768)
    {
        log_line("PAT chunk read failed");
        return -1;
    }

    build_gray_palette(dst_gray_palette);
    return 0;
}

/* 加载菜单和 Splash 两套调色板 */
int load_palettes()
{
    if (load_palette_chunk(MENU_PALETTE_CHUNK, g_menu_gray_palette) != 0)
    {
        return -1;
    }

    if (load_palette_chunk(SPLASH_PALETTE_CHUNK, g_gray_palette) != 0)
    {
        return -1;
    }

    return 0;
}

/* 加载原始 FBP 格式图片数据（320x200 索引色） */
int load_raw_fbp(char *filename, char *dst)
{
    LAVA_FILE_HANDLE fp;
    long read_len;
    long i;
    int c;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("raw open failed");
        return -1;
    }

    i = 0;
    while (i < FBP_W * FBP_H)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            log_line(filename);
            log_line("raw read failed");
            return -1;
        }
        dst[i] = c;
        i = i + 1;
    }
    fclose(fp);

    read_len = FBP_W * FBP_H;
    g_app.decode_len = read_len;
    log_long("RAW read", read_len);

    g_app.sample0 = dst[0] & 255;
    g_app.sample1 = dst[(FBP_H / 2) * FBP_W + (FBP_W / 2)] & 255;
    g_app.sample2 = dst[(FBP_H - 1) * FBP_W + (FBP_W - 1)] & 255;
    log_long("FBP px0", g_app.sample0);
    log_long("FBP px1", g_app.sample1);
    log_long("FBP px2", g_app.sample2);

    return 0;
}

/* 将打包格式的屏幕数据复制到屏幕缓冲区 */
void copy_packed_screen(char *srcbuf)
{
    int i;

    for (i = 0; i < SCREEN_BYTES; i++)
    {
        g_screen_buf[i] = srcbuf[i];
    }
}

/* 构建两套 16 级淡入淡出查找表：一套朝黑，一套朝白。 */
void build_fade_byte_table()
{
    int fade;
    int packed;
    int hi;
    int lo;

    for (fade = 0; fade < 16; fade++)
    {
        for (packed = 0; packed < 256; packed++)
        {
            hi = (packed >> 4) & 15;
            lo = packed & 15;
            hi = hi + ((15 - hi) * fade) / 15;
            lo = lo + ((15 - lo) * fade) / 15;
            g_fade_table[fade * 256 + packed] = (hi << 4) | lo;
            hi = ((packed >> 4) & 15) - (((packed >> 4) & 15) * fade) / 15;
            lo = (packed & 15) - ((packed & 15) * fade) / 15;
            g_fade_white_table[fade * 256 + packed] = (hi << 4) | lo;
        }
    }
}

/* 从文件精确读取指定字节数到缓冲区。
 * hall walk mask 已超过 LavaX 16 位 int，循环计数必须用 long。 */
int load_raw_exact(char *filename, char *dst, long bytes)
{
    LAVA_FILE_HANDLE fp;
    long i;
    int c;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("raw open failed");
        return -1;
    }

    for (i = 0; i < bytes; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            log_line(filename);
            log_line("raw read failed");
            return -1;
        }
        dst[i] = c;
    }
    fclose(fp);
    return 0;
}

/* 从文件指定偏移读取一段连续字节，适合按帧/按头像做小缓存。 */
int load_raw_exact_offset(char *filename, long offset, char *dst, long bytes)
{
    LAVA_FILE_HANDLE fp;
    long i;
    int c;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("raw open failed");
        return -1;
    }
    fseek(fp, offset, SEEK_SET);

    for (i = 0; i < bytes; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            log_line(filename);
            log_line("raw read failed");
            return -1;
        }
        dst[i] = c;
    }
    fclose(fp);
    return 0;
}

long read_file_le32(LAVA_FILE_HANDLE fp)
{
    int b0;
    int b1;
    int b2;
    int b3;

    b0 = getc(fp);
    b1 = getc(fp);
    b2 = getc(fp);
    b3 = getc(fp);
    if (b0 < 0 || b1 < 0 || b2 < 0 || b3 < 0)
    {
        return -1;
    }
    return (long)b0 | ((long)b1 << 8) | ((long)b2 << 16) | ((long)b3 << 24);
}

int read_file_le16(LAVA_FILE_HANDLE fp)
{
    int b0;
    int b1;

    b0 = getc(fp);
    b1 = getc(fp);
    if (b0 < 0 || b1 < 0)
    {
        return -1;
    }
    return b0 | (b1 << 8);
}

int read_file_u16_into(LAVA_FILE_HANDLE fp, int *out)
{
    int b0;
    int b1;

    b0 = getc(fp);
    b1 = getc(fp);
    if (b0 < 0 || b1 < 0)
    {
        return -1;
    }
    *out = b0 | (b1 << 8);
    return 0;
}

int pal_asset_find_in_index(char *idx_name, int asset_id, long *offset, long *length)
{
    LAVA_FILE_HANDLE fp;
    long version;
    long count;
    long record_size;
    long i;
    long id;
    long type;
    long off;
    long len;
    long width;
    long height;
    long flags;

    fp = fopen(idx_name, "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, 8, SEEK_SET);
    version = read_file_le32(fp);
    count = read_file_le32(fp);
    record_size = read_file_le32(fp);
    if (version < 0 || count < 0 || record_size != 28)
    {
        fclose(fp);
        return -1;
    }
    for (i = 0; i < count; i++)
    {
        id = read_file_le32(fp);
        type = read_file_le32(fp);
        off = read_file_le32(fp);
        len = read_file_le32(fp);
        width = read_file_le32(fp);
        height = read_file_le32(fp);
        flags = read_file_le32(fp);
        if (id < 0 || type < 0 || off < 0 || len < 0 || width < 0 || height < 0 || flags < 0)
        {
            fclose(fp);
            return -1;
        }
        if (id == asset_id)
        {
            *offset = off;
            *length = len;
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return -1;
}

int load_palspr_asset_unit_index(int asset_id, int unit_idx, char *dst, long bytes)
{
    long offset;
    long length;

    if (pal_asset_find_in_index("PALSPR.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    if (offset < 0 || bytes <= 0 || length < bytes * (unit_idx + 1))
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palspr, "PALSPR");
    return load_raw_exact_offset("PALSPR.DAT", offset + bytes * unit_idx, dst, bytes);
}

int palspr_asset_id_for_res(int res_id)
{
    if (res_id == PAL_RES_STORY_ACTOR) return PAL_ASSET_SPRITE_STORY_ACTOR;
    if (res_id == PAL_RES_STORY_ACTOR_MASK) return PAL_ASSET_SPRITE_STORY_ACTOR_MASK;
    if (res_id == PAL_RES_STORY_ACTOR_193) return PAL_ASSET_SPRITE_STORY_ACTOR_193;
    if (res_id == PAL_RES_STORY_ACTOR_193_MASK) return PAL_ASSET_SPRITE_STORY_ACTOR_193_MASK;
    if (res_id == PAL_RES_STORY_ACTOR_627) return PAL_ASSET_SPRITE_STORY_ACTOR_627;
    if (res_id == PAL_RES_STORY_ACTOR_627_MASK) return PAL_ASSET_SPRITE_STORY_ACTOR_627_MASK;
    if (res_id == PAL_RES_INN_NPC) return PAL_ASSET_SPRITE_INN_NPC;
    if (res_id == PAL_RES_INN_NPC_MASK) return PAL_ASSET_SPRITE_INN_NPC_MASK;
    if (res_id == PAL_RES_TITLE) return PAL_ASSET_SPRITE_TITLE;
    if (res_id == PAL_RES_TITLE_MASK) return PAL_ASSET_SPRITE_TITLE_MASK;
    if (res_id == PAL_RES_KITCHEN_SERVE) return PAL_ASSET_SPRITE_KITCHEN_SERVE;
    if (res_id == PAL_RES_KITCHEN_SERVE_MASK) return PAL_ASSET_SPRITE_KITCHEN_SERVE_MASK;
    if (res_id == PAL_RES_STORY_FACES) return PAL_ASSET_FACE_STORY_FACES;
    if (res_id == PAL_RES_STORY_FACES_MASK) return PAL_ASSET_FACE_STORY_FACES_MASK;
    if (res_id == PAL_RES_INTRO_OVERLAY) return PAL_ASSET_OVERLAY_INTRO;
    if (res_id == PAL_RES_INTRO_OVERLAY_MASK) return PAL_ASSET_OVERLAY_INTRO_MASK;
    if (res_id == PAL_RES_NUDGE_OVERLAY) return PAL_ASSET_OVERLAY_NUDGE;
    if (res_id == PAL_RES_NUDGE_OVERLAY_MASK) return PAL_ASSET_OVERLAY_NUDGE_MASK;
    if (res_id == PAL_RES_HALL_OVERLAY) return PAL_ASSET_OVERLAY_HALL;
    if (res_id == PAL_RES_HALL_OVERLAY_MASK) return PAL_ASSET_OVERLAY_HALL_MASK;
    if (res_id == PAL_RES_TASK_OVERLAY) return PAL_ASSET_OVERLAY_TASK;
    if (res_id == PAL_RES_TASK_OVERLAY_MASK) return PAL_ASSET_OVERLAY_TASK_MASK;
    return 0;
}

int load_palmap_asset_p2_surface(int asset_id, char *dst, int width, int height)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long length;
    int c;
    int p0;
    int p1;
    int p2;
    int p3;
    int stride_p2;
    int stride;
    int row;
    int col;
    long need_bytes;
    long i;

    if (pal_asset_find_in_index("PALMAP.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    stride_p2 = (width + 3) / 4;
    stride = (width + 1) / 2;
    need_bytes = (long)stride_p2 * height;
    if (length < need_bytes)
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palmap, "PALMAP");
    fp = fopen("PALMAP.DAT", "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, offset, SEEK_SET);
    for (row = 0; row < height; row++)
    {
        for (col = 0; col < stride_p2; col++)
        {
            c = getc(fp);
            if (c < 0)
            {
                fclose(fp);
                return -1;
            }
            p0 = ((c >> 6) & 3) * 5;
            p1 = ((c >> 4) & 3) * 5;
            p2 = ((c >> 2) & 3) * 5;
            p3 = (c & 3) * 5;
            i = row * stride + col * 2;
            if (col * 4 < width)
            {
                dst[i] = (p0 << 4) | p1;
            }
            if (col * 4 + 2 < width)
            {
                dst[i + 1] = (p2 << 4) | p3;
            }
        }
    }
    fclose(fp);
    return 0;
}

int palmap_pan_asset_id_for_res(int res_id)
{
    if (res_id == PAL_RES_ROOM_INTRO_PAN) return PAL_ASSET_SCENE_ROOM_INTRO_PAN;
    if (res_id == PAL_RES_ROOM_NUDGE_PAN) return PAL_ASSET_SCENE_ROOM_NUDGE_PAN;
    if (res_id == PAL_RES_STORAGE_ROOM_PAN) return PAL_ASSET_SCENE_STORAGE_PAN;
    if (res_id == PAL_RES_AUNT_ROOM_PAN) return PAL_ASSET_SCENE_AUNT_PAN;
    if (res_id == PAL_RES_CORRIDOR_ROOM_LEFT_PAN) return PAL_ASSET_SCENE_CORRIDOR_LEFT_PAN;
    if (res_id == PAL_RES_HALL_REWARD_PAN) return PAL_ASSET_SCENE_HALL_REWARD_PAN;
    if (res_id == PAL_RES_HALL_TASK_PAN) return PAL_ASSET_SCENE_HALL_TASK_PAN;
    if (res_id == PAL_RES_HALL_SERVE_PAN) return PAL_ASSET_SCENE_HALL_SERVE_PAN;
    if (res_id == PAL_RES_HALL_DRUNK_PAN) return PAL_ASSET_SCENE_HALL_DRUNK_PAN;
    if (res_id == PAL_RES_HALL_SHRIMP_PAN) return PAL_ASSET_SCENE_HALL_SHRIMP_PAN;
    if (res_id == PAL_RES_HALL_LINGER_LEADER_PAN) return PAL_ASSET_SCENE_HALL_LINGER_LEADER_PAN;
    if (res_id == PAL_RES_HALL_LINGER_LACKEY_PAN) return PAL_ASSET_SCENE_HALL_LINGER_LACKEY_PAN;
    if (res_id == PAL_RES_HALL_LINGER_FOOD_PAN) return PAL_ASSET_SCENE_HALL_LINGER_FOOD_PAN;
    if (res_id == PAL_RES_HALL_REWARD_WEST_PAN) return PAL_ASSET_SCENE_HALL_REWARD_WEST_PAN;
    if (res_id == PAL_RES_HALL_TASK_WEST_PAN) return PAL_ASSET_SCENE_HALL_TASK_WEST_PAN;
    if (res_id == PAL_RES_HALL_SERVE_WEST_PAN) return PAL_ASSET_SCENE_HALL_SERVE_WEST_PAN;
    if (res_id == PAL_RES_HALL_DRUNK_WEST_PAN) return PAL_ASSET_SCENE_HALL_DRUNK_WEST_PAN;
    if (res_id == PAL_RES_HALL_SHRIMP_WEST_PAN) return PAL_ASSET_SCENE_HALL_SHRIMP_WEST_PAN;
    if (res_id == PAL_RES_HALL_LINGER_LEADER_WEST_PAN) return PAL_ASSET_SCENE_HALL_LINGER_LEADER_WEST_PAN;
    if (res_id == PAL_RES_HALL_LINGER_LACKEY_WEST_PAN) return PAL_ASSET_SCENE_HALL_LINGER_LACKEY_WEST_PAN;
    if (res_id == PAL_RES_HALL_LINGER_FOOD_WEST_PAN) return PAL_ASSET_SCENE_HALL_LINGER_FOOD_WEST_PAN;
    if (res_id == PAL_RES_OUTSIDE_PAN) return PAL_ASSET_SCENE_OUTSIDE_PAN;
    return 0;
}

int load_palmap_asset_exact(int asset_id, char *dst, long bytes)
{
    long offset;
    long length;
    char line[64];

    if (pal_asset_find_in_index("PALMAP.IDX", asset_id, &offset, &length) != 0)
    {
        sprintf(line, "palmap-exact-miss asset=%d", asset_id);
        log_line(line);
        return -1;
    }
    if (bytes <= 0 || length < bytes)
    {
        sprintf(line, "palmap-exact-short asset=%d", asset_id);
        log_line(line);
        return -1;
    }
    log_asset_source_once(&g_logged_source_palmap, "PALMAP");
    if (load_raw_exact_offset("PALMAP.DAT", offset, dst, bytes) != 0)
    {
        sprintf(line, "palmap-exact-readfail asset=%d", asset_id);
        log_line(line);
        return -1;
    }
    return 0;
}

int palmap_walk_asset_id_for_res(int res_id)
{
    if (res_id == PAL_RES_ROOM_INTRO_WALK_MASK) return PAL_ASSET_WALK_ROOM_INTRO;
    if (res_id == PAL_RES_ROOM_NUDGE_WALK_MASK) return PAL_ASSET_WALK_ROOM_NUDGE;
    if (res_id == PAL_RES_STORAGE_ROOM_WALK_MASK) return PAL_ASSET_WALK_STORAGE;
    if (res_id == PAL_RES_AUNT_ROOM_WALK_MASK) return PAL_ASSET_WALK_AUNT;
    if (res_id == PAL_RES_CORRIDOR_ROOM_LEFT_WALK_MASK) return PAL_ASSET_WALK_CORRIDOR_LEFT;
    if (res_id == PAL_RES_HALL_WALK_MASK) return PAL_ASSET_WALK_HALL;
    if (res_id == PAL_RES_HALL_WEST_WALK_MASK) return PAL_ASSET_WALK_HALL_WEST;
    if (res_id == PAL_RES_OUTSIDE_WALK_MASK) return PAL_ASSET_WALK_OUTSIDE;
    return 0;
}

int palfbp_asset_id_for_res(int res_id)
{
    if (res_id == PAL_RES_SPLASH_UP) return PAL_ASSET_FBP_SPLASH_UP;
    if (res_id == PAL_RES_SPLASH_DOWN) return PAL_ASSET_FBP_SPLASH_DOWN;
    if (res_id == PAL_RES_MENU_BG) return PAL_ASSET_FBP_MENU_BG;
    if (res_id == PAL_RES_STORY_SEQ) return PAL_ASSET_FBP_STORY_SEQ;
    return 0;
}

int load_palfbp_asset_p2_screen_unit(int asset_id, int unit_idx, char *dst)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long length;
    long frame_offset;
    int i;
    int c;

    if (pal_asset_find_in_index("PALFBP.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    frame_offset = (long)unit_idx * SCREEN_BYTES_P2;
    if (frame_offset < 0 || length < frame_offset + SCREEN_BYTES_P2)
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palfbp, "PALFBP");
    fp = fopen("PALFBP.DAT", "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, offset + frame_offset, SEEK_SET);
    for (i = 0; i < SCREEN_BYTES_P2; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }
        dst[i * 2] = ((((c >> 6) & 3) * 5) << 4) | (((c >> 4) & 3) * 5);
        dst[i * 2 + 1] = ((((c >> 2) & 3) * 5) << 4) | ((c & 3) * 5);
    }
    fclose(fp);
    return 0;
}

int load_palfbp_screen_frame(int asset_id, int frame, int invert)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long length;
    long frame_offset;
    int i;
    int c;
    int p0;
    int p1;
    int p2;
    int p3;

    if (pal_asset_find_in_index("PALFBP.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    frame_offset = (long)frame * SCREEN_BYTES_P2;
    if (frame_offset < 0 || length < frame_offset + SCREEN_BYTES_P2)
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palfbp, "PALFBP");
    fp = fopen("PALFBP.DAT", "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, offset + frame_offset, SEEK_SET);
    for (i = 0; i < SCREEN_BYTES_P2; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }
        p0 = ((c >> 6) & 3) * 5;
        p1 = ((c >> 4) & 3) * 5;
        p2 = ((c >> 2) & 3) * 5;
        p3 = (c & 3) * 5;
        if (invert)
        {
            p0 = 15 - p0;
            p1 = 15 - p1;
            p2 = 15 - p2;
            p3 = 15 - p3;
        }
        g_screen_buf[i * 2] = (p0 << 4) | p1;
        g_screen_buf[i * 2 + 1] = (p2 << 4) | p3;
    }
    fclose(fp);
    return 0;
}

int check_palfbp_asset_exists(int asset_id)
{
    long offset;
    long length;

    return pal_asset_find_in_index("PALFBP.IDX", asset_id, &offset, &length);
}

int load_palmsg_dialog_asset(int asset_id, struct PalDialogState *dialog)
{
    long offset;
    long length;
    int i;
    int pos;
    addr fields[5];

    if (pal_asset_find_in_index("PALMSG.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    if (length <= 4 || length >= PALMSG_PAGE_BUF_BYTES)
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palmsg, "PALMSG");
    if (load_raw_exact_offset("PALMSG.DAT", offset, g_palmsg_page_buf, length) != 0)
    {
        return -1;
    }
    dialog->top = g_palmsg_page_buf[0] + g_palmsg_page_buf[1] * 256;
    dialog->face_id = g_palmsg_page_buf[2] + g_palmsg_page_buf[3] * 256;
    pos = 4;
    for (i = 0; i < 5; i++)
    {
        if (pos >= length)
        {
            return -1;
        }
        fields[i] = (addr)(g_palmsg_page_buf + pos);
        while (pos < length && g_palmsg_page_buf[pos] != 0)
        {
            pos = pos + 1;
        }
        if (pos >= length)
        {
            return -1;
        }
        pos = pos + 1;
    }
    dialog->speaker = fields[0];
    dialog->line0 = fields[1];
    dialog->line1 = fields[2];
    dialog->line2 = fields[3];
    dialog->line3 = fields[4];
    return 0;
}

int palmsg_asset_id_for_segment_step(int segment, int step)
{
    if (segment >= INN_SEGMENT_NUDGE && segment <= INN_SEGMENT_LINGER)
    {
        return PAL_ASSET_MSG_NUDGE_00 + segment * 100 + step;
    }
    return 0;
}

char *pal_resource_filename(int res_id)
{
#define PAL_RES_CASE(id, name, kind, width, height, unit_bytes) if (res_id == (id)) return (name);
    PAL_RESOURCE_DESC_LIST(PAL_RES_CASE)
#undef PAL_RES_CASE
    return "";
}

int pal_resource_kind(int res_id)
{
#define PAL_RES_CASE(id, name, kind, width, height, unit_bytes) if (res_id == (id)) return (kind);
    PAL_RESOURCE_DESC_LIST(PAL_RES_CASE)
#undef PAL_RES_CASE
    return PAL_RES_KIND_NONE;
}

int pal_resource_width(int res_id)
{
#define PAL_RES_CASE(id, name, kind, width, height, unit_bytes) if (res_id == (id)) return (width);
    PAL_RESOURCE_DESC_LIST(PAL_RES_CASE)
#undef PAL_RES_CASE
    return 0;
}

int pal_resource_height(int res_id)
{
#define PAL_RES_CASE(id, name, kind, width, height, unit_bytes) if (res_id == (id)) return (height);
    PAL_RESOURCE_DESC_LIST(PAL_RES_CASE)
#undef PAL_RES_CASE
    return 0;
}

long pal_resource_unit_bytes(int res_id)
{
#define PAL_RES_CASE(id, name, kind, width, height, unit_bytes) if (res_id == (id)) return (long)(unit_bytes);
    PAL_RESOURCE_DESC_LIST(PAL_RES_CASE)
#undef PAL_RES_CASE
    return 0;
}

int check_resource_exists(int res_id)
{
    int asset_id;
    long offset;
    long length;

    if (check_file_exists(pal_resource_filename(res_id)) == 0)
    {
        return 0;
    }
    asset_id = palspr_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (pal_asset_find_in_index("PALSPR.IDX", asset_id, &offset, &length) == 0)
        {
            return 0;
        }
    }
    asset_id = palmap_pan_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (pal_asset_find_in_index("PALMAP.IDX", asset_id, &offset, &length) == 0)
        {
            return 0;
        }
    }
    asset_id = palmap_walk_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (pal_asset_find_in_index("PALMAP.IDX", asset_id, &offset, &length) == 0)
        {
            return 0;
        }
    }
    asset_id = palfbp_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (pal_asset_find_in_index("PALFBP.IDX", asset_id, &offset, &length) == 0)
        {
            return 0;
        }
    }
    return -1;
}

int load_resource_p2_exact(int res_id, char *dst)
{
    int asset_id;

    asset_id = palfbp_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (load_palfbp_asset_p2_screen_unit(asset_id, 0, dst) == 0)
        {
            return 0;
        }
    }
    return load_raw_p2_exact(pal_resource_filename(res_id), dst);
}

int load_resource_exact(int res_id, char *dst, long bytes)
{
    int asset_id;
    char line[48];

    asset_id = palspr_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (load_palspr_asset_unit_index(asset_id, 0, dst, bytes) == 0)
        {
            return 0;
        }
    }
    asset_id = palmap_walk_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (load_palmap_asset_exact(asset_id, dst, bytes) == 0)
        {
            return 0;
        }
        log_asset_fallback_once(&g_logged_fallback_palmap, "PALMAP");
        sprintf(line, "palmap-fallback res=%d", res_id);
        log_line(line);
    }
    return load_raw_exact(pal_resource_filename(res_id), dst, bytes);
}

int load_resource_exact_offset(int res_id, long offset, char *dst, long bytes)
{
    return load_raw_exact_offset(pal_resource_filename(res_id), offset, dst, bytes);
}

int load_resource_p2_surface(int res_id, char *dst, int width, int height)
{
    int asset_id;
    char line[48];

    asset_id = palmap_pan_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (load_palmap_asset_p2_surface(asset_id, dst, width, height) == 0)
        {
            return 0;
        }
        log_asset_fallback_once(&g_logged_fallback_palmap, "PALMAP");
        sprintf(line, "palmap-fallback res=%d", res_id);
        log_line(line);
    }
    return load_raw_p2_surface(pal_resource_filename(res_id), dst, width, height);
}

int load_resource_unit(int res_id, char *dst)
{
    int kind;

    kind = pal_resource_kind(res_id);
    if (kind == PAL_RES_KIND_P2_SCREEN)
    {
        return load_resource_p2_exact(res_id, dst);
    }
    if (kind == PAL_RES_KIND_P2_SURFACE)
    {
        return load_resource_surface_auto(res_id, dst);
    }
    return load_resource_exact(res_id, dst, pal_resource_unit_bytes(res_id));
}

int load_resource_unit_index(int res_id, int unit_idx, char *dst)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long i;
    int c;
    long bytes;
    int kind;
    int asset_id;

    bytes = pal_resource_unit_bytes(res_id);
    kind = pal_resource_kind(res_id);
    offset = bytes * unit_idx;
    if (kind == PAL_RES_KIND_P2_SCREEN)
    {
        asset_id = palfbp_asset_id_for_res(res_id);
        if (asset_id != 0)
        {
            if (load_palfbp_asset_p2_screen_unit(asset_id, unit_idx, dst) == 0)
            {
                return 0;
            }
        }
        fp = fopen(pal_resource_filename(res_id), "rb");
        if (fp == 0)
        {
            return -1;
        }
        fseek(fp, offset, SEEK_SET);
        for (i = 0; i < bytes; i++)
        {
            c = getc(fp);
            if (c < 0)
            {
                fclose(fp);
                return -1;
            }
            dst[i * 2] = ((((c >> 6) & 3) * 5) << 4) | (((c >> 4) & 3) * 5);
            dst[i * 2 + 1] = ((((c >> 2) & 3) * 5) << 4) | ((c & 3) * 5);
        }
        fclose(fp);
        return 0;
    }
    asset_id = palspr_asset_id_for_res(res_id);
    if (asset_id != 0)
    {
        if (load_palspr_asset_unit_index(asset_id, unit_idx, dst, bytes) == 0)
        {
            return 0;
        }
    }
    return load_resource_exact_offset(res_id, offset, dst, bytes);
}

int load_resource_surface_auto(int res_id, char *dst)
{
    return load_resource_p2_surface(res_id, dst,
        pal_resource_width(res_id),
        pal_resource_height(res_id));
}

/* 加载所有预处理素材资源（logo/dream/splash/menu/仙鹤/房间/大厅等） */
int load_prebaked_assets()
{
    int i;
    char filename[32];

    if (check_file_exists("logo.p2") != 0 && check_palfbp_asset_exists(PAL_ASSET_FBP_LOGO) != 0)
    {
        return -1;
    }
    if (check_file_exists("dream.p2") != 0 && check_palfbp_asset_exists(PAL_ASSET_FBP_DREAM) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORY_SEQ) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORY_FACES) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORY_FACES_MASK) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORY_ACTOR) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORY_ACTOR_MASK) != 0)
    {
        return -1;
    }
    g_story_actor_loaded_sprite_num = -1;
    g_story_actor_loaded_frame_idx = -1;
    if (check_resource_exists(PAL_RES_KITCHEN_SERVE) != 0 || check_resource_exists(PAL_RES_KITCHEN_SERVE_MASK) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_INTRO_OVERLAY) != 0 || check_resource_exists(PAL_RES_INTRO_OVERLAY_MASK) != 0 ||
        check_resource_exists(PAL_RES_NUDGE_OVERLAY) != 0 || check_resource_exists(PAL_RES_NUDGE_OVERLAY_MASK) != 0 ||
        check_resource_exists(PAL_RES_HALL_OVERLAY) != 0 || check_resource_exists(PAL_RES_HALL_OVERLAY_MASK) != 0 ||
        check_resource_exists(PAL_RES_TASK_OVERLAY) != 0 || check_resource_exists(PAL_RES_TASK_OVERLAY_MASK) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_INN_NPC) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_INN_NPC_MASK) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_ROOM_INTRO_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_ROOM_NUDGE_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_STORAGE_ROOM_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_AUNT_ROOM_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_CORRIDOR_ROOM_LEFT_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_OUTSIDE_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_REWARD_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_REWARD_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_TASK_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_TASK_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_SERVE_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_SERVE_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_DRUNK_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_DRUNK_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_SHRIMP_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_SHRIMP_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_LEADER_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_LEADER_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_LACKEY_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_LACKEY_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_FOOD_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_HALL_LINGER_FOOD_WEST_PAN) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_ROOM_INTRO_WALK_MASK) != 0 || check_resource_exists(PAL_RES_ROOM_NUDGE_WALK_MASK) != 0 ||
        check_resource_exists(PAL_RES_STORAGE_ROOM_WALK_MASK) != 0 || check_resource_exists(PAL_RES_AUNT_ROOM_WALK_MASK) != 0 ||
        check_resource_exists(PAL_RES_CORRIDOR_ROOM_LEFT_WALK_MASK) != 0 || check_resource_exists(PAL_RES_HALL_WALK_MASK) != 0 ||
        check_resource_exists(PAL_RES_HALL_WEST_WALK_MASK) != 0 || check_resource_exists(PAL_RES_OUTSIDE_WALK_MASK) != 0)
    {
        return -1;
    }
    if (check_resource_exists(PAL_RES_TITLE_MASK) != 0)
    {
        return -1;
    }
    g_app.story_frame = -1;
    set_story_branch_frame(0);
    if (g_app.story_frame < 0)
    {
        return -1;
    }

    if (load_resource_unit(PAL_RES_SPLASH_UP, g_chunk_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit(PAL_RES_SPLASH_DOWN, g_fbp_down_buf) != 0)
    {
        return -1;
    }
    g_chunk_buf_kind = CHUNK_BUF_KIND_SPLASH_UP;
    if (load_resource_unit(PAL_RES_TITLE, g_story_overlay_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit(PAL_RES_TITLE_MASK, g_story_overlay_mask_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit(PAL_RES_KITCHEN_SERVE, g_kitchen_serve_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit(PAL_RES_KITCHEN_SERVE_MASK, g_kitchen_serve_mask_buf) != 0)
    {
        return -1;
    }
    if (SPLASH_CRANE_CACHE_BYTES > INN_OBJECT_COUNT * INN_NPC_BYTES ||
        TITLE_P4_BYTES > SCREEN_BYTES ||
        ((ROOM_INTRO_MASK_W * ROOM_INTRO_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((ROOM_NUDGE_MASK_W * ROOM_NUDGE_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((STORAGE_ROOM_MASK_W * STORAGE_ROOM_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((AUNT_ROOM_MASK_W * AUNT_ROOM_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((CORRIDOR_ROOM_LEFT_MASK_W * CORRIDOR_ROOM_LEFT_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((HALL_MASK_W * HALL_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((HALL_WEST_MASK_W * HALL_WEST_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ((OUTSIDE_MASK_W * OUTSIDE_MASK_H + 7) / 8) > SCENE_WALK_MASK_MAX_BYTES ||
        ROOM_INTRO_PAN_W > ROOM_PAN_MAX_W || ROOM_INTRO_PAN_H > ROOM_PAN_MAX_H ||
        ROOM_NUDGE_PAN_W > ROOM_PAN_MAX_W || ROOM_NUDGE_PAN_H > ROOM_PAN_MAX_H ||
        STORAGE_ROOM_PAN_W > ROOM_PAN_MAX_W || STORAGE_ROOM_PAN_H > ROOM_PAN_MAX_H ||
        AUNT_ROOM_PAN_W > ROOM_PAN_MAX_W || AUNT_ROOM_PAN_H > ROOM_PAN_MAX_H ||
        CORRIDOR_ROOM_LEFT_PAN_W > ROOM_PAN_MAX_W || CORRIDOR_ROOM_LEFT_PAN_H > ROOM_PAN_MAX_H ||
        OUTSIDE_PAN_W > HALL_PAN_MAX_W || OUTSIDE_PAN_H > HALL_PAN_MAX_H ||
        HALL_PAN_W > HALL_PAN_MAX_W || HALL_PAN_H > HALL_PAN_MAX_H ||
        HALL_WEST_PAN_W > HALL_PAN_MAX_W || HALL_WEST_PAN_H > HALL_PAN_MAX_H)
    {
        log_line("room pan surface overflow");
        return -1;
    }
    g_scene_pan_content_h = 0;
    g_loaded_hall_pan_key = -1;
    g_loaded_scene_walk_mask_key = -1;
    g_story_face_loaded_face_id = -1;
    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        g_inn_npc_cache_frame_idx[i] = -1;
    }

    for (i = 0; i < 8; i++)
    {
        sprintf(filename, "crane_s%d.p4", i);
        if (load_raw_exact(filename,
                g_inn_npc_buf + SPLASH_CRANE_SMALL_OFFSET + i * CRANE_SMALL_BYTES,
                CRANE_SMALL_BYTES) != 0)
        {
            return -1;
        }

        sprintf(filename, "crane_m%d.p4", i);
        if (load_raw_exact(filename,
                g_inn_npc_buf + SPLASH_CRANE_MID_OFFSET + i * CRANE_MID_BYTES,
                CRANE_MID_BYTES) != 0)
        {
            return -1;
        }

        sprintf(filename, "crane_l%d.p4", i);
        if (load_raw_exact(filename,
                g_inn_npc_buf + SPLASH_CRANE_LARGE_OFFSET + i * CRANE_LARGE_BYTES,
                CRANE_LARGE_BYTES) != 0)
        {
            return -1;
        }
    }

    build_fade_byte_table();
    return 0;
}

/* 检查文件是否存在（尝试以只读方式打开） */
int check_file_exists(char *filename)
{
    LAVA_FILE_HANDLE fp;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("file missing");
        return -1;
    }
    fclose(fp);
    return 0;
}

/* 加载 P2 格式全屏图片并展开为 4bpp 打包格式 */
int load_raw_p2_exact(char *filename, char *dst)
{
    LAVA_FILE_HANDLE fp;
    int i;
    int c;
    int p0;
    int p1;
    int p2;
    int p3;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("raw open failed");
        return -1;
    }

    for (i = 0; i < SCREEN_BYTES_P2; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            log_line(filename);
            log_line("raw read failed");
            return -1;
        }
        p0 = ((c >> 6) & 3) * 5;
        p1 = ((c >> 4) & 3) * 5;
        p2 = ((c >> 2) & 3) * 5;
        p3 = (c & 3) * 5;
        dst[i * 2] = (p0 << 4) | p1;
        dst[i * 2 + 1] = (p2 << 4) | p3;
    }
    fclose(fp);
    return 0;
}

/* 加载 P2 格式图片到指定宽高的表面缓冲区 */
int load_raw_p2_surface(char *filename, char *dst, int width, int height)
{
    LAVA_FILE_HANDLE fp;
    long i;
    int c;
    int p0;
    int p1;
    int p2;
    int p3;
    int stride_p2;
    int stride;
    int row;
    int col;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        log_line(filename);
        log_line("raw open failed");
        return -1;
    }

    stride_p2 = (width + 3) / 4;
    stride = (width + 1) / 2;
    for (row = 0; row < height; row++)
    {
        for (col = 0; col < stride_p2; col++)
        {
            c = getc(fp);
            if (c < 0)
            {
                fclose(fp);
                log_line(filename);
                log_line("raw read failed");
                return -1;
            }
            p0 = ((c >> 6) & 3) * 5;
            p1 = ((c >> 4) & 3) * 5;
            p2 = ((c >> 2) & 3) * 5;
            p3 = (c & 3) * 5;
            i = row * stride + col * 2;
            if (col * 4 < width)
            {
                dst[i] = (p0 << 4) | p1;
            }
            if (col * 4 + 2 < width)
            {
                dst[i + 1] = (p2 << 4) | p3;
            }
        }
    }
    fclose(fp);
    return 0;
}

/* 从 logo.p2 加载 Logo 动画的指定帧到屏幕缓冲区 */
int load_logo_frame(int frame)
{
    LAVA_FILE_HANDLE fp;
    int i;
    int c;
    long offset;

    if (load_palfbp_screen_frame(PAL_ASSET_FBP_LOGO, frame, 1) == 0)
    {
        return 0;
    }

    fp = fopen("logo.p2", "rb");
    if (fp == 0)
    {
        return -1;
    }

    offset = (long)frame * SCREEN_BYTES_P2;
    fseek(fp, offset, SEEK_SET);
    for (i = 0; i < SCREEN_BYTES_P2; i++)
    {
        int p0;
        int p1;
        int p2;
        int p3;

        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }

        /* Softstar logo 阶段单独做一次反色：背景/图形的黑白极性与其余开场保持相反。 */
        p0 = 15 - (((c >> 6) & 3) * 5);
        p1 = 15 - (((c >> 4) & 3) * 5);
        p2 = 15 - (((c >> 2) & 3) * 5);
        p3 = 15 - ((c & 3) * 5);
        g_screen_buf[i * 2] = (p0 << 4) | p1;
        g_screen_buf[i * 2 + 1] = (p2 << 4) | p3;
    }
    fclose(fp);
    return 0;
}

/* 绘制当前帧的 Logo 动画画面，加载失败则清屏 */
void draw_logo_screen()
{
    if (load_logo_frame(g_app.logo_frame) != 0)
    {
        clear_screen_buf(15);
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 从 dream.p2 加载梦境动画的指定帧到屏幕缓冲区 */
int load_dream_frame(int frame)
{
    LAVA_FILE_HANDLE fp;
    int i;
    int c;
    long offset;

    if (load_palfbp_screen_frame(PAL_ASSET_FBP_DREAM, frame, 0) == 0)
    {
        return 0;
    }

    fp = fopen("dream.p2", "rb");
    if (fp == 0)
    {
        return -1;
    }

    offset = (long)frame * SCREEN_BYTES_P2;
    fseek(fp, offset, SEEK_SET);
    for (i = 0; i < SCREEN_BYTES_P2; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }
        g_screen_buf[i * 2] = ((((c >> 6) & 3) * 5) << 4) | (((c >> 4) & 3) * 5);
        g_screen_buf[i * 2 + 1] = ((((c >> 2) & 3) * 5) << 4) | ((c & 3) * 5);
    }
    fclose(fp);
    return 0;
}

/* 绘制当前帧的梦境动画画面，加载失败则清屏 */
void draw_dream_screen()
{
    if (load_dream_frame(g_app.dream_frame) != 0)
    {
        clear_screen_buf(15);
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 检测开场动画的跳过按键（回车），带按键锁防连按 */
int intro_anim_skip_pressed()
{
    if (g_intro_anim_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_intro_anim_key_lock = 0;
        }
        return 0;
    }
    if (CheckKey(KEY_ENTER))
    {
        g_intro_anim_key_lock = 1;
        return 1;
    }
    return 0;
}

/* 从 story_seq 资源加载故事分支画面的指定帧到临时缓冲区 */
int load_story_branch_frame(int frame)
{
    return load_resource_unit_index(PAL_RES_STORY_SEQ, frame, g_chunk_buf);
}

/* 从多帧 p4 资源加载一张全屏 overlay/mask。 */
int load_story_overlay_frame(int res_id, int frame, char *dst)
{
    return load_resource_unit_index(res_id, frame, dst);
}

int ensure_menu_bg_loaded()
{
    if (g_chunk_buf_kind == CHUNK_BUF_KIND_MENU_BG)
    {
        return 0;
    }
    if (load_resource_unit(PAL_RES_MENU_BG, g_chunk_buf) != 0)
    {
        return -1;
    }
    g_chunk_buf_kind = CHUNK_BUF_KIND_MENU_BG;
    return 0;
}

char *splash_crane_small_ptr(int frame_idx)
{
    return g_inn_npc_buf + SPLASH_CRANE_SMALL_OFFSET + (frame_idx & 7) * CRANE_SMALL_BYTES;
}

char *splash_crane_mid_ptr(int frame_idx)
{
    return g_inn_npc_buf + SPLASH_CRANE_MID_OFFSET + (frame_idx & 7) * CRANE_MID_BYTES;
}

char *splash_crane_large_ptr(int frame_idx)
{
    return g_inn_npc_buf + SPLASH_CRANE_LARGE_OFFSET + (frame_idx & 7) * CRANE_LARGE_BYTES;
}

/* 解析故事 overlay 帧号：首幕第 15 页在停留期间自动播李大娘离房四帧。 */
int resolve_story_overlay_frame(int frame)
{
    int idx;

    if (g_app.phase == PHASE_STORY_INTRO && current_intro_dialog_step() == 15 && frame == 15)
    {
        idx = (g_app.frame - g_story_anim_start_frame) / 3;
        if (idx < 0)
        {
            idx = 0;
        }
        if (idx > 3)
        {
            idx = 3;
        }
        return 15 + idx;
    }
    return frame;
}

/* 设置当前故事分支画面帧（跳过相同帧，解析特殊帧） */
void set_story_branch_frame(int frame)
{
    frame = resolve_story_branch_frame(frame);
    if (frame < 0)
    {
        frame = 0;
    }
    if (g_app.story_frame == frame && g_chunk_buf_kind == CHUNK_BUF_KIND_STORY_BRANCH)
    {
        return;
    }
    if (load_story_branch_frame(frame) == 0)
    {
        g_app.story_frame = frame;
        g_chunk_buf_kind = CHUNK_BUF_KIND_STORY_BRANCH;
    }
}

/* 解析故事分支帧号，对特殊步进替换为角色走动动画帧 */
int resolve_story_branch_frame(int frame)
{
    if (g_app.phase == PHASE_STORY_INTRO && current_intro_dialog_step() == 19 && frame == 9)
    {
        return current_intro_walkout_frame();
    }
    if (g_app.phase == PHASE_STORY_INTRO && current_intro_dialog_step() == 15 && frame == 5)
    {
        return current_intro_aunt_walkout_frame();
    }
    return frame;
}

/* 获取当前主角走出动画的帧索引（基于动画计时） */
int current_intro_walkout_frame()
{
    int idx;

    idx = (g_app.frame - g_story_anim_start_frame) / 3;
    if (idx < 0)
    {
        idx = 0;
    }
    if (idx >= STORY_INTRO_WALKOUT_FRAME_COUNT)
    {
        idx = STORY_INTRO_WALKOUT_FRAME_COUNT - 1;
    }
    return g_story_intro_walkout_frames[idx];
}

/* 获取当前婶婶走出动画的帧索引（基于动画计时） */
int current_intro_aunt_walkout_frame()
{
    int idx;

    idx = (g_app.frame - g_story_anim_start_frame) / 3;
    if (idx < 0)
    {
        idx = 0;
    }
    if (idx >= STORY_INTRO_AUNT_WALKOUT_FRAME_COUNT)
    {
        idx = STORY_INTRO_AUNT_WALKOUT_FRAME_COUNT - 1;
    }
    return g_story_intro_aunt_walkout_frames[idx];
}

/* 绘制故事分支画面（从临时缓冲区复制并应用淡入淡出） */
void draw_story_branch_screen()
{
    int i;
    char *fade_table;

    copy_packed_screen(g_chunk_buf);
    if (g_app.branch_fade > 0)
    {
        fade_table = g_fade_table + g_app.branch_fade * 256;
        for (i = 0; i < SCREEN_BYTES; i++)
        {
            g_screen_buf[i] = fade_table[g_screen_buf[i] & 255];
        }
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 在当前故事背景上叠加一整张角色 overlay：先画 mask，再画图像，避免内部透明洞穿模。 */
void draw_story_overlay_screen(int overlay_res_id, int mask_res_id, int frame)
{
    frame = resolve_story_overlay_frame(frame);

    if (load_story_overlay_frame(mask_res_id, frame, g_story_overlay_mask_buf) != 0)
    {
        return;
    }
    if (load_story_overlay_frame(overlay_res_id, frame, g_story_overlay_buf) != 0)
    {
        return;
    }

    blit_packed_sprite_clip_h_nofade(g_story_overlay_mask_buf, SCREEN_W, SCREEN_H, SCREEN_STRIDE, SCREEN_H, 0, 0);
    blit_packed_sprite_clip_h_nofade(g_story_overlay_buf, SCREEN_W, SCREEN_H, SCREEN_STRIDE, SCREEN_H, 0, 0);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 绘制故事对白框：根据 top 参数决定位置（顶部/底部/居中），支持头像显示 */
void draw_story_dialog_box(int top, int face_id, char *speaker, char *line0, char *line1, char *line2, char *line3)
{
    int box_left;
    int box_right;
    int box_w;
    int box_y;
    int box_h;
    int text_y;
    int box_bottom;
    int line_count;
    int i;
    int text_x;
    int text_width;
    int text_pad;
    int line_widths[5];
    int max_line_width;
    int has_face;
    char lines[5][80];

    box_left = 4;
    box_right = 155;
    text_x = 10;
    text_width = box_right - box_left - 11;
    has_face = face_id > 0 && top != 2;

    if (has_face)
    {
        text_width = box_right - box_left - STORY_FACE_W - 13;
    }

    /* Full-width dialog pages should wrap against the panel width itself.
       Otherwise pages with portraits get split into about 9 Han chars and
       leave a large empty block on the right. */
    if (top == 2)
    {
        text_width = 9*12;
    }
    memset(lines, 0, sizeof(lines));
    line_count = build_dialog_lines(lines, speaker, line0, line1, line2, line3, text_width, top == 2);
    if (line_count < 1)
    {
        line_count = 1;
    }

    max_line_width = 0;
    for (i = 0; i < line_count; i++)
    {
        line_widths[i] = text_width_dialog(lines[i]);
        if (line_widths[i] > max_line_width)
        {
            max_line_width = line_widths[i];
        }
    }

    box_h = line_count * 12 + 8;
    if (box_h < 28)
    {
        box_h = 28;
    }

    if (top == 2)
    {
        box_w = max_line_width + 16;
        if (box_w < 48)
        {
            box_w = 48;
        }
        if (box_w > SCREEN_W - 8)
        {
            box_w = SCREEN_W - 8;
        }
        box_left = (SCREEN_W - box_w) / 2;
        box_right = box_left + box_w - 1;

        box_h = line_count * 12 + 6;
        if (box_h < 20)
        {
            box_h = 20;
        }
        box_y = (SCREEN_H - box_h) / 2;
    }
    else if (top)
    {
        box_y = 4;
    }
    else
    {
        box_y = 84;
    }

    box_bottom = box_y + box_h - 1;
    if (box_bottom > SCREEN_H - 4)
    {
        box_y = SCREEN_H - 4 - box_h;
    }
    if (box_y < 4)
    {
        box_y = 4;
    }

    if (has_face)
    {
        draw_story_face(top, face_id, box_y);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
    }
    SetBgColor(0);
    SetFgColor(15);

    text_pad = 6;
    text_y = box_y + 4;
    if (has_face && top)
    {
        text_pad = STORY_FACE_W + 8 - 10;
    }
    if (top == 2)
    {
        text_pad = 3;
        text_y = box_y + 3;
    }
    else if(top == 0) {
        box_left = 0;
        text_pad = 3;
    }
    for (i = 0; i < line_count; i++)
    {
        if (lines[i][0])
        {
            if (top == 2)
            {
                text_x = box_left + (box_right - box_left + 1 - line_widths[i]) / 2;
            }
            else
            {
                text_x = box_left + text_pad;
            }
            TextOut(text_x, text_y, lines[i], 0x0c);
        }
        text_y = text_y + 12;
    }
}

int story_face_index(int face_id)
{
    int i;

    for (i = 0; i < STORY_FACE_COUNT; i++)
    {
        if (g_story_face_ids[i] == face_id)
        {
            return i;
        }
    }
    return -1;
}

int ensure_story_face_loaded(int face_id)
{
    int idx;

    if (g_story_face_loaded_face_id == face_id)
    {
        return 0;
    }

    idx = story_face_index(face_id);
    if (idx < 0)
    {
        return -1;
    }
    if (load_resource_unit_index(PAL_RES_STORY_FACES, idx, g_story_face_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit_index(PAL_RES_STORY_FACES_MASK, idx, g_story_face_mask_buf) != 0)
    {
        return -1;
    }
    g_story_face_loaded_face_id = face_id;
    return 0;
}

/* 根据 face_id 查找角色头像在单头像缓存中的指针 */
char *story_face_ptr(int face_id)
{
    if (ensure_story_face_loaded(face_id) != 0)
    {
        return 0;
    }
    return g_story_face_buf;
}

/* 根据 face_id 查找角色头像遮罩在单头像缓存中的指针 */
char *story_face_mask_ptr(int face_id)
{
    if (ensure_story_face_loaded(face_id) != 0)
    {
        return 0;
    }
    return g_story_face_mask_buf;
}

/* 在对白框内绘制角色头像（根据上下位置调整左右侧） */
void draw_story_face(int top, int face_id, int box_y)
{
    char *face;
    char *face_mask;
    int face_x;
    int face_y;

    if (face_id <= 0 || top == 2)
    {
        return;
    }

    face = story_face_ptr(face_id);
    face_mask = story_face_mask_ptr(face_id);
    if (face == 0 || face_mask == 0)
    {
        return;
    }

    face_y = box_y;
    if (top)
    {
        face_x = 4;
    }
    else
    {
        face_x = SCREEN_W - STORY_FACE_W - 4;
    }

    blit_packed_sprite_clip_h_nofade(face_mask, STORY_FACE_W, STORY_FACE_H, STORY_FACE_STRIDE, STORY_FACE_H, face_x, face_y);
    blit_packed_sprite_clip_h_nofade(face, STORY_FACE_W, STORY_FACE_H, STORY_FACE_STRIDE, STORY_FACE_H, face_x, face_y);
}

int inn_help_overlay_hidden()
{
    return g_app.phase == PHASE_INN_HUB && g_inn_help_hidden;
}

/* 绘制操作提示框（两行白色文字在半透明底板上） */
void draw_story_hint_box(char *line0, char *line1)
{
    int box_x0;
    int box_x1;

    if (inn_help_overlay_hidden())
    {
        return;
    }

    box_x0 = 46;
    box_x1 = 155;

    SetBgColor(0);
    SetFgColor(15);
    Rectangle(box_x0, STORY_HINT_BOX_Y, box_x1, STORY_HINT_BOX_Y + 30, 0);
    //if (line0)
    //{
        TextOut(box_x0 + 6, STORY_HINT_BOX_Y + 4, line0, 0x0c);
    //}
    //if (line1)
    //{
        TextOut(box_x0 + 6, STORY_HINT_BOX_Y + 16, line1, 0x0c);
    //}
    //Refresh();
}

/* 在屏幕右上角绘制当前区域名称标签 */
void draw_inn_area_badge(char *name)
{
    //SetBgColor(0);
    //Block(100, 4, 155, 20, 0);
    //SetFgColor(15);
    TextOut(110, 117, name, 0x0c);
}

/* 绘制左上角任务状态信息框（酒/虾持有状态和金钱） */
void draw_task_state_box()
{
    char cash_line[20];
    char *item_line;

    if (inn_help_overlay_hidden())
    {
        return;
    }

    SetBgColor(0);
    SetFgColor(15);
    //Block(4, 4, 88, 31, 1);
    if (has_task_item(TASK_ITEM_WINE))
    {
        if (has_task_item(TASK_ITEM_SHRIMP))
        {
            item_line = "酒:有 虾:有";
        }
        else
        {
            item_line = "酒:有 虾:无";
        }
    }
    else if (has_task_item(TASK_ITEM_SHRIMP))
    {
        item_line = "酒:无 虾:有";
    }
    else
    {
        item_line = "酒:无 虾:无";
    }
    TextOut(0, 28, item_line, 0x0c);
    sprintf(cash_line, "钱:%d文", g_task_cash);
    TextOut(0, 40, cash_line, 0x0c);
}

/* 绘制事件触发提示框（目标名称和按键提示） */
void draw_inn_trigger_box()
{
    char line0[50];
    int box_x;

    if (inn_help_overlay_hidden())
    {
        return;
    }

    SetBgColor(0);
    SetFgColor(15);
    box_x = 0;
    sprintf(line0, "目标:%s", current_inn_trigger_name());
    TextOut(box_x, 2, line0, 0x0c);
    if (current_scene_auto_trigger_idx() >= 0)
    {
        TextOut(box_x, 15, "靠近自动触发", 0x0c);
    }
    else if (player_can_trigger_story())
    {
        TextOut(box_x, 15, "回车触发", 0x0c);
    }
    else
    {
        TextOut(box_x, 15, "靠近触发", 0x0c);
    }
}

/* 绘制调试信息框：cx/cy=主角当前屏幕坐标，tx/ty=目标屏幕坐标，gx/gy=目标世界坐标 */
void draw_inn_trigger_debug_box()
{
    int cx;
    int cy;
    int tx;
    int ty;
    int trigger_ok;
    int target_space;
    int player_tx;
    int player_ty;
    int player_h;
    int door_tx;
    int door_ty;
    int door_h;
    char line0[24];
    char line1[24];
    char line2[24];

    if (inn_help_overlay_hidden())
    {
        return;
    }

    cx = g_inn_world_x;
    cy = g_inn_world_y;
    if (!current_trigger_target_world(&tx, &ty, &target_space))
    {
        tx = 0;
        ty = 0;
        target_space = PAL_TRIGGER_SPACE_HALL;
    }

    trigger_ok = player_can_trigger_story();

    SetBgColor(0);
    SetFgColor(15);

    sprintf(line0, "cx:%d cy:%d", cx, cy);
    sprintf(line1, "tx:%d ty:%d", tx, ty);
    TextOut(70, 0, line0, 0x0c);
    TextOut(70, 10, line1, 0x0c);

    if (room_hub_mode() && story_flag(STORY_FLAG_NUDGE_DONE))
    {
        room_world_to_tile(g_inn_world_x, g_inn_world_y, &player_tx, &player_ty, &player_h);
        room_world_to_tile(INN_ROOM_DOOR_WORLD_X, INN_ROOM_DOOR_WORLD_Y, &door_tx, &door_ty, &door_h);
        sprintf(line2, "tile:%d,%d,%d", player_tx == door_tx, player_ty == door_ty, player_h == door_h);
    }
    else
    {
        sprintf(line2, "hit:%d", trigger_ok);
    }
    TextOut(70, 20, line2, 0x0c);
}

/*
 * 这个客栈场景使用 2.5D 斜 45 度视角：
 * 北在屏幕右上，东在屏幕右下，南在屏幕左下，西在屏幕左上。
 * 把方向直接画在左下角，避免再把正交地图的上下左右理解套进来。
 */
void draw_inn_compass()
{
    int cx;
    int cy;
    int i;

    cx = 18;
    cy = 108;

    SetBgColor(0);
    SetFgColor(15);

    for (i = 1; i <= 7; i = i + 1)
    {
        Rectangle(cx + i, cy - i, cx + i, cy - i, 0);
        Rectangle(cx - i, cy + i, cx - i, cy + i, 0);
        Rectangle(cx - i, cy - i, cx - i, cy - i, 0);
        Rectangle(cx + i, cy + i, cx + i, cy + i, 0);
    }

    for (i = 0; i <= 7; i = i + 1)
    {
        Rectangle(cx + i, cy - i, cx + i, cy - i, 0);
        Rectangle(cx - i, cy + i, cx - i, cy + i, 0);
    }
    for (i = 0; i <= 4; i = i + 1)
    {
        Rectangle(cx - i, cy - i, cx - i, cy - i, 0);
        Rectangle(cx + i, cy + i, cx + i, cy + i, 0);
    }

    Rectangle(cx + 8, cy - 8, cx + 8, cy - 8, 0);
    Rectangle(cx + 7, cy - 8, cx + 7, cy - 8, 0);
    Rectangle(cx + 8, cy - 7, cx + 8, cy - 7, 0);
    Rectangle(cx - 8, cy + 8, cx - 8, cy + 8, 0);
    Rectangle(cx - 7, cy + 8, cx - 7, cy + 8, 0);
    Rectangle(cx - 8, cy + 7, cx - 8, cy + 7, 0);
    Rectangle(cx - 5, cy - 5, cx - 5, cy - 5, 0);
    Rectangle(cx - 4, cy - 5, cx - 4, cy - 5, 0);
    Rectangle(cx - 5, cy - 4, cx - 5, cy - 4, 0);
    Rectangle(cx + 5, cy + 5, cx + 5, cy + 5, 0);
    Rectangle(cx + 4, cy + 5, cx + 4, cy + 5, 0);
    Rectangle(cx + 5, cy + 4, cx + 5, cy + 4, 0);

    Rectangle(cx - 1, cy - 1, cx + 1, cy + 1, 0);

    TextOut(29, 89, "N", 0x0c);
    TextOut(2, 114, "S", 0x0c);
}

/* 切换客栈自由移动界面的辅助信息显示；隐藏后仅保留指南针和区域名称。 */
void toggle_inn_help_overlay()
{
    g_inn_help_hidden = !g_inn_help_hidden;
}

/* 判断当前是否处于房间模式（房间内自由移动） */
int room_hub_mode()
{
    return !story_flag(STORY_FLAG_HALL_DONE) && g_inn_area == INN_AREA_ROOM;
}

/* 根据 area 映射到当前最小 scene 元数据索引。 */
int pal_scene_idx_for_area(int area)
{
    if (area == INN_AREA_ROOM)
    {
        if (!story_flag(STORY_FLAG_NUDGE_DONE))
        {
            return PAL_SCENE_ROOM_INTRO;
        }
        return PAL_SCENE_ROOM_NUDGE;
    }
    if (area == INN_AREA_STORAGE_ROOM)
    {
        return PAL_SCENE_STORAGE_ROOM;
    }
    if (area == INN_AREA_AUNT_ROOM)
    {
        return PAL_SCENE_AUNT_ROOM;
    }
    if (area == INN_AREA_CORRIDOR_ROOM_LEFT)
    {
        return PAL_SCENE_PLAYER_ROOM;
    }
    if (area == INN_AREA_CORRIDOR_ROOM_RIGHT)
    {
        return PAL_SCENE_AUNT_ROOM;
    }
    if (area == INN_AREA_KITCHEN)
    {
        return PAL_SCENE_KITCHEN;
    }
    if (area == INN_AREA_CORRIDOR)
    {
        return PAL_SCENE_CORRIDOR;
    }
    if (area == INN_AREA_STAIRS)
    {
        return PAL_SCENE_STAIRS;
    }
    if (area == INN_AREA_HALL)
    {
        return PAL_SCENE_HALL;
    }
    if (area == INN_AREA_OUTSIDE)
    {
        return PAL_SCENE_OUTSIDE;
    }
    return -1;
}

/* 返回当前房间类子场景在 PalScene 表中的索引。 */
int current_room_scene_idx()
{
    int scene_idx;

    scene_idx = pal_scene_idx_for_area(g_inn_area);
    if (scene_idx < 0)
    {
        if (!story_flag(STORY_FLAG_NUDGE_DONE))
        {
            return PAL_SCENE_ROOM_INTRO;
        }
        return PAL_SCENE_ROOM_NUDGE;
    }
    return scene_idx;
}

/* 返回当前大厅类子场景在 PalScene 表中的索引。 */
int current_hall_scene_idx()
{
    int scene_idx;

    scene_idx = pal_scene_idx_for_area(g_inn_area);
    if (scene_idx < 0)
    {
        return PAL_SCENE_HALL;
    }
    return scene_idx;
}

/* 返回当前运行场景对应的统一 PalScene 索引。 */
int current_scene_idx()
{
    if (indoor_room_mode())
    {
        return current_room_scene_idx();
    }
    return current_hall_scene_idx();
}

/* 返回当前场景默认绑定的最小触发脚本 ID。 */
int current_scene_trigger_script_id()
{
    return g_pal_scenes[current_scene_idx()].trigger_script_id;
}

/* 返回当前场景默认绑定的进入脚本 ID。 */
int current_scene_enter_script_id()
{
    return g_pal_scenes[current_scene_idx()].enter_script_id;
}

/* 返回当前场景进入脚本的种类。 */
int current_scene_enter_script_kind()
{
    return g_pal_scenes[current_scene_idx()].enter_script_kind;
}

/* 返回当前场景对象范围的起始索引。 */
int current_scene_object_begin()
{
    return g_pal_scenes[current_scene_idx()].object_begin;
}

/* 返回当前场景对象范围数量。 */
int current_scene_object_count()
{
    return g_pal_scenes[current_scene_idx()].object_count;
}

/* 判断当前是否处于房门外走廊模式（scene 2） */
int corridor_hub_mode()
{
    return !story_flag(STORY_FLAG_HALL_DONE) && g_inn_area == INN_AREA_CORRIDOR;
}

/* 判断当前是否处于柴房模式。 */
int storage_room_mode()
{
    return g_inn_area == INN_AREA_STORAGE_ROOM;
}

/* 判断当前是否处于李大娘卧室模式。 */
int aunt_room_mode()
{
    return g_inn_area == INN_AREA_AUNT_ROOM;
}

/* 判断当前是否处于李逍遥卧室模式。 */
int player_room_mode()
{
    return g_inn_area == INN_AREA_CORRIDOR_ROOM_LEFT;
}

/* 判断当前是否处于厨房模式。 */
int kitchen_room_mode()
{
    return g_inn_area == INN_AREA_KITCHEN;
}

int outside_mode()
{
    return g_inn_area == INN_AREA_OUTSIDE;
}

/* 判断当前是否处于任一室内房间模式。 */
int indoor_room_mode()
{
    return room_hub_mode() || storage_room_mode() || aunt_room_mode() || player_room_mode() || kitchen_room_mode();
}

/* 计算当前房间视口 X 世界坐标（跟随主角，含边界裁剪） */
int current_room_view_x()
{
    int scene_idx;
    int view_x;

    scene_idx = current_room_scene_idx();
    view_x = g_inn_world_x - 160;

    if (view_x < g_pal_scenes[scene_idx].view_min_x)
    {
        view_x = g_pal_scenes[scene_idx].view_min_x;
    }
    if (view_x > g_pal_scenes[scene_idx].view_max_x)
    {
        view_x = g_pal_scenes[scene_idx].view_max_x;
    }
    return view_x;
}

/* 计算当前房间视口 Y 世界坐标（跟随主角，含边界裁剪） */
int current_room_view_y()
{
    int scene_idx;
    int view_y;

    scene_idx = current_room_scene_idx();
    view_y = g_inn_world_y - 112;

    if (view_y < g_pal_scenes[scene_idx].view_min_y)
    {
        view_y = g_pal_scenes[scene_idx].view_min_y;
    }
    if (view_y > g_pal_scenes[scene_idx].view_max_y)
    {
        view_y = g_pal_scenes[scene_idx].view_max_y;
    }
    return view_y;
}

/* 将世界坐标转换为房间菱形瓦片坐标及半格标记 */
void room_world_to_tile(int world_x, int world_y, int *tile_x, int *tile_y, int *half)
{
    int x;
    int y;
    int h;
    int xr;
    int yr;

    x = world_x / 32;
    y = world_y / 16;
    h = 0;
    xr = world_x % 32;
    yr = world_y % 16;

    if (xr + yr * 2 >= 16)
    {
        if (xr + yr * 2 >= 48)
        {
            x = x + 1;
            y = y + 1;
        }
        else if (32 - xr + yr * 2 < 16)
        {
            x = x + 1;
        }
        else if (32 - xr + yr * 2 < 48)
        {
            h = 1;
        }
        else
        {
            y = y + 1;
        }
    }

    *tile_x = x;
    *tile_y = y;
    *half = h;
}

/* 检测主角是否站在房门触发瓦片上 */
int room_door_trigger_hit()
{
    int player_tx;
    int player_ty;
    int player_h;
    int door_tx;
    int door_ty;
    int door_h;

    room_world_to_tile(g_inn_world_x, g_inn_world_y, &player_tx, &player_ty, &player_h);
    room_world_to_tile(INN_ROOM_DOOR_WORLD_X, INN_ROOM_DOOR_WORLD_Y, &door_tx, &door_ty, &door_h);

    return player_tx == door_tx && player_ty == door_ty && player_h == door_h;
}

/* 从位打包缓冲区中读取指定位置的 bit 值 */
int get_packed_bit(char *buf, long bit_index)
{
    return ((buf[bit_index >> 3] & 255) >> (bit_index & 7)) & 1;
}

/* 用 room asset / hall west / outside 做最小 walk mask 缓存 key。 */
int current_walk_mask_cache_key()
{
    return current_walk_mask_res_id();
}

int current_walk_mask_res_id()
{
    int scene_idx;

    if (indoor_room_mode())
    {
        scene_idx = current_room_scene_idx();
        return g_pal_scenes[scene_idx].walk_mask_res_id;
    }
    if (outside_mode())
    {
        return g_pal_scenes[current_scene_idx()].walk_mask_res_id;
    }
    return g_pal_scenes[current_hall_scene_idx()].walk_mask_res_id;
}

int current_walk_mask_uses_tile_half()
{
    return current_walk_mask_res_id() == PAL_RES_HALL_WALK_MASK;
}

void current_walk_mask_bounds(int *min_x, int *min_y, int *width, int *height)
{
    int scene_idx;

    if (indoor_room_mode())
    {
        scene_idx = current_room_scene_idx();
        *min_x = g_pal_scenes[scene_idx].mask_min_x;
        *min_y = g_pal_scenes[scene_idx].mask_min_y;
        *width = g_pal_scenes[scene_idx].mask_w;
        *height = g_pal_scenes[scene_idx].mask_h;
        return;
    }
    scene_idx = current_scene_idx();
    *min_x = g_pal_scenes[scene_idx].mask_min_x;
    *min_y = g_pal_scenes[scene_idx].mask_min_y;
    *width = g_pal_scenes[scene_idx].mask_w;
    *height = g_pal_scenes[scene_idx].mask_h;
}

long current_walk_mask_bytes()
{
    return pal_resource_unit_bytes(current_walk_mask_res_id());
}

void world_to_tile_cell(int world_x, int world_y, int *tile_x, int *tile_y, int *half)
{
    int xr;
    int yr;

    *tile_x = world_x / 32;
    *tile_y = world_y / 16;
    *half = 0;
    xr = world_x % 32;
    yr = world_y % 16;

    if (xr + yr * 2 >= 16)
    {
        if (xr + yr * 2 >= 48)
        {
            *tile_x = *tile_x + 1;
            *tile_y = *tile_y + 1;
        }
        else if (32 - xr + yr * 2 < 16)
        {
            *tile_x = *tile_x + 1;
        }
        else if (32 - xr + yr * 2 < 48)
        {
            *half = 1;
        }
        else
        {
            *tile_y = *tile_y + 1;
        }
    }
}

int ensure_current_walk_mask_loaded()
{
    long bytes;
    int key;
    char line[64];

    key = current_walk_mask_cache_key();
    if (key == g_loaded_scene_walk_mask_key)
    {
        return 0;
    }

    bytes = current_walk_mask_bytes();
    if (bytes > SCENE_WALK_MASK_MAX_BYTES)
    {
        log_line("walk mask overflow");
        return -1;
    }
    if (load_resource_exact(current_walk_mask_res_id(), g_scene_walk_mask_buf, bytes) != 0)
    {
        return -1;
    }
    sprintf(line, "walkmask-load res=%d key=%d", current_walk_mask_res_id(), key);
    log_line(line);
    g_loaded_scene_walk_mask_key = key;
    return 0;
}

/* 当前房间 walk mask 已统一收口到共享缓冲，调用方需先 ensure。 */
char *current_room_walk_mask()
{
    return g_scene_walk_mask_buf;
}

/* 用 room_asset_kind 作为共享背景缓存 key，避开与 hall variant 的 key 冲突。 */
int current_room_pan_cache_key()
{
    int scene_idx;

    scene_idx = current_room_scene_idx();
    return g_pal_scenes[scene_idx].pan_res_id;
}

int current_room_pan_res_id()
{
    return g_pal_scenes[current_room_scene_idx()].pan_res_id;
}

int ensure_room_pan_loaded()
{
    int scene_idx;
    int key;
    char line[64];

    scene_idx = current_room_scene_idx();
    key = current_room_pan_cache_key();
    if (key == g_loaded_hall_pan_key)
    {
        return 0;
    }
    if (load_resource_surface_auto(current_room_pan_res_id(), g_scene_pan_buf) != 0)
    {
        return -1;
    }
    sprintf(line, "room-pan-load res=%d key=%d", current_room_pan_res_id(), key);
    log_line(line);
    g_scene_pan_content_h = scan_pan_content_height(g_scene_pan_buf,
        g_pal_scenes[scene_idx].pan_w,
        g_pal_scenes[scene_idx].pan_h);
    g_loaded_hall_pan_key = key;
    return 0;
}

/* 获取当前房间的共享背景缓冲区指针。 */
char *current_room_pan_buf()
{
    return g_scene_pan_buf;
}

/* 获取当前房间背景共享缓存的有效内容高度。 */
int current_room_pan_content_h()
{
    return g_scene_pan_content_h;
}

/* 根据剧情进度计算当前应加载的大厅背景索引号 */
int current_hall_pan_key()
{
    return current_hall_story_pan_key();
}

/* 确保当前需要的大厅背景已加载到缓冲区（按需加载，带缓存） */
int ensure_hall_pan_loaded()
{
    int variant_idx;
    int key;
    char line[64];

    variant_idx = current_hall_pan_variant_idx();
    key = g_pal_hall_pan_variants[variant_idx].pan_res_id;
    if (key == g_loaded_hall_pan_key)
    {
        return 0;
    }

    if (load_resource_surface_auto(current_hall_pan_res_id(), g_scene_pan_buf) != 0)
    {
        return -1;
    }
    sprintf(line, "hall-pan-load res=%d key=%d", current_hall_pan_res_id(), key);
    log_line(line);

    g_scene_pan_content_h = scan_pan_content_height(g_scene_pan_buf,
        g_pal_hall_pan_variants[variant_idx].pan_w,
        g_pal_hall_pan_variants[variant_idx].pan_h);
    g_loaded_hall_pan_key = key;
    return 0;
}

/* 将房间世界坐标 X 转换为屏幕 X 坐标 */
int room_world_to_screen_x(int world_x)
{
    return (world_x - current_room_view_x()) * SCREEN_W / FBP_W;
}

/* 将房间世界坐标 Y 转换为屏幕 Y 坐标（含 10 像素偏移） */
int room_world_to_screen_y(int world_y)
{
    return (world_y - current_room_view_y() + 10) * SCREEN_H / FBP_H;
}

/* 计算当前大厅视口 X 世界坐标（跟随主角，含边界裁剪） */
int current_hall_view_x()
{
    int scene_idx;
    int view_x;

    scene_idx = current_hall_scene_idx();
    view_x = g_inn_world_x - 160;
    if (view_x < g_pal_scenes[scene_idx].view_min_x)
    {
        view_x = g_pal_scenes[scene_idx].view_min_x;
    }
    if (view_x > g_pal_scenes[scene_idx].view_max_x)
    {
        view_x = g_pal_scenes[scene_idx].view_max_x;
    }
    return view_x;
}

int hall_west_mode()
{
    if (outside_mode())
    {
        return 0;
    }
    return current_hall_view_x() < HALL_PAN_VIEW_X;
}

/* linger 终态阶段根据 NPC 朝向选择最后一批大厅底图。 */
int current_hall_linger_pan_key()
{
    if (inn_object_visible(INN_OBJECT_FOOD_LACKEY) && inn_object_dir(INN_OBJECT_FOOD_LACKEY) == 0)
    {
        return 7;
    }
    if (inn_object_visible(INN_OBJECT_LACKEY) && inn_object_dir(INN_OBJECT_LACKEY) == 0)
    {
        return 6;
    }
    return 5;
}

/* 根据当前主线进度计算大厅背景分镜 key。 */
int current_hall_story_pan_key()
{
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return 0;
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
        {
            return 1;
        }
        return 2;
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return 3;
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return 4;
    }
    return current_hall_linger_pan_key();
}

int current_hall_pan_view_x()
{
    return g_pal_hall_pan_variants[current_hall_pan_variant_idx()].pan_view_x;
}

int current_hall_pan_view_y()
{
    return g_pal_hall_pan_variants[current_hall_pan_variant_idx()].pan_view_y;
}

int current_hall_pan_width()
{
    return g_pal_hall_pan_variants[current_hall_pan_variant_idx()].pan_w;
}

/* 计算当前大厅视口 Y 世界坐标（跟随主角，含边界裁剪） */
int current_hall_view_y()
{
    int scene_idx;
    int view_y;

    scene_idx = current_hall_scene_idx();
    view_y = g_inn_world_y - 112;
    if (view_y < g_pal_scenes[scene_idx].view_min_y)
    {
        view_y = g_pal_scenes[scene_idx].view_min_y;
    }
    if (view_y > g_pal_scenes[scene_idx].view_max_y)
    {
        view_y = g_pal_scenes[scene_idx].view_max_y;
    }
    return view_y;
}

/* 将大厅世界坐标 X 转换为屏幕 X 坐标 */
int hall_world_to_screen_x(int world_x)
{
    return (world_x - current_hall_view_x()) * SCREEN_W / FBP_W;
}

/* 将大厅世界坐标 Y 转换为屏幕 Y 坐标（含 10 像素偏移） */
int hall_world_to_screen_y(int world_y)
{
    return (world_y - current_hall_view_y() + 10) * SCREEN_H / FBP_H;
}

/* 检测房间世界坐标是否在可行走区域（通过位遮罩判定） */
int room_walkable_world(int world_x, int world_y)
{
    int scene_idx;
    int mask_x;
    int mask_y;

    scene_idx = current_room_scene_idx();
    if (g_pal_scenes[scene_idx].room_asset_kind == PAL_ROOM_ASSET_KITCHEN)
    {
        /*
         * 厨房暂时复用 corridor_room_left 的 walk mask，
         * 但李大娘任务点 576,1088 位于该遮罩上方。
         * 为了让主角在这个触发点附近仍能继续向北/向西走开，
         * 这里补一小块厨房左上区域的可走区，避免被边界卡死。
         */
        if (world_x >= 528 && world_x <= 656 && world_y >= 1040 && world_y <= 1138)
        {
            return 1;
        }
    }

    if (ensure_current_walk_mask_loaded() != 0)
    {
        return 0;
    }

    if (world_x < g_pal_scenes[scene_idx].mask_min_x || world_y < g_pal_scenes[scene_idx].mask_min_y)
    {
        return 0;
    }

    mask_x = (world_x - g_pal_scenes[scene_idx].mask_min_x) / 2;
    mask_y = world_y - g_pal_scenes[scene_idx].mask_min_y;
    if (mask_x < 0 || mask_x >= g_pal_scenes[scene_idx].mask_w || mask_y < 0 || mask_y >= g_pal_scenes[scene_idx].mask_h)
    {
        return 0;
    }

    return get_packed_bit(current_room_walk_mask(), (long)mask_y * g_pal_scenes[scene_idx].mask_w + mask_x);
}

/* 检测大厅世界坐标是否在可行走区域（通过位遮罩判定） */
int hall_walkable_world(int world_x, int world_y)
{
    char *mask;
    int min_x;
    int min_y;
    int width;
    int height;
    int mask_x;
    int mask_y;
    int tile_x;
    int tile_y;
    int half;
    long bit_index;

    if (ensure_current_walk_mask_loaded() != 0)
    {
        return 0;
    }
    current_walk_mask_bounds(&min_x, &min_y, &width, &height);
    mask = g_scene_walk_mask_buf;

    if (current_walk_mask_uses_tile_half())
    {
        if (world_x < min_x || world_y < min_y || world_x > min_x + (width - 1) * 2 || world_y > min_y + height - 1)
        {
            return 0;
        }
        world_to_tile_cell(world_x, world_y, &tile_x, &tile_y, &half);
        if (tile_x < HALL_TILE_MASK_MIN_X || tile_y < HALL_TILE_MASK_MIN_Y)
        {
            return 0;
        }
        mask_x = (tile_x - HALL_TILE_MASK_MIN_X) * 2 + half;
        mask_y = tile_y - HALL_TILE_MASK_MIN_Y;
        if (mask_x < 0 || mask_x >= HALL_MASK_W || mask_y < 0 || mask_y >= HALL_MASK_H)
        {
            return 0;
        }
        bit_index = (long)mask_y * HALL_MASK_W + mask_x;
        return get_packed_bit(mask, bit_index);
    }

    mask_x = (world_x - min_x) / 2;
    mask_y = world_y - min_y;
    if (mask_x < 0 || mask_x >= width || mask_y < 0 || mask_y >= height)
    {
        return 0;
    }

    bit_index = (long)mask_y * width + mask_x;
    return get_packed_bit(mask, bit_index);
}

#define ASTAR_GRID_SIZE (HALL_MASK_W * HALL_MASK_H)
#define ASTAR_NODE_NONE (-1)

char g_astar_closed[ASTAR_GRID_SIZE];
int g_astar_gscore[ASTAR_GRID_SIZE];
int g_astar_parent[ASTAR_GRID_SIZE];
int g_astar_open_id[ASTAR_GRID_SIZE];
int g_astar_open_f[ASTAR_GRID_SIZE];
int g_astar_bridge_x0;
int g_astar_bridge_x1;
int g_astar_bridge_y0;
int g_astar_bridge_y1;
int g_astar_bridge_ready;

void world_to_mask(int wx, int wy, int *mx, int *my);

void compute_astar_bridge()
{
    int ux;
    int uy;
    int dx;
    int dy;

    if (g_astar_bridge_ready)
    {
        return;
    }
    if (ensure_current_walk_mask_loaded() != 0)
    {
        return;
    }

    world_to_mask(INN_UPSTAIRS_STAIR_WORLD_X, INN_UPSTAIRS_STAIR_WORLD_Y, &ux, &uy);
    world_to_mask(INN_DOWNSTAIRS_STAIR_WORLD_X, INN_DOWNSTAIRS_STAIR_WORLD_Y, &dx, &dy);

    g_astar_bridge_x0 = ux < dx ? ux : dx;
    g_astar_bridge_x1 = ux < dx ? dx : ux;
    g_astar_bridge_y0 = uy < dy ? uy : dy;
    g_astar_bridge_y1 = uy < dy ? dy : uy;
    g_astar_bridge_ready = 1;
}

void world_to_mask(int wx, int wy, int *mx, int *my)
{
    int tile_x;
    int tile_y;
    int half;
    int xr;
    int yr;

    tile_x = wx / 32;
    tile_y = wy / 16;
    xr = wx % 32;
    yr = wy % 16;
    half = 0;
    if (xr + yr * 2 >= 16)
    {
        if (xr + yr * 2 >= 48)
        {
            tile_x = tile_x + 1;
            tile_y = tile_y + 1;
            half = 0;
        }
        else if (32 - xr + yr * 2 < 16)
        {
            half = 1;
        }
        else
        {
            tile_y = tile_y + 1;
            half = 0;
        }
    }
    *mx = (tile_x - HALL_TILE_MASK_MIN_X) * 2 + half;
    *my = tile_y - HALL_TILE_MASK_MIN_Y;
}

void mask_to_world(int mx, int my, int *wx, int *wy)
{
    int tile_x;
    int half;

    tile_x = mx / 2 + HALL_TILE_MASK_MIN_X;
    half = mx % 2;
    *wx = tile_x * 32 + half * 16;
    *wy = (my + HALL_TILE_MASK_MIN_Y) * 16;
}

int astar_mask_walkable(int mx, int my)
{
    char *mask;
    long bit_index;

    if (mx < 0 || mx >= HALL_MASK_W || my < 0 || my >= HALL_MASK_H)
    {
        return 0;
    }
    mask = g_scene_walk_mask_buf;
    bit_index = (long)my * HALL_MASK_W + mx;
    if (get_packed_bit(mask, bit_index))
    {
        return 1;
    }

    if (mx >= g_astar_bridge_x0 && mx <= g_astar_bridge_x1 &&
        my >= g_astar_bridge_y0 && my <= g_astar_bridge_y1)
    {
        return 1;
    }

    return 0;
}

int astar_h(int ax, int ay, int bx, int by)
{
    int dx;
    int dy;
    dx = ax - bx;
    if (dx < 0) dx = -dx;
    dy = ay - by;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

int hall_astar(int start_wx, int start_wy, int goal_wx, int goal_wy,
    int *out_wx, int *out_wy)
{
    int sx;
    int sy;
    int gx;
    int gy;
    int si;
    int gi;
    int open_count;
    int best_idx;
    int best_f;
    int ci;
    int cg;
    int cx;
    int cy;
    int d;
    int nx;
    int ny;
    int ni;
    int ng;
    int nf;
    int dx_list[4];
    int dy_list[4];
    int k;
    int pcnt;
    int pidx;

    dx_list[0] = 1; dy_list[0] = 0;
    dx_list[1] = -1; dy_list[1] = 0;
    dx_list[2] = 0; dy_list[2] = 1;
    dx_list[3] = 0; dy_list[3] = -1;

    world_to_mask(start_wx, start_wy, &sx, &sy);
    world_to_mask(goal_wx, goal_wy, &gx, &gy);

    if (sx < 0 || sx >= HALL_MASK_W || sy < 0 || sy >= HALL_MASK_H)
    {
        return 0;
    }
    if (gx < 0 || gx >= HALL_MASK_W || gy < 0 || gy >= HALL_MASK_H)
    {
        return 0;
    }

    si = sy * HALL_MASK_W + sx;
    gi = gy * HALL_MASK_W + gx;

    if (si == gi)
    {
        return 0;
    }

    for (k = 0; k < ASTAR_GRID_SIZE; k++)
    {
        g_astar_closed[k] = 0;
        g_astar_gscore[k] = 9999;
        g_astar_parent[k] = ASTAR_NODE_NONE;
    }

    g_astar_gscore[si] = 0;
    g_astar_open_id[0] = si;
    g_astar_open_f[0] = astar_h(sx, sy, gx, gy);
    open_count = 1;

    while (open_count > 0)
    {
        best_idx = 0;
        best_f = g_astar_open_f[0];
        for (k = 1; k < open_count; k++)
        {
            if (g_astar_open_f[k] < best_f)
            {
                best_f = g_astar_open_f[k];
                best_idx = k;
            }
        }

        ci = g_astar_open_id[best_idx];
        g_astar_open_id[best_idx] = g_astar_open_id[open_count - 1];
        g_astar_open_f[best_idx] = g_astar_open_f[open_count - 1];
        open_count = open_count - 1;

        if (ci == gi)
        {
            pcnt = 0;
            k = gi;
            while (g_astar_parent[k] >= 0)
            {
                k = g_astar_parent[k];
                pcnt = pcnt + 1;
            }
            if (pcnt == 0)
            {
                return 0;
            }
            if (pcnt > NPC_PATH_MAX)
            {
                pcnt = NPC_PATH_MAX;
            }
            k = gi;
            pidx = pcnt;
            while (pidx > 0 && g_astar_parent[k] >= 0)
            {
                pidx = pidx - 1;
                out_wx[pidx] = 0;
                out_wy[pidx] = 0;
                mask_to_world(k % HALL_MASK_W, k / HALL_MASK_W,
                    &out_wx[pidx], &out_wy[pidx]);
                k = g_astar_parent[k];
            }
            return pcnt;
        }

        g_astar_closed[ci] = 1;
        cg = g_astar_gscore[ci];
        cx = ci % HALL_MASK_W;
        cy = ci / HALL_MASK_W;

        for (d = 0; d < 4; d++)
        {
            nx = cx + dx_list[d];
            ny = cy + dy_list[d];
            if (nx < 0 || nx >= HALL_MASK_W || ny < 0 || ny >= HALL_MASK_H)
            {
                continue;
            }
            ni = ny * HALL_MASK_W + nx;
            if (g_astar_closed[ni])
            {
                continue;
            }
            if (!astar_mask_walkable(nx, ny))
            {
                continue;
            }
            ng = cg + 1;
            if (ng < g_astar_gscore[ni])
            {
                g_astar_gscore[ni] = ng;
                g_astar_parent[ni] = ci;
                nf = ng + astar_h(nx, ny, gx, gy);
                g_astar_open_id[open_count] = ni;
                g_astar_open_f[open_count] = nf;
                open_count = open_count + 1;
            }
        }
    }

    return 0;
}

void npc_compute_waypoint(int object_id)
{
    int wx_buf[NPC_PATH_MAX];
    int wy_buf[NPC_PATH_MAX];
    int result;
    int k;
    char line[128];

    if (INN_OBJ(object_id).x == INN_OBJ(object_id).target_x &&
        INN_OBJ(object_id).y == INN_OBJ(object_id).target_y)
    {
        INN_OBJ(object_id).path_len = 0;
        return;
    }

    compute_astar_bridge();

    result = hall_astar(INN_OBJ(object_id).x, INN_OBJ(object_id).y,
        INN_OBJ(object_id).target_x, INN_OBJ(object_id).target_y,
        wx_buf, wy_buf);

    sprintf(line, "astar npc%d from=%d,%d to=%d,%d path=%d",
        object_id, INN_OBJ(object_id).x, INN_OBJ(object_id).y,
        INN_OBJ(object_id).target_x, INN_OBJ(object_id).target_y,
        result);
    log_line(line);

    if (result > 0)
    {
        INN_OBJ(object_id).path_len = result;
        INN_OBJ(object_id).path_idx = 0;
        for (k = 0; k < result; k++)
        {
            INN_OBJ(object_id).path_wx[k] = wx_buf[k];
            INN_OBJ(object_id).path_wy[k] = wy_buf[k];
        }
    }
    else
    {
        INN_OBJ(object_id).path_len = 0;
    }
}

/* 绘制房间背景大图（从预烘焙全景图裁剪视口区域） */
void draw_room_pan_background()
{
    int scene_idx;
    char *src;
    int src_w;
    int src_h;
    int src_stride;
    int crop_x;
    int crop_y;
    int x;
    int y;
    int color;
    int sx;
    int sy;
    int src_content_h;

    if (ensure_room_pan_loaded() != 0)
    {
        return;
    }

    scene_idx = current_room_scene_idx();
    src = current_room_pan_buf();
    src_w = g_pal_scenes[scene_idx].pan_w;
    src_h = g_pal_scenes[scene_idx].pan_h;
    crop_x = (current_room_view_x() - g_pal_scenes[scene_idx].pan_view_x) * SCREEN_W / FBP_W;
    crop_y = (current_room_view_y() - g_pal_scenes[scene_idx].pan_view_y) * SCREEN_H / FBP_H;
    src_content_h = current_room_pan_content_h();
    if (src_content_h < 1)
    {
        src_content_h = src_h;
    }
    if (src_content_h > src_h)
    {
        src_content_h = src_h;
    }
    src_stride = (src_w + 1) / 2;

    
    for (y = 0; y < SCREEN_H; y++)
    {
        for (x = 0; x < SCREEN_W; x++)
        {
            sx = crop_x + x;
            sy = crop_y + y;
            if (sx < 0 || sx >= src_w || sy < 0 || sy >= src_content_h)
            {
                color = 15;
            }
            else
            {
                color = get_packed_pixel(src, src_stride, sx, sy);
            }
            put_screen_pixel(x, y, color);
        }
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 绘制大厅背景大图（按需加载并裁剪视口区域） */
void draw_hall_pan_background()
{
    int src_stride;
    int src_w;
    int crop_x;
    int crop_y;
    int x;
    int y;
    int color;
    int sx;
    int sy;

    if (ensure_hall_pan_loaded() != 0)
    {
        return;
    }

    src_w = current_hall_pan_width();
    src_stride = (src_w + 1) / 2;
    crop_x = (current_hall_view_x() - current_hall_pan_view_x()) * SCREEN_W / FBP_W;
    crop_y = (current_hall_view_y() - current_hall_pan_view_y()) * SCREEN_H / FBP_H;

    for (y = 0; y < SCREEN_H; y++)
    {
        for (x = 0; x < SCREEN_W; x++)
        {
            sx = crop_x + x;
            sy = crop_y + y;
            if (sx < 0 || sx >= src_w || sy < 0 || sy >= g_scene_pan_content_h)
            {
                color = 15;
            }
            else
            {
                color = get_packed_pixel(g_scene_pan_buf, src_stride, sx, sy);
            }
            put_screen_pixel(x, y, color);
        }
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 绘制客栈主角精灵（根据世界坐标转换到屏幕位置） */
void draw_inn_actor()
{
    char *actor;
    char *actor_mask;
    char *sprite_ptr[INN_OBJECT_COUNT + 1];
    char *mask_ptr[INN_OBJECT_COUNT + 1];
    int draw_x[INN_OBJECT_COUNT + 1];
    int draw_y[INN_OBJECT_COUNT + 1];
    int draw_w[INN_OBJECT_COUNT + 1];
    int draw_h[INN_OBJECT_COUNT + 1];
    int draw_stride[INN_OBJECT_COUNT + 1];
    int draw_bottom[INN_OBJECT_COUNT + 1];
    int order[INN_OBJECT_COUNT + 1];
    int count;
    int obj_x;
    int obj_y;
    int start_i;
    int end_i;
    int i;
    int j;
    int tmp;
    int x;
    int y;
    int dx;
    int dy;

    if (indoor_room_mode())
    {
        x = room_world_to_screen_x(g_inn_world_x);
        y = room_world_to_screen_y(g_inn_world_y);
    }
    else if (corridor_hub_mode())
    {
        x = hall_world_to_screen_x(g_inn_world_x);
        y = hall_world_to_screen_y(g_inn_world_y);
    }
    else
    {
        x = hall_world_to_screen_x(g_inn_world_x);
        y = hall_world_to_screen_y(g_inn_world_y);
    }

    count = 0;
    if (storage_room_mode() || aunt_room_mode() || kitchen_room_mode())
    {
        start_i = current_scene_object_begin();
        end_i = start_i + current_scene_object_count();
        for (i = start_i; i < end_i; i++)
        {
            if (!inn_object_visible(i))
            {
                continue;
            }
            if (storage_room_mode() && !inn_object_in_storage_room(i))
            {
                continue;
            }
            if (aunt_room_mode() && !inn_object_in_aunt_room(i))
            {
                continue;
            }
            if (kitchen_room_mode() && story_flag(STORY_FLAG_SERVE_DONE))
            {
                continue;
            }
            if (kitchen_room_mode() && !inn_object_in_kitchen(i))
            {
                continue;
            }

            sprite_ptr[count] = inn_object_sprite_ptr(i);
            mask_ptr[count] = inn_object_mask_ptr(i);
            if (sprite_ptr[count] == 0 || mask_ptr[count] == 0)
            {
                continue;
            }

            obj_x = room_world_to_screen_x(INN_OBJ(i).x);
            obj_y = room_world_to_screen_y(INN_OBJ(i).y);
            draw_w[count] = INN_NPC_W;
            draw_h[count] = INN_NPC_H;
            draw_stride[count] = INN_NPC_STRIDE;
            draw_x[count] = obj_x - INN_NPC_W / 2;
            draw_y[count] = obj_y + 1 - INN_NPC_H;
            draw_bottom[count] = obj_y + 1;
            count = count + 1;
        }
    }
    else if (!indoor_room_mode())
    {
        start_i = current_scene_object_begin();
        end_i = start_i + current_scene_object_count();
        for (i = start_i; i < end_i; i++)
        {
            if (!inn_object_visible(i))
            {
                continue;
            }
            if (inn_object_in_indoor_scene(i))
            {
                continue;
            }
            sprite_ptr[count] = inn_object_sprite_ptr(i);
            mask_ptr[count] = inn_object_mask_ptr(i);
            if (sprite_ptr[count] == 0 || mask_ptr[count] == 0)
            {
                continue;
            }

            obj_x = hall_world_to_screen_x(INN_OBJ(i).x);
            obj_y = hall_world_to_screen_y(INN_OBJ(i).y);
            draw_w[count] = INN_NPC_W;
            draw_h[count] = INN_NPC_H;
            draw_stride[count] = INN_NPC_STRIDE;
            draw_x[count] = obj_x - INN_NPC_W / 2;
            draw_y[count] = obj_y + 1 - INN_NPC_H;
            draw_bottom[count] = obj_y + 1;
            count = count + 1;
        }
    }

    actor = story_actor_ptr(g_inn_actor_dir * 3 + g_inn_actor_frame);
    actor_mask = story_actor_mask_ptr(g_inn_actor_dir * 3 + g_inn_actor_frame);
    dx = x - STORY_ACTOR_W / 2 + STORY_ACTOR_ANCHOR_X;
    /* Keep the visible feet close to the logical hub position. */
    dy = y + STORY_ACTOR_ANCHOR_Y - STORY_ACTOR_H;

    sprite_ptr[count] = actor;
    mask_ptr[count] = actor_mask;
    draw_w[count] = STORY_ACTOR_W;
    draw_h[count] = STORY_ACTOR_H;
    draw_stride[count] = STORY_ACTOR_STRIDE;
    draw_x[count] = dx;
    draw_y[count] = dy;
    draw_bottom[count] = y + STORY_ACTOR_ANCHOR_Y;
    count = count + 1;

    for (i = 0; i < count; i++)
    {
        order[i] = i;
    }
    for (i = 0; i < count; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            if (draw_bottom[order[i]] > draw_bottom[order[j]])
            {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0; i < count; i++)
    {
        j = order[i];
        blit_packed_sprite_clip_h_nofade(mask_ptr[j], draw_w[j], draw_h[j], draw_stride[j], draw_h[j], draw_x[j], draw_y[j]);
        blit_packed_sprite_clip_h_nofade(sprite_ptr[j], draw_w[j], draw_h[j], draw_stride[j], draw_h[j], draw_x[j], draw_y[j]);
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 绘制 autoscript 驱动的活跃事件对象。
 * 使用 g_original_scene1_event_* 影子状态确定位置和方向。
 * 对象 11/20 (sprite 21) 用 story_actor 精灵，对象 26 (sprite 29) 用 inn_npc 精灵。
 * 当前只绘制 state>0 且在当前 viewport 范围内的对象。 */
void draw_autoscript_objects()
{
    int i;
    int obj_id;
    int idx;
    int wx;
    int wy;
    int dir;
    int view_x;
    int view_y;
    int sx;
    int sy;
    char *actor;
    char *actor_mask;

    if (g_inn_area != INN_AREA_ROOM && g_inn_area != INN_AREA_CORRIDOR && g_inn_area != INN_AREA_STAIRS && g_inn_area != INN_AREA_HALL)
    {
        return;
    }

    for (i = 0; i < PAL_AUTOSCRIPT_OBJECT_COUNT; i++)
    {
        obj_id = g_pal_autoscript_object_ids[i];
        idx = obj_id - 1;
        if (idx < 0 || idx >= STORY_SCENE1_EVENT_COUNT)
        {
            continue;
        }
        if (g_original_scene1_event_state[idx] <= 0)
        {
            continue;
        }
        wx = g_original_scene1_event_x[idx];
        wy = g_original_scene1_event_y[idx];
        if (wx == 0 && wy == 0)
        {
            continue;
        }
        view_x = current_room_view_x();
        view_y = current_room_view_y();
        if (g_inn_area == INN_AREA_HALL || g_inn_area == INN_AREA_STAIRS)
        {
            view_x = current_hall_view_x();
            view_y = current_hall_view_y();
        }
        sx = wx - view_x;
        sy = wy - view_y;
        if (sx < -16 || sx > 176 || sy < -40 || sy > 144)
        {
            continue;
        }
        dir = g_original_scene1_event_dir[idx];
        if (dir < 0 || dir >= 4)
        {
            dir = 0;
        }
        sx = sx - STORY_ACTOR_W / 2 + STORY_ACTOR_ANCHOR_X;
        sy = sy + STORY_ACTOR_ANCHOR_Y - STORY_ACTOR_H;
        actor = story_actor_ptr(dir * 3);
        actor_mask = story_actor_mask_ptr(dir * 3);
        blit_packed_sprite_clip_h_nofade(actor_mask, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_STRIDE, STORY_ACTOR_H, sx, sy);
        blit_packed_sprite_clip_h_nofade(actor, STORY_ACTOR_W, STORY_ACTOR_H, STORY_ACTOR_STRIDE, STORY_ACTOR_H, sx, sy);
    }
}

/* 绘制当前场景的可行走区域覆盖层（房间/走廊/大厅） */
void draw_inn_walkable_overlay()
{
    int in_room;
    int tile_x0;
    int tile_x1;
    int tile_y0;
    int tile_y1;
    int tile_row;
    int tile_x;
    int tile_half;
    int view_x;
    int view_y;
    int sample_x;
    int sample_y;
    int draw_x;
    int draw_y;
    int sx;
    int sy;

    if (inn_help_overlay_hidden())
    {
        return;
    }

    if (g_app.phase != PHASE_INN_HUB)
    {
        return;
    }

    if (ensure_current_walk_mask_loaded() != 0)
    {
        return;
    }

    in_room = indoor_room_mode();
    if (in_room)
    {
        view_x = current_room_view_x();
        view_y = current_room_view_y();
    }
    else
    {
        view_x = current_hall_view_x();
        view_y = current_hall_view_y();
    }

    tile_x0 = view_x / 32 - 1;
    tile_x1 = (view_x + FBP_W + 31) / 32 + 1;
    tile_y0 = view_y / 16 - 1;
    tile_y1 = (view_y + FBP_H + 15) / 16 + 1;

    for (tile_row = tile_y0; tile_row <= tile_y1; tile_row++)
    {
        for (tile_x = tile_x0; tile_x <= tile_x1; tile_x++)
        {
            for (tile_half = 0; tile_half < 2; tile_half++)
            {
                sample_x = tile_x * 32 + tile_half * 16;
                sample_y = tile_row * 16 + tile_half * 8;
                if (in_room)
                {
                    if (!room_walkable_world(sample_x, sample_y))
                    {
                        continue;
                    }
                }
                else
                {
                    if (!hall_walkable_world(sample_x, sample_y))
                    {
                        continue;
                    }
                }

                draw_x = sample_x - 16;
                draw_y = sample_y - 8;
                sx = (draw_x - view_x) * SCREEN_W / FBP_W;
                sy = (draw_y - view_y + 10) * SCREEN_H / FBP_H;
                sx = sx + 9;
                sy = sy - 1;
                if (sx < -7 || sx >= SCREEN_W + 7 || sy < -5 || sy >= SCREEN_H + 5)
                {
                    continue;
                }
                fill_screen_diamond(sx, sy, 6, 4, 13);
            }
        }
    }
}

/* 根据移动方向增量设置主角朝向（0=下 1=左 2=上 3=右） */
void set_inn_actor_dir_from_delta(int move_x, int move_y)
{
    if (move_x < 0 && move_y < 0)
    {
        g_inn_actor_dir = 1;
    }
    else if (move_x > 0 && move_y < 0)
    {
        g_inn_actor_dir = 2;
    }
    else if (move_x < 0 && move_y > 0)
    {
        g_inn_actor_dir = 0;
    }
    else if (move_x > 0 && move_y > 0)
    {
        g_inn_actor_dir = 3;
    }
    else if (move_x < 0)
    {
        g_inn_actor_dir = 1;
    }
    else if (move_x > 0)
    {
        g_inn_actor_dir = 3;
    }
    else if (move_y < 0)
    {
        g_inn_actor_dir = 2;
    }
    else if (move_y > 0)
    {
        g_inn_actor_dir = 0;
    }
}

/* 获取指定帧索引的主角遮罩数据指针（朝向*3+帧号） */
int current_story_actor_sprite_num()
{
    /* 当前自由行走与对白内原地演出仍只支持标准 12 帧主角行走表。
     * 原版 enter 链里出现的 193/627 更接近场景演出姿态 sprite，
     * 直接拿来当运行时行走表会导致贴图错乱，因此先稳定回退到默认 2。 */
    return 2;
}

int current_story_actor_data_res_id()
{
    if (current_story_actor_sprite_num() == 193)
    {
        return PAL_RES_STORY_ACTOR_193;
    }
    if (current_story_actor_sprite_num() == 627)
    {
        return PAL_RES_STORY_ACTOR_627;
    }
    return PAL_RES_STORY_ACTOR;
}

int current_story_actor_asset_id()
{
    if (current_story_actor_sprite_num() == 193)
    {
        return PAL_ASSET_SPRITE_STORY_ACTOR_193;
    }
    if (current_story_actor_sprite_num() == 627)
    {
        return PAL_ASSET_SPRITE_STORY_ACTOR_627;
    }
    return PAL_ASSET_SPRITE_STORY_ACTOR;
}

int current_story_actor_mask_res_id()
{
    if (current_story_actor_sprite_num() == 193)
    {
        return PAL_RES_STORY_ACTOR_193_MASK;
    }
    if (current_story_actor_sprite_num() == 627)
    {
        return PAL_RES_STORY_ACTOR_627_MASK;
    }
    return PAL_RES_STORY_ACTOR_MASK;
}

int current_story_actor_mask_asset_id()
{
    if (current_story_actor_sprite_num() == 193)
    {
        return PAL_ASSET_SPRITE_STORY_ACTOR_193_MASK;
    }
    if (current_story_actor_sprite_num() == 627)
    {
        return PAL_ASSET_SPRITE_STORY_ACTOR_627_MASK;
    }
    return PAL_ASSET_SPRITE_STORY_ACTOR_MASK;
}

int ensure_story_actor_loaded(int frame_idx)
{
    int sprite_num;

    sprite_num = current_story_actor_sprite_num();
    if (g_story_actor_loaded_sprite_num == sprite_num && g_story_actor_loaded_frame_idx == frame_idx)
    {
        return 0;
    }
    if (load_resource_unit_index(current_story_actor_data_res_id(), frame_idx, g_story_actor_buf) != 0)
    {
        return -1;
    }
    if (load_resource_unit_index(current_story_actor_mask_res_id(), frame_idx, g_story_actor_mask_buf) != 0)
    {
        return -1;
    }
    g_story_actor_loaded_sprite_num = sprite_num;
    g_story_actor_loaded_frame_idx = frame_idx;
    return 0;
}

/* 获取指定帧索引的主角遮罩数据指针（朝向*3+帧号） */
char *story_actor_mask_ptr(int frame_idx)
{
    if (frame_idx < 0 || frame_idx >= STORY_ACTOR_FRAME_COUNT)
    {
        frame_idx = 0;
    }
    ensure_story_actor_loaded(frame_idx);
    return g_story_actor_mask_buf;
}

/* 获取指定帧索引的主角精灵数据指针（朝向*3+帧号） */
char *story_actor_ptr(int frame_idx)
{
    if (frame_idx < 0 || frame_idx >= STORY_ACTOR_FRAME_COUNT)
    {
        frame_idx = 0;
    }
    ensure_story_actor_loaded(frame_idx);
    return g_story_actor_buf;
}

/* 判断坐标是否在目标点的矩形范围内 */
int inn_near_pos(int x, int y, int target_x, int target_y, int radius_x, int radius_y)
{
    int dx;
    int dy;

    dx = x - target_x;
    if (dx < 0)
    {
        dx = -dx;
    }
    dy = y - target_y;
    if (dy < 0)
    {
        dy = -dy;
    }
    return dx <= radius_x && dy <= radius_y;
}

/* 判断主角是否靠近二楼楼梯口。 */
int player_near_upstairs_stair()
{
    return inn_near_pos(g_inn_world_x, g_inn_world_y,
        INN_UPSTAIRS_STAIR_WORLD_X, INN_UPSTAIRS_STAIR_WORLD_Y, 12, 8);
}

/* 判断主角是否靠近一楼楼梯口。 */
int player_near_downstairs_stair()
{
    return inn_near_pos(g_inn_world_x, g_inn_world_y,
        INN_DOWNSTAIRS_STAIR_WORLD_X, INN_DOWNSTAIRS_STAIR_WORLD_Y, 12, 8);
}

/* 检测是否有方向键按下 */
int inn_nav_key_down()
{
    return CheckKey(KEY_UP) || CheckKey(KEY_DOWN) || CheckKey(KEY_LEFT) || CheckKey(KEY_RIGHT);
}

/* 检测屏幕坐标是否在可行走区域（旧版硬编码矩形区域） */
int inn_walkable_pos(int x, int y)
{
    if (x >= 16 && x <= 58 && y >= 42 && y <= 80)
    {
        return 1;
    }
    if (x >= 48 && x <= 92 && y >= 50 && y <= 78)
    {
        return 1;
    }
    if (x >= 84 && x <= 144 && y >= 54 && y <= 86)
    {
        return 1;
    }
    return 0;
}

/* 根据当前世界坐标自动判定所在区域（房间/走廊/楼梯/大厅） */
void sync_inn_area_from_pos()
{
    int stairs_dist;
    int upstairs_dist;

    if (outside_mode())
    {
        return;
    }
    if (indoor_room_mode())
    {
        if (storage_room_mode())
        {
            g_inn_area = INN_AREA_STORAGE_ROOM;
        }
        else if (aunt_room_mode())
        {
            g_inn_area = INN_AREA_AUNT_ROOM;
        }
        else if (player_room_mode())
        {
            g_inn_area = INN_AREA_CORRIDOR_ROOM_LEFT;
        }
        else if (kitchen_room_mode())
        {
            g_inn_area = INN_AREA_KITCHEN;
        }
        else
        {
            g_inn_area = INN_AREA_ROOM;
        }
        return;
    }
    if (corridor_hub_mode())
    {
        g_inn_area = INN_AREA_CORRIDOR;
        return;
    }

    stairs_dist = abs(g_inn_world_x - INN_STAIRS_WORLD_X) + abs(g_inn_world_y - INN_STAIRS_WORLD_Y) * 2;
    upstairs_dist = abs(g_inn_world_x - INN_UPSTAIRS_STAIR_WORLD_X) + abs(g_inn_world_y - INN_UPSTAIRS_STAIR_WORLD_Y) * 2;
    if (upstairs_dist < stairs_dist)
    {
        stairs_dist = upstairs_dist;
    }
    if (stairs_dist <= INN_STAIRS_AREA_DIST)
    {
        g_inn_area = INN_AREA_STAIRS;
        return;
    }
    g_inn_area = INN_AREA_HALL;
}

/* 根据区域设置主角的世界坐标锚点和屏幕位置 */
void set_inn_anchor_for_area(int area)
{
    int scene_idx;

    g_inn_area = area;
    scene_idx = pal_scene_idx_for_area(area);
    if (scene_idx < 0)
    {
        scene_idx = PAL_SCENE_HALL;
    }
    g_inn_pos_x = g_pal_scenes[scene_idx].anchor_pos_x;
    g_inn_pos_y = g_pal_scenes[scene_idx].anchor_pos_y;
    g_inn_world_x = g_pal_scenes[scene_idx].anchor_world_x;
    g_inn_world_y = g_pal_scenes[scene_idx].anchor_world_y;
    clear_inn_motion_state();
}

void set_inn_area_only(int area)
{
    g_inn_area = area;
    clear_inn_motion_state();
}

/* 清空当前主角自动移动/楼梯轨道状态。 */
void clear_inn_motion_state()
{
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    g_inn_stair_auto_steps = 0;
    g_inn_stair_auto_dir = 0;
    g_inn_stair_trigger_lock = 0;
    g_inn_stair_start_x = 0;
    g_inn_stair_start_y = 0;
    g_inn_stair_target_x = 0;
    g_inn_stair_target_y = 0;
    g_inn_auto_walk_active = 0;
    g_inn_auto_walk_target_x = 0;
    g_inn_auto_walk_target_y = 0;
    g_inn_auto_walk_final_dir = 0;
}

/* 按 scene 默认锚点切换场景，并设置切换后的主角朝向。 */
void pal_change_scene_anchor(int area, int actor_dir)
{
    set_inn_anchor_for_area(area);
    g_inn_actor_dir = actor_dir;
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    pal_scene_enter(area);
}

/* 按指定世界坐标切换场景，保留 scene 默认屏幕锚点并覆盖主角世界坐标。 */
void pal_change_scene_world(int area, int world_x, int world_y, int actor_dir)
{
    int scene_idx;

    set_inn_anchor_for_area(area);
    scene_idx = pal_scene_idx_for_area(area);
    if (scene_idx >= 0)
    {
        g_inn_pos_x = g_pal_scenes[scene_idx].anchor_pos_x;
        g_inn_pos_y = g_pal_scenes[scene_idx].anchor_pos_y;
    }
    g_inn_area = area;
    g_inn_world_x = world_x;
    g_inn_world_y = world_y;
    g_inn_actor_dir = actor_dir;
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    pal_scene_enter(area);
}

/* 当前只允许执行客栈最小脚本层自己的脚本 id。 */
int is_inn_custom_script_id(int script_id)
{
    return script_id >= INN_SCRIPT_ID_RESET && script_id <= INN_SCRIPT_ID_TRIGGER_AUNT;
}

/* 执行 generated 的原版 scene enter prelude。
 * 当前只显式消费已知安全 opcode，其余 opcode 会记日志并停止。 */
void run_generated_original_enter_prelude(char *tag, int *ops, int count)
{
    int i;
    int op;
    int a;
    int b;
    int c;
    char line[64];

    for (i = 0; i < count; i++)
    {
        op = ops[i * 4 + 0];
        op = LAVAX_U16(op);
        a = ops[i * 4 + 1];
        b = ops[i * 4 + 2];
        c = ops[i * 4 + 3];

        if (op == 0x0015 && c == 0)
        {
            g_original_party_direction = a;
            g_original_party_frame = a * 3 + b;
            g_inn_actor_dir = a;
            g_inn_actor_frame = b;
        }
        else if (op == 0x0043)
        {
            g_original_music_num = a;
        }
        else if (op == 0x0045)
        {
            g_original_battle_music_num = a;
        }
        else if (op == 0x0046)
        {
            g_original_scene_view_x = a * 32 + c * 16 - 160;
            g_original_scene_view_y = b * 16 + c * 8 - 112;
        }
        else if (op == 0x0065)
        {
            if (a == 0)
            {
                g_original_player_sprite_num = b;
            }
        }
        else if (op == 0x0075)
        {
            g_original_party_count = 0;
            if (a != 0)
            {
                g_original_party_roles[g_original_party_count++] = a - 1;
            }
            if (b != 0 && g_original_party_count < 3)
            {
                g_original_party_roles[g_original_party_count++] = b - 1;
            }
            if (c != 0 && g_original_party_count < 3)
            {
                g_original_party_roles[g_original_party_count++] = c - 1;
            }
            if (g_original_party_count == 0)
            {
                g_original_party_roles[0] = 0;
                g_original_party_count = 1;
            }
        }
        else if (op == 0x0005)
        {
            /* 文本分页等待：当前由 intro 播放器承接，这里只显式吞掉。 */
        }
        else
        {
            sprintf(line, "%s unsupported:%d", tag, op);
            log_line(line);
            break;
        }
    }
}

/* 执行 generated 的原版首个对白块：
 * 当前只记录对话框位置、face 和消息 id 列表，用来把 original enter
 * 的执行边界推进到“第一段对白页结束”。 */
void run_generated_original_dialog_chunk(char *tag, int *ops, int count)
{
    int i;
    int op;
    int a;
    int b;
    int c;
    char line[64];

    g_original_dialog_top = 0;
    g_original_dialog_face = 0;
    g_original_dialog_msg_count = 0;

    for (i = 0; i < count; i++)
    {
        op = ops[i * 4 + 0];
        op = LAVAX_U16(op);
        a = ops[i * 4 + 1];
        b = ops[i * 4 + 2];
        c = ops[i * 4 + 3];

        if (op == 0x003B)
        {
            g_original_dialog_top = 2;
            g_original_dialog_face = 0;
        }
        else if (op == 0x003C)
        {
            g_original_dialog_top = 1;
            g_original_dialog_face = a;
        }
        else if (op == 0x003D)
        {
            g_original_dialog_top = 0;
            g_original_dialog_face = a;
        }
        else if (op == 0x003E)
        {
            g_original_dialog_top = 2;
            g_original_dialog_face = 0;
        }
        else if (op == 0xFFFF || op == -1)
        {
            if (g_original_dialog_msg_count < 8)
            {
                g_original_dialog_msg_ids[g_original_dialog_msg_count] = a;
                g_original_dialog_msg_count = g_original_dialog_msg_count + 1;
            }
        }
        else if (op == 0x0005 || op == 0x0000 || op == 0x0001)
        {
            return;
        }
        else
        {
            sprintf(line, "%s dialog unsupported:%d", tag, op);
            log_line(line);
            return;
        }
    }
}

/* 解释单条原版脚本指令。
 * 返回 PAL_SCRIPT_DONE / PAL_SCRIPT_CONTINUE / PAL_SCRIPT_WAIT_FRAME / PAL_SCRIPT_WAIT_DIALOG / PAL_SCRIPT_UNSUPPORTED。
 * 调用者负责循环控制和 pc 推进。 */
int pal_interpret_instruction(int op, int a, int b, int c)
{
    int dx;
    int dy;

    op = LAVAX_U16(op);

    if (op == 0x0015 && c == 0)
    {
        g_original_party_direction = a;
        g_original_party_frame = a * 3 + b;
        g_inn_actor_dir = a;
        g_inn_actor_frame = b;
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0043)
    {
        g_original_music_num = a;
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0045)
    {
        g_original_battle_music_num = a;
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0046)
    {
        g_original_scene_view_x = a * 32 + c * 16 - 160;
        g_original_scene_view_y = b * 16 + c * 8 - 112;
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0065)
    {
        if (a == 0)
        {
            g_original_player_sprite_num = b;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0075)
    {
        g_original_party_count = 0;
        if (a != 0)
        {
            g_original_party_roles[g_original_party_count++] = a - 1;
        }
        if (b != 0 && g_original_party_count < 3)
        {
            g_original_party_roles[g_original_party_count++] = b - 1;
        }
        if (c != 0 && g_original_party_count < 3)
        {
            g_original_party_roles[g_original_party_count++] = c - 1;
        }
        if (g_original_party_count == 0)
        {
            g_original_party_roles[0] = 0;
            g_original_party_count = 1;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0016)
    {
        if (a > 0 && a <= STORY_SCENE1_EVENT_COUNT)
        {
            g_original_scene1_event_dir[a - 1] = b;
            g_original_scene1_event_frame[a - 1] = c;
            if (a == 12)
            {
                g_inn_actor_dir = b;
                g_inn_actor_frame = c;
            }
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x003B)
    {
        g_original_dialog_top = 2;
        g_original_dialog_face = 0;
        g_original_dialog_msg_count = 0;
        g_original_dialog_block_count = g_original_dialog_block_count + 1;
        if (g_original_dialog_block_count == 1)
        {
            g_original_dialog0_top = 2;
            g_original_dialog0_face = 0;
            g_original_dialog0_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 2)
        {
            g_original_dialog1_top = 2;
            g_original_dialog1_face = 0;
            g_original_dialog1_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 3)
        {
            g_original_dialog2_top = 2;
            g_original_dialog2_face = 0;
            g_original_dialog2_msg_count = 0;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x003C)
    {
        g_original_dialog_top = 1;
        g_original_dialog_face = a;
        g_original_dialog_msg_count = 0;
        g_original_dialog_block_count = g_original_dialog_block_count + 1;
        if (g_original_dialog_block_count == 1)
        {
            g_original_dialog0_top = 1;
            g_original_dialog0_face = a;
            g_original_dialog0_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 2)
        {
            g_original_dialog1_top = 1;
            g_original_dialog1_face = a;
            g_original_dialog1_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 3)
        {
            g_original_dialog2_top = 1;
            g_original_dialog2_face = a;
            g_original_dialog2_msg_count = 0;
        }
        return PAL_SCRIPT_WAIT_DIALOG;
    }
    if (op == 0x003D)
    {
        g_original_dialog_top = 0;
        g_original_dialog_face = a;
        g_original_dialog_msg_count = 0;
        g_original_dialog_block_count = g_original_dialog_block_count + 1;
        if (g_original_dialog_block_count == 1)
        {
            g_original_dialog0_top = 0;
            g_original_dialog0_face = a;
            g_original_dialog0_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 2)
        {
            g_original_dialog1_top = 0;
            g_original_dialog1_face = a;
            g_original_dialog1_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 3)
        {
            g_original_dialog2_top = 0;
            g_original_dialog2_face = a;
            g_original_dialog2_msg_count = 0;
        }
        return PAL_SCRIPT_WAIT_DIALOG;
    }
    if (op == 0x003E)
    {
        g_original_dialog_top = 2;
        g_original_dialog_face = 0;
        g_original_dialog_msg_count = 0;
        g_original_dialog_block_count = g_original_dialog_block_count + 1;
        if (g_original_dialog_block_count == 1)
        {
            g_original_dialog0_top = 2;
            g_original_dialog0_face = 0;
            g_original_dialog0_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 2)
        {
            g_original_dialog1_top = 2;
            g_original_dialog1_face = 0;
            g_original_dialog1_msg_count = 0;
        }
        else if (g_original_dialog_block_count == 3)
        {
            g_original_dialog2_top = 2;
            g_original_dialog2_face = 0;
            g_original_dialog2_msg_count = 0;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0xFFFF || op == -1)
    {
        if (g_original_dialog_msg_count < 8)
        {
            g_original_dialog_msg_ids[g_original_dialog_msg_count] = a;
            g_original_dialog_msg_count = g_original_dialog_msg_count + 1;
        }
        if (g_original_dialog_block_count == 1 && g_original_dialog0_msg_count < 8)
        {
            g_original_dialog0_msg_ids[g_original_dialog0_msg_count] = a;
            g_original_dialog0_msg_count = g_original_dialog0_msg_count + 1;
        }
        if (g_original_dialog_block_count == 2 && g_original_dialog1_msg_count < 8)
        {
            g_original_dialog1_msg_ids[g_original_dialog1_msg_count] = a;
            g_original_dialog1_msg_count = g_original_dialog1_msg_count + 1;
        }
        if (g_original_dialog_block_count == 3 && g_original_dialog2_msg_count < 8)
        {
            g_original_dialog2_msg_ids[g_original_dialog2_msg_count] = a;
            g_original_dialog2_msg_count = g_original_dialog2_msg_count + 1;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0009)
    {
        g_original_wait_frames_total = g_original_wait_frames_total + (a ? a : 1);
        return PAL_SCRIPT_WAIT_FRAME;
    }
    if (op == 0x0001 || op == 0x0000)
    {
        return PAL_SCRIPT_DONE;
    }
    if (op == 0x0002)
    {
        return PAL_SCRIPT_WAIT_FRAME;
    }
    if (op == 0x0047)
    {
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0049)
    {
        if (a > 0 && a <= STORY_SCENE1_EVENT_COUNT)
        {
            if (b & 0x8000)
            {
                g_original_scene1_event_state[a - 1] = b - 65536;
            }
            else
            {
                g_original_scene1_event_state[a - 1] = b;
            }
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x006C)
    {
        if (a > 0 && a <= STORY_SCENE1_EVENT_COUNT)
        {
            dx = (b & 0x8000) ? b - 65536 : b;
            dy = (c & 0x8000) ? c - 65536 : c;
            g_original_scene1_event_x[a - 1] = g_original_scene1_event_x[a - 1] + dx;
            g_original_scene1_event_y[a - 1] = g_original_scene1_event_y[a - 1] + dy;
            g_original_scene1_event_frame[a - 1] = (g_original_scene1_event_frame[a - 1] + 1) & 3;
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0070)
    {
        g_original_scene_view_x = a * 32 + c * 16 - 160;
        g_original_scene_view_y = b * 16 + c * 8 - 112;
        if (c == 0)
        {
            g_original_party_direction = 3;
        }
        else
        {
            g_original_party_direction = 0;
        }
        g_original_party_frame = g_original_party_direction * 3;
        g_inn_actor_dir = g_original_party_direction;
        g_inn_actor_frame = 0;
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0005 || op == 0x008E)
    {
        return PAL_SCRIPT_CONTINUE;
    }
    return PAL_SCRIPT_UNSUPPORTED;
}

/* 执行单条 autoscript 指令，obj_id 是当前场景内的事件对象 ID (1-based)。
 * 写入 g_original_scene1_event_* 影子状态。
 * 返回 PAL_SCRIPT_DONE / PAL_SCRIPT_CONTINUE / PAL_SCRIPT_WAIT_FRAME / PAL_SCRIPT_UNSUPPORTED。
 * autoscript 每对象每帧最多执行一条指令。 */
int pal_run_autoscript_instruction(int obj_id, int op, int a, int b, int c)
{
    int target_x;
    int target_y;
    int speed;
    int dx;
    int dy;
    int dist;
    int idx;

    op = LAVAX_U16(op);

    if (op == 0x0000)
    {
        return PAL_SCRIPT_DONE;
    }
    if (op == 0x0001)
    {
        return PAL_SCRIPT_DONE;
    }
    if (op == 0x0002)
    {
        return PAL_SCRIPT_WAIT_FRAME;
    }
    if (op == 0x000F)
    {
        idx = obj_id - 1;
        if (idx >= 0 && idx < STORY_SCENE1_EVENT_COUNT)
        {
            if (a != 65535)
            {
                g_original_scene1_event_dir[idx] = a;
            }
            if (b != 65535)
            {
                g_original_scene1_event_frame[idx] = b;
            }
        }
        return PAL_SCRIPT_CONTINUE;
    }
    if (op == 0x0010)
    {
        idx = obj_id - 1;
        if (idx < 0 || idx >= STORY_SCENE1_EVENT_COUNT)
        {
            return PAL_SCRIPT_CONTINUE;
        }
        target_x = a * 32 + c * 16;
        target_y = b * 16 + c * 8;
        if (g_original_scene1_event_x[idx] == target_x && g_original_scene1_event_y[idx] == target_y)
        {
            return PAL_SCRIPT_CONTINUE;
        }
        dx = target_x - g_original_scene1_event_x[idx];
        dy = target_y - g_original_scene1_event_y[idx];
        speed = 6;
        if (dx < 0) { dx = -dx; }
        if (dy < 0) { dy = -dy; }
        dist = dx + dy;
        if (dist <= speed)
        {
            g_original_scene1_event_x[idx] = target_x;
            g_original_scene1_event_y[idx] = target_y;
            return PAL_SCRIPT_CONTINUE;
        }
        dx = target_x - g_original_scene1_event_x[idx];
        dy = target_y - g_original_scene1_event_y[idx];
        if (dx > speed) dx = speed;
        if (dx < -speed) dx = -speed;
        if (dy > speed) dy = speed;
        if (dy < -speed) dy = -speed;
        g_original_scene1_event_x[idx] = g_original_scene1_event_x[idx] + dx;
        g_original_scene1_event_y[idx] = g_original_scene1_event_y[idx] + dy;
        return PAL_SCRIPT_WAIT_FRAME;
    }
    if (op == 0x0049)
    {
        idx = a - 1;
        if (idx >= 0 && idx < STORY_SCENE1_EVENT_COUNT)
        {
            if (b & 0x8000)
            {
                g_original_scene1_event_state[idx] = b - 65536;
            }
            else
            {
                g_original_scene1_event_state[idx] = b;
            }
        }
        return PAL_SCRIPT_CONTINUE;
    }
    return PAL_SCRIPT_UNSUPPORTED;
}

int pal_run_autoscript_step(int obj_id, int *ops, int count, int pc)
{
    int op;
    int a;
    int b;
    int c;

    if (pc < 0 || pc >= count)
    {
        return PAL_SCRIPT_DONE;
    }

    op = ops[pc * 4 + 0];
    a = ops[pc * 4 + 1];
    b = ops[pc * 4 + 2];
    c = ops[pc * 4 + 3];
    return pal_run_autoscript_instruction(obj_id, op, a, b, c);
}

/* 执行 generated 的原版 scene enter 长序列。
 * 当前通过 pal_interpret_instruction 逐条解释所有指令。
 * 这层保持一次性跑完全部的旧语义，后续 autoscript 调度可改为单步调用。 */
void run_generated_original_sequence(char *tag, int *ops, int count)
{
    int i;
    int op;
    int a;
    int b;
    int c;
    int result;
    char line[64];

    g_original_dialog_block_count = 0;
    g_original_dialog_msg_count = 0;

    for (i = 0; i < count; i++)
    {
        op = ops[i * 4 + 0];
        a = ops[i * 4 + 1];
        b = ops[i * 4 + 2];
        c = ops[i * 4 + 3];

        result = pal_interpret_instruction(op, a, b, c);

        if (result == PAL_SCRIPT_DONE)
        {
            return;
        }
        if (result == PAL_SCRIPT_UNSUPPORTED)
        {
            sprintf(line, "%s seq unsupported:%d", tag, LAVAX_U16(op));
            log_line(line);
            break;
        }
    }
}

int run_palscr_sequence_asset(char *tag, int asset_id, int count)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long length;
    int i;
    int op;
    int a;
    int b;
    int c;
    int result;
    char line[64];

    if (pal_asset_find_in_index("PALSCR.IDX", asset_id, &offset, &length) != 0)
    {
        sprintf(line, "%s asset-miss=%d", tag, asset_id);
        log_line(line);
        return -1;
    }
    if (length < (long)count * 8)
    {
        sprintf(line, "%s asset-short=%d", tag, asset_id);
        log_line(line);
        return -1;
    }
    fp = fopen("PALSCR.DAT", "rb");
    if (fp == 0)
    {
        sprintf(line, "%s dat-open-fail=%d", tag, asset_id);
        log_line(line);
        return -1;
    }
    fseek(fp, offset, SEEK_SET);

    g_original_dialog_block_count = 0;
    g_original_dialog_msg_count = 0;

    for (i = 0; i < count; i++)
    {
        if (read_file_u16_into(fp, &op) != 0 ||
            read_file_u16_into(fp, &a) != 0 ||
            read_file_u16_into(fp, &b) != 0 ||
            read_file_u16_into(fp, &c) != 0)
        {
            sprintf(line, "%s read-fail pc=%d", tag, i);
            log_line(line);
            fclose(fp);
            return -1;
        }
        result = pal_interpret_instruction(op, a, b, c);
        if (result == PAL_SCRIPT_DONE)
        {
            fclose(fp);
            return 0;
        }
        if (result == PAL_SCRIPT_UNSUPPORTED)
        {
            sprintf(line, "%s seq unsupported:%d", tag, LAVAX_U16(op));
            log_line(line);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return 0;
}

int read_palscr_instruction_asset(int asset_id, int pc, int *op, int *a, int *b, int *c)
{
    LAVA_FILE_HANDLE fp;
    long offset;
    long length;
    long ins_offset;

    if (pal_asset_find_in_index("PALSCR.IDX", asset_id, &offset, &length) != 0)
    {
        return -1;
    }
    ins_offset = (long)pc * 8;
    if (pc < 0 || length < ins_offset + 8)
    {
        return -1;
    }
    log_asset_source_once(&g_logged_source_palscr, "PALSCR");
    fp = fopen("PALSCR.DAT", "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, offset + ins_offset, SEEK_SET);
    if (read_file_u16_into(fp, op) != 0 ||
        read_file_u16_into(fp, a) != 0 ||
        read_file_u16_into(fp, b) != 0 ||
        read_file_u16_into(fp, c) != 0)
    {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return 0;
}

/* 重置最小运行时队伍基线。 */
void reset_runtime_party_baseline()
{
    g_runtime_party_count = 1;
    g_runtime_party_roles[0] = 0;
    g_runtime_party_roles[1] = 0;
    g_runtime_party_roles[2] = 0;
}

/* 把原版脚本记录下来的队伍状态同步到当前最小运行时基线。 */
void sync_runtime_party_from_original()
{
    if (g_original_party_count <= 0)
    {
        reset_runtime_party_baseline();
        return;
    }
    g_runtime_party_count = g_original_party_count;
    g_runtime_party_roles[0] = g_original_party_roles[0];
    g_runtime_party_roles[1] = g_original_party_roles[1];
    g_runtime_party_roles[2] = g_original_party_roles[2];
}

/* 把原版脚本里 0x0046 算出的 viewport 中心映回当前最小 runtime world 坐标。
 * 这里只在结果仍落在当前 walk mask 内时采用，避免破坏现有客栈线。 */
void apply_original_scene_view_to_runtime()
{
    int world_x;
    int world_y;

    world_x = g_original_scene_view_x + 160;
    world_y = g_original_scene_view_y + 112;

    if (room_walkable_world(world_x, world_y))
    {
        g_inn_world_x = world_x;
        g_inn_world_y = world_y;
    }
}

/* 当前最小原版 scene-enter 桥接器：
 * - 先只把 scene 1 的原版入口 7952 桥接到现有 intro 播放器；
 * - 其它原版入口暂时只记日志，不误走 custom 脚本执行器。 */
void run_original_scene_enter_script(int entry_id)
{
    char line[48];

    if (entry_id == STORY_SCENE1_ENTER_SCRIPT)
    {
        if (run_palscr_sequence_asset("scene1 enter", PAL_ASSET_SCR_SC1_STAGE2, STORY_SCENE1_ENTER_STAGE2_COUNT) != 0)
        {
            log_line("scene1 enter source=generated");
            run_generated_original_sequence("scene1 enter", g_story_scene1_enter_stage2, STORY_SCENE1_ENTER_STAGE2_COUNT);
        }
        else
        {
            log_line("scene1 enter source=palscr");
        }
        sync_runtime_party_from_original();
        apply_original_scene_view_to_runtime();
        pal_dialog_begin_source(PAL_DIALOG_SOURCE_INTRO, STORY_INTRO_PAGES - 1);
        log_line("intro-step=0/22");
        g_story_anim_start_frame = 0;
        g_story_idle_frames = 0;
        return;
    }

    if (entry_id == STORY_SCENE4_ENTER_SCRIPT)
    {
        if (run_palscr_sequence_asset("scene4 enter", PAL_ASSET_SCR_SC4_PRELUDE, STORY_SCENE4_ENTER_PRELUDE_COUNT) != 0)
        {
            log_line("scene4 enter source=generated");
            run_generated_original_enter_prelude("scene4 enter", g_story_scene4_enter_prelude, STORY_SCENE4_ENTER_PRELUDE_COUNT);
        }
        else
        {
            log_line("scene4 enter source=palscr");
        }
        sync_runtime_party_from_original();
        return;
    }

    sprintf(line, "original enter unsupported:%d", entry_id);
    log_line(line);
}

/* 当前最小 scene 进入入口：先统一同步对象状态，后续再接 enter script。 */
void pal_scene_enter(int area)
{
    int enter_script_kind;
    int enter_script_id;
    char line[80];

    g_inn_area = area;
    sync_all_inn_objects();
    enter_script_kind = current_scene_enter_script_kind();
    enter_script_id = current_scene_enter_script_id();
    sprintf(line, "scene-enter area=%d enter=%d trigger=%d", area, enter_script_id, current_scene_trigger_script_id());
    log_line(line);
    if (enter_script_kind == PAL_ENTER_SCRIPT_CUSTOM &&
        enter_script_id != PAL_SCRIPT_NONE &&
        is_inn_custom_script_id(enter_script_id) &&
        player_can_trigger_story())
    {
        run_inn_script(enter_script_id);
    }
    else if (enter_script_kind == PAL_ENTER_SCRIPT_ORIGINAL && enter_script_id != PAL_SCRIPT_NONE)
    {
        run_original_scene_enter_script(enter_script_id);
    }
}

/* 启动楼梯自动移动：从当前位置记录起点，后续按起点到终点的整段直线推进。 */
void begin_inn_stair_auto(int dir, int target_x, int target_y)
{
    g_inn_stair_auto_steps = 1;
    g_inn_stair_auto_dir = dir;
    g_inn_stair_trigger_lock = 1;
    g_inn_stair_start_x = g_inn_world_x;
    g_inn_stair_start_y = g_inn_world_y;
    g_inn_stair_target_x = target_x;
    g_inn_stair_target_y = target_y;
}

/* 启动大厅内自动走位：沿大厅可走区朝目标点移动，结束后把朝向钉到指定方向。 */
void begin_inn_auto_walk(int target_x, int target_y, int final_dir)
{
    g_inn_auto_walk_active = 1;
    g_inn_auto_walk_target_x = target_x;
    g_inn_auto_walk_target_y = target_y;
    g_inn_auto_walk_final_dir = final_dir;
}

/* 统一的场景门口触发判定：主角和会走路的 NPC 都用这一套门点范围。 */
int scene_transfer_trigger_hit(int world_x, int world_y, int trigger_x, int trigger_y)
{
    return scene_hit_ready(PAL_TRANSFER_HIT_RECT, world_x, world_y, trigger_x, trigger_y, 15, 12);
}

int scene_hit_ready(int hit_kind, int world_x, int world_y, int trigger_x, int trigger_y, int arg0, int arg1)
{
    if (hit_kind == PAL_TRANSFER_HIT_RECT)
    {
        return abs(world_x - trigger_x) <= arg0 && abs(world_y - trigger_y) <= arg1;
    }
    return abs(world_x - trigger_x) + abs(world_y - trigger_y) * 2 <= arg0;
}

int scene_transfer_ready(struct PalSceneTransfer LAVAX_INREF transfer)
{
    if (g_inn_area != transfer.from_area)
    {
        return 0;
    }
    if ((g_story_flags & transfer.required_flags_set) != transfer.required_flags_set)
    {
        return 0;
    }
    if ((g_story_flags & transfer.required_flags_clear) != 0)
    {
        return 0;
    }
    return scene_hit_ready(transfer.hit_kind,
        g_inn_world_x, g_inn_world_y,
        transfer.trigger_x, transfer.trigger_y,
        transfer.hit_arg0, transfer.hit_arg1);
}

int first_ready_scene_scan_idx(int scan_kind)
{
    int i;

    if (scan_kind == PAL_READY_SCAN_TRANSFER)
    {
        for (i = 0; i < PAL_SCENE_TRANSFER_COUNT; i++)
        {
            if (scene_transfer_ready(g_pal_scene_transfers[i]))
            {
                return i;
            }
        }
        return -1;
    }

    for (i = 0; i < PAL_SCENE_AUTO_TRIGGER_COUNT; i++)
    {
        if (scene_auto_trigger_ready(g_pal_scene_auto_triggers[i]))
        {
            return i;
        }
    }
    return -1;
}

int current_scene_transfer_idx()
{
    return first_ready_scene_scan_idx(PAL_READY_SCAN_TRANSFER);
}

void apply_scene_transfer(int transfer_idx)
{
    int actor_dir;
    char line[64];

    actor_dir = g_pal_scene_transfers[transfer_idx].actor_dir;
    if (actor_dir == PAL_TRANSFER_KEEP_DIR)
    {
        actor_dir = g_inn_actor_dir;
    }
    sprintf(line, "scene-transfer idx=%d from=%d to=%d", transfer_idx,
        g_pal_scene_transfers[transfer_idx].from_area,
        g_pal_scene_transfers[transfer_idx].to_area);
    log_line(line);
    if (g_pal_scene_transfers[transfer_idx].target_mode == PAL_TRANSFER_TARGET_WORLD)
    {
        pal_change_scene_world(g_pal_scene_transfers[transfer_idx].to_area,
            g_pal_scene_transfers[transfer_idx].target_world_x,
            g_pal_scene_transfers[transfer_idx].target_world_y,
            actor_dir);
        return;
    }
    pal_change_scene_anchor(g_pal_scene_transfers[transfer_idx].to_area, actor_dir);
}

int scene_auto_trigger_ready(struct PalSceneAutoTrigger LAVAX_INREF trigger)
{
    if (g_inn_area != trigger.area)
    {
        return 0;
    }
    if ((g_story_flags & trigger.required_flags_set) != trigger.required_flags_set)
    {
        return 0;
    }
    if ((g_story_flags & trigger.required_flags_clear) != 0)
    {
        return 0;
    }
    return scene_hit_ready(trigger.hit_kind,
        g_inn_world_x, g_inn_world_y,
        trigger.trigger_x, trigger.trigger_y,
        trigger.hit_arg0, trigger.hit_arg1);
}

int current_scene_auto_trigger_idx()
{
    return first_ready_scene_scan_idx(PAL_READY_SCAN_AUTO);
}

void apply_scene_auto_trigger(int trigger_idx)
{
    if (g_pal_scene_auto_triggers[trigger_idx].action == PAL_AUTO_ACTION_START_NEXT_STORY)
    {
        start_next_inn_story();
    }
}

/* 判断苗人首领是否已经切进客房一。 */
int inn_object_in_storage_room(int object_id)
{
    return object_id == INN_OBJECT_LEADER &&
        INN_OBJ(object_id).target_x == INN_GUEST_ROOM_LEFT_LEADER_WORLD_X &&
        INN_OBJ(object_id).target_y == INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
}

/* 标记苗人随从是否已经进到客房二，避免在大厅里反复重生再走一遍。 */
int inn_object_in_aunt_room(int object_id)
{
    if (object_id == INN_OBJECT_LACKEY)
    {
        return INN_OBJ(object_id).target_x == INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X &&
            INN_OBJ(object_id).target_y == INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        return INN_OBJ(object_id).target_x == INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X &&
            INN_OBJ(object_id).target_y == INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
    }
    return 0;
}

/* 判断李大娘是否已经切进厨房。 */
int inn_object_in_kitchen(int object_id)
{
    return object_id == INN_OBJECT_AUNT &&
        INN_OBJ(object_id).target_x == INN_KITCHEN_AUNT_WORLD_X &&
        INN_OBJ(object_id).target_y == INN_KITCHEN_AUNT_WORLD_Y;
}

/* 处于室内子场景的 NPC 不应继续画在大厅里。 */
int inn_object_in_indoor_scene(int object_id)
{
    return inn_object_in_storage_room(object_id) ||
        inn_object_in_aunt_room(object_id) ||
        inn_object_in_kitchen(object_id);
}

/* 返回客房二里距离主角最近的那个随从，用于提示框与同屏单点交互。 */
int nearest_aunt_room_talk_object()
{
    int lackey_dist;
    int food_dist;

    lackey_dist = 0x7fffffff;
    food_dist = 0x7fffffff;
    if (inn_object_visible(INN_OBJECT_LACKEY) && inn_object_in_aunt_room(INN_OBJECT_LACKEY))
    {
        lackey_dist = abs(g_inn_world_x - INN_OBJ(INN_OBJECT_LACKEY).x) +
            abs(g_inn_world_y - INN_OBJ(INN_OBJECT_LACKEY).y) * 2;
    }
    if (inn_object_visible(INN_OBJECT_FOOD_LACKEY) && inn_object_in_aunt_room(INN_OBJECT_FOOD_LACKEY))
    {
        food_dist = abs(g_inn_world_x - INN_OBJ(INN_OBJECT_FOOD_LACKEY).x) +
            abs(g_inn_world_y - INN_OBJ(INN_OBJECT_FOOD_LACKEY).y) * 2;
    }
    if (lackey_dist == 0x7fffffff && food_dist == 0x7fffffff)
    {
        return -1;
    }
    if (lackey_dist <= food_dist)
    {
        return INN_OBJECT_LACKEY;
    }
    return INN_OBJECT_FOOD_LACKEY;
}

/* 只有靠近对应随从时，才允许触发那个人的一句对白。 */
int aunt_room_talk_object()
{
    int near_lackey;
    int near_food;

    near_lackey = inn_object_visible(INN_OBJECT_LACKEY) &&
        inn_object_in_aunt_room(INN_OBJECT_LACKEY) &&
        inn_near_pos(g_inn_world_x, g_inn_world_y,
            INN_OBJ(INN_OBJECT_LACKEY).x, INN_OBJ(INN_OBJECT_LACKEY).y,
            INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
    near_food = inn_object_visible(INN_OBJECT_FOOD_LACKEY) &&
        inn_object_in_aunt_room(INN_OBJECT_FOOD_LACKEY) &&
        inn_near_pos(g_inn_world_x, g_inn_world_y,
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).x, INN_OBJ(INN_OBJECT_FOOD_LACKEY).y,
            INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);

    if (!near_lackey && !near_food)
    {
        return -1;
    }
    if (near_lackey && !near_food)
    {
        return INN_OBJECT_LACKEY;
    }
    if (near_food && !near_lackey)
    {
        return INN_OBJECT_FOOD_LACKEY;
    }
    return nearest_aunt_room_talk_object();
}

/* 获取指定 NPC 的基础世界坐标 X */
int inn_object_base_x(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        if (inn_object_in_kitchen(object_id) && !story_flag(STORY_FLAG_SERVE_DONE))
        {
            return INN_KITCHEN_AUNT_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1264;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_AUNT_WAIT_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            return INN_KITCHEN_DOOR_WORLD_X;
        }
        return INN_AUNT_WORLD_X;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        if (inn_object_in_storage_room(object_id) &&
            (!story_flag(STORY_FLAG_TASK_DONE) || (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))))
        {
            return INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1216;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_LEFT_DOOR_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))
        {
            return INN_GUEST_ROOM_LEFT_DOOR_WORLD_X;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
        }
        return INN_LEADER_WORLD_X;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        if (inn_object_in_aunt_room(object_id) && !story_flag(STORY_FLAG_SHRIMP_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1184;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
        }
        return INN_LACKEY_WORLD_X;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        if (inn_object_in_aunt_room(object_id) && !story_flag(STORY_FLAG_SHRIMP_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1152;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
        }
        return INN_FOOD_LACKEY_WORLD_X;
    }
    return INN_DRUNK_WORLD_X;
}

/* 获取指定 NPC 的基础世界坐标 Y */
int inn_object_base_y(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        if (inn_object_in_kitchen(object_id) && !story_flag(STORY_FLAG_SERVE_DONE))
        {
            return INN_KITCHEN_AUNT_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1352;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_AUNT_WAIT_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            return INN_KITCHEN_DOOR_WORLD_Y;
        }
        return INN_AUNT_WORLD_Y;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        if (inn_object_in_storage_room(object_id) &&
            (!story_flag(STORY_FLAG_TASK_DONE) || (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))))
        {
            return INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1344;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))
        {
            return INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
        }
        return INN_LEADER_WORLD_Y;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        if (inn_object_in_aunt_room(object_id) && !story_flag(STORY_FLAG_SHRIMP_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1312;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
        }
        return INN_LACKEY_WORLD_Y;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        if (inn_object_in_aunt_room(object_id) && !story_flag(STORY_FLAG_SHRIMP_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
        }
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1344;
        }
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y;
        }
        if (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
        {
            return INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
        }
        return INN_FOOD_LACKEY_WORLD_Y;
    }
    return INN_DRUNK_WORLD_Y;
}

/* 获取指定 NPC 巡逻范围最小 Y 值 */
int inn_object_patrol_min(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        return 104;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        return 115;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        return 129;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        return 141;
    }
    return 132;
}

/* 获取指定 NPC 巡逻范围最大 Y 值 */
int inn_object_patrol_max(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        return 112;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        return 121;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        return 135;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        return 145;
    }
    return 141;
}

/* 获取指定 NPC 每次巡逻移动的步长 */
int inn_object_patrol_step(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        return 1;
    }
    if (object_id == INN_OBJECT_DRUNK)
    {
        return 2;
    }
    return 1;
}

/* 同步指定 NPC 的位置和运动方向（根据可见性重置或还原） */
void sync_inn_object_state(int object_id)
{
    int spawn_x;
    int spawn_y;
    int spawned_from_entry;

    if (object_id < 0 || object_id >= INN_OBJECT_COUNT)
    {
        return;
    }
    INN_OBJ(object_id).trigger_pc = 0;
    INN_OBJ(object_id).auto_pc = 0;
    INN_OBJ(object_id).idle_trigger = 0;
    INN_OBJ(object_id).idle_auto = 0;
    INN_OBJ(object_id).path_len = 0;
    spawned_from_entry = 0;
    if (!inn_object_visible(object_id))
    {
        INN_OBJ(object_id).x = 0;
        INN_OBJ(object_id).y = 0;
        INN_OBJ(object_id).target_x = 0;
        INN_OBJ(object_id).target_y = 0;
        INN_OBJ(object_id).motion_dir = 0;
        return;
    }

    INN_OBJ(object_id).target_x = inn_object_base_x(object_id);
    INN_OBJ(object_id).target_y = inn_object_base_y(object_id);
    if (INN_OBJ(object_id).x == 0 && INN_OBJ(object_id).y == 0)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            INN_OBJ(object_id).x = INN_OBJ(object_id).target_x;
            INN_OBJ(object_id).y = INN_OBJ(object_id).target_y;
        }
        else
        {
            inn_object_entry_target(object_id, &spawn_x, &spawn_y);
            INN_OBJ(object_id).x = spawn_x;
            INN_OBJ(object_id).y = spawn_y;
            spawned_from_entry = 1;
        }
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        INN_OBJ(object_id).motion_dir = 0;
    }
    else if (inn_object_uses_stairs_route(object_id))
    {
        if (spawned_from_entry || INN_OBJ(object_id).motion_dir == 1)
        {
            INN_OBJ(object_id).motion_dir = 1;
        }
        else
        {
            INN_OBJ(object_id).motion_dir = 0;
        }
    }
    else
    {
        INN_OBJ(object_id).motion_dir = 0;
    }
}

/* 同步所有 NPC 的位置和运动方向 */
void sync_all_inn_objects()
{
    int i;

    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        sync_inn_object_state(i);
    }
}

void pal_autoscript_reset()
{
    int i;
    for (i = 0; i < PAL_AUTOSCRIPT_OBJECT_COUNT; i++)
    {
        g_pal_autoscript_pcs[i] = 0;
        g_pal_autoscript_idles[i] = 0;
    }
}

void pal_autoscript_dispatch()
{
    int i;
    int obj_id;
    int asset_id;
    int *ops;
    int count;
    int pc;
    int result;
    int next_pc;
    int next_op;
    int op;
    int a;
    int b;
    int c;

    for (i = 0; i < PAL_AUTOSCRIPT_OBJECT_COUNT; i++)
    {
        obj_id = g_pal_autoscript_object_ids[i];
        if (obj_id < 1 || obj_id > STORY_SCENE1_EVENT_COUNT)
        {
            continue;
        }
        if (g_original_scene1_event_state[obj_id - 1] <= 0)
        {
            continue;
        }
        asset_id = 0;
        if (i == 0) { ops = g_pal_autoscript_obj0; count = PAL_AUTOSCRIPT_OBJ0_COUNT; }
        else if (i == 1) { ops = g_pal_autoscript_obj1; count = PAL_AUTOSCRIPT_OBJ1_COUNT; }
        else if (i == 2) { ops = g_pal_autoscript_obj2; count = PAL_AUTOSCRIPT_OBJ2_COUNT; }
        else { continue; }

        if (obj_id == 11) asset_id = PAL_ASSET_SCR_AUTO_OBJ11;
        else if (obj_id == 20) asset_id = PAL_ASSET_SCR_AUTO_OBJ20;
        else if (obj_id == 26) asset_id = PAL_ASSET_SCR_AUTO_OBJ26;

        pc = g_pal_autoscript_pcs[i];
        next_pc = pc;
        if (asset_id != 0 && read_palscr_instruction_asset(asset_id, pc, &op, &a, &b, &c) == 0)
        {
            result = pal_run_autoscript_instruction(obj_id, op, a, b, c);
        }
        else
        {
            result = pal_run_autoscript_step(obj_id, ops, count, pc);
        }

        if (result == PAL_SCRIPT_DONE)
        {
            g_pal_autoscript_pcs[i] = 0;
        }
        else if (result == PAL_SCRIPT_CONTINUE)
        {
            next_pc = pc + 1;
            if (next_pc >= count)
            {
                g_pal_autoscript_pcs[i] = 0;
            }
            else
            {
                if (asset_id != 0 && read_palscr_instruction_asset(asset_id, next_pc, &next_op, &a, &b, &c) == 0)
                {
                    next_op = LAVAX_U16(next_op);
                }
                else
                {
                    next_op = ops[next_pc * 4 + 0];
                    next_op = LAVAX_U16(next_op);
                    a = ops[next_pc * 4 + 1];
                    b = ops[next_pc * 4 + 2];
                    c = ops[next_pc * 4 + 3];
                }
                if (next_op == 0x0002)
                {
                    g_pal_autoscript_idles[i] = g_pal_autoscript_idles[i] + 1;
                    if (b != 0 && g_pal_autoscript_idles[i] >= b)
                    {
                        g_pal_autoscript_idles[i] = 0;
                        g_pal_autoscript_pcs[i] = next_pc + 1;
                    }
                    else
                    {
                        g_pal_autoscript_pcs[i] = a;
                    }
                }
                else
                {
                    g_pal_autoscript_pcs[i] = next_pc;
                }
            }
        }
        else if (result == PAL_SCRIPT_WAIT_FRAME)
        {
            g_pal_autoscript_pcs[i] = pc;
        }
        else
        {
            g_pal_autoscript_pcs[i] = 0;
        }
    }
}

/* 更新所有 NPC 的运动状态：可见 NPC 会从出场点缓慢走到自己的站位。 */
void update_inn_objects()
{
    int desired_visible;
    int i;
    int move_x;
    int move_y;
    int next_x;
    int next_y;
    int exit_x;
    int exit_y;

    if (indoor_room_mode())
    {
        return;
    }

    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        desired_visible = inn_object_should_be_visible(i);
        if (desired_visible)
        {
            if (!inn_object_visible(i))
            {
                set_inn_object_visible(i, 1);
                set_inn_object_dir(i, inn_object_idle_dir(i));
            }
            if (inn_object_uses_stairs_route(i) && INN_OBJ(i).motion_dir == 1)
            {
                INN_OBJ(i).target_x = INN_STAIRS_WORLD_X;
                INN_OBJ(i).target_y = INN_STAIRS_WORLD_Y;
            }
            else
            {
                int new_tx;
                int new_ty;
                new_tx = inn_object_base_x(i);
                new_ty = inn_object_base_y(i);
                if (new_tx != INN_OBJ(i).target_x || new_ty != INN_OBJ(i).target_y)
                {
                    INN_OBJ(i).target_x = new_tx;
                    INN_OBJ(i).target_y = new_ty;
                    INN_OBJ(i).path_len = 0;
                }
            }
        }
        else if (inn_object_visible(i))
        {
            inn_object_exit_target(i, &new_tx, &new_ty);
            if (new_tx != INN_OBJ(i).target_x || new_ty != INN_OBJ(i).target_y)
            {
                INN_OBJ(i).target_x = new_tx;
                INN_OBJ(i).target_y = new_ty;
                INN_OBJ(i).path_len = 0;
            }
        }
        else
        {
            continue;
        }

        if (INN_OBJ(i).x == INN_OBJ(i).target_x && INN_OBJ(i).y == INN_OBJ(i).target_y)
        {
            if (desired_visible && inn_object_uses_stairs_route(i) && INN_OBJ(i).motion_dir == 1)
            {
                INN_OBJ(i).motion_dir = 0;
                continue;
            }
            if (desired_visible &&
                i == INN_OBJECT_LEADER &&
                ((!story_flag(STORY_FLAG_TASK_DONE)) ||
                 (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))) &&
                scene_transfer_trigger_hit(INN_OBJ(i).x, INN_OBJ(i).y,
                    INN_GUEST_ROOM_LEFT_DOOR_WORLD_X, INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y))
            {
                INN_OBJ(i).x = INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
                INN_OBJ(i).y = INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
                INN_OBJ(i).target_x = INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
                INN_OBJ(i).target_y = INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
                INN_OBJ(i).direction = 2;
                continue;
            }
            if (desired_visible &&
                (i == INN_OBJECT_LACKEY || i == INN_OBJECT_FOOD_LACKEY) &&
                (!story_flag(STORY_FLAG_TASK_DONE) ||
                 (story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))) &&
                scene_transfer_trigger_hit(INN_OBJ(i).x, INN_OBJ(i).y,
                    INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X, INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y))
            {
                if (i == INN_OBJECT_LACKEY)
                {
                    INN_OBJ(i).x = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
                    INN_OBJ(i).y = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
                    INN_OBJ(i).target_x = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
                    INN_OBJ(i).target_y = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
                    INN_OBJ(i).direction = 2;
                }
                else
                {
                    INN_OBJ(i).x = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
                    INN_OBJ(i).y = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
                    INN_OBJ(i).target_x = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
                    INN_OBJ(i).target_y = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
                    INN_OBJ(i).direction = 0;
                }
                continue;
            }
            if (desired_visible && !story_flag(STORY_FLAG_SERVE_DONE) &&
                i == INN_OBJECT_AUNT &&
                scene_transfer_trigger_hit(INN_OBJ(i).x, INN_OBJ(i).y,
                    INN_KITCHEN_DOOR_WORLD_X, INN_KITCHEN_DOOR_WORLD_Y))
            {
                INN_OBJ(i).x = INN_KITCHEN_AUNT_WORLD_X;
                INN_OBJ(i).y = INN_KITCHEN_AUNT_WORLD_Y;
                INN_OBJ(i).target_x = INN_KITCHEN_AUNT_WORLD_X;
                INN_OBJ(i).target_y = INN_KITCHEN_AUNT_WORLD_Y;
                INN_OBJ(i).direction = 2;
                continue;
            }
            if (!desired_visible)
            {
                set_inn_object_visible(i, 0);
                continue;
            }
            INN_OBJ(i).direction = inn_object_idle_dir(i);
            continue;
        }

        move_x = 0;
        move_y = 0;

        if (INN_OBJ(i).path_len == 0)
        {
            npc_compute_waypoint(i);
        }

        if (INN_OBJ(i).path_len > 0 && INN_OBJ(i).path_idx < INN_OBJ(i).path_len)
        {
            int wpx;
            int wpy;
            wpx = INN_OBJ(i).path_wx[INN_OBJ(i).path_idx];
            wpy = INN_OBJ(i).path_wy[INN_OBJ(i).path_idx];

            if (abs(INN_OBJ(i).x - wpx) < INN_WALK_SPEED &&
                abs(INN_OBJ(i).y - wpy) < INN_WALK_RISE)
            {
                INN_OBJ(i).path_idx = INN_OBJ(i).path_idx + 1;
                if (INN_OBJ(i).path_idx < INN_OBJ(i).path_len)
                {
                    wpx = INN_OBJ(i).path_wx[INN_OBJ(i).path_idx];
                    wpy = INN_OBJ(i).path_wy[INN_OBJ(i).path_idx];
                }
            }

            if (INN_OBJ(i).path_idx < INN_OBJ(i).path_len)
            {
                if (wpx > INN_OBJ(i).x)
                {
                    move_x = INN_WALK_SPEED;
                }
                else if (wpx < INN_OBJ(i).x)
                {
                    move_x = -INN_WALK_SPEED;
                }
                if (wpy > INN_OBJ(i).y)
                {
                    move_y = INN_WALK_RISE;
                }
                else if (wpy < INN_OBJ(i).y)
                {
                    move_y = -INN_WALK_RISE;
                }
                if (abs(wpx - INN_OBJ(i).x) < INN_WALK_SPEED)
                {
                    move_x = wpx - INN_OBJ(i).x;
                }
                if (abs(wpy - INN_OBJ(i).y) < INN_WALK_RISE)
                {
                    move_y = wpy - INN_OBJ(i).y;
                }
            }
        }

        if (move_x == 0 && move_y == 0)
        {
            if (INN_OBJ(i).target_x > INN_OBJ(i).x)
            {
                move_x = INN_WALK_SPEED;
            }
            else if (INN_OBJ(i).target_x < INN_OBJ(i).x)
            {
                move_x = -INN_WALK_SPEED;
            }
            if (INN_OBJ(i).target_y > INN_OBJ(i).y)
            {
                move_y = INN_WALK_RISE;
            }
            else if (INN_OBJ(i).target_y < INN_OBJ(i).y)
            {
                move_y = -INN_WALK_RISE;
            }
            if (abs(INN_OBJ(i).target_x - INN_OBJ(i).x) < INN_WALK_SPEED)
            {
                move_x = INN_OBJ(i).target_x - INN_OBJ(i).x;
            }
            if (abs(INN_OBJ(i).target_y - INN_OBJ(i).y) < INN_WALK_RISE)
            {
                move_y = INN_OBJ(i).target_y - INN_OBJ(i).y;
            }
        }

        next_x = INN_OBJ(i).x + move_x;
        next_y = INN_OBJ(i).y + move_y;
        if (INN_OBJ(i).path_len > 0 && INN_OBJ(i).path_idx < INN_OBJ(i).path_len)
        {
            INN_OBJ(i).x = next_x;
            INN_OBJ(i).y = next_y;
        }
        else if (hall_walkable_world(next_x, next_y))
        {
            INN_OBJ(i).x = next_x;
            INN_OBJ(i).y = next_y;
        }

        if (move_x < 0 && move_y < 0)
        {
            INN_OBJ(i).direction = 1;
        }
        else if (move_x > 0 && move_y < 0)
        {
            INN_OBJ(i).direction = 2;
        }
        else if (move_x < 0 && move_y > 0)
        {
            INN_OBJ(i).direction = 0;
        }
        else if (move_x > 0 && move_y > 0)
        {
            INN_OBJ(i).direction = 3;
        }

        if (INN_OBJ(i).x == INN_OBJ(i).target_x && INN_OBJ(i).y == INN_OBJ(i).target_y)
        {
            if (!desired_visible)
            {
                set_inn_object_visible(i, 0);
            }
            else
            {
                INN_OBJ(i).direction = inn_object_idle_dir(i);
            }
        }
    }
}
/* 检测主角是否被某个可见 NPC 阻挡（大厅模式下生效） */
int inn_actor_blocked_by_object(int x, int y)
{
    int i;

    if (indoor_room_mode())
    {
        return 0;
    }

    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        if (!inn_object_visible(i))
        {
            continue;
        }
        if (abs(INN_OBJ(i).x - x) + abs(INN_OBJ(i).y - y) * 2 < 16)
        {
            return 1;
        }
    }
    return 0;
}

/* 获取当前事件触发点的屏幕 X 坐标（根据剧情进度确定目标） */
int current_inn_trigger_x()
{
    int world_x;
    int world_y;
    int space_kind;

    if (!current_trigger_target_world(&world_x, &world_y, &space_kind))
    {
        return 0;
    }
    if (space_kind == PAL_TRIGGER_SPACE_ROOM)
    {
        return room_world_to_screen_x(world_x);
    }
    return hall_world_to_screen_x(world_x);
}

/* 获取当前事件触发点的屏幕 Y 坐标 */
int current_inn_trigger_y()
{
    int world_x;
    int world_y;
    int space_kind;

    if (!current_trigger_target_world(&world_x, &world_y, &space_kind))
    {
        return 0;
    }
    if (space_kind == PAL_TRIGGER_SPACE_ROOM)
    {
        return room_world_to_screen_y(world_y);
    }
    return hall_world_to_screen_y(world_y);
}

/* 获取当前事件触发点的中文名称（床边/房门/大厅/婶婶/楼梯口/道士/苗人） */
char *current_inn_trigger_name()
{
    return current_trigger_target_name();
}

/* 判断主角是否足够接近当前剧情触发点（世界坐标距离判定） */
int player_can_trigger_story()
{
    if (storage_room_mode() || aunt_room_mode() || player_room_mode() || kitchen_room_mode())
    {
        if (storage_room_mode())
        {
            if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
            {
                return inn_near_pos(g_inn_world_x, g_inn_world_y,
                    INN_GUEST_ROOM_LEFT_LEADER_WORLD_X, INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y,
                    INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
            }
            return 1;
        }
        if (aunt_room_mode())
        {
            if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
            {
                return current_scene_auto_trigger_idx() >= 0;
            }
            return aunt_room_talk_object() >= 0;
        }
        if (kitchen_room_mode())
        {
            return player_can_trigger_kitchen_aunt();
        }
        return 0;
    }
    if (room_hub_mode())
    {
        if (!story_flag(STORY_FLAG_NUDGE_DONE))
        {
            return abs(g_inn_world_x - INN_ROOM_WORLD_X) + abs(g_inn_world_y - INN_ROOM_WORLD_Y) * 2 <= 34;
        }
        if (room_door_trigger_hit())
        {
            return 1;
        }
        return abs(g_inn_world_x - INN_ROOM_DOOR_WORLD_X) + abs(g_inn_world_y - INN_ROOM_DOOR_WORLD_Y) * 2 <= 34;
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        return abs(g_inn_world_x - INN_CORRIDOR_HALL_WORLD_X) + abs(g_inn_world_y - INN_CORRIDOR_HALL_WORLD_Y) * 2 <= 42;
    }

    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return abs(g_inn_world_x - INN_OBJ(INN_OBJECT_AUNT).x) + abs(g_inn_world_y - INN_OBJ(INN_OBJECT_AUNT).y) * 2 <= 42;
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            return 0;
        }
        return abs(g_inn_world_x - INN_DRUNK_TALK_WORLD_X) + abs(g_inn_world_y - INN_DRUNK_TALK_WORLD_Y) * 2 <= 30;
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return abs(g_inn_world_x - INN_OBJ(INN_OBJECT_DRUNK).x) + abs(g_inn_world_y - INN_OBJ(INN_OBJECT_DRUNK).y) * 2 <= 42;
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return abs(g_inn_world_x - INN_OBJ(INN_OBJECT_AUNT).x) + abs(g_inn_world_y - INN_OBJ(INN_OBJECT_AUNT).y) * 2 <= 42;
    }
    if (!story_flag(STORY_FLAG_LINGER_DONE))
    {
        return 0;
    }

    return abs(g_inn_world_x - INN_OBJ(INN_OBJECT_LEADER).x) + abs(g_inn_world_y - INN_OBJ(INN_OBJECT_LEADER).y) * 2 <= 42;

    return 0;
}

/*
 * 厨房阶段有两个手动触发点：
 * 1. 李大娘：确认乞丐是否处理完，并交代去端菜；
 * 2. 桌子：真正端起酒菜，之后任务改成送去二楼。
 */
int player_can_trigger_kitchen_aunt()
{
    if (!kitchen_room_mode())
    {
        return 0;
    }
    if (!story_flag(STORY_FLAG_TASK_DONE) || story_flag(STORY_FLAG_SERVE_DONE) || story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
    {
        return 0;
    }
    if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && story_flag(STORY_FLAG_SERVE_TABLE_READY))
    {
        return inn_near_pos(g_inn_world_x, g_inn_world_y,
            INN_KITCHEN_TABLE_WORLD_X, INN_KITCHEN_TABLE_WORLD_Y,
            INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
    }
    return inn_near_pos(g_inn_world_x, g_inn_world_y,
        INN_KITCHEN_AUNT_WORLD_X, INN_KITCHEN_AUNT_WORLD_Y,
        INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
}

/* 李大娘去厨房时应从当前大厅站位直接走，不应先瞬移到别处。 */
void begin_aunt_descend_to_kitchen()
{
    set_inn_object_visible(INN_OBJECT_AUNT, 1);
    if (INN_OBJ(INN_OBJECT_AUNT).x == 0 && INN_OBJ(INN_OBJECT_AUNT).y == 0)
    {
        INN_OBJ(INN_OBJECT_AUNT).x = INN_AUNT_WAIT_WORLD_X;
        INN_OBJ(INN_OBJECT_AUNT).y = INN_AUNT_WAIT_WORLD_Y;
    }
    INN_OBJ(INN_OBJECT_AUNT).target_x = INN_OBJ(INN_OBJECT_AUNT).x;
    INN_OBJ(INN_OBJECT_AUNT).target_y = INN_OBJ(INN_OBJECT_AUNT).y;
    INN_OBJ(INN_OBJECT_AUNT).direction = 1;
    INN_OBJ(INN_OBJECT_AUNT).motion_dir = 0;
    g_loaded_hall_pan_key = -1;
}

/* 读取指定剧情标志位是否已设置 */
int story_flag(int flag)
{
    return (g_story_flags & flag) != 0;
}

/* 设置或清除指定剧情标志位 */
void set_story_flag(int flag, int value)
{
    if (value)
    {
        g_story_flags = g_story_flags | flag;
    }
    else
    {
        g_story_flags = g_story_flags & (~flag);
    }
}

/* 判断是否拥有指定任务物品（酒/虾） */
int has_task_item(int item)
{
    return (g_task_items & item) != 0;
}

/* 设置或清除指定任务物品的拥有状态 */
void set_task_item(int item, int value)
{
    if (value)
    {
        g_task_items = g_task_items | item;
    }
    else
    {
        g_task_items = g_task_items & (~item);
    }
}

/* 设置当前金钱数量 */
void set_task_cash(int value)
{
    g_task_cash = value;
}

/* 设置 NPC 可见性并同步其位置状态 */
void set_inn_object_visible(int object_id, int visible)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        INN_OBJ(object_id).visible = visible;
        sync_inn_object_state(object_id);
    }
}

/* 设置 NPC 朝向（0=下 1=左 2=上 3=右） */
void set_inn_object_dir(int object_id, int direction)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        INN_OBJ(object_id).direction = direction;
    }
}

/* 获取 NPC 是否可见 */
int inn_object_visible(int object_id)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        return INN_OBJ(object_id).visible;
    }
    return 0;
}

/* 获取 NPC 当前朝向 */
int inn_object_dir(int object_id)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        return INN_OBJ(object_id).direction;
    }
    return 0;
}

/* 获取大厅 NPC 当前应使用的预烘焙帧索引；目前大厅自由移动只用站立帧。 */
int inn_object_frame_idx(int object_id)
{
    int base;

    if (object_id == INN_OBJECT_AUNT)
    {
        base = INN_NPC_AUNT_OFFSET;
    }
    else if (object_id == INN_OBJECT_LEADER)
    {
        base = INN_NPC_LEADER_OFFSET;
    }
    else if (object_id == INN_OBJECT_LACKEY)
    {
        base = INN_NPC_LACKEY_OFFSET;
    }
    else if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        base = INN_NPC_FOOD_LACKEY_OFFSET;
    }
    else
    {
        return INN_NPC_DRUNK_OFFSET;
    }

    if (INN_OBJ(object_id).x != INN_OBJ(object_id).target_x ||
        INN_OBJ(object_id).y != INN_OBJ(object_id).target_y)
    {
        return base + inn_object_dir(object_id) * 3 + 1 + ((g_app.frame >> 1) & 1);
    }
    return base + inn_object_dir(object_id) * 3;
}

/* 根据当前剧情阶段判断 NPC 是否应出现在自由移动场景里。 */
int inn_object_should_be_visible(int object_id)
{
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        return object_id == INN_OBJECT_AUNT || object_id == INN_OBJECT_LEADER || object_id == INN_OBJECT_LACKEY || object_id == INN_OBJECT_FOOD_LACKEY;
    }
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return 1;
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        return 1;
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return object_id == INN_OBJECT_DRUNK;
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return object_id == INN_OBJECT_AUNT;
    }
    if (!story_flag(STORY_FLAG_LINGER_DONE))
    {
        return object_id == INN_OBJECT_LEADER || object_id == INN_OBJECT_LACKEY || object_id == INN_OBJECT_FOOD_LACKEY;
    }
    return object_id == INN_OBJECT_LEADER || object_id == INN_OBJECT_LACKEY || object_id == INN_OBJECT_FOOD_LACKEY;
}

/* NPC 静止时恢复到当前阶段希望的朝向。 */
int inn_object_idle_dir(int object_id)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 1;
        }
        if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            return 2;
        }
        return 1;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 3;
        }
        return 2;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 0;
        }
        return 3;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            return 2;
        }
        if (story_flag(STORY_FLAG_LINGER_DONE))
        {
            return 0;
        }
        return 2;
    }
    return 0;
}

/* 只有李大娘需要走“楼上梯口 -> 自动下楼 -> 大厅梯口”这条路线。 */
int inn_object_uses_stairs_route(int object_id)
{
    return object_id == INN_OBJECT_AUNT;
}

/* NPC 进场时从各自入口切入：婶婶从楼上梯口、苗人同层进场、道士从门口。 */
void inn_object_entry_target(int object_id, int *x, int *y)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        *x = INN_UPSTAIRS_STAIR_WORLD_X;
        *y = INN_UPSTAIRS_STAIR_WORLD_Y;
        return;
    }
    if (object_id == INN_OBJECT_DRUNK)
    {
        *x = INN_DRUNK_DOOR_WORLD_X;
        *y = INN_DRUNK_DOOR_WORLD_Y;
        return;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        *x = 1232;
        *y = 1360;
        return;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        *x = 1216;
        *y = 1352;
        return;
    }

    *x = 1248;
    *y = 1352;
}

/* NPC 退场时走向的出口：苗人同层退场，婶婶回后堂，道士回门口。 */
void inn_object_exit_target(int object_id, int *x, int *y)
{
    if (object_id == INN_OBJECT_AUNT)
    {
        *x = INN_AUNT_DOOR_WORLD_X;
        *y = INN_AUNT_DOOR_WORLD_Y;
        return;
    }
    if (object_id == INN_OBJECT_DRUNK)
    {
        *x = INN_DRUNK_DOOR_WORLD_X;
        *y = INN_DRUNK_DOOR_WORLD_Y;
        return;
    }
    if (object_id == INN_OBJECT_LEADER)
    {
        *x = 1232;
        *y = 1360;
        return;
    }
    if (object_id == INN_OBJECT_LACKEY)
    {
        *x = 1216;
        *y = 1352;
        return;
    }

    *x = 1248;
    *y = 1352;
}

/* 获取大厅 NPC 预烘焙精灵数据指针 */
char *inn_object_sprite_ptr(int object_id)
{
    int frame_idx;

    if (object_id < 0 || object_id >= INN_OBJECT_COUNT)
    {
        return 0;
    }
    frame_idx = inn_object_frame_idx(object_id);
    if (frame_idx < 0 || frame_idx >= INN_NPC_FRAME_COUNT)
    {
        return 0;
    }
    if (g_inn_npc_cache_frame_idx[object_id] != frame_idx)
    {
        if (load_resource_unit_index(PAL_RES_INN_NPC, frame_idx,
                g_inn_npc_buf + object_id * INN_NPC_BYTES) != 0)
        {
            return 0;
        }
        if (load_resource_unit_index(PAL_RES_INN_NPC_MASK, frame_idx,
                g_inn_npc_mask_buf + object_id * INN_NPC_BYTES) != 0)
        {
            return 0;
        }
        g_inn_npc_cache_frame_idx[object_id] = frame_idx;
    }
    return g_inn_npc_buf + object_id * INN_NPC_BYTES;
}

/* 获取大厅 NPC 预烘焙遮罩数据指针 */
char *inn_object_mask_ptr(int object_id)
{
    int frame_idx;

    if (object_id < 0 || object_id >= INN_OBJECT_COUNT)
    {
        return 0;
    }
    frame_idx = inn_object_frame_idx(object_id);
    if (frame_idx < 0 || frame_idx >= INN_NPC_FRAME_COUNT)
    {
        return 0;
    }
    if (g_inn_npc_cache_frame_idx[object_id] != frame_idx)
    {
        if (load_resource_unit_index(PAL_RES_INN_NPC, frame_idx,
                g_inn_npc_buf + object_id * INN_NPC_BYTES) != 0)
        {
            return 0;
        }
        if (load_resource_unit_index(PAL_RES_INN_NPC_MASK, frame_idx,
                g_inn_npc_mask_buf + object_id * INN_NPC_BYTES) != 0)
        {
            return 0;
        }
        g_inn_npc_cache_frame_idx[object_id] = frame_idx;
    }
    return g_inn_npc_mask_buf + object_id * INN_NPC_BYTES;
}

/* 初始化当前旧档兼容已支持的 5 个最小场景条目。 */
void init_pal_scenes()
{
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].save_scene_num = 1;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].area = INN_AREA_ROOM;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].enter_script_kind = PAL_ENTER_SCRIPT_ORIGINAL;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].enter_script_id = STORY_SCENE1_ENTER_SCRIPT;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].trigger_script_id = INN_SCRIPT_ID_TRIGGER_ROOM;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].object_begin = 0;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].object_count = 5;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].anchor_world_x = INN_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].anchor_world_y = INN_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].view_min_x = ROOM_INTRO_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].view_max_x = ROOM_INTRO_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].view_min_y = ROOM_INTRO_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].view_max_y = ROOM_INTRO_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].fallback_world_x = INN_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].fallback_world_y = INN_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].room_asset_kind = PAL_ROOM_ASSET_INTRO;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].mask_min_x = ROOM_INTRO_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].mask_min_y = ROOM_INTRO_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].mask_w = ROOM_INTRO_MASK_W;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].mask_h = ROOM_INTRO_MASK_H;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].walk_mask_res_id = PAL_RES_ROOM_INTRO_WALK_MASK;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].pan_view_x = ROOM_INTRO_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].pan_view_y = ROOM_INTRO_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].pan_w = ROOM_INTRO_PAN_W;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].pan_h = ROOM_INTRO_PAN_H;
    g_pal_scenes[PAL_SCENE_ROOM_INTRO].pan_res_id = PAL_RES_ROOM_INTRO_PAN;

    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].save_scene_num = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].area = INN_AREA_ROOM;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].enter_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].trigger_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].object_begin = 0;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].object_count = 5;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].anchor_world_x = INN_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].anchor_world_y = INN_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].view_min_x = ROOM_NUDGE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].view_max_x = ROOM_NUDGE_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].view_min_y = ROOM_NUDGE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].view_max_y = ROOM_NUDGE_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].fallback_world_x = INN_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].fallback_world_y = INN_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].room_asset_kind = PAL_ROOM_ASSET_NUDGE;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].mask_min_x = ROOM_NUDGE_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].mask_min_y = ROOM_NUDGE_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].mask_w = ROOM_NUDGE_MASK_W;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].mask_h = ROOM_NUDGE_MASK_H;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].walk_mask_res_id = PAL_RES_ROOM_NUDGE_WALK_MASK;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].pan_view_x = ROOM_NUDGE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].pan_view_y = ROOM_NUDGE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].pan_w = ROOM_NUDGE_PAN_W;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].pan_h = ROOM_NUDGE_PAN_H;
    g_pal_scenes[PAL_SCENE_ROOM_NUDGE].pan_res_id = PAL_RES_ROOM_NUDGE_PAN;

    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].save_scene_num = 1;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].area = INN_AREA_STORAGE_ROOM;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].enter_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].trigger_script_id = INN_SCRIPT_ID_TRIGGER_STORAGE;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].object_begin = INN_OBJECT_LEADER;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].object_count = 1;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].anchor_world_x = INN_STORAGE_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].anchor_world_y = INN_STORAGE_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].view_min_x = STORAGE_ROOM_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].view_max_x = STORAGE_ROOM_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].view_min_y = STORAGE_ROOM_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].view_max_y = STORAGE_ROOM_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].fallback_world_x = INN_STORAGE_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].fallback_world_y = INN_STORAGE_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].room_asset_kind = PAL_ROOM_ASSET_STORAGE;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].mask_min_x = STORAGE_ROOM_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].mask_min_y = STORAGE_ROOM_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].mask_w = STORAGE_ROOM_MASK_W;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].mask_h = STORAGE_ROOM_MASK_H;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].walk_mask_res_id = PAL_RES_STORAGE_ROOM_WALK_MASK;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].pan_view_x = STORAGE_ROOM_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].pan_view_y = STORAGE_ROOM_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].pan_w = STORAGE_ROOM_PAN_W;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].pan_h = STORAGE_ROOM_PAN_H;
    g_pal_scenes[PAL_SCENE_STORAGE_ROOM].pan_res_id = PAL_RES_STORAGE_ROOM_PAN;

    g_pal_scenes[PAL_SCENE_AUNT_ROOM].save_scene_num = 2;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].area = INN_AREA_AUNT_ROOM;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].enter_script_id = STORY_SCENE2_ENTER_SCRIPT > 0 ? STORY_SCENE2_ENTER_SCRIPT : PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].trigger_script_id = INN_SCRIPT_ID_TRIGGER_AUNT;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].object_begin = INN_OBJECT_LACKEY;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].object_count = 2;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].anchor_world_x = INN_AUNT_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].anchor_world_y = INN_AUNT_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].view_min_x = AUNT_ROOM_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].view_max_x = AUNT_ROOM_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].view_min_y = AUNT_ROOM_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].view_max_y = AUNT_ROOM_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].fallback_world_x = INN_AUNT_ROOM_WORLD_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].fallback_world_y = INN_AUNT_ROOM_WORLD_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].room_asset_kind = PAL_ROOM_ASSET_AUNT;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].mask_min_x = AUNT_ROOM_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].mask_min_y = AUNT_ROOM_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].mask_w = AUNT_ROOM_MASK_W;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].mask_h = AUNT_ROOM_MASK_H;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].walk_mask_res_id = PAL_RES_AUNT_ROOM_WALK_MASK;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].pan_view_x = AUNT_ROOM_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].pan_view_y = AUNT_ROOM_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].pan_w = AUNT_ROOM_PAN_W;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].pan_h = AUNT_ROOM_PAN_H;
    g_pal_scenes[PAL_SCENE_AUNT_ROOM].pan_res_id = PAL_RES_AUNT_ROOM_PAN;

    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].save_scene_num = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].area = INN_AREA_CORRIDOR_ROOM_LEFT;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].enter_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].trigger_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].object_begin = 0;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].object_count = 0;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].anchor_world_x = INN_CORRIDOR_ROOM_LEFT_WORLD_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].anchor_world_y = INN_CORRIDOR_ROOM_LEFT_WORLD_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].view_min_x = ROOM_NUDGE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].view_max_x = ROOM_NUDGE_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].view_min_y = ROOM_NUDGE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].view_max_y = ROOM_NUDGE_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].fallback_world_x = INN_CORRIDOR_ROOM_LEFT_WORLD_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].fallback_world_y = INN_CORRIDOR_ROOM_LEFT_WORLD_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].room_asset_kind = PAL_ROOM_ASSET_NUDGE;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].mask_min_x = ROOM_NUDGE_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].mask_min_y = ROOM_NUDGE_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].mask_w = ROOM_NUDGE_MASK_W;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].mask_h = ROOM_NUDGE_MASK_H;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].walk_mask_res_id = PAL_RES_ROOM_NUDGE_WALK_MASK;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].pan_view_x = ROOM_NUDGE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].pan_view_y = ROOM_NUDGE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].pan_w = ROOM_NUDGE_PAN_W;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].pan_h = ROOM_NUDGE_PAN_H;
    g_pal_scenes[PAL_SCENE_PLAYER_ROOM].pan_res_id = PAL_RES_ROOM_NUDGE_PAN;

    g_pal_scenes[PAL_SCENE_KITCHEN].save_scene_num = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_KITCHEN].area = INN_AREA_KITCHEN;
    g_pal_scenes[PAL_SCENE_KITCHEN].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_KITCHEN].enter_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_KITCHEN].trigger_script_id = INN_SCRIPT_ID_TRIGGER_KITCHEN;
    g_pal_scenes[PAL_SCENE_KITCHEN].object_begin = INN_OBJECT_AUNT;
    g_pal_scenes[PAL_SCENE_KITCHEN].object_count = 1;
    g_pal_scenes[PAL_SCENE_KITCHEN].anchor_pos_x = INN_ROOM_POS_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].anchor_pos_y = INN_ROOM_POS_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].anchor_world_x = INN_KITCHEN_WORLD_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].anchor_world_y = INN_KITCHEN_WORLD_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].view_min_x = CORRIDOR_ROOM_LEFT_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].view_max_x = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].view_min_y = CORRIDOR_ROOM_LEFT_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].view_max_y = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].fallback_world_x = INN_KITCHEN_WORLD_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].fallback_world_y = INN_KITCHEN_WORLD_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].walk_domain = PAL_SCENE_WALK_ROOM;
    g_pal_scenes[PAL_SCENE_KITCHEN].room_asset_kind = PAL_ROOM_ASSET_KITCHEN;
    g_pal_scenes[PAL_SCENE_KITCHEN].mask_min_x = CORRIDOR_ROOM_LEFT_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].mask_min_y = CORRIDOR_ROOM_LEFT_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].mask_w = CORRIDOR_ROOM_LEFT_MASK_W;
    g_pal_scenes[PAL_SCENE_KITCHEN].mask_h = CORRIDOR_ROOM_LEFT_MASK_H;
    g_pal_scenes[PAL_SCENE_KITCHEN].walk_mask_res_id = PAL_RES_CORRIDOR_ROOM_LEFT_WALK_MASK;
    g_pal_scenes[PAL_SCENE_KITCHEN].pan_view_x = CORRIDOR_ROOM_LEFT_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_KITCHEN].pan_view_y = CORRIDOR_ROOM_LEFT_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_KITCHEN].pan_w = CORRIDOR_ROOM_LEFT_PAN_W;
    g_pal_scenes[PAL_SCENE_KITCHEN].pan_h = CORRIDOR_ROOM_LEFT_PAN_H;
    g_pal_scenes[PAL_SCENE_KITCHEN].pan_res_id = PAL_RES_CORRIDOR_ROOM_LEFT_PAN;

    g_pal_scenes[PAL_SCENE_CORRIDOR].save_scene_num = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_CORRIDOR].area = INN_AREA_CORRIDOR;
    g_pal_scenes[PAL_SCENE_CORRIDOR].enter_script_kind = PAL_ENTER_SCRIPT_CUSTOM;
    g_pal_scenes[PAL_SCENE_CORRIDOR].enter_script_id = INN_SCRIPT_ID_TRIGGER_HALL;
    g_pal_scenes[PAL_SCENE_CORRIDOR].trigger_script_id = INN_SCRIPT_ID_TRIGGER_HALL;
    g_pal_scenes[PAL_SCENE_CORRIDOR].object_begin = 0;
    g_pal_scenes[PAL_SCENE_CORRIDOR].object_count = 5;
    g_pal_scenes[PAL_SCENE_CORRIDOR].anchor_pos_x = INN_CORRIDOR_POS_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].anchor_pos_y = INN_CORRIDOR_POS_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].anchor_world_x = INN_CORRIDOR_DOOR_WORLD_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].anchor_world_y = INN_CORRIDOR_DOOR_WORLD_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].view_min_x = HALL_WEST_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].view_max_x = HALL_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].view_min_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].view_max_y = HALL_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].fallback_world_x = INN_CORRIDOR_DOOR_WORLD_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].fallback_world_y = INN_CORRIDOR_DOOR_WORLD_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].walk_domain = PAL_SCENE_WALK_HALL;
    g_pal_scenes[PAL_SCENE_CORRIDOR].room_asset_kind = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_CORRIDOR].mask_min_x = HALL_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].mask_min_y = HALL_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].mask_w = HALL_MASK_WORLD_W;
    g_pal_scenes[PAL_SCENE_CORRIDOR].mask_h = HALL_MASK_WORLD_H;
    g_pal_scenes[PAL_SCENE_CORRIDOR].walk_mask_res_id = PAL_RES_HALL_WALK_MASK;
    g_pal_scenes[PAL_SCENE_CORRIDOR].pan_view_x = HALL_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_CORRIDOR].pan_view_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_CORRIDOR].pan_w = HALL_PAN_W;
    g_pal_scenes[PAL_SCENE_CORRIDOR].pan_h = HALL_PAN_H;
    g_pal_scenes[PAL_SCENE_CORRIDOR].pan_res_id = PAL_RES_HALL_REWARD_PAN;

    g_pal_scenes[PAL_SCENE_STAIRS].save_scene_num = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_STAIRS].area = INN_AREA_STAIRS;
    g_pal_scenes[PAL_SCENE_STAIRS].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_STAIRS].enter_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_STAIRS].trigger_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_STAIRS].object_begin = 0;
    g_pal_scenes[PAL_SCENE_STAIRS].object_count = 5;
    g_pal_scenes[PAL_SCENE_STAIRS].anchor_pos_x = INN_STAIRS_POS_X;
    g_pal_scenes[PAL_SCENE_STAIRS].anchor_pos_y = INN_STAIRS_POS_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].anchor_world_x = INN_STAIRS_WORLD_X;
    g_pal_scenes[PAL_SCENE_STAIRS].anchor_world_y = INN_STAIRS_WORLD_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].view_min_x = HALL_WEST_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_STAIRS].view_max_x = HALL_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_STAIRS].view_min_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].view_max_y = HALL_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].fallback_world_x = INN_STAIRS_WORLD_X;
    g_pal_scenes[PAL_SCENE_STAIRS].fallback_world_y = INN_STAIRS_WORLD_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].walk_domain = PAL_SCENE_WALK_HALL;
    g_pal_scenes[PAL_SCENE_STAIRS].room_asset_kind = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_STAIRS].mask_min_x = HALL_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_STAIRS].mask_min_y = HALL_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].mask_w = HALL_MASK_WORLD_W;
    g_pal_scenes[PAL_SCENE_STAIRS].mask_h = HALL_MASK_WORLD_H;
    g_pal_scenes[PAL_SCENE_STAIRS].walk_mask_res_id = PAL_RES_HALL_WALK_MASK;
    g_pal_scenes[PAL_SCENE_STAIRS].pan_view_x = HALL_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_STAIRS].pan_view_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_STAIRS].pan_w = HALL_PAN_W;
    g_pal_scenes[PAL_SCENE_STAIRS].pan_h = HALL_PAN_H;
    g_pal_scenes[PAL_SCENE_STAIRS].pan_res_id = PAL_RES_HALL_REWARD_PAN;

    g_pal_scenes[PAL_SCENE_HALL].save_scene_num = 3;
    g_pal_scenes[PAL_SCENE_HALL].area = INN_AREA_HALL;
    g_pal_scenes[PAL_SCENE_HALL].enter_script_kind = PAL_ENTER_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_HALL].enter_script_id = STORY_SCENE3_ENTER_SCRIPT > 0 ? STORY_SCENE3_ENTER_SCRIPT : PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_HALL].trigger_script_id = INN_SCRIPT_ID_TRIGGER_HALL;
    g_pal_scenes[PAL_SCENE_HALL].object_begin = 0;
    g_pal_scenes[PAL_SCENE_HALL].object_count = 5;
    g_pal_scenes[PAL_SCENE_HALL].anchor_pos_x = INN_HALL_POS_X;
    g_pal_scenes[PAL_SCENE_HALL].anchor_pos_y = INN_HALL_POS_Y;
    g_pal_scenes[PAL_SCENE_HALL].anchor_world_x = INN_HALL_WORLD_X;
    g_pal_scenes[PAL_SCENE_HALL].anchor_world_y = INN_HALL_WORLD_Y;
    g_pal_scenes[PAL_SCENE_HALL].view_min_x = HALL_WEST_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_HALL].view_max_x = HALL_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_HALL].view_min_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_HALL].view_max_y = HALL_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_HALL].fallback_world_x = INN_HALL_WORLD_X;
    g_pal_scenes[PAL_SCENE_HALL].fallback_world_y = INN_HALL_WORLD_Y;
    g_pal_scenes[PAL_SCENE_HALL].walk_domain = PAL_SCENE_WALK_HALL;
    g_pal_scenes[PAL_SCENE_HALL].room_asset_kind = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_HALL].mask_min_x = HALL_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_HALL].mask_min_y = HALL_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_HALL].mask_w = HALL_MASK_WORLD_W;
    g_pal_scenes[PAL_SCENE_HALL].mask_h = HALL_MASK_WORLD_H;
    g_pal_scenes[PAL_SCENE_HALL].walk_mask_res_id = PAL_RES_HALL_WALK_MASK;
    g_pal_scenes[PAL_SCENE_HALL].pan_view_x = HALL_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_HALL].pan_view_y = HALL_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_HALL].pan_w = HALL_PAN_W;
    g_pal_scenes[PAL_SCENE_HALL].pan_h = HALL_PAN_H;
    g_pal_scenes[PAL_SCENE_HALL].pan_res_id = PAL_RES_HALL_REWARD_PAN;

    g_pal_scenes[PAL_SCENE_OUTSIDE].save_scene_num = 4;
    g_pal_scenes[PAL_SCENE_OUTSIDE].area = INN_AREA_OUTSIDE;
    g_pal_scenes[PAL_SCENE_OUTSIDE].enter_script_kind = PAL_ENTER_SCRIPT_ORIGINAL;
    g_pal_scenes[PAL_SCENE_OUTSIDE].enter_script_id = STORY_SCENE4_ENTER_SCRIPT > 0 ? STORY_SCENE4_ENTER_SCRIPT : PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_OUTSIDE].trigger_script_id = PAL_SCRIPT_NONE;
    g_pal_scenes[PAL_SCENE_OUTSIDE].object_begin = 0;
    g_pal_scenes[PAL_SCENE_OUTSIDE].object_count = 5;
    g_pal_scenes[PAL_SCENE_OUTSIDE].anchor_pos_x = INN_HALL_POS_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].anchor_pos_y = INN_HALL_POS_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].anchor_world_x = INN_OUTSIDE_WORLD_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].anchor_world_y = INN_OUTSIDE_WORLD_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].view_min_x = OUTSIDE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].view_max_x = OUTSIDE_PAN_MAX_VIEW_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].view_min_y = OUTSIDE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].view_max_y = OUTSIDE_PAN_MAX_VIEW_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].fallback_world_x = INN_OUTSIDE_WORLD_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].fallback_world_y = INN_OUTSIDE_WORLD_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].walk_domain = PAL_SCENE_WALK_HALL;
    g_pal_scenes[PAL_SCENE_OUTSIDE].room_asset_kind = PAL_SAVE_SCENE_NONE;
    g_pal_scenes[PAL_SCENE_OUTSIDE].mask_min_x = OUTSIDE_MASK_MIN_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].mask_min_y = OUTSIDE_MASK_MIN_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].mask_w = OUTSIDE_MASK_W;
    g_pal_scenes[PAL_SCENE_OUTSIDE].mask_h = OUTSIDE_MASK_H;
    g_pal_scenes[PAL_SCENE_OUTSIDE].walk_mask_res_id = PAL_RES_OUTSIDE_WALK_MASK;
    g_pal_scenes[PAL_SCENE_OUTSIDE].pan_view_x = OUTSIDE_PAN_VIEW_X;
    g_pal_scenes[PAL_SCENE_OUTSIDE].pan_view_y = OUTSIDE_PAN_VIEW_Y;
    g_pal_scenes[PAL_SCENE_OUTSIDE].pan_w = OUTSIDE_PAN_W;
    g_pal_scenes[PAL_SCENE_OUTSIDE].pan_h = OUTSIDE_PAN_H;
    g_pal_scenes[PAL_SCENE_OUTSIDE].pan_res_id = PAL_RES_OUTSIDE_PAN;
}

/* 初始化大厅背景 normal/west/outside 三类视口元数据。 */
void init_pal_hall_pan_variants()
{
    int i;

#define SET_HALL_VARIANT(slot, keyv, vx, vy, vw, vh, resv) \
    g_pal_hall_pan_variants[(slot)].cache_key = (keyv); \
    g_pal_hall_pan_variants[(slot)].pan_view_x = (vx); \
    g_pal_hall_pan_variants[(slot)].pan_view_y = (vy); \
    g_pal_hall_pan_variants[(slot)].pan_w = (vw); \
    g_pal_hall_pan_variants[(slot)].pan_h = (vh); \
    g_pal_hall_pan_variants[(slot)].pan_res_id = (resv)

    for (i = 0; i < 8; i++)
    {
        if (i == 0)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_REWARD_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_REWARD_WEST_PAN);
        }
        else if (i == 1)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_TASK_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_TASK_WEST_PAN);
        }
        else if (i == 2)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_SERVE_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_SERVE_WEST_PAN);
        }
        else if (i == 3)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_DRUNK_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_DRUNK_WEST_PAN);
        }
        else if (i == 4)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_SHRIMP_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_SHRIMP_WEST_PAN);
        }
        else if (i == 5)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_LINGER_LEADER_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_LINGER_LEADER_WEST_PAN);
        }
        else if (i == 6)
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_LINGER_LACKEY_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_LINGER_LACKEY_WEST_PAN);
        }
        else
        {
            SET_HALL_VARIANT(PAL_HALL_VARIANT_NORMAL_0 + i, i,
                HALL_PAN_VIEW_X, HALL_PAN_VIEW_Y, HALL_PAN_W, HALL_PAN_H, PAL_RES_HALL_LINGER_FOOD_PAN);
            SET_HALL_VARIANT(PAL_HALL_VARIANT_WEST_0 + i, 100 + i,
                HALL_WEST_PAN_VIEW_X, HALL_WEST_PAN_VIEW_Y, HALL_WEST_PAN_W, HALL_WEST_PAN_H, PAL_RES_HALL_LINGER_FOOD_WEST_PAN);
        }
    }
    SET_HALL_VARIANT(PAL_HALL_VARIANT_OUTSIDE, 200,
        OUTSIDE_PAN_VIEW_X, OUTSIDE_PAN_VIEW_Y, OUTSIDE_PAN_W, OUTSIDE_PAN_H, PAL_RES_OUTSIDE_PAN);

#undef SET_HALL_VARIANT
}

void init_pal_scene_transfers()
{
#define SET_SCENE_TRANSFER(slot, fromv, hitv, txv, tyv, a0v, a1v, setv, clearv, tov, modev, wxv, wyv, dirv) \
    g_pal_scene_transfers[(slot)].from_area = (fromv); \
    g_pal_scene_transfers[(slot)].hit_kind = (hitv); \
    g_pal_scene_transfers[(slot)].trigger_x = (txv); \
    g_pal_scene_transfers[(slot)].trigger_y = (tyv); \
    g_pal_scene_transfers[(slot)].hit_arg0 = (a0v); \
    g_pal_scene_transfers[(slot)].hit_arg1 = (a1v); \
    g_pal_scene_transfers[(slot)].required_flags_set = (setv); \
    g_pal_scene_transfers[(slot)].required_flags_clear = (clearv); \
    g_pal_scene_transfers[(slot)].to_area = (tov); \
    g_pal_scene_transfers[(slot)].target_mode = (modev); \
    g_pal_scene_transfers[(slot)].target_world_x = (wxv); \
    g_pal_scene_transfers[(slot)].target_world_y = (wyv); \
    g_pal_scene_transfers[(slot)].actor_dir = (dirv)

    SET_SCENE_TRANSFER(0, INN_AREA_STORAGE_ROOM, PAL_TRANSFER_HIT_DIST2,
        INN_STORAGE_ROOM_EXIT_WORLD_X, INN_STORAGE_ROOM_EXIT_WORLD_Y, INN_SIDE_ROOM_TRIGGER_DIST, 0,
        0, 0,
        INN_AREA_HALL, PAL_TRANSFER_TARGET_WORLD,
        INN_STORAGE_HALL_RETURN_WORLD_X, INN_STORAGE_HALL_RETURN_WORLD_Y, 0);
    SET_SCENE_TRANSFER(1, INN_AREA_AUNT_ROOM, PAL_TRANSFER_HIT_DIST2,
        INN_AUNT_ROOM_EXIT_WORLD_X, INN_AUNT_ROOM_EXIT_WORLD_Y, INN_SIDE_ROOM_TRIGGER_DIST, 0,
        0, 0,
        INN_AREA_HALL, PAL_TRANSFER_TARGET_WORLD,
        INN_AUNT_ROOM_HALL_RETURN_WORLD_X, INN_AUNT_ROOM_HALL_RETURN_WORLD_Y, 0);
    SET_SCENE_TRANSFER(2, INN_AREA_CORRIDOR_ROOM_LEFT, PAL_TRANSFER_HIT_DIST2,
        INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_X, INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_Y, INN_SIDE_ROOM_TRIGGER_DIST, 0,
        0, 0,
        INN_AREA_HALL, PAL_TRANSFER_TARGET_WORLD,
        INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_X, INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_Y, 0);
    SET_SCENE_TRANSFER(3, INN_AREA_KITCHEN, PAL_TRANSFER_HIT_DIST2,
        INN_KITCHEN_EXIT_WORLD_X, INN_KITCHEN_EXIT_WORLD_Y, INN_SIDE_ROOM_TRIGGER_DIST, 0,
        0, 0,
        INN_AREA_HALL, PAL_TRANSFER_TARGET_WORLD,
        INN_KITCHEN_HALL_RETURN_WORLD_X, INN_KITCHEN_HALL_RETURN_WORLD_Y, 0);
    SET_SCENE_TRANSFER(4, INN_AREA_HALL, PAL_TRANSFER_HIT_RECT,
        INN_GUEST_ROOM_LEFT_DOOR_WORLD_X, INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y, 15, 12,
        0, 0,
        INN_AREA_STORAGE_ROOM, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);
    SET_SCENE_TRANSFER(5, INN_AREA_HALL, PAL_TRANSFER_HIT_RECT,
        INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X, INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y, 15, 12,
        0, 0,
        INN_AREA_AUNT_ROOM, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);
    SET_SCENE_TRANSFER(6, INN_AREA_HALL, PAL_TRANSFER_HIT_RECT,
        INN_PLAYER_ROOM_DOOR_WORLD_X, INN_PLAYER_ROOM_DOOR_WORLD_Y, 15, 12,
        0, 0,
        INN_AREA_CORRIDOR_ROOM_LEFT, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);
    SET_SCENE_TRANSFER(7, INN_AREA_HALL, PAL_TRANSFER_HIT_RECT,
        INN_KITCHEN_DOOR_WORLD_X, INN_KITCHEN_DOOR_WORLD_Y, 15, 12,
        0, 0,
        INN_AREA_KITCHEN, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);
    SET_SCENE_TRANSFER(8, INN_AREA_HALL, PAL_TRANSFER_HIT_RECT,
        INN_HALL_OUTSIDE_TRIGGER_WORLD_X, INN_HALL_OUTSIDE_TRIGGER_WORLD_Y, 15, 12,
        STORY_FLAG_SHRIMP_DONE, STORY_FLAG_LINGER_DONE,
        INN_AREA_OUTSIDE, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);
    SET_SCENE_TRANSFER(9, INN_AREA_OUTSIDE, PAL_TRANSFER_HIT_RECT,
        INN_OUTSIDE_INN_DOOR_WORLD_X, INN_OUTSIDE_INN_DOOR_WORLD_Y, 15, 12,
        0, 0,
        INN_AREA_HALL, PAL_TRANSFER_TARGET_WORLD,
        INN_HALL_OUTSIDE_TRIGGER_WORLD_X, INN_HALL_OUTSIDE_TRIGGER_WORLD_Y, 0);
    SET_SCENE_TRANSFER(10, INN_AREA_ROOM, PAL_TRANSFER_HIT_RECT,
        INN_ROOM_DOOR_WORLD_X, INN_ROOM_DOOR_WORLD_Y, 15, 12,
        STORY_FLAG_NUDGE_DONE, STORY_FLAG_HALL_DONE,
        INN_AREA_CORRIDOR, PAL_TRANSFER_TARGET_ANCHOR,
        0, 0, PAL_TRANSFER_KEEP_DIR);

#undef SET_SCENE_TRANSFER
}

void init_pal_scene_auto_triggers()
{
#define SET_AUTO_TRIGGER(slot, areav, hitv, txv, tyv, a0v, a1v, setv, clearv, actionv) \
    g_pal_scene_auto_triggers[(slot)].area = (areav); \
    g_pal_scene_auto_triggers[(slot)].hit_kind = (hitv); \
    g_pal_scene_auto_triggers[(slot)].trigger_x = (txv); \
    g_pal_scene_auto_triggers[(slot)].trigger_y = (tyv); \
    g_pal_scene_auto_triggers[(slot)].hit_arg0 = (a0v); \
    g_pal_scene_auto_triggers[(slot)].hit_arg1 = (a1v); \
    g_pal_scene_auto_triggers[(slot)].required_flags_set = (setv); \
    g_pal_scene_auto_triggers[(slot)].required_flags_clear = (clearv); \
    g_pal_scene_auto_triggers[(slot)].action = (actionv)

    SET_AUTO_TRIGGER(0, INN_AREA_AUNT_ROOM, PAL_TRANSFER_HIT_RECT,
        INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X, INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y,
        INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y,
        STORY_FLAG_SERVE_PROMPT_DONE | STORY_FLAG_SERVE_LEADER_DONE,
        STORY_FLAG_SERVE_DONE,
        PAL_AUTO_ACTION_START_NEXT_STORY);
    SET_AUTO_TRIGGER(1, INN_AREA_CORRIDOR, PAL_TRANSFER_HIT_DIST2,
        INN_CORRIDOR_HALL_WORLD_X, INN_CORRIDOR_HALL_WORLD_Y,
        42, 0,
        0,
        STORY_FLAG_HALL_DONE,
        PAL_AUTO_ACTION_START_NEXT_STORY);

#undef SET_AUTO_TRIGGER
}

void init_pal_trigger_targets()
{
#define SET_TRIGGER_TARGET(slot, areav, setv, clearv, kindv, spacev, av, bv, labelv) \
    g_pal_trigger_targets[(slot)].area_match = (areav); \
    g_pal_trigger_targets[(slot)].required_flags_set = (setv); \
    g_pal_trigger_targets[(slot)].required_flags_clear = (clearv); \
    g_pal_trigger_targets[(slot)].target_kind = (kindv); \
    g_pal_trigger_targets[(slot)].target_space = (spacev); \
    g_pal_trigger_targets[(slot)].target_a = (av); \
    g_pal_trigger_targets[(slot)].target_b = (bv); \
    g_pal_trigger_targets[(slot)].label_id = (labelv)

    SET_TRIGGER_TARGET(0, INN_AREA_STORAGE_ROOM,
        STORY_FLAG_SERVE_PROMPT_DONE, STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_LEADER_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_GUEST_ROOM_LEFT_LEADER_WORLD_X, INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y, PAL_TRIGGER_LABEL_LEADER);
    SET_TRIGGER_TARGET(1, INN_AREA_STORAGE_ROOM,
        0, 0,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_STORAGE_ROOM_EXIT_WORLD_X, INN_STORAGE_ROOM_EXIT_WORLD_Y, PAL_TRIGGER_LABEL_STORAGE_DOOR);
    SET_TRIGGER_TARGET(2, INN_AREA_AUNT_ROOM,
        STORY_FLAG_SERVE_PROMPT_DONE | STORY_FLAG_SERVE_LEADER_DONE, STORY_FLAG_SERVE_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X, INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y, PAL_TRIGGER_LABEL_AUNT_ROOM_INSIDE);
    SET_TRIGGER_TARGET(3, INN_AREA_AUNT_ROOM,
        0, 0,
        PAL_TRIGGER_TARGET_AUNT_DYNAMIC, PAL_TRIGGER_SPACE_ROOM,
        INN_AUNT_ROOM_EXIT_WORLD_X, INN_AUNT_ROOM_EXIT_WORLD_Y, PAL_TRIGGER_LABEL_AUNT_ROOM_DOOR);
    SET_TRIGGER_TARGET(4, INN_AREA_CORRIDOR_ROOM_LEFT,
        0, 0,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_X, INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_Y, PAL_TRIGGER_LABEL_PLAYER_ROOM_DOOR);
    SET_TRIGGER_TARGET(5, INN_AREA_KITCHEN,
        STORY_FLAG_TASK_DONE | STORY_FLAG_KITCHEN_HELP_READY | STORY_FLAG_SERVE_TABLE_READY,
        STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_PROMPT_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_KITCHEN_TABLE_WORLD_X, INN_KITCHEN_TABLE_WORLD_Y, PAL_TRIGGER_LABEL_KITCHEN_TABLE);
    SET_TRIGGER_TARGET(6, INN_AREA_KITCHEN,
        STORY_FLAG_TASK_DONE,
        STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_PROMPT_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_KITCHEN_AUNT_WORLD_X, INN_KITCHEN_AUNT_WORLD_Y, PAL_TRIGGER_LABEL_KITCHEN_AUNT);
    SET_TRIGGER_TARGET(7, INN_AREA_KITCHEN,
        0, 0,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_KITCHEN_EXIT_WORLD_X, INN_KITCHEN_EXIT_WORLD_Y, PAL_TRIGGER_LABEL_KITCHEN_DOOR);
    SET_TRIGGER_TARGET(8, INN_AREA_OUTSIDE,
        0, 0,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_OUTSIDE_INN_DOOR_WORLD_X, INN_OUTSIDE_INN_DOOR_WORLD_Y, PAL_TRIGGER_LABEL_INN_DOOR);
    SET_TRIGGER_TARGET(9, INN_AREA_ROOM,
        0, STORY_FLAG_NUDGE_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_ROOM_WORLD_X, INN_ROOM_WORLD_Y, PAL_TRIGGER_LABEL_BED);
    SET_TRIGGER_TARGET(10, INN_AREA_ROOM,
        STORY_FLAG_NUDGE_DONE, STORY_FLAG_HALL_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_ROOM,
        INN_ROOM_DOOR_WORLD_X, INN_ROOM_DOOR_WORLD_Y, PAL_TRIGGER_LABEL_ROOM_DOOR);
    SET_TRIGGER_TARGET(11, INN_AREA_CORRIDOR,
        0, STORY_FLAG_HALL_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_CORRIDOR_HALL_WORLD_X, INN_CORRIDOR_HALL_WORLD_Y, PAL_TRIGGER_LABEL_STAIRS);
    SET_TRIGGER_TARGET(12, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_HALL_DONE, STORY_FLAG_TASK_DONE,
        PAL_TRIGGER_TARGET_OBJECT, PAL_TRIGGER_SPACE_HALL,
        INN_OBJECT_AUNT, 0, PAL_TRIGGER_LABEL_AUNT);
    SET_TRIGGER_TARGET(13, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_TASK_DONE, STORY_FLAG_SERVE_DONE | STORY_FLAG_KITCHEN_HELP_READY,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_DRUNK_TALK_WORLD_X, INN_DRUNK_TALK_WORLD_Y, PAL_TRIGGER_LABEL_DRUNK);
    SET_TRIGGER_TARGET(14, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_TASK_DONE | STORY_FLAG_KITCHEN_HELP_READY, STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_PROMPT_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_KITCHEN_DOOR_WORLD_X, INN_KITCHEN_DOOR_WORLD_Y, PAL_TRIGGER_LABEL_KITCHEN);
    SET_TRIGGER_TARGET(15, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_TASK_DONE | STORY_FLAG_SERVE_PROMPT_DONE, STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_LEADER_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_GUEST_ROOM_LEFT_DOOR_WORLD_X, INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y, PAL_TRIGGER_LABEL_LEADER);
    SET_TRIGGER_TARGET(16, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_TASK_DONE | STORY_FLAG_SERVE_PROMPT_DONE | STORY_FLAG_SERVE_LEADER_DONE,
        STORY_FLAG_SERVE_DONE | STORY_FLAG_SERVE_ROOM_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X, INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y, PAL_TRIGGER_LABEL_LACKEY);
    SET_TRIGGER_TARGET(17, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_SERVE_DONE, STORY_FLAG_DRUNK_DONE,
        PAL_TRIGGER_TARGET_OBJECT, PAL_TRIGGER_SPACE_HALL,
        INN_OBJECT_DRUNK, 0, PAL_TRIGGER_LABEL_DRUNK);
    SET_TRIGGER_TARGET(18, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_SERVE_DONE | STORY_FLAG_DRUNK_DONE, STORY_FLAG_SHRIMP_DONE,
        PAL_TRIGGER_TARGET_OBJECT, PAL_TRIGGER_SPACE_HALL,
        INN_OBJECT_AUNT, 0, PAL_TRIGGER_LABEL_AUNT);
    SET_TRIGGER_TARGET(19, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_SHRIMP_DONE, STORY_FLAG_LINGER_DONE,
        PAL_TRIGGER_TARGET_POINT, PAL_TRIGGER_SPACE_HALL,
        INN_HALL_OUTSIDE_TRIGGER_WORLD_X, INN_HALL_OUTSIDE_TRIGGER_WORLD_Y, PAL_TRIGGER_LABEL_OUTSIDE);
    SET_TRIGGER_TARGET(20, PAL_TRIGGER_AREA_ANY_HALL,
        STORY_FLAG_LINGER_DONE, 0,
        PAL_TRIGGER_TARGET_OBJECT, PAL_TRIGGER_SPACE_HALL,
        INN_OBJECT_LEADER, 0, PAL_TRIGGER_LABEL_LEADER);

#undef SET_TRIGGER_TARGET
}

int trigger_target_match(struct PalTriggerTarget LAVAX_INREF target)
{
    if (target.area_match == PAL_TRIGGER_AREA_ANY_HALL)
    {
        if (g_inn_area != INN_AREA_HALL && g_inn_area != INN_AREA_STAIRS)
        {
            return 0;
        }
    }
    else if (g_inn_area != target.area_match)
    {
        return 0;
    }
    if ((g_story_flags & target.required_flags_set) != target.required_flags_set)
    {
        return 0;
    }
    if ((g_story_flags & target.required_flags_clear) != 0)
    {
        return 0;
    }
    return 1;
}

int current_trigger_target_idx()
{
    int i;

    for (i = 0; i < PAL_TRIGGER_TARGET_COUNT; i++)
    {
        if (trigger_target_match(g_pal_trigger_targets[i]))
        {
            return i;
        }
    }
    return -1;
}

int current_dynamic_aunt_target_object()
{
    return nearest_aunt_room_talk_object();
}

int current_dynamic_aunt_target_world(int *world_x, int *world_y, int fallback_x, int fallback_y)
{
    int talk_object;

    talk_object = current_dynamic_aunt_target_object();
    if (talk_object >= 0)
    {
        *world_x = INN_OBJ(talk_object).x;
        *world_y = INN_OBJ(talk_object).y;
        return 1;
    }
    *world_x = fallback_x;
    *world_y = fallback_y;
    return 0;
}

char *current_dynamic_aunt_target_name()
{
    int talk_object;

    talk_object = current_dynamic_aunt_target_object();
    if (talk_object == INN_OBJECT_FOOD_LACKEY)
    {
        return "苗人随从乙";
    }
    if (talk_object == INN_OBJECT_LACKEY)
    {
        return "苗人随从甲";
    }
    return 0;
}

int resolve_trigger_target_world(struct PalTriggerTarget LAVAX_INREF target, int *world_x, int *world_y)
{
    if (target.target_kind == PAL_TRIGGER_TARGET_POINT)
    {
        *world_x = target.target_a;
        *world_y = target.target_b;
        return 1;
    }
    if (target.target_kind == PAL_TRIGGER_TARGET_OBJECT)
    {
        *world_x = INN_OBJ(target.target_a).x;
        *world_y = INN_OBJ(target.target_a).y;
        return 1;
    }
    return current_dynamic_aunt_target_world(world_x, world_y, target.target_a, target.target_b);
}

char *resolve_trigger_target_name(struct PalTriggerTarget LAVAX_INREF target)
{
    char *name;

    if (target.target_kind == PAL_TRIGGER_TARGET_AUNT_DYNAMIC)
    {
        name = current_dynamic_aunt_target_name();
        if (name != 0)
        {
            return name;
        }
    }
    if (target.label_id == PAL_TRIGGER_LABEL_BED) return "床边";
    if (target.label_id == PAL_TRIGGER_LABEL_ROOM_DOOR) return "房门";
    if (target.label_id == PAL_TRIGGER_LABEL_STAIRS) return "楼梯口";
    if (target.label_id == PAL_TRIGGER_LABEL_AUNT) return "婶婶";
    if (target.label_id == PAL_TRIGGER_LABEL_DRUNK) return "道士";
    if (target.label_id == PAL_TRIGGER_LABEL_KITCHEN) return "厨房";
    if (target.label_id == PAL_TRIGGER_LABEL_LEADER) return "苗人头领";
    if (target.label_id == PAL_TRIGGER_LABEL_LACKEY) return "苗人随从";
    if (target.label_id == PAL_TRIGGER_LABEL_STORAGE_DOOR) return "客房一门口";
    if (target.label_id == PAL_TRIGGER_LABEL_AUNT_ROOM_INSIDE) return "客房二里侧";
    if (target.label_id == PAL_TRIGGER_LABEL_AUNT_ROOM_DOOR) return "客房二门口";
    if (target.label_id == PAL_TRIGGER_LABEL_PLAYER_ROOM_DOOR) return "卧室门口";
    if (target.label_id == PAL_TRIGGER_LABEL_KITCHEN_DOOR) return "厨房门口";
    if (target.label_id == PAL_TRIGGER_LABEL_KITCHEN_AUNT) return "李大娘";
    if (target.label_id == PAL_TRIGGER_LABEL_KITCHEN_TABLE) return "酒菜桌";
    if (target.label_id == PAL_TRIGGER_LABEL_INN_DOOR) return "客栈门口";
    if (target.label_id == PAL_TRIGGER_LABEL_OUTSIDE) return "客栈外";
    if (target.label_id == PAL_TRIGGER_LABEL_LACKEY_A) return "苗人随从甲";
    if (target.label_id == PAL_TRIGGER_LABEL_LACKEY_B) return "苗人随从乙";
    return "";
}

int current_trigger_target_world(int *world_x, int *world_y, int *space_kind)
{
    int idx;

    idx = current_trigger_target_idx();
    if (idx < 0)
    {
        return 0;
    }
    *space_kind = g_pal_trigger_targets[idx].target_space;
    return resolve_trigger_target_world(g_pal_trigger_targets[idx], world_x, world_y);
}

char *current_trigger_target_name()
{
    int idx;

    idx = current_trigger_target_idx();
    if (idx < 0)
    {
        return "";
    }
    return resolve_trigger_target_name(g_pal_trigger_targets[idx]);
}

/* 根据当前剧情状态、west 模式和 outside 模式选择大厅背景 variant。 */
int current_hall_pan_variant_idx()
{
    int key;

    if (outside_mode())
    {
        return PAL_HALL_VARIANT_OUTSIDE;
    }
    key = current_hall_pan_key();
    if (hall_west_mode())
    {
        return PAL_HALL_VARIANT_WEST_0 + key;
    }
    return PAL_HALL_VARIANT_NORMAL_0 + key;
}

/* hall 侧当前先由 variant 元数据决定 pan resource id。 */
int current_hall_pan_res_id()
{
    return g_pal_hall_pan_variants[current_hall_pan_variant_idx()].pan_res_id;
}

/* 判断旧档视口是否落入指定场景元数据范围。 */
int pal_scene_matches_view(struct PalScene LAVAX_INREF scene, int save_scene_num, int view_x, int view_y)
{
    return scene.save_scene_num == save_scene_num &&
        view_x >= scene.view_min_x && view_x <= scene.view_max_x &&
        view_y >= scene.view_min_y && view_y <= scene.view_max_y;
}

/* 根据旧档的 scene_num 和视口范围找到当前支持的最小场景条目。 */
int pal_find_save_scene(int save_scene_num, int view_x, int view_y)
{
    int i;

    for (i = 0; i < PAL_SCENE_COUNT; i++)
    {
        if (pal_scene_matches_view(g_pal_scenes[i], save_scene_num, view_x, view_y))
        {
            return i;
        }
    }
    return -1;
}

/* 向脚本表写入一条结构化脚本项。 */
void set_inn_script_entry(struct PalScriptEntry *entry, int opcode, int a, int b, int c)
{
    entry->opcode = opcode;
    entry->a = a;
    entry->b = b;
    entry->c = c;
}

#if defined(LAVA_NATIVE_COMPILED)
#define set_inn_script_entry(entry, opcode, a, b, c) \
    set_inn_script_entry(&(entry), opcode, a, b, c)
#endif

/* 按 LavaX 已验证可工作的方式逐字段初始化客栈脚本表。 */
void init_inn_script_tables()
{
    set_inn_script_entry(g_inn_script_reset[0], INN_SCRIPT_SET_FLAG, STORY_FLAG_NUDGE_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[1], INN_SCRIPT_SET_FLAG, STORY_FLAG_HALL_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[2], INN_SCRIPT_SET_FLAG, STORY_FLAG_TASK_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[3], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[4], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[5], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[6], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[7], INN_SCRIPT_SET_FLAG, STORY_FLAG_DRUNK_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[8], INN_SCRIPT_SET_FLAG, STORY_FLAG_SHRIMP_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[9], INN_SCRIPT_SET_FLAG, STORY_FLAG_LINGER_DONE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[10], INN_SCRIPT_SET_FLAG, STORY_FLAG_KITCHEN_HELP_READY, 0, 0);
    set_inn_script_entry(g_inn_script_reset[11], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_TABLE_READY, 0, 0);
    set_inn_script_entry(g_inn_script_reset[12], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 0, 0);
    set_inn_script_entry(g_inn_script_reset[13], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_SHRIMP, 0, 0);
    set_inn_script_entry(g_inn_script_reset[14], INN_SCRIPT_SET_TASK_CASH, 0, 0, 0);
    set_inn_script_entry(g_inn_script_reset[15], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 0, 0);
    set_inn_script_entry(g_inn_script_reset[16], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 0, 0);
    set_inn_script_entry(g_inn_script_reset[17], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 0, 0);
    set_inn_script_entry(g_inn_script_reset[18], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 0, 0);
    set_inn_script_entry(g_inn_script_reset[19], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 0, 0);
    set_inn_script_entry(g_inn_script_reset[20], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_reset[21], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0);
    set_inn_script_entry(g_inn_script_reset[22], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0);
    set_inn_script_entry(g_inn_script_reset[23], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0);
    set_inn_script_entry(g_inn_script_reset[24], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_DRUNK, 0, 0);
    set_inn_script_entry(g_inn_script_reset[25], INN_SCRIPT_SET_AREA, INN_AREA_ROOM, 0, 0);
    set_inn_script_entry(g_inn_script_reset[26], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_trigger_room[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_NUDGE_DONE, 1, 3);
    set_inn_script_entry(g_inn_script_trigger_room[1], INN_SCRIPT_SET_FLAG, STORY_FLAG_NUDGE_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_room[2], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_NUDGE, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_room[3], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_trigger_storage[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_DONE, 1, 5);
    set_inn_script_entry(g_inn_script_trigger_storage[1], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 5);
    set_inn_script_entry(g_inn_script_trigger_storage[2], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 1, 5);
    set_inn_script_entry(g_inn_script_trigger_storage[3], INN_SCRIPT_START_DIALOG_SOURCE, PAL_DIALOG_SOURCE_GUEST_LEFT, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_storage[4], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_storage[5], INN_SCRIPT_START_DIALOG_SOURCE, PAL_DIALOG_SOURCE_GUEST_LEFT, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_storage[6], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_trigger_kitchen[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_KITCHEN_HELP_READY, 0, 5);
    set_inn_script_entry(g_inn_script_trigger_kitchen[1], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_TABLE_READY, 0, 5);
    set_inn_script_entry(g_inn_script_trigger_kitchen[2], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 1, 4);
    set_inn_script_entry(g_inn_script_trigger_kitchen[3], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_SERVE, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_kitchen[4], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_kitchen[5], INN_SCRIPT_START_DIALOG_SOURCE, PAL_DIALOG_SOURCE_KITCHEN_AUNT, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_kitchen[6], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_trigger_aunt[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_DONE, 1, 5);
    set_inn_script_entry(g_inn_script_trigger_aunt[1], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 5);
    set_inn_script_entry(g_inn_script_trigger_aunt[2], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 0, 5);
    set_inn_script_entry(g_inn_script_trigger_aunt[3], INN_SCRIPT_START_DIALOG_SOURCE, PAL_DIALOG_SOURCE_GUEST_RIGHT, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_aunt[4], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_aunt[5], INN_SCRIPT_START_DIALOG_SOURCE, PAL_DIALOG_SOURCE_GUEST_RIGHT, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_aunt[6], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_trigger_hall[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_HALL_DONE, 0, 6);
    set_inn_script_entry(g_inn_script_trigger_hall[1], INN_SCRIPT_IF_FLAG, STORY_FLAG_TASK_DONE, 0, 9);
    set_inn_script_entry(g_inn_script_trigger_hall[2], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_DONE, 1, 12);
    set_inn_script_entry(g_inn_script_trigger_hall[3], INN_SCRIPT_IF_FLAG, STORY_FLAG_KITCHEN_HELP_READY, 0, 26);
    set_inn_script_entry(g_inn_script_trigger_hall[4], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[5], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[6], INN_SCRIPT_SET_FLAG, STORY_FLAG_HALL_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[7], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_HALL, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[8], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[9], INN_SCRIPT_SET_FLAG, STORY_FLAG_TASK_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[10], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_TASK, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[11], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[12], INN_SCRIPT_IF_FLAG, STORY_FLAG_DRUNK_DONE, 1, 16);
    set_inn_script_entry(g_inn_script_trigger_hall[13], INN_SCRIPT_SET_FLAG, STORY_FLAG_DRUNK_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[14], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_DRUNK, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[15], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[16], INN_SCRIPT_IF_FLAG, STORY_FLAG_SHRIMP_DONE, 1, 20);
    set_inn_script_entry(g_inn_script_trigger_hall[17], INN_SCRIPT_SET_FLAG, STORY_FLAG_SHRIMP_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[18], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_SHRIMP, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[19], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[20], INN_SCRIPT_IF_FLAG, STORY_FLAG_LINGER_DONE, 1, 24);
    set_inn_script_entry(g_inn_script_trigger_hall[21], INN_SCRIPT_SET_FLAG, STORY_FLAG_LINGER_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[22], INN_SCRIPT_START_SEGMENT, INN_SEGMENT_LINGER, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[23], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[24], INN_SCRIPT_IF_FLAG, STORY_FLAG_KITCHEN_HELP_READY, 0, 26);
    set_inn_script_entry(g_inn_script_trigger_hall[25], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[26], INN_SCRIPT_START_DRUNK_REPEAT, 0, 0, 0);
    set_inn_script_entry(g_inn_script_trigger_hall[27], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_hall[0], INN_SCRIPT_SET_TASK_CASH, 500, 0, 0);
    set_inn_script_entry(g_inn_script_finish_hall[1], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[2], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[3], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[4], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[5], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[6], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_hall[7], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0);
    set_inn_script_entry(g_inn_script_finish_hall[8], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0);
    set_inn_script_entry(g_inn_script_finish_hall[9], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0);
    set_inn_script_entry(g_inn_script_finish_hall[10], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_DRUNK, 0, 0);
    set_inn_script_entry(g_inn_script_finish_hall[11], INN_SCRIPT_SET_AREA, INN_AREA_HALL, 2, 0);
    set_inn_script_entry(g_inn_script_finish_hall[12], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_task[0], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_task[1], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_task[2], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_serve[0], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 7);
    set_inn_script_entry(g_inn_script_finish_serve[1], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 0, 10);
    set_inn_script_entry(g_inn_script_finish_serve[2], INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 0, 13);
    set_inn_script_entry(g_inn_script_finish_serve[3], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[4], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[5], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[6], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_finish_serve[7], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[8], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[9], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_finish_serve[10], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[11], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[12], INN_SCRIPT_END, 0, 0, 0);
    set_inn_script_entry(g_inn_script_finish_serve[13], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[14], INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[15], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[16], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[17], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_serve[18], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_drunk[0], INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 0, 0);
    set_inn_script_entry(g_inn_script_finish_drunk[1], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 0, 0);
    set_inn_script_entry(g_inn_script_finish_drunk[2], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_drunk[3], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0);
    set_inn_script_entry(g_inn_script_finish_drunk[4], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_shrimp[0], INN_SCRIPT_SET_TASK_CASH, 50, 0, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[1], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[2], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[3], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[4], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[5], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[6], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0);
    set_inn_script_entry(g_inn_script_finish_shrimp[7], INN_SCRIPT_END, 0, 0, 0);

    set_inn_script_entry(g_inn_script_finish_linger[0], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0);
    set_inn_script_entry(g_inn_script_finish_linger[1], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_linger[2], INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0);
    set_inn_script_entry(g_inn_script_finish_linger[3], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0);
    set_inn_script_entry(g_inn_script_finish_linger[4], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0);
    set_inn_script_entry(g_inn_script_finish_linger[5], INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 0, 0);
    set_inn_script_entry(g_inn_script_finish_linger[6], INN_SCRIPT_END, 0, 0, 0);
}

/* 读取一条结构化脚本项。 */
void read_inn_script_entry(int script_id, int pc, struct PalScriptEntry *entry)
{
    if (script_id == INN_SCRIPT_ID_RESET)
    {
        entry->opcode = g_inn_script_reset[pc].opcode;
        entry->a = g_inn_script_reset[pc].a;
        entry->b = g_inn_script_reset[pc].b;
        entry->c = g_inn_script_reset[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_ROOM)
    {
        entry->opcode = g_inn_script_trigger_room[pc].opcode;
        entry->a = g_inn_script_trigger_room[pc].a;
        entry->b = g_inn_script_trigger_room[pc].b;
        entry->c = g_inn_script_trigger_room[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_HALL)
    {
        entry->opcode = g_inn_script_trigger_hall[pc].opcode;
        entry->a = g_inn_script_trigger_hall[pc].a;
        entry->b = g_inn_script_trigger_hall[pc].b;
        entry->c = g_inn_script_trigger_hall[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_STORAGE)
    {
        entry->opcode = g_inn_script_trigger_storage[pc].opcode;
        entry->a = g_inn_script_trigger_storage[pc].a;
        entry->b = g_inn_script_trigger_storage[pc].b;
        entry->c = g_inn_script_trigger_storage[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_KITCHEN)
    {
        entry->opcode = g_inn_script_trigger_kitchen[pc].opcode;
        entry->a = g_inn_script_trigger_kitchen[pc].a;
        entry->b = g_inn_script_trigger_kitchen[pc].b;
        entry->c = g_inn_script_trigger_kitchen[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_AUNT)
    {
        entry->opcode = g_inn_script_trigger_aunt[pc].opcode;
        entry->a = g_inn_script_trigger_aunt[pc].a;
        entry->b = g_inn_script_trigger_aunt[pc].b;
        entry->c = g_inn_script_trigger_aunt[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_HALL)
    {
        entry->opcode = g_inn_script_finish_hall[pc].opcode;
        entry->a = g_inn_script_finish_hall[pc].a;
        entry->b = g_inn_script_finish_hall[pc].b;
        entry->c = g_inn_script_finish_hall[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_TASK)
    {
        entry->opcode = g_inn_script_finish_task[pc].opcode;
        entry->a = g_inn_script_finish_task[pc].a;
        entry->b = g_inn_script_finish_task[pc].b;
        entry->c = g_inn_script_finish_task[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SERVE)
    {
        entry->opcode = g_inn_script_finish_serve[pc].opcode;
        entry->a = g_inn_script_finish_serve[pc].a;
        entry->b = g_inn_script_finish_serve[pc].b;
        entry->c = g_inn_script_finish_serve[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_DRUNK)
    {
        entry->opcode = g_inn_script_finish_drunk[pc].opcode;
        entry->a = g_inn_script_finish_drunk[pc].a;
        entry->b = g_inn_script_finish_drunk[pc].b;
        entry->c = g_inn_script_finish_drunk[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SHRIMP)
    {
        entry->opcode = g_inn_script_finish_shrimp[pc].opcode;
        entry->a = g_inn_script_finish_shrimp[pc].a;
        entry->b = g_inn_script_finish_shrimp[pc].b;
        entry->c = g_inn_script_finish_shrimp[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_LINGER)
    {
        entry->opcode = g_inn_script_finish_linger[pc].opcode;
        entry->a = g_inn_script_finish_linger[pc].a;
        entry->b = g_inn_script_finish_linger[pc].b;
        entry->c = g_inn_script_finish_linger[pc].c;
        return;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_STORAGE)
    {
        entry->opcode = g_inn_script_trigger_storage[pc].opcode;
        entry->a = g_inn_script_trigger_storage[pc].a;
        entry->b = g_inn_script_trigger_storage[pc].b;
        entry->c = g_inn_script_trigger_storage[pc].c;
        return;
    }
    entry->opcode = INN_SCRIPT_END;
    entry->a = 0;
    entry->b = 0;
    entry->c = 0;
}

#if defined(LAVA_NATIVE_COMPILED)
#define read_inn_script_entry(script_id, pc, entry) \
    read_inn_script_entry(script_id, pc, &(entry))
#endif

/* 获取指定脚本 ID 的操作条目数量 */
int inn_script_count(int script_id)
{
    if (script_id == INN_SCRIPT_ID_RESET)
    {
        return INN_SCRIPT_COUNT_RESET;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_ROOM)
    {
        return INN_SCRIPT_COUNT_TRIGGER_ROOM;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_HALL)
    {
        return INN_SCRIPT_COUNT_TRIGGER_HALL;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_HALL)
    {
        return INN_SCRIPT_COUNT_FINISH_HALL;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_TASK)
    {
        return INN_SCRIPT_COUNT_FINISH_TASK;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SERVE)
    {
        return INN_SCRIPT_COUNT_FINISH_SERVE;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_DRUNK)
    {
        return INN_SCRIPT_COUNT_FINISH_DRUNK;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SHRIMP)
    {
        return INN_SCRIPT_COUNT_FINISH_SHRIMP;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_LINGER)
    {
        return INN_SCRIPT_COUNT_FINISH_LINGER;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_STORAGE)
    {
        return INN_SCRIPT_COUNT_TRIGGER_STORAGE;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_KITCHEN)
    {
        return INN_SCRIPT_COUNT_TRIGGER_KITCHEN;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_AUNT)
    {
        return INN_SCRIPT_COUNT_TRIGGER_AUNT;
    }
    return 0;
}

/* 解释执行客栈脚本（支持条件跳转、设标志、设对象、切区域、启动片段等操作） */
void run_inn_script(int script_id)
{
    int pc;
    int op;
    int a;
    int b;
    int c;
    int count;
    struct PalScriptEntry entry;
    char line[64];

    count = inn_script_count(script_id);
    sprintf(line, "inn-script start=%d count=%d", script_id, count);
    log_line(line);
    pc = 0;
    while (pc < count)
    {
        read_inn_script_entry(script_id, pc, entry);
        op = entry.opcode;
        a = entry.a;
        b = entry.b;
        c = entry.c;
        if (op == INN_SCRIPT_END)
        {
            return;
        }
        if (op == INN_SCRIPT_IF_FLAG)
        {
            if (story_flag(a) == b)
            {
                pc = c;
                continue;
            }
        }
        else if (op == INN_SCRIPT_SET_FLAG)
        {
            set_story_flag(a, b);
        }
        else if (op == INN_SCRIPT_SET_OBJECT_VISIBLE)
        {
            set_inn_object_visible(a, b);
        }
        else if (op == INN_SCRIPT_SET_OBJECT_DIR)
        {
            set_inn_object_dir(a, b);
        }
        else if (op == INN_SCRIPT_SET_AREA)
        {
            if (b == 1)
            {
                set_inn_area_only(a);
            }
            else if (b == 2)
            {
                sync_inn_area_from_pos();
            }
            else
            {
                set_inn_anchor_for_area(a);
            }
        }
        else if (op == INN_SCRIPT_SET_TASK_ITEM)
        {
            set_task_item(a, b);
        }
        else if (op == INN_SCRIPT_SET_TASK_CASH)
        {
            set_task_cash(a);
        }
        else if (op == INN_SCRIPT_START_DIALOG_SOURCE)
        {
            sprintf(line, "inn-script dialog source=%d phase=%d", a, pal_dialog_source_phase(a));
            log_line(line);
            pal_dialog_begin_source(a, c);
        }
        else if (op == INN_SCRIPT_START_DRUNK_REPEAT)
        {
            log_line("inn-script drunk-repeat");
            begin_drunk_repeat_dialog();
        }
        else if (op == INN_SCRIPT_START_SEGMENT)
        {
            sprintf(line, "inn-script segment=%d", a);
            log_line(line);
            start_story_segment(a);
        }
        pc = pc + 1;
    }
}

/* 根据按键移动主角，处理房间/走廊/大厅的可行走判定和 NPC 碰撞 */
void move_inn_actor()
{
    int stair_dir;
    int stair_start_x;
    int stair_start_y;
    int stair_total_dx;
    int stair_total_dy;
    int old_x;
    int old_y;
    int next_x;
    int next_y;
    int move_x;
    int move_y;
    int repeat;

    if (g_inn_stair_auto_steps > 0)
    {
        stair_dir = g_inn_stair_auto_dir;
        stair_start_x = g_inn_stair_start_x;
        stair_start_y = g_inn_stair_start_y;
        stair_total_dx = g_inn_stair_target_x - stair_start_x;
        stair_total_dy = g_inn_stair_target_y - stair_start_y;
        old_x = g_inn_world_x;
        old_y = g_inn_world_y;

        repeat = INN_PLAYER_MOVE_REPEAT;
        while (repeat > 0 && (g_inn_world_x != g_inn_stair_target_x || g_inn_world_y != g_inn_stair_target_y))
        {
            next_x = g_inn_world_x;
            next_y = g_inn_world_y;
            if (abs(stair_total_dx) >= abs(stair_total_dy) && stair_total_dx != 0)
            {
                if (abs(g_inn_stair_target_x - g_inn_world_x) <= INN_WALK_SPEED)
                {
                    next_x = g_inn_stair_target_x;
                }
                else if (g_inn_stair_target_x > g_inn_world_x)
                {
                    next_x = g_inn_world_x + INN_WALK_SPEED;
                }
                else
                {
                    next_x = g_inn_world_x - INN_WALK_SPEED;
                }
                next_y = stair_start_y + (next_x - stair_start_x) * stair_total_dy / stair_total_dx;
            }
            else if (stair_total_dy != 0)
            {
                if (abs(g_inn_stair_target_y - g_inn_world_y) <= INN_WALK_RISE)
                {
                    next_y = g_inn_stair_target_y;
                }
                else if (g_inn_stair_target_y > g_inn_world_y)
                {
                    next_y = g_inn_world_y + INN_WALK_RISE;
                }
                else
                {
                    next_y = g_inn_world_y - INN_WALK_RISE;
                }
                next_x = stair_start_x + (next_y - stair_start_y) * stair_total_dx / stair_total_dy;
            }
            else
            {
                next_x = g_inn_stair_target_x;
                next_y = g_inn_stair_target_y;
            }

            move_x = next_x - g_inn_world_x;
            move_y = next_y - g_inn_world_y;
            set_inn_actor_dir_from_delta(move_x, move_y);
            /* 楼梯是场景切换轨道，不受大厅 walk mask 约束，直接沿记录好的楼梯直线移动。 */
            g_inn_world_x = next_x;
            g_inn_world_y = next_y;
            repeat = repeat - 1;
        }
        g_inn_actor_moving = (g_inn_world_x != old_x || g_inn_world_y != old_y);
        if (g_inn_actor_moving)
        {
            if ((g_app.frame & 1) == 0)
            {
                g_inn_actor_frame = (g_inn_actor_frame + 1) % 3;
            }
        }
        else
        {
            g_inn_actor_frame = 0;
            g_inn_stair_auto_steps = 0;
            g_inn_stair_auto_dir = 0;
            g_inn_stair_start_x = 0;
            g_inn_stair_start_y = 0;
        }
        sync_inn_area_from_pos();
        if (g_inn_world_x == g_inn_stair_target_x && g_inn_world_y == g_inn_stair_target_y)
        {
            g_inn_stair_auto_steps = 0;
            g_inn_stair_auto_dir = 0;
            g_inn_stair_start_x = 0;
            g_inn_stair_start_y = 0;
        }
        return;
    }

    if (g_inn_auto_walk_active)
    {
        old_x = g_inn_world_x;
        old_y = g_inn_world_y;
        repeat = INN_PLAYER_MOVE_REPEAT;
        while (repeat > 0 && (g_inn_world_x != g_inn_auto_walk_target_x || g_inn_world_y != g_inn_auto_walk_target_y))
        {
            next_x = g_inn_world_x;
            next_y = g_inn_world_y;
            move_x = 0;
            move_y = 0;

            if (g_inn_auto_walk_target_x > g_inn_world_x)
            {
                move_x = INN_WALK_SPEED;
            }
            else if (g_inn_auto_walk_target_x < g_inn_world_x)
            {
                move_x = -INN_WALK_SPEED;
            }
            if (g_inn_auto_walk_target_y > g_inn_world_y)
            {
                move_y = INN_WALK_RISE;
            }
            else if (g_inn_auto_walk_target_y < g_inn_world_y)
            {
                move_y = -INN_WALK_RISE;
            }
            if (abs(g_inn_auto_walk_target_x - g_inn_world_x) < INN_WALK_SPEED)
            {
                move_x = g_inn_auto_walk_target_x - g_inn_world_x;
            }
            if (abs(g_inn_auto_walk_target_y - g_inn_world_y) < INN_WALK_RISE)
            {
                move_y = g_inn_auto_walk_target_y - g_inn_world_y;
            }

            next_x = next_x + move_x;
            next_y = next_y + move_y;
            set_inn_actor_dir_from_delta(move_x, move_y);

            if (((indoor_room_mode() && room_walkable_world(next_x, next_y)) ||
                 (!indoor_room_mode() && hall_walkable_world(next_x, next_y) && !inn_actor_blocked_by_object(next_x, next_y))))
            {
                g_inn_world_x = next_x;
                g_inn_world_y = next_y;
            }
            else
            {
                if (((indoor_room_mode() && room_walkable_world(next_x, g_inn_world_y)) ||
                     (!indoor_room_mode() && hall_walkable_world(next_x, g_inn_world_y) && !inn_actor_blocked_by_object(next_x, g_inn_world_y))))
                {
                    g_inn_world_x = next_x;
                }
                if (((indoor_room_mode() && room_walkable_world(g_inn_world_x, next_y)) ||
                     (!indoor_room_mode() && hall_walkable_world(g_inn_world_x, next_y) && !inn_actor_blocked_by_object(g_inn_world_x, next_y))))
                {
                    g_inn_world_y = next_y;
                }
            }
            repeat = repeat - 1;
        }

        sync_inn_area_from_pos();
        g_inn_actor_moving = (g_inn_world_x != old_x || g_inn_world_y != old_y);
        if (g_inn_actor_moving)
        {
            if ((g_app.frame & 1) == 0)
            {
                g_inn_actor_frame = (g_inn_actor_frame + 1) % 3;
            }
        }
        else
        {
            g_inn_actor_frame = 0;
        }

        if (g_inn_world_x == g_inn_auto_walk_target_x && g_inn_world_y == g_inn_auto_walk_target_y)
        {
            g_inn_auto_walk_active = 0;
            g_inn_actor_dir = g_inn_auto_walk_final_dir;
            g_inn_actor_frame = 0;
            g_inn_actor_moving = 0;
        }
        return;
    }

    if (indoor_room_mode())
    {
        old_x = g_inn_world_x;
        old_y = g_inn_world_y;
        move_x = 0;
        move_y = 0;
        if (CheckKey(KEY_LEFT))
        {
            move_x = move_x - INN_WALK_SPEED;
            move_y = move_y - INN_WALK_RISE;
        }
        if (CheckKey(KEY_RIGHT))
        {
            move_x = move_x + INN_WALK_SPEED;
            move_y = move_y + INN_WALK_RISE;
        }
        if (CheckKey(KEY_UP))
        {
            move_x = move_x + INN_WALK_SPEED;
            move_y = move_y - INN_WALK_RISE;
        }
        if (CheckKey(KEY_DOWN))
        {
            move_x = move_x - INN_WALK_SPEED;
            move_y = move_y + INN_WALK_RISE;
        }
        set_inn_actor_dir_from_delta(move_x, move_y);
        repeat = INN_PLAYER_MOVE_REPEAT;
        while (repeat > 0)
        {
            next_x = g_inn_world_x + move_x;
            next_y = g_inn_world_y + move_y;
            if (room_walkable_world(next_x, next_y))
            {
                g_inn_world_x = next_x;
                g_inn_world_y = next_y;
            }
            repeat = repeat - 1;
        }

        g_inn_actor_moving = (g_inn_world_x != old_x || g_inn_world_y != old_y);
        if (g_inn_actor_moving)
        {
            if ((g_app.frame & 1) == 0)
            {
                g_inn_actor_frame = (g_inn_actor_frame + 1) % 3;
            }
        }
        else
        {
            g_inn_actor_frame = 0;
        }
        sync_inn_area_from_pos();
        return;
    }

    if (corridor_hub_mode())
    {
        old_x = g_inn_world_x;
        old_y = g_inn_world_y;
        move_x = 0;
        move_y = 0;
        if (CheckKey(KEY_LEFT))
        {
            move_x = move_x - INN_WALK_SPEED;
            move_y = move_y - INN_WALK_RISE;
        }
        if (CheckKey(KEY_RIGHT))
        {
            move_x = move_x + INN_WALK_SPEED;
            move_y = move_y + INN_WALK_RISE;
        }
        if (CheckKey(KEY_UP))
        {
            move_x = move_x + INN_WALK_SPEED;
            move_y = move_y - INN_WALK_RISE;
        }
        if (CheckKey(KEY_DOWN))
        {
            move_x = move_x - INN_WALK_SPEED;
            move_y = move_y + INN_WALK_RISE;
        }
        set_inn_actor_dir_from_delta(move_x, move_y);

        repeat = INN_PLAYER_MOVE_REPEAT;
        while (repeat > 0)
        {
            next_x = g_inn_world_x + move_x;
            next_y = g_inn_world_y + move_y;
            if (hall_walkable_world(next_x, next_y))
            {
                g_inn_world_x = next_x;
                g_inn_world_y = next_y;
            }
            repeat = repeat - 1;
        }

        g_inn_actor_moving = (g_inn_world_x != old_x || g_inn_world_y != old_y);
        if (g_inn_actor_moving)
        {
            if ((g_app.frame & 1) == 0)
            {
                g_inn_actor_frame = (g_inn_actor_frame + 1) % 3;
            }
        }
        else
        {
            g_inn_actor_frame = 0;
        }
        g_inn_area = INN_AREA_CORRIDOR;
        return;
    }

    old_x = g_inn_world_x;
    old_y = g_inn_world_y;
    move_x = 0;
    move_y = 0;
    if (CheckKey(KEY_LEFT))
    {
        move_x = move_x - INN_WALK_SPEED;
        move_y = move_y - INN_WALK_RISE;
    }
    if (CheckKey(KEY_RIGHT))
    {
        move_x = move_x + INN_WALK_SPEED;
        move_y = move_y + INN_WALK_RISE;
    }
    if (CheckKey(KEY_UP))
    {
        move_x = move_x + INN_WALK_SPEED;
        move_y = move_y - INN_WALK_RISE;
    }
    if (CheckKey(KEY_DOWN))
    {
        move_x = move_x - INN_WALK_SPEED;
        move_y = move_y + INN_WALK_RISE;
    }

    set_inn_actor_dir_from_delta(move_x, move_y);

    repeat = INN_PLAYER_MOVE_REPEAT;
    while (repeat > 0)
    {
        next_x = g_inn_world_x + move_x;
        next_y = g_inn_world_y + move_y;
        if (hall_walkable_world(next_x, next_y) && !inn_actor_blocked_by_object(next_x, next_y))
        {
            g_inn_world_x = next_x;
            g_inn_world_y = next_y;
        }
        else
        {
            if (hall_walkable_world(next_x, g_inn_world_y) && !inn_actor_blocked_by_object(next_x, g_inn_world_y))
            {
                g_inn_world_x = next_x;
            }
            if (hall_walkable_world(g_inn_world_x, next_y) && !inn_actor_blocked_by_object(g_inn_world_x, next_y))
            {
                g_inn_world_y = next_y;
            }
        }
        repeat = repeat - 1;
    }

    sync_inn_area_from_pos();
    g_inn_actor_moving = (g_inn_world_x != old_x || g_inn_world_y != old_y);
    if (g_inn_actor_moving)
    {
        if ((g_app.frame & 1) == 0)
        {
            g_inn_actor_frame = (g_inn_actor_frame + 1) % 3;
        }
    }
    else
    {
        g_inn_actor_frame = 0;
    }
}

/* 重置所有剧情进度、对话步骤、物品状态和 NPC 状态 */
void reset_story_progress()
{
    pal_dialog_clear();
    g_intro_anim_key_lock = 0;
    g_story_anim_start_frame = 0;
    g_story_hub_key_lock = 1;
    g_inn_nav_key_lock = 0;
    g_inn_help_toggle_lock = 0;
    g_inn_help_hidden = 1;
    g_inn_scene_transition_lock = 0;
    g_story_idle_frames = 0;
    g_load_slot_sel = 1;
    g_load_slot_key_lock = 0;
    g_load_notice_code = LOAD_NOTICE_NONE;
    g_load_notice_key_lock = 0;
    g_save_notice_code = SAVE_NOTICE_NONE;
    g_save_notice_key_lock = 0;
    g_inn_world_x = INN_ROOM_WORLD_X;
    g_inn_world_y = INN_ROOM_WORLD_Y;
    g_inn_actor_dir = 0;
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    g_inn_stair_auto_steps = 0;
    g_inn_stair_auto_dir = 0;
    g_inn_stair_trigger_lock = 0;
    g_inn_stair_start_x = 0;
    g_inn_stair_start_y = 0;
    g_inn_stair_target_x = 0;
    g_inn_stair_target_y = 0;
    g_inn_auto_walk_active = 0;
    g_inn_auto_walk_target_x = 0;
    g_inn_auto_walk_target_y = 0;
    g_inn_auto_walk_final_dir = 0;
    g_story_flags = 0;
    g_task_items = 0;
    g_task_cash = 0;
    g_last_logged_phase = -999;
    g_logged_source_palspr = 0;
    g_logged_source_palmap = 0;
    g_logged_source_palfbp = 0;
    g_logged_source_palmsg = 0;
    g_logged_source_palscr = 0;
    g_logged_fallback_palmap = 0;
    g_original_music_num = 0;
    g_original_battle_music_num = 0;
    g_original_scene_view_x = 0;
    g_original_scene_view_y = 0;
    g_original_player_sprite_num = 0;
    g_original_party_direction = 0;
    g_original_party_frame = 0;
    g_original_party_count = 0;
    g_original_party_roles[0] = 0;
    g_original_party_roles[1] = 0;
    g_original_party_roles[2] = 0;
    reset_runtime_party_baseline();
    g_original_wait_frames_total = 0;
    g_original_dialog_block_count = 0;
    g_original_dialog_top = 0;
    g_original_dialog_face = 0;
    g_original_dialog_msg_count = 0;
    g_original_dialog_msg_ids[0] = 0;
    g_original_dialog_msg_ids[1] = 0;
    g_original_dialog_msg_ids[2] = 0;
    g_original_dialog_msg_ids[3] = 0;
    g_original_dialog_msg_ids[4] = 0;
    g_original_dialog_msg_ids[5] = 0;
    g_original_dialog_msg_ids[6] = 0;
    g_original_dialog_msg_ids[7] = 0;
    g_original_dialog0_top = 0;
    g_original_dialog0_face = 0;
    g_original_dialog0_msg_count = 0;
    g_original_dialog0_msg_ids[0] = 0;
    g_original_dialog0_msg_ids[1] = 0;
    g_original_dialog0_msg_ids[2] = 0;
    g_original_dialog0_msg_ids[3] = 0;
    g_original_dialog0_msg_ids[4] = 0;
    g_original_dialog0_msg_ids[5] = 0;
    g_original_dialog0_msg_ids[6] = 0;
    g_original_dialog0_msg_ids[7] = 0;
    g_original_dialog1_top = 0;
    g_original_dialog1_face = 0;
    g_original_dialog1_msg_count = 0;
    g_original_dialog1_msg_ids[0] = 0;
    g_original_dialog1_msg_ids[1] = 0;
    g_original_dialog1_msg_ids[2] = 0;
    g_original_dialog1_msg_ids[3] = 0;
    g_original_dialog1_msg_ids[4] = 0;
    g_original_dialog1_msg_ids[5] = 0;
    g_original_dialog1_msg_ids[6] = 0;
    g_original_dialog1_msg_ids[7] = 0;
    g_original_dialog2_top = 0;
    g_original_dialog2_face = 0;
    g_original_dialog2_msg_count = 0;
    g_original_dialog2_msg_ids[0] = 0;
    g_original_dialog2_msg_ids[1] = 0;
    g_original_dialog2_msg_ids[2] = 0;
    g_original_dialog2_msg_ids[3] = 0;
    g_original_dialog2_msg_ids[4] = 0;
    g_original_dialog2_msg_ids[5] = 0;
    g_original_dialog2_msg_ids[6] = 0;
    g_original_dialog2_msg_ids[7] = 0;
    reset_original_scene1_event_state();
    run_inn_script(INN_SCRIPT_ID_RESET);
    sync_all_inn_objects();
}

/* 进入客栈自由探索模式（phase=5，带淡入） */
void enter_inn_hub()
{
    g_app.branch_fade = 15;
    g_story_hub_key_lock = 1;
    g_inn_help_toggle_lock = 1;
    g_app.phase = PHASE_INN_HUB;
}

/* 触发下一段剧情（根据位置和进度选择房间/大厅/送菜脚本） */
void start_next_inn_story()
{
    char line[64];

    if (!player_can_trigger_story())
    {
        return;
    }
    sprintf(line, "story-trigger area=%d target=%d", g_inn_area, current_trigger_target_idx());
    log_line(line);
    run_current_scene_trigger_script_if_any();
}

int story_segment_phase(int segment)
{
    if (segment >= INN_SEGMENT_NUDGE && segment <= INN_SEGMENT_LINGER)
    {
        return PHASE_STORY_NUDGE + segment;
    }
    return -1;
}

int story_segment_last_step(int segment)
{
    if (segment == INN_SEGMENT_NUDGE) return STORY_NUDGE_PAGES - 1;
    if (segment == INN_SEGMENT_HALL) return STORY_HALL_PAGES - 1;
    if (segment == INN_SEGMENT_TASK) return STORY_TASK_PAGES - 1;
    if (segment == INN_SEGMENT_SERVE) return serve_flow_last_page();
    if (segment == INN_SEGMENT_DRUNK) return STORY_DRUNK_PAGES - 1;
    if (segment == INN_SEGMENT_SHRIMP) return STORY_SHRIMP_PAGES - 1;
    if (segment == INN_SEGMENT_LINGER) return STORY_LINGER_PAGES - 1;
    return -1;
}

int current_story_phase_segment()
{
    if (g_app.phase >= PHASE_STORY_NUDGE && g_app.phase <= PHASE_STORY_LINGER)
    {
        return g_app.phase - PHASE_STORY_NUDGE;
    }
    return -1;
}

int finish_script_for_phase(int phase)
{
    if (phase >= PHASE_STORY_HALL && phase <= PHASE_STORY_LINGER)
    {
        return INN_SCRIPT_ID_FINISH_HALL + (phase - PHASE_STORY_HALL);
    }
    return PAL_SCRIPT_NONE;
}

/* 启动送菜任务流程（根据已完成阶段设置起始步骤） */
void start_serve_flow()
{
    int start_step;
    char line[48];

    if (serve_flow_stage() <= 0)
    {
        start_step = 0;
    }
    else if (serve_flow_stage() == 1)
    {
        start_step = 1;
    }
    else if (serve_flow_stage() == 2)
    {
        start_step = 2;
    }
    else
    {
        start_step = 10;
    }

    sprintf(line, "serve-flow start=%d", start_step);
    log_line(line);
    pal_dialog_begin_segment_state(INN_SEGMENT_SERVE,
        story_segment_phase(INN_SEGMENT_SERVE),
        story_segment_last_step(INN_SEGMENT_SERVE),
        start_step, 0);
}

/* 获取送菜任务的当前阶段（0=接任务 1=送酒菜 2=送隔壁 3=偷听后下楼） */
int serve_flow_stage()
{
    if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
    {
        return 0;
    }
    if (!story_flag(STORY_FLAG_SERVE_LEADER_DONE))
    {
        return 1;
    }
    if (!story_flag(STORY_FLAG_SERVE_ROOM_DONE))
    {
        return 2;
    }
    return 3;
}

/* 获取送菜任务流程的最后一页步数（根据当前阶段确定） */
int serve_flow_last_page()
{
    if (serve_flow_stage() <= 0)
    {
        return 0;
    }
    if (serve_flow_stage() == 1)
    {
        return 1;
    }
    if (serve_flow_stage() == 2)
    {
        return 9;
    }
    return 10;
}

/* 启动指定剧情片段（设置步骤、按键锁并切换 phase） */
void start_story_segment(int segment)
{
    int phase;

    if (segment == INN_SEGMENT_SERVE)
    {
        start_serve_flow();
        return;
    }

    phase = story_segment_phase(segment);
    if (phase < 0)
    {
        return;
    }
    pal_dialog_begin_segment(segment, phase, story_segment_last_step(segment));
    if (segment == INN_SEGMENT_DRUNK)
    {
        g_pal_dialog.render_mode = PAL_DIALOG_RENDER_IN_PLACE;
        g_pal_dialog.variant = 0;
    }
}

/* 结束当前剧情阶段：执行对应完成脚本然后回到客栈探索模式 */
void finish_current_story_phase()
{
    int phase;
    int script_id;

    pal_dialog_clear();
    phase = g_app.phase;
    script_id = finish_script_for_phase(phase);
    if (script_id != PAL_SCRIPT_NONE)
    {
        run_inn_script(script_id);
    }
    if (phase == PHASE_STORY_TASK)
    {
        begin_aunt_descend_to_kitchen();
    }
    enter_inn_hub();
}

/* 结束客房内的临时对白，回到当前房间探索。 */
void finish_guest_room_dialog()
{
    pal_dialog_clear();
    g_story_hub_key_lock = 1;
    g_app.phase = PHASE_INN_HUB;
}

int start_indoor_serve_target_story_if_any()
{
    int target;

    target = current_trigger_target_idx();
    if (current_scene_trigger_script_id() == INN_SCRIPT_ID_TRIGGER_STORAGE)
    {
        if (target == 0 && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) &&
            !story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))
        {
            log_line("room-target segment=serve-leader");
            start_story_segment(INN_SEGMENT_SERVE);
            return 1;
        }
        return 0;
    }
    if (current_scene_trigger_script_id() == INN_SCRIPT_ID_TRIGGER_AUNT)
    {
        if (target == 2 && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) &&
            story_flag(STORY_FLAG_SERVE_LEADER_DONE) && !story_flag(STORY_FLAG_SERVE_DONE))
        {
            log_line("room-target segment=serve-room");
            start_story_segment(INN_SEGMENT_SERVE);
            return 1;
        }
    }
    return 0;
}

int start_hall_target_story_if_any()
{
    int target;

    if (current_scene_trigger_script_id() != INN_SCRIPT_ID_TRIGGER_HALL)
    {
        return 0;
    }
    target = current_trigger_target_idx();
    if (target == 17 && story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_DRUNK_DONE))
    {
        log_line("hall-target segment=drunk");
        set_story_flag(STORY_FLAG_DRUNK_DONE, 1);
        start_story_segment(INN_SEGMENT_DRUNK);
        return 1;
    }
    if (target == 18 && story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_DRUNK_DONE) && !story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        log_line("hall-target segment=shrimp");
        set_story_flag(STORY_FLAG_SHRIMP_DONE, 1);
        start_story_segment(INN_SEGMENT_SHRIMP);
        return 1;
    }
    if (target == 19 && story_flag(STORY_FLAG_SHRIMP_DONE) && !story_flag(STORY_FLAG_LINGER_DONE))
    {
        log_line("hall-target segment=linger");
        set_story_flag(STORY_FLAG_LINGER_DONE, 1);
        start_story_segment(INN_SEGMENT_LINGER);
        return 1;
    }
    return 0;
}

void run_current_scene_trigger_script_if_any()
{
    char line[64];

    if (current_scene_trigger_script_id() != PAL_SCRIPT_NONE)
    {
        if (start_indoor_serve_target_story_if_any())
        {
            return;
        }
        if (start_hall_target_story_if_any())
        {
            return;
        }
        sprintf(line, "scene-trigger script=%d area=%d", current_scene_trigger_script_id(), g_inn_area);
        log_line(line);
        run_inn_script(current_scene_trigger_script_id());
    }
}

void begin_drunk_repeat_dialog()
{
    log_line("drunk-repeat start");
    pal_dialog_begin_segment_state(INN_SEGMENT_DRUNK,
        story_segment_phase(INN_SEGMENT_DRUNK),
        story_segment_last_step(INN_SEGMENT_DRUNK),
        1, 1);
    g_pal_dialog.render_mode = PAL_DIALOG_RENDER_IN_PLACE;
}

/* 根据剧情进度和 NPC 状态确定当前大厅场景应使用的预烘焙帧号 */
int current_inn_hall_frame()
{
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        return STORY_HUB_HALL_FRAME;
    }
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return STORY_HUB_HALL_REWARD_CLEAN_FRAME;
    }
    if (inn_object_visible(INN_OBJECT_DRUNK))
    {
        return STORY_HUB_DRUNK_DOOR_CLEAN_FRAME;
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        return STORY_HUB_TASK_FINAL_FRAME;
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return STORY_HUB_SERVE_FINAL_FRAME;
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return STORY_HUB_SHRIMP_AUNT_CLEAN_FRAME;
    }
    if (inn_object_visible(INN_OBJECT_FOOD_LACKEY) && inn_object_dir(INN_OBJECT_FOOD_LACKEY) == 0)
    {
        return STORY_HUB_LINGER_FOOD_CLEAN_FRAME;
    }
    if (inn_object_visible(INN_OBJECT_LACKEY) && inn_object_dir(INN_OBJECT_LACKEY) == 0)
    {
        return STORY_HUB_LINGER_LACKEY_CLEAN_FRAME;
    }
    if (inn_object_visible(INN_OBJECT_LEADER))
    {
        return STORY_HUB_LINGER_LEADER_CLEAN_FRAME;
    }
    if (inn_object_visible(INN_OBJECT_AUNT))
    {
        return STORY_HUB_SHRIMP_AUNT_CLEAN_FRAME;
    }
    return STORY_HUB_HALL_REWARD_CLEAN_FRAME;
}

/* 绘制客栈交互界面：背景、主角、NPC、UI 提示等 */
void draw_inn_interact_screen()
{
    
    if (room_hub_mode())
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("房间");
        if (!story_flag(STORY_FLAG_NUDGE_DONE))
        {
            draw_story_hint_box("去床边", "发现暗道");
        }
        else
        {
            draw_story_hint_box("走到房门口", "去外面看看");
        }
    }
    else if (storage_room_mode())
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("客房一");
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            draw_story_hint_box("靠近头领", "送酒菜");
        }
        else
        {
            draw_story_hint_box("走到客房一门口", "回二楼走廊");
        }
    }
    else if (aunt_room_mode())
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("客房二");
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            draw_story_hint_box("往里走", "送进房里");
        }
        else
        {
            draw_story_hint_box("靠近随从", "回二楼");
        }
    }
    else if (player_room_mode())
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("李逍遥卧室");
        draw_story_hint_box("走到卧室门口", "回客栈大厅");
    }
    else if (kitchen_room_mode())
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        if (story_flag(STORY_FLAG_SERVE_TABLE_READY) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            draw_kitchen_serve_sprite();
        }
        draw_inn_actor();
        draw_inn_area_badge("厨房");
        if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            draw_story_hint_box("走到厨房门口", "回客栈大厅");
        }
        else if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
        {
            draw_story_hint_box("靠近大娘", "先赶乞丐");
        }
        else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
        {
            draw_story_hint_box("靠近大娘", "听她吩咐");
        }
        else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            draw_story_hint_box("走到桌边按回车", "端起酒菜");
        }
        else if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            draw_story_hint_box("走到门口", "送上二楼");
        }
        else
        {
            draw_story_hint_box("走到厨房门口", "回客栈大厅");
        }
    }
    else if (outside_mode())
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("客栈外");
        draw_story_hint_box("方向键走动", "回门口进店");
    }
    else if (corridor_hub_mode())
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅入口");
        draw_story_hint_box("走到楼梯口", "触发剧情");
    }
    else if (g_inn_area == INN_AREA_STAIRS)
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("楼梯口");
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            draw_story_hint_box("走到楼梯口", "去大厅");
        }
        else if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            draw_story_hint_box("走到楼梯口", "婶婶在等");
        }
        else if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
            {
                draw_story_hint_box("走到门口", "回车对话");
            }
            else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                draw_story_hint_box("去厨房", "先找大娘");
            }
            else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
            {
                draw_story_hint_box("去厨房", "先端酒菜");
            }
            else
            {
                draw_story_hint_box("上二楼", "送酒菜");
            }
        }
        else
        {
            draw_story_hint_box("客栈走动", "楼上忙完");
        }
    }
    else if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("走到大厅里按回车", "招呼客人");
    }
        else if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            draw_hall_pan_background();
            draw_inn_walkable_overlay();
            draw_inn_actor();
            draw_inn_area_badge("大厅");
            draw_story_hint_box("走到李大娘身边按回车", "她在门口等你");
        }
        else if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            draw_hall_pan_background();
            draw_inn_walkable_overlay();
            draw_inn_actor();
            draw_inn_area_badge("大厅");
            if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
            {
                draw_story_hint_box("靠近道士", "先赶乞丐");
            }
            else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                draw_story_hint_box("去找大娘", "听她交代");
            }
            else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
            {
                draw_story_hint_box("去找大娘", "端起酒菜");
            }
            else
            {
                draw_story_hint_box("上二楼", "送酒对话");
            }
        }
    else if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("靠近门口", "去看看");
    }
    else if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("走到大厅里按回车", "回去应声");
    }
    else if (!story_flag(STORY_FLAG_LINGER_DONE))
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("走到门口", "离开客栈");
    }
    else
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("客栈走动", "按B退出");
    }
    draw_task_state_box();
    draw_autoscript_objects();
    draw_inn_trigger_box();
    draw_inn_trigger_debug_box();
    draw_inn_compass();
}

/* 绘制屏幕覆盖层（预留空函数） */
void draw_overlay()
{
}

/* 在屏幕缓冲区写入单个像素（4bpp 打包格式，奇偶半字节） */
void put_screen_pixel(int x, int y, int color)
{
    int idx;
    int oldv;

    idx = y * (SCREEN_W / 2) + (x >> 1);
    oldv = g_screen_buf[idx] & 255;
    if (x & 1)
    {
        g_screen_buf[idx] = (oldv & 0xF0) | (color & 15);
    }
    else
    {
        g_screen_buf[idx] = ((color & 15) << 4) | (oldv & 15);
    }
}

/* 在屏幕缓冲区填充矩形区域（带边界裁剪） */
void fill_screen_rect(int x0, int y0, int x1, int y1, int color)
{
    int x;
    int y;

    if (x0 < 0)
    {
        x0 = 0;
    }
    if (y0 < 0)
    {
        y0 = 0;
    }
    if (x1 >= SCREEN_W)
    {
        x1 = SCREEN_W - 1;
    }
    if (y1 >= SCREEN_H)
    {
        y1 = SCREEN_H - 1;
    }
    if (x0 > x1 || y0 > y1)
    {
        return;
    }

    for (y = y0; y <= y1; y++)
    {
        for (x = x0; x <= x1; x++)
        {
            put_screen_pixel(x, y, color);
        }
    }
}

void fill_screen_diamond(int cx, int cy, int radius_x, int radius_y, int color)
{
    int dy;
    int span;
    int x;
    int y;
    int old_color;

    color = color;

    if (radius_x <= 0 || radius_y <= 0)
    {
        if (cx >= 0 && cx < SCREEN_W && cy >= 0 && cy < SCREEN_H)
        {
            old_color = get_packed_pixel(g_screen_buf, SCREEN_STRIDE, cx, cy);
            put_screen_pixel(cx, cy, old_color * 4 / 5);
        }
        return;
    }
    for (dy = -radius_y; dy <= radius_y; dy++)
    {
        span = radius_x - (abs(dy) * radius_x + radius_y - 1) / radius_y;
        if (span < 0)
        {
            span = 0;
        }
        y = cy + dy;
        if (y < 0 || y >= SCREEN_H)
        {
            continue;
        }
        for (x = cx - span; x <= cx + span; x++)
        {
            if (x < 0 || x >= SCREEN_W)
            {
                continue;
            }
            old_color = get_packed_pixel(g_screen_buf, SCREEN_STRIDE, x, y);
            put_screen_pixel(x, y, old_color * 4 / 5);
        }
    }
}

/* 对颜色值应用当前全局淡入淡出级别（向白色渐变） */
int apply_fade(int color)
{
    return color + ((15 - color) * g_app.fade_level) / 15;
}

/* 用指定颜色（0-15）清空整个屏幕缓冲区 */
void clear_screen_buf(int color)
{
    int i;
    int packed;

    packed = ((color & 15) << 4) | (color & 15);
    for (i = 0; i < SCREEN_W * SCREEN_H / 2; i++)
    {
        g_screen_buf[i] = packed;
    }
}

/* 计算文本的像素宽度（ASCII 6px，中文 12px） */
int text_char_len_width(char *text, int idx, int *char_width)
{
    int c0;

    c0 = text[idx] & 255;
    if (c0 < 0x80)
    {
        *char_width = 6;
        return 1;
    }

    if ((c0 & 0xE0) == 0xC0 && text[idx + 1] && ((text[idx + 1] & 255) & 0xC0) == 0x80)
    {
        *char_width = 12;
        return 2;
    }
    if ((c0 & 0xF0) == 0xE0 && text[idx + 1] && text[idx + 2] &&
        ((text[idx + 1] & 255) & 0xC0) == 0x80 && ((text[idx + 2] & 255) & 0xC0) == 0x80)
    {
        *char_width = 12;
        return 3;
    }
    if ((c0 & 0xF8) == 0xF0 && text[idx + 1] && text[idx + 2] && text[idx + 3] &&
        ((text[idx + 1] & 255) & 0xC0) == 0x80 &&
        ((text[idx + 2] & 255) & 0xC0) == 0x80 &&
        ((text[idx + 3] & 255) & 0xC0) == 0x80)
    {
        *char_width = 12;
        return 4;
    }

    if (text[idx + 1])
    {
        *char_width = 12;
        return 2;
    }

    *char_width = 12;
    return 1;
}

int text_width_small(char *text)
{
    int i;
    int width;
    int char_len;
    int char_width;

    i = 0;
    width = 0;
    while (text[i])
    {
        char_len = text_char_len_width(text, i, &char_width);
        width = width + char_width;
        i = i + char_len;
    }

    return width;
}

/* 计算对白文本的像素宽度（同 text_width_small） */
int text_width_dialog(char *text)
{
    return text_width_small(text);
}

/* 在行宽度限制下将文本追加到目标缓冲区，返回已消耗的源字节数 */
int append_dialog_wrapped(char *dst, int dst_size, int *width, char *src, int max_width)
{
    int src_i;
    int dst_i;
    int char_len;
    int char_width;
    int j;

    src_i = 0;
    dst_i = 0;
    while (dst[dst_i])
    {
        dst_i = dst_i + 1;
    }

    while (src && src[src_i])
    {
        char_len = text_char_len_width(src, src_i, &char_width);

        if (*width > 0 && *width + char_width > max_width)
        {
            return src_i;
        }
        if (dst_i + char_len >= dst_size)
        {
            break;
        }

        for (j = 0; j < char_len; j++)
        {
            dst[dst_i] = src[src_i + j];
            dst_i = dst_i + 1;
        }

        *width = *width + char_width;
        src_i = src_i + char_len;
    }

    dst[dst_i] = 0;
    return src_i;
}

/* 将多段对白文本（说话人+4行内容）按宽度限制排版为最多 5 行 */
int build_dialog_lines(char lines[5][80], char *speaker, char *line0, char *line1, char *line2, char *line3, int max_width, int keep_source_breaks)
{
    char *segments[5];
    int force_break[5];
    int seg_count;
    int line_idx;
    int width;
    int i;
    int consumed;
    char *segment;
    char *next_segment;

    /* 对白统一按每行 9 个汉字宽度排。 */
    max_width = 9 * 12;

    segments[0] = speaker;
    force_break[0] = 0;
    segments[1] = line0;
    force_break[1] = keep_source_breaks;
    segments[2] = line1;
    force_break[2] = keep_source_breaks;
    segments[3] = line2;
    force_break[3] = keep_source_breaks;
    segments[4] = line3;
    force_break[4] = keep_source_breaks;
    seg_count = 5;

    for (i = 0; i < 5; i++)
    {
        lines[i][0] = 0;
    }

    line_idx = 0;
    width = 0;
    for (i = 0; i < seg_count && line_idx < 5; i++)
    {
        segment = segments[i];
        while (segment && segment[0] && line_idx < 5)
        {
            consumed = append_dialog_wrapped(lines[line_idx], 80, &width, segment, max_width);
            if (consumed <= 0)
            {
                if (line_idx >= 4)
                {
                    break;
                }
                line_idx = line_idx + 1;
                width = text_width_dialog(lines[line_idx]);
                continue;
            }
            segment = segment + consumed;
            if (segment[0])
            {
                if (line_idx >= 4)
                {
                    break;
                }
                line_idx = line_idx + 1;
                width = 0;
            }
        }
        if (line_idx >= 4 && segment && segment[0])
        {
            break;
        }
        if (force_break[i])
        {
            next_segment = 0;
            if (i + 1 < seg_count)
            {
                next_segment = segments[i + 1];
            }
            if (next_segment)
            {
                if (next_segment[0])
                {
                    if (line_idx < 4)
                    {
                        line_idx = line_idx + 1;
                        width = 0;
                    }
                }
            }
        }
    }

    for (i = 4; i >= 0; i--)
    {
        if (lines[i][0])
        {
            return i + 1;
        }
    }
    return 0;
}

/* 渲染文本并捕获为单色遮罩位图（用于后续着色绘制） */
void capture_text_small_mask(char *dst, int width, char *text, int color)
{
    int scratch_x;
    int scratch_y;
    int actual_width;
    int x;
    int y;

    scratch_x = 0;
    scratch_y = 0;
    actual_width = text_width_small(text);
    if (actual_width <= 0)
    {
        return;
    }
    if (actual_width > width)
    {
        actual_width = width;
    }

    GetBlock(scratch_x, scratch_y, width, MENU_FONT_H, 1, g_menu_mask_capture_bg);
    SetFgColor(15);
    Box(scratch_x, scratch_y, scratch_x + width - 1, scratch_y + MENU_FONT_H - 1, 1, 1);
    SetBgColor(15);
    SetFgColor(color);
    TextOut(scratch_x, scratch_y, text, 0x01);

    for (y = 0; y < MENU_FONT_H; y++)
    {
        for (x = 0; x < width; x++)
        {
            dst[y * width + x] = 0;
            if (x < actual_width && GetPoint(scratch_x + x, scratch_y + y) == color)
            {
                dst[y * width + x] = 1;
            }
        }
    }
    WriteBlock(scratch_x, scratch_y, width, MENU_FONT_H, 1, g_menu_mask_capture_bg);
}

/* 将预渲染的文本遮罩以指定颜色绘制到屏幕缓冲区 */
void blit_text_small_mask(int dx, int dy, char *mask, int width, int color)
{
    int x;
    int y;

    for (y = 0; y < MENU_FONT_H; y++)
    {
        for (x = 0; x < width; x++)
        {
            if (mask[y * width + x])
            {
                put_screen_pixel(dx + x, dy + y, color);
            }
        }
    }
}

/* 菜单现已改为直接 TextOut，保留空函数以避免改动初始化路径。 */
void prepare_menu_masks()
{
}

/* 读取指定 slot 的 .rpg 头部（saved_times/view_x/view_y/party/scene/palette）。 */
int read_save_header(int slot, struct SaveHeader *header)
{
    LAVA_FILE_HANDLE fp;
    char filename[24];
    char buf[12];
    int i;
    int c;

    sprintf(filename, "SAVES/%d.rpg", slot);
    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        return -1;
    }

    for (i = 0; i < 12; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }
        buf[i] = c;
    }
    fclose(fp);

    header->slot = slot;
    header->saved_times = read_u16_le(buf + 0);
    header->view_x = read_u16_le(buf + 2);
    header->view_y = read_u16_le(buf + 4);
    header->party_members = read_u16_le(buf + 6);
    header->scene_num = read_u16_le(buf + 8);
    header->palette_offset = read_u16_le(buf + 10);
    return 0;
}

#define LAVAX_SAVE_MAGIC 0x5856 /* "VX" */
#define LAVAX_SAVE_VERSION 1

int g_save_counter[6];

int get_save_counter(int slot)
{
    char filename[24];
    LAVA_FILE_HANDLE fp;
    struct SaveHeader header;

    sprintf(filename, "SAVES/%d.rpg", slot);
    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        return 0;
    }
    fclose(fp);
    if (read_save_header(slot, &header) != 0)
    {
        return 0;
    }
    return header.saved_times;
}

int current_save_scene_num()
{
    if (g_inn_area == INN_AREA_OUTSIDE)
    {
        return 4;
    }
    if (g_inn_area == INN_AREA_HALL || g_inn_area == INN_AREA_STAIRS || g_inn_area == INN_AREA_CORRIDOR)
    {
        return 3;
    }
    if (g_inn_area == INN_AREA_AUNT_ROOM)
    {
        return 2;
    }
    return 1;
}

int save_game(int slot)
{
    char filename[24];
    LAVA_FILE_HANDLE fp;
    char buf[256];
    int scene_idx;
    int saved_times;
    int view_x;
    int view_y;
    int scene_num;
    int i;
    int pos;

    scene_idx = current_scene_idx();
    if (scene_idx < 0)
    {
        return -1;
    }
    scene_num = current_save_scene_num();

    saved_times = get_save_counter(slot) + 1;
    view_x = g_inn_world_x - 160;
    view_y = g_inn_world_y - 112;

    MakeDir("SAVES");

    sprintf(filename, "SAVES/%d.rpg", slot);
    fp = fopen(filename, "wb");
    if (fp == 0)
    {
        return -1;
    }

    for (i = 0; i < 256; i++)
    {
        buf[i] = 0;
    }

    write_u16_le(buf + 0, saved_times);
    write_u16_le(buf + 2, view_x);
    write_u16_le(buf + 4, view_y);
    write_u16_le(buf + 6, g_runtime_party_count);
    write_u16_le(buf + 8, scene_num);
    write_u16_le(buf + 10, 0);

    fwrite(buf, 1, 12, fp);

    pos = 12;
    write_u16_le(buf + 0, LAVAX_SAVE_MAGIC);
    write_u16_le(buf + 2, LAVAX_SAVE_VERSION);
    fwrite(buf, 1, 4, fp);
    pos = 4;

    write_u16_le(buf + 0, g_story_flags);
    write_u16_le(buf + 2, g_task_items);
    write_u16_le(buf + 4, g_task_cash);
    write_u16_le(buf + 6, g_inn_area);
    write_u16_le(buf + 8, g_inn_actor_dir);
    write_u16_le(buf + 10, g_inn_actor_frame);
    fwrite(buf, 1, 12, fp);

    write_u16_le(buf + 0, g_app.menu_sel);
    write_u16_le(buf + 2, g_inn_help_hidden);
    fwrite(buf, 1, 4, fp);

    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        write_u16_le(buf + 0, INN_OBJ(i).visible);
        write_u16_le(buf + 2, INN_OBJ(i).direction);
        write_u16_le(buf + 4, INN_OBJ(i).x);
        write_u16_le(buf + 6, INN_OBJ(i).y);
        fwrite(buf, 1, 8, fp);
    }

    fclose(fp);

    g_save_counter[slot] = saved_times;
    return 0;
}

int read_lavax_extension(LAVA_FILE_HANDLE fp)
{
    char buf[256];
    int magic;
    int version;
    int i;
    int c;
    int obj_visible;
    int obj_dir;
    int obj_x;
    int obj_y;

    for (i = 0; i < 4; i++)
    {
        c = getc(fp);
        if (c < 0) return -1;
        buf[i] = c;
    }
    magic = read_u16_le(buf);
    version = read_u16_le(buf + 2);
    if (magic != LAVAX_SAVE_MAGIC)
    {
        return -1;
    }
    if (version > LAVAX_SAVE_VERSION)
    {
        return -1;
    }

    for (i = 0; i < 12; i++)
    {
        c = getc(fp);
        if (c < 0) return -1;
        buf[i] = c;
    }
    g_story_flags = read_u16_le(buf + 0);
    g_task_items = read_u16_le(buf + 2);
    g_task_cash = read_u16_le(buf + 4);
    g_inn_area = read_u16_le(buf + 6);
    g_inn_actor_dir = read_u16_le(buf + 8);
    g_inn_actor_frame = read_u16_le(buf + 10);

    for (i = 0; i < 4; i++)
    {
        c = getc(fp);
        if (c < 0) return -1;
        buf[i] = c;
    }
    g_app.menu_sel = read_u16_le(buf + 0);
    g_inn_help_hidden = read_u16_le(buf + 2);

    for (i = 0; i < INN_OBJECT_COUNT; i++)
    {
        int j;
        for (j = 0; j < 8; j++)
        {
            c = getc(fp);
            if (c < 0) return -1;
            buf[j] = c;
        }
        obj_visible = read_u16_le(buf + 0);
        obj_dir = read_u16_le(buf + 2);
        obj_x = read_u16_le(buf + 4);
        obj_y = read_u16_le(buf + 6);
        INN_OBJ(i).visible = obj_visible;
        INN_OBJ(i).direction = obj_dir;
        INN_OBJ(i).x = obj_x;
        INN_OBJ(i).y = obj_y;
    }

    return 0;
}

int load_game_full(int slot)
{
    char filename[24];
    LAVA_FILE_HANDLE fp;
    struct SaveHeader header;
    int scene_idx;
    int result;

    if (read_save_header(slot, &header) != 0)
    {
        return -1;
    }

    reset_story_progress();
    g_app.branch_fade = 15;
    g_inn_stair_auto_steps = 0;
    g_inn_stair_auto_dir = 0;
    g_inn_stair_trigger_lock = 0;
    g_inn_stair_start_x = 0;
    g_inn_stair_start_y = 0;
    g_inn_stair_target_x = 0;
    g_inn_stair_target_y = 0;
    g_inn_auto_walk_active = 0;
    g_inn_auto_walk_target_x = 0;
    g_inn_auto_walk_target_y = 0;
    g_inn_auto_walk_final_dir = 0;

    scene_idx = pal_find_save_scene(header.scene_num, header.view_x, header.view_y);
    if (scene_idx < 0)
    {
        return -2;
    }

    g_runtime_party_count = header.party_members;
    if (g_runtime_party_count <= 0) g_runtime_party_count = 1;
    if (g_runtime_party_count > 3) g_runtime_party_count = 3;
    g_runtime_party_roles[0] = 0;
    g_runtime_party_roles[1] = 0;
    g_runtime_party_roles[2] = 0;

    g_inn_world_x = header.view_x + 160;
    g_inn_world_y = header.view_y + 112;

    sprintf(filename, "SAVES/%d.rpg", slot);
    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        return -1;
    }
    fseek(fp, 12, 0);
    result = read_lavax_extension(fp);
    fclose(fp);

    if (result != 0)
    {
        if (header.scene_num == 1)
        {
            set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        }
        else if (header.scene_num == 2)
        {
            set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        }
        else if (header.scene_num == 3)
        {
            set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
            set_story_flag(STORY_FLAG_HALL_DONE, 1);
            set_story_flag(STORY_FLAG_TASK_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_PROMPT_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_LEADER_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_ROOM_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_DONE, 1);
            set_story_flag(STORY_FLAG_DRUNK_DONE, 1);
            set_story_flag(STORY_FLAG_SHRIMP_DONE, 1);
            set_story_flag(STORY_FLAG_LINGER_DONE, 1);
        }
        else if (header.scene_num == 4)
        {
            set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
            set_story_flag(STORY_FLAG_HALL_DONE, 1);
            set_story_flag(STORY_FLAG_TASK_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_PROMPT_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_LEADER_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_ROOM_DONE, 1);
            set_story_flag(STORY_FLAG_SERVE_DONE, 1);
            set_story_flag(STORY_FLAG_DRUNK_DONE, 1);
            set_story_flag(STORY_FLAG_SHRIMP_DONE, 1);
        }

        g_inn_area = g_pal_scenes[scene_idx].area;
    }

    if (g_pal_scenes[scene_idx].walk_domain == PAL_SCENE_WALK_ROOM)
    {
        if (!room_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = g_pal_scenes[scene_idx].fallback_world_x;
            g_inn_world_y = g_pal_scenes[scene_idx].fallback_world_y;
        }
    }
    else
    {
        if (!hall_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = g_pal_scenes[scene_idx].fallback_world_x;
            g_inn_world_y = g_pal_scenes[scene_idx].fallback_world_y;
        }
    }

    sync_all_inn_objects();
    enter_inn_hub();
    return 0;
}
int save_header_supported(struct SaveHeader LAVAX_INREF header)
{
    return pal_find_save_scene(header.scene_num, header.view_x, header.view_y) >= 0;
}

/* 进入旧档提示页；当前只在无旧档或超出支持范围时使用。 */
void set_load_notice(int code)
{
    if (code == LOAD_NOTICE_NO_SAVE)
    {
        log_line("load save: selected slot missing");
    }
    else if (code == LOAD_NOTICE_NO_COMPAT)
    {
        log_line("load save: no compatible guesthouse save");
    }
    g_load_notice_code = code;
    g_load_notice_key_lock = 1;
    g_app.phase = PHASE_LOAD_NOTICE;
}

/* 把兼容旧档映射到当前最小客栈运行时：优先恢复房间/大厅位置，不尝试完整脚本上下文。 */
int apply_compatible_save(struct SaveHeader LAVAX_INREF header)
{
    int scene_idx;

    reset_story_progress();
    g_app.branch_fade = 15;
    g_inn_actor_dir = 0;
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    g_inn_stair_auto_steps = 0;
    g_inn_stair_auto_dir = 0;
    g_inn_stair_trigger_lock = 0;
    g_inn_stair_start_x = 0;
    g_inn_stair_start_y = 0;
    g_inn_stair_target_x = 0;
    g_inn_stair_target_y = 0;

    scene_idx = pal_find_save_scene(header.scene_num, header.view_x, header.view_y);
    if (scene_idx < 0)
    {
        return -1;
    }

    if (header.scene_num == 1)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
    }
    else if (header.scene_num == 2)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
    }
    else if (header.scene_num == 3)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        set_story_flag(STORY_FLAG_HALL_DONE, 1);
        set_story_flag(STORY_FLAG_TASK_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_PROMPT_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_LEADER_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_ROOM_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_DONE, 1);
        set_story_flag(STORY_FLAG_DRUNK_DONE, 1);
        set_story_flag(STORY_FLAG_SHRIMP_DONE, 1);
        set_story_flag(STORY_FLAG_LINGER_DONE, 1);
    }
    else if (header.scene_num == 4)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        set_story_flag(STORY_FLAG_HALL_DONE, 1);
        set_story_flag(STORY_FLAG_TASK_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_PROMPT_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_LEADER_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_ROOM_DONE, 1);
        set_story_flag(STORY_FLAG_SERVE_DONE, 1);
        set_story_flag(STORY_FLAG_DRUNK_DONE, 1);
        set_story_flag(STORY_FLAG_SHRIMP_DONE, 1);
    }
    else
    {
        return -1;
    }

    g_runtime_party_count = header.party_members;
    if (g_runtime_party_count <= 0)
    {
        g_runtime_party_count = 1;
    }
    if (g_runtime_party_count > 3)
    {
        g_runtime_party_count = 3;
    }
    g_runtime_party_roles[0] = 0;
    g_runtime_party_roles[1] = 0;
    g_runtime_party_roles[2] = 0;

    g_inn_area = g_pal_scenes[scene_idx].area;
    g_inn_world_x = header.view_x + 160;
    g_inn_world_y = header.view_y + 112;
    if (g_pal_scenes[scene_idx].walk_domain == PAL_SCENE_WALK_ROOM)
    {
        if (!room_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = g_pal_scenes[scene_idx].fallback_world_x;
            g_inn_world_y = g_pal_scenes[scene_idx].fallback_world_y;
        }
    }
    else
    {
        if (!hall_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = g_pal_scenes[scene_idx].fallback_world_x;
            g_inn_world_y = g_pal_scenes[scene_idx].fallback_world_y;
        }
    }
    if (header.scene_num == 3)
    {
        sync_inn_area_from_pos();
        if (g_inn_area != INN_AREA_HALL && g_inn_area != INN_AREA_STAIRS)
        {
            g_inn_area = INN_AREA_HALL;
        }
    }

    sync_all_inn_objects();
    enter_inn_hub();
    return 0;
}

/* 读取指定记录槽位：文件缺失返回 -1，不在当前支持范围内返回 -2。 */
int load_selected_save_slot(int slot)
{
    int result;
    char line[64];

    sprintf(line, "load save: slot=%d", slot);
    log_line(line);

    result = load_game_full(slot);
    if (result == 0)
    {
        return 0;
    }
    return result;
}

/* 绘制旧档记录槽位菜单：按原版保留 5 个记录位，并显示各槽位的 saved_times。 */
void draw_load_slot_screen()
{
    struct SaveHeader header;
    char times_line[16];
    char *label;
    int slot;
    int times;
    int y0;
    int times_x;
    int selected_color;

    if (ensure_menu_bg_loaded() != 0)
    {
        clear_screen_buf(15);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
        return;
    }
    copy_packed_screen(g_chunk_buf);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);

    selected_color = load_slot_selected_color();
    for (slot = 1; slot <= 5; slot++)
    {
        y0 = 4 + (slot - 1) * 24;
        SetFgColor(15);
        Box(98, y0, 154, y0 + 14, 1, 1);
        SetFgColor(12);
        Line(99, y0 + 1, 153, y0 + 1, 1);
        Line(99, y0 + 1, 99, y0 + 13, 1);
        SetFgColor(8);
        Line(99, y0 + 13, 153, y0 + 13, 1);
        Line(153, y0 + 1, 153, y0 + 13, 1);
        SetFgColor(0);
        Box(98, y0, 154, y0 + 14, 0, 1);
        SetFgColor(8);
        Line(132, y0 + 2, 132, y0 + 12, 1);
        if (slot == g_load_slot_sel)
        {
            if (load_slot_arrow_visible())
            {
                SetFgColor(selected_color);
                TextOut(88, y0 + 2, ">", 1);
            }
        }

        times = 0;
        if (read_save_header(slot, &header) == 0)
        {
            times = header.saved_times;
        }

        if (slot == 1)
        {
            label = "第一记";
        }
        else if (slot == 2)
        {
            label = "第二记";
        }
        else if (slot == 3)
        {
            label = "第三记";
        }
        else if (slot == 4)
        {
            label = "第四记";
        }
        else
        {
            label = "第五记";
        }

        if (slot == g_load_slot_sel)
        {
            SetFgColor(selected_color);
        }
        else
        {
            SetFgColor(0);
        }
        TextOut(102, y0 + 2, label, 1);

        sprintf(times_line, "%d", times);
        times_x = 150 - text_width_small(times_line);
        if (times_x < 138)
        {
            times_x = 138;
        }
        if (slot == g_load_slot_sel)
        {
            SetFgColor(selected_color);
        }
        else
        {
            SetFgColor(4);
        }
        TextOut(times_x, y0 + 2, times_line, 1);
    }
    SetFgColor(0);
}

void draw_save_slot_screen()
{
    struct SaveHeader header;
    char times_line[16];
    char *label;
    int slot;
    int times;
    int y0;
    int times_x;
    int selected_color;

    if (ensure_menu_bg_loaded() != 0)
    {
        clear_screen_buf(15);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
        return;
    }
    copy_packed_screen(g_chunk_buf);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);

    SetFgColor(0);
    TextOut(8, 4, "选择记录位", 1);
    TextOut(8, 16, "回车保存  B返回", 1);

    selected_color = load_slot_selected_color();
    for (slot = 1; slot <= 5; slot++)
    {
        y0 = 28 + (slot - 1) * 18;
        SetFgColor(15);
        Box(98, y0, 154, y0 + 14, 1, 1);
        SetFgColor(12);
        Line(99, y0 + 1, 153, y0 + 1, 1);
        Line(99, y0 + 1, 99, y0 + 13, 1);
        SetFgColor(8);
        Line(99, y0 + 13, 153, y0 + 13, 1);
        Line(153, y0 + 1, 153, y0 + 13, 1);
        SetFgColor(0);
        Box(98, y0, 154, y0 + 14, 0, 1);
        SetFgColor(8);
        Line(132, y0 + 2, 132, y0 + 12, 1);
        if (slot == g_load_slot_sel)
        {
            if (load_slot_arrow_visible())
            {
                SetFgColor(selected_color);
                TextOut(88, y0 + 2, ">", 1);
            }
        }

        times = 0;
        if (read_save_header(slot, &header) == 0)
        {
            times = header.saved_times;
        }

        if (slot == 1) label = "第一记";
        else if (slot == 2) label = "第二记";
        else if (slot == 3) label = "第三记";
        else if (slot == 4) label = "第四记";
        else label = "第五记";

        if (slot == g_load_slot_sel) SetFgColor(selected_color);
        else SetFgColor(0);
        TextOut(102, y0 + 2, label, 1);

        sprintf(times_line, "%d", times);
        times_x = 150 - text_width_small(times_line);
        if (times_x < 138) times_x = 138;
        if (slot == g_load_slot_sel) SetFgColor(selected_color);
        else SetFgColor(4);
        TextOut(times_x, y0 + 2, times_line, 1);
    }
    SetFgColor(0);
}

/* 绘制旧档提示页：说明当前没有该记录，或该旧档超出当前客栈实现范围。 */
void draw_load_notice_screen()
{
    if (ensure_menu_bg_loaded() != 0)
    {
        clear_screen_buf(15);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
        return;
    }
    copy_packed_screen(g_chunk_buf);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
    SetFgColor(0);
    if (g_load_notice_code == LOAD_NOTICE_NO_SAVE)
    {
        TextOut(28, 44, "没有这个记录", 1);
        TextOut(16, 58, "请选择其它记录", 1);
        TextOut(22, 72, "回车返回记录页", 1);
    }
    else
    {
        TextOut(16, 44, "旧档超出当前范围", 1);
        TextOut(16, 58, "目前只支持客栈内", 1);
        TextOut(22, 72, "回车返回记录页", 1);
    }
}

void draw_save_notice_screen()
{
    if (ensure_menu_bg_loaded() != 0)
    {
        clear_screen_buf(15);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
        return;
    }
    copy_packed_screen(g_chunk_buf);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
    SetFgColor(0);
    if (g_save_notice_code == SAVE_NOTICE_OK)
    {
        TextOut(28, 44, "记录保存成功", 1);
        TextOut(22, 72, "回车返回客栈", 1);
    }
    else
    {
        TextOut(28, 44, "记录保存失败", 1);
        TextOut(22, 72, "回车返回客栈", 1);
    }
}

/* 从 4bpp 打包格式中读取指定 (x,y) 位置的像素值 */
int get_packed_pixel(char *src, int stride, int x, int y)
{
    int packed;
    long idx;

    idx = (long)y * stride + (x >> 1);
    packed = src[idx] & 255;
    if (x & 1)
    {
        return packed & 15;
    }
    return (packed >> 4) & 15;
}

/* 从底部向上扫描大图，返回有效内容区域的高度（像素行数） */
int scan_pan_content_height(char *src, int width, int height)
{
    int stride;
    int y;
    int x;
    int non_bg_count;
    int min_non_bg;

    stride = (width + 1) / 2;
    min_non_bg = width / 16;
    if (min_non_bg < 8)
    {
        min_non_bg = 8;
    }
    for (y = height - 1; y >= 0; y--)
    {
        non_bg_count = 0;
        for (x = 0; x < width; x++)
        {
            if (get_packed_pixel(src, stride, x, y) != 15)
            {
                non_bg_count = non_bg_count + 1;
                if (non_bg_count >= min_non_bg)
                {
                    return y + 1;
                }
            }
        }
    }
    return 0;
}

/* 绘制 4bpp 打包格式精灵（跳过透明色 0，应用全局淡入淡出） */
void blit_packed_sprite_fade(char *src, int src_w, int src_h, int stride, int dx, int dy)
{
    int x;
    int y;
    int color;

    if (g_app.fade_level == 0)
    {
        for (y = 0; y < src_h; y++)
        {
            if (dy + y < 0 || dy + y >= SCREEN_H)
            {
                continue;
            }
            for (x = 0; x < src_w; x++)
            {
                if (dx + x < 0 || dx + x >= SCREEN_W)
                {
                    continue;
                }
                color = get_packed_pixel(src, stride, x, y);
                if (color != 0)
                {
                    put_screen_pixel(dx + x, dy + y, color);
                }
            }
        }
    }
    else
    {
        for (y = 0; y < src_h; y++)
        {
            if (dy + y < 0 || dy + y >= SCREEN_H)
            {
                continue;
            }
            for (x = 0; x < src_w; x++)
            {
                if (dx + x < 0 || dx + x >= SCREEN_W)
                {
                    continue;
                }
                color = get_packed_pixel(src, stride, x, y);
                if (color != 0)
                {
                    put_screen_pixel(dx + x, dy + y, apply_fade(color));
                }
            }
        }
    }
}

/* 绘制 4bpp 打包格式精灵（带高度裁剪，无淡入淡出） */
void blit_packed_sprite_clip_h_nofade(char *src, int src_w, int src_h, int stride, int draw_h, int dx, int dy)
{
    int x;
    int y;
    int color;

    if (draw_h > src_h)
    {
        draw_h = src_h;
    }
    if (draw_h <= 0)
    {
        return;
    }

    for (y = 0; y < draw_h; y++)
    {
        if (dy + y < 0 || dy + y >= SCREEN_H)
        {
            continue;
        }
        for (x = 0; x < src_w; x++)
        {
            if (dx + x < 0 || dx + x >= SCREEN_W)
            {
                continue;
            }
            color = get_packed_pixel(src, stride, x, y);
            if (color != 0)
            {
                put_screen_pixel(dx + x, dy + y, color);
            }
        }
    }
}

/* 绘制原始索引色精灵（通过灰度调色板映射，带淡入淡出） */
void blit_raw_sprite(char *src, int src_w, int src_h, int dx, int dy)
{
    int x;
    int y;
    int sx;
    int sy;
    int color;

    for (y = 0; y < src_h; y++)
    {
        sy = dy + y;
        if (sy < 0 || sy >= SCREEN_H)
        {
            continue;
        }
        for (x = 0; x < src_w; x++)
        {
            sx = dx + x;
            if (sx < 0 || sx >= SCREEN_W)
            {
                continue;
            }
            color = src[y * src_w + x] & 255;
            if (color != 0)
            {
                put_screen_pixel(sx, sy, apply_fade(g_gray_palette[color] & 15));
            }
        }
    }
}

/* 绘制原始索引色精灵（带整数缩放、调色板映射和淡入淡出） */
void blit_raw_sprite_scaled(char *src, int src_w, int src_h, int dx, int dy, int scale_num, int scale_den)
{
    int x;
    int y;
    int sx;
    int sy;
    int color;
    int dst_w;
    int dst_h;

    dst_w = src_w * scale_num / scale_den;
    dst_h = src_h * scale_num / scale_den;
    if (dst_w <= 0 || dst_h <= 0)
    {
        return;
    }

    for (y = 0; y < dst_h; y++)
    {
        sy = y * src_h / dst_h;
        for (x = 0; x < dst_w; x++)
        {
            sx = x * src_w / dst_w;
            color = src[sy * src_w + sx] & 255;
            if (color != 0)
            {
                if (dx + x >= 0 && dx + x < SCREEN_W && dy + y >= 0 && dy + y < SCREEN_H)
                {
                    put_screen_pixel(dx + x, dy + y, apply_fade(g_gray_palette[color] & 15));
                }
            }
        }
    }
}

/* 绘制原始索引色精灵（带高度裁剪、调色板映射和淡入淡出） */
void blit_raw_sprite_clip_h(char *src, int src_w, int src_h, int draw_h, int dx, int dy)
{
    int x;
    int y;
    int sx;
    int sy;
    int color;

    if (draw_h > src_h)
    {
        draw_h = src_h;
    }
    if (draw_h <= 0)
    {
        return;
    }

    for (y = 0; y < draw_h; y++)
    {
        sy = dy + y;
        if (sy < 0 || sy >= SCREEN_H)
        {
            continue;
        }
        for (x = 0; x < src_w; x++)
        {
            sx = dx + x;
            if (sx < 0 || sx >= SCREEN_W)
            {
                continue;
            }
            color = src[y * src_w + x] & 255;
            if (color != 0)
            {
                put_screen_pixel(sx, sy, apply_fade(g_gray_palette[color] & 15));
            }
        }
    }
}

/* 绘制原始索引色精灵（带高度裁剪、整数缩放和淡入淡出） */
void blit_raw_sprite_clip_h_scaled(char *src, int src_w, int src_h, int draw_h, int dx, int dy, int scale_num, int scale_den)
{
    int x;
    int y;
    int sx;
    int sy;
    int color;
    int clipped_h;
    int dst_w;
    int dst_h;

    if (draw_h > src_h)
    {
        draw_h = src_h;
    }
    if (draw_h <= 0)
    {
        return;
    }

    clipped_h = draw_h;
    dst_w = src_w * scale_num / scale_den;
    dst_h = clipped_h * scale_num / scale_den;
    if (dst_w <= 0 || dst_h <= 0)
    {
        return;
    }

    for (y = 0; y < dst_h; y++)
    {
        sy = y * clipped_h / dst_h;
        for (x = 0; x < dst_w; x++)
        {
            sx = x * src_w / dst_w;
            color = src[sy * src_w + sx] & 255;
            if (color != 0)
            {
                if (dx + x >= 0 && dx + x < SCREEN_W && dy + y >= 0 && dy + y < SCREEN_H)
                {
                    put_screen_pixel(dx + x, dy + y, apply_fade(g_gray_palette[color] & 15));
                }
            }
        }
    }
}

/* 绘制原始索引色精灵（带高度裁剪和整数缩放，无淡入淡出） */
void blit_raw_sprite_clip_h_scaled_nofade(char *src, int src_w, int src_h, int draw_h, int dx, int dy, int scale_num, int scale_den)
{
    int x;
    int y;
    int sx;
    int sy;
    int color;
    int clipped_h;
    int dst_w;
    int dst_h;

    if (draw_h > src_h)
    {
        draw_h = src_h;
    }
    if (draw_h <= 0)
    {
        return;
    }

    clipped_h = draw_h;
    dst_w = src_w * scale_num / scale_den;
    dst_h = clipped_h * scale_num / scale_den;
    if (dst_w <= 0 || dst_h <= 0)
    {
        return;
    }

    for (y = 0; y < dst_h; y++)
    {
        sy = y * clipped_h / dst_h;
        for (x = 0; x < dst_w; x++)
        {
            sx = x * src_w / dst_w;
            color = src[sy * src_w + sx] & 255;
            if (color != 0)
            {
                if (dx + x >= 0 && dx + x < SCREEN_W && dy + y >= 0 && dy + y < SCREEN_H)
                {
                    put_screen_pixel(dx + x, dy + y, g_gray_palette[color] & 15);
                }
            }
        }
    }
}

/* 初始化 9 只仙鹤的位置、帧号、缩放比例和移动速度 */
void init_cranes()
{
    int i;

    srand(1);
    for (i = 0; i < 9; i++)
    {
        g_app.crane_x[i] = 300 + rand() % 301;
        g_app.crane_y[i] = rand() % 81;
        g_app.crane_f[i] = rand() % 8;
        if (i < 3)
        {
            g_app.crane_scale_num[i] = 1;
            g_app.crane_scale_den[i] = 3;
            g_app.crane_speed[i] = 1;
        }
        else if (i < 6)
        {
            g_app.crane_scale_num[i] = 2;
            g_app.crane_scale_den[i] = 5;
            g_app.crane_speed[i] = 1;
        }
        else
        {
            g_app.crane_scale_num[i] = 1;
            g_app.crane_scale_den[i] = 2;
            g_app.crane_speed[i] = 2;
        }
    }
}

/* 绘制 Splash 卷帘动画：上下画面卷帘展开 + 仙鹤飞过 + 标题渐显 */
void draw_scaled_split_fbp()
{
    int y;
    int x;
    int i;
    int src_row;
    int dst_row;
    int split_y;
    char *srcbuf;
    char *fade_table;

    if (g_splash_fadeout_frame > 0)
    {
        fade_table = g_fade_white_table + g_app.fade_level * 256;
    }
    else
    {
        fade_table = g_fade_table + g_app.fade_level * 256;
    }
    split_y = SCREEN_H - g_app.img_pos;

    if (g_app.fade_level == 0 && g_splash_fadeout_frame == 0)
    {
        for (y = 0; y < SCREEN_H; y++)
        {
            if (y < split_y)
            {
                memcpy(&g_screen_buf[y * SCREEN_STRIDE],
                       &g_chunk_buf[(y + g_app.img_pos) * SCREEN_STRIDE],
                       SCREEN_STRIDE);
            }
            else
            {
                memcpy(&g_screen_buf[y * SCREEN_STRIDE],
                       &g_fbp_down_buf[(y - split_y) * SCREEN_STRIDE],
                       SCREEN_STRIDE);
            }
        }
    }
    else
    {
        for (y = 0; y < SCREEN_H; y++)
        {
            if (y < split_y)
            {
                srcbuf = g_chunk_buf;
                src_row = (y + g_app.img_pos) * SCREEN_STRIDE;
            }
            else
            {
                srcbuf = g_fbp_down_buf;
                src_row = (y - split_y) * SCREEN_STRIDE;
            }
            dst_row = y * SCREEN_STRIDE;
            for (x = 0; x < SCREEN_STRIDE; x++)
            {
                g_screen_buf[dst_row + x] = fade_table[srcbuf[src_row + x] & 255];
            }
        }
    }

    for (i = 0; i < 9; i++)
    {
        if (i < 3)
        {
            blit_packed_sprite_fade(
                splash_crane_small_ptr(g_app.crane_f[i]),
                CRANE_SMALL_W,
                CRANE_SMALL_H,
                CRANE_SMALL_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
        else if (i < 6)
        {
            blit_packed_sprite_fade(
                splash_crane_mid_ptr(g_app.crane_f[i]),
                CRANE_MID_W,
                CRANE_MID_H,
                CRANE_MID_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
        else
        {
            blit_packed_sprite_fade(
                splash_crane_large_ptr(g_app.crane_f[i]),
                CRANE_LARGE_W,
                CRANE_LARGE_H,
                CRANE_LARGE_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
    }

    blit_packed_sprite_clip_h_nofade(
        g_story_overlay_mask_buf,
        TITLE_P4_W,
        TITLE_P4_H,
        TITLE_P4_STRIDE,
        g_app.title_height * TITLE_P4_H / TITLE_H,
        120,
        8);

    blit_packed_sprite_clip_h_nofade(
        g_story_overlay_buf,
        TITLE_P4_W,
        TITLE_P4_H,
        TITLE_P4_STRIDE,
        g_app.title_height * TITLE_P4_H / TITLE_H,
        120,
        8);

    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
    draw_overlay();
}

/* 绘制素材加载失败的错误提示画面 */
void draw_error_screen()
{
    SetFgColor(0);
    SetBgColor(15);
    ClearScreen();
    TextOut(8, 20, "SDLPal LavaX", 1);
    TextOut(8, 40, "Splash load failed", 1);
    TextOut(8, 60, "Press B to exit", 1);
}

/* 绘制主菜单画面（背景 + 直接 TextOut 菜单文字） */
void draw_menu_screen()
{
    int selected_color;

    if (ensure_menu_bg_loaded() != 0)
    {
        clear_screen_buf(15);
        WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
        return;
    }
    copy_packed_screen(g_chunk_buf);
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);

    selected_color = menu_selected_color();
    if (g_app.menu_sel == 0)
    {
        SetFgColor(selected_color);
        TextOut(MENU_TEXT_X, MENU_TEXT_Y0, "新的故事", 1);
        SetFgColor(MENU_COLOR_NORMAL);
        TextOut(MENU_TEXT_X, MENU_TEXT_Y1, "旧的回忆", 1);
    }
    else
    {
        SetFgColor(MENU_COLOR_NORMAL);
        TextOut(MENU_TEXT_X, MENU_TEXT_Y0, "新的故事", 1);
        SetFgColor(selected_color);
        TextOut(MENU_TEXT_X, MENU_TEXT_Y1, "旧的回忆", 1);
    }
    SetFgColor(0);
}

/* 根据当前游戏阶段返回帧间隔毫秒数 */
int frame_delay_ms()
{
    if (g_app.phase == PHASE_LOGO)
    {
        return LOGO_FRAME_DELAY_MS;
    }
    if (g_app.phase == PHASE_SPLASH)
    {
        return SPLASH_FRAME_DELAY_MS;
    }
    if (g_app.phase == PHASE_DREAM)
    {
        return DREAM_FRAME_DELAY_MS;
    }
    return MENU_FRAME_DELAY_MS;
}

/* 计算菜单选中项的当前闪烁颜色值（6 步循环呼吸灯效果） */
int menu_selected_color()
{
    int phase;

    phase = (g_app.frame / MENU_BLINK_FRAME_HOLD) % MENU_BLINK_STEPS;
    if (phase == 0)
    {
        return 4;
    }
    if (phase == 1)
    {
        return 3;
    }
    if (phase == 2)
    {
        return 2;
    }
    if (phase == 3)
    {
        return 1;
    }
    if (phase == 4)
    {
        return 2;
    }
    return 3;
}

/* 旧档槽位页的选中项高亮色：比主菜单更稳定，避免整行频繁呼吸闪烁。 */
int load_slot_selected_color()
{
    if (((g_app.frame / 3) & 1) == 0)
    {
        return 3;
    }
    return 2;
}

void set_save_notice(int code)
{
    g_save_notice_code = code;
    g_save_notice_key_lock = 1;
    g_app.phase = PHASE_SAVE_NOTICE;
}

/* 旧档槽位页箭头闪烁：模拟原版菜单光标的明灭节奏。 */
int load_slot_arrow_visible()
{
    return ((g_app.frame / 4) & 1) == 0;
}

/* 更新 Logo 阶段：播放动画并在结束或回车跳过后切到 Splash */
void update_logo_phase()
{
    draw_logo_screen();
    if (intro_anim_skip_pressed())
    {
        g_app.phase = PHASE_SPLASH;
    }
    else if (g_app.logo_frame < LOGO_FRAMES - 1)
    {
        g_app.logo_frame = g_app.logo_frame + 1;
    }
    else if (g_app.logo_hold < LOGO_HOLD_FRAMES)
    {
        g_app.logo_hold = g_app.logo_hold + 1;
    }
    else
    {
        g_app.phase = PHASE_SPLASH;
    }
}

/* 更新 Splash 阶段：推进卷帘、仙鹤、标题和淡入动画 */
void update_splash_phase()
{
    int i;

    if (intro_anim_skip_pressed())
    {
        g_app.phase = PHASE_MENU;
    }

    if (g_splash_fadeout_frame > 0)
    {
        g_app.fade_level = g_splash_fadeout_frame * 15 / SPLASH_BG_FADEOUT_FRAMES;
        if (g_app.fade_level > 15)
        {
            g_app.fade_level = 15;
        }

        draw_scaled_split_fbp();

        if (g_splash_fadeout_frame >= SPLASH_BG_FADEOUT_FRAMES)
        {
            g_splash_fadeout_frame = 0;
            g_splash_white_hold_frame = 1;
        }
        else
        {
            g_splash_fadeout_frame = g_splash_fadeout_frame + 1;
        }
        return;
    }

    if (g_splash_white_hold_frame > 0)
    {
        g_app.fade_level = 15;
        draw_scaled_split_fbp();
        if (g_splash_white_hold_frame >= SPLASH_WHITE_HOLD_FRAMES)
        {
            g_splash_white_hold_frame = 0;
            g_app.phase = PHASE_MENU;
        }
        else
        {
            g_splash_white_hold_frame = g_splash_white_hold_frame + 1;
        }
        return;
    }

    if (g_app.img_pos > 1)
    {
        g_app.img_pos = g_app.img_pos - 1;
    }

    for (i = 0; i < 9; i++)
    {
        g_app.crane_f[i] = (g_app.crane_f[i] + (g_app.frame & 1)) % 8;
        if (g_app.img_pos > 1 && (g_app.img_pos & 1))
        {
            g_app.crane_y[i] = g_app.crane_y[i] + 1;
        }
        g_app.crane_x[i] = g_app.crane_x[i] - g_app.crane_speed[i];
    }

    if (g_app.title_height < TITLE_H)
    {
        g_app.title_height = g_app.title_height + 1;
        if (g_app.title_height > TITLE_H)
        {
            g_app.title_height = TITLE_H;
        }
    }

    if (g_app.fade_level > 0 && (g_app.frame & 3) == 0)
    {
        g_app.fade_level = g_app.fade_level - 1;
    }

    draw_scaled_split_fbp();

    if (g_app.phase == PHASE_SPLASH && g_app.img_pos <= 1 && g_app.title_height >= TITLE_H && g_app.fade_level == 0)
    {
        if (g_splash_ready_hold_frame == 0)
        {
            g_splash_ready_hold_frame = 1;
        }
        else if (g_splash_ready_hold_frame >= SPLASH_READY_HOLD_FRAMES)
        {
            g_splash_fadeout_frame = 1;
            g_splash_white_hold_frame = 0;
        }
        else
        {
            g_splash_ready_hold_frame = g_splash_ready_hold_frame + 1;
        }
    }
}

/* 更新主菜单阶段：处理上下选择与回车进入新的故事 */
void update_menu_phase()
{
    char line[48];

    draw_menu_screen();
    if (g_intro_anim_key_lock && !CheckKey(KEY_ENTER))
    {
        g_intro_anim_key_lock = 0;
    }
    if (CheckKey(KEY_UP))
    {
        if (g_app.menu_sel != 0)
        {
            g_app.menu_sel = 0;
            log_line("menu-sel=0");
        }
    }
    if (CheckKey(KEY_DOWN))
    {
        if (g_app.menu_sel != 1)
        {
            g_app.menu_sel = 1;
            log_line("menu-sel=1");
        }
    }
    if (!g_intro_anim_key_lock && CheckKey(KEY_ENTER))
    {
        g_app.branch_sel = g_app.menu_sel;
        sprintf(line, "menu-confirm=%d", g_app.menu_sel);
        log_line(line);
        if (g_app.menu_sel == 0)
        {
            g_app.dream_frame = 0;
            reset_story_progress();
            g_app.branch_fade = 15;
            /* Require releasing Enter before dream-skip can fire. */
            g_intro_anim_key_lock = 1;
            g_app.phase = PHASE_DREAM;
        }
        else
        {
            g_intro_anim_key_lock = 1;
            g_load_slot_sel = 1;
            g_load_slot_key_lock = 1;
            g_app.phase = PHASE_LOAD_SLOT;
        }
    }
}

/* 更新梦境阶段：按帧播放固定序列，并支持回车跳过 */
void update_dream_phase()
{
    draw_dream_screen();
    if (intro_anim_skip_pressed())
    {
        pal_change_scene_anchor(INN_AREA_ROOM, 0);
    }
    else if (g_app.dream_frame < DREAM_FRAMES - 1)
    {
        g_app.dream_frame = g_app.dream_frame + 1;
    }
    else
    {
        pal_change_scene_anchor(INN_AREA_ROOM, 0);
    }
}

/* 更新开场房间对白阶段：推进分页并在结束后进入客栈枢纽 */
void update_story_intro_phase()
{
    if (g_app.branch_fade > 0)
    {
        g_app.branch_fade = g_app.branch_fade - 1;
    }
    if (!pal_dialog_matches_source(PAL_DIALOG_SOURCE_INTRO))
    {
        finish_current_story_phase();
        return;
    }
    draw_pal_dialog_state(g_pal_dialog);
    update_pal_dialog_state();
}

/* 更新客栈枢纽阶段：处理自由移动、楼梯切换和剧情触发 */
void update_inn_hub_phase()
{
    int transfer_idx;
    int auto_trigger_idx;

    if (g_app.branch_fade > 0)
    {
        g_app.branch_fade = g_app.branch_fade - 1;
    }
    update_inn_objects();
    pal_autoscript_dispatch();
    if (g_inn_nav_key_lock)
    {
        g_inn_nav_key_lock = 0;
    }
    if (g_inn_help_toggle_lock)
    {
        if (!CheckKey(KEY_SELECT))
        {
            g_inn_help_toggle_lock = 0;
        }
    }
    else if (CheckKey(KEY_SELECT))
    {
        g_inn_help_toggle_lock = 1;
        toggle_inn_help_overlay();
    }
    if (g_inn_scene_transition_lock)
    {
        if (current_scene_transfer_idx() < 0)
        {
            g_inn_scene_transition_lock = 0;
        }
    }
    if (g_inn_stair_trigger_lock)
    {
        if (!player_near_upstairs_stair() && !player_near_downstairs_stair() && g_inn_stair_auto_steps <= 0)
        {
            g_inn_stair_trigger_lock = 0;
        }
    }
    else if (g_inn_stair_auto_steps <= 0 && player_near_upstairs_stair())
    {
        begin_inn_stair_auto(1, INN_DOWNSTAIRS_STAIR_WORLD_X, INN_DOWNSTAIRS_STAIR_WORLD_Y);
    }
    else if (g_inn_stair_auto_steps <= 0 && player_near_downstairs_stair())
    {
        begin_inn_stair_auto(-1, INN_UPSTAIRS_STAIR_WORLD_X, INN_UPSTAIRS_STAIR_WORLD_Y);
    }
    if (!g_inn_help_toggle_lock && !g_story_hub_key_lock && CheckKey(KEY_SELECT) && CheckKey(KEY_ENTER))
    {
        g_load_slot_sel = 1;
        g_load_slot_key_lock = 1;
        g_inn_help_toggle_lock = 1;
        g_story_hub_key_lock = 1;
        g_app.phase = PHASE_SAVE_SLOT;
        return;
    }
    if (g_inn_stair_auto_steps > 0 || g_inn_auto_walk_active || inn_nav_key_down())
    {
        move_inn_actor();
    }
    else
    {
        g_inn_actor_moving = 0;
        g_inn_actor_frame = 0;
    }
    draw_inn_interact_screen();
    transfer_idx = current_scene_transfer_idx();
    auto_trigger_idx = current_scene_auto_trigger_idx();
    if (!g_inn_scene_transition_lock && transfer_idx >= 0)
    {
        g_inn_scene_transition_lock = 1;
        apply_scene_transfer(transfer_idx);
    }
    else if (auto_trigger_idx >= 0)
    {
        g_story_hub_key_lock = 1;
        apply_scene_auto_trigger(auto_trigger_idx);
    }
    else if (g_story_hub_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_story_hub_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_story_hub_key_lock = 1;
        start_next_inn_story();
    }
}

/* 更新客栈各段固定对白阶段：按当前 phase 调用对应绘制与翻页逻辑 */
void update_serve_story_segment_phase()
{
    if (!pal_dialog_matches_source(INN_SEGMENT_SERVE))
    {
        finish_current_story_phase();
        return;
    }
    if (aunt_room_mode() && g_pal_dialog.step == 4 && g_pal_dialog.variant == 1 && g_inn_auto_walk_active)
    {
        draw_room_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_autoscript_objects();
        move_inn_actor();
        if (g_inn_auto_walk_active && !g_inn_actor_moving)
        {
            g_inn_world_x = INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_X;
            g_inn_world_y = INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_Y;
            g_inn_auto_walk_active = 0;
            g_inn_actor_dir = 2;
            g_inn_actor_frame = 0;
            g_inn_actor_moving = 0;
            sync_inn_area_from_pos();
        }
        if (!g_inn_auto_walk_active)
        {
            g_pal_dialog.variant = 0;
            INN_OBJ(INN_OBJECT_LACKEY).x = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_X;
            INN_OBJ(INN_OBJECT_LACKEY).y = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_Y;
            INN_OBJ(INN_OBJECT_LACKEY).target_x = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_X;
            INN_OBJ(INN_OBJECT_LACKEY).target_y = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_Y;
            INN_OBJ(INN_OBJECT_LACKEY).direction = 3;
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).x = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_X;
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).y = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_Y;
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).target_x = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_X;
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).target_y = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_Y;
            INN_OBJ(INN_OBJECT_FOOD_LACKEY).direction = 1;
            g_pal_dialog.key_lock = 1;
        }
    }
    else
    {
        draw_pal_dialog_state(g_pal_dialog);
        update_pal_dialog_state();
    }
}

void update_drunk_story_segment_phase()
{
    if (!pal_dialog_matches_source(INN_SEGMENT_DRUNK))
    {
        if (g_pal_dialog.variant == 1)
        {
            set_story_flag(STORY_FLAG_KITCHEN_HELP_READY, 1);
            begin_aunt_descend_to_kitchen();
            finish_guest_room_dialog();
            return;
        }
        finish_current_story_phase();
        return;
    }
    draw_pal_dialog_state(g_pal_dialog);
    update_pal_dialog_state();
}

void update_story_segment_phase()
{
    int segment;

    segment = current_story_phase_segment();
    if (segment < 0)
    {
        return;
    }
    if (segment == INN_SEGMENT_SERVE)
    {
        update_serve_story_segment_phase();
        return;
    }
    if (segment == INN_SEGMENT_DRUNK)
    {
        update_drunk_story_segment_phase();
        return;
    }
    if (!pal_dialog_matches_source(segment))
    {
        finish_current_story_phase();
        return;
    }
    draw_pal_dialog_state(g_pal_dialog);
    update_pal_dialog_state();
}

void update_source_dialog_phase(int source)
{
    if (!pal_dialog_matches_source(source))
    {
        finish_guest_room_dialog();
        return;
    }
    draw_pal_dialog_state(g_pal_dialog);
    update_pal_dialog_state();
}

int current_phase_dialog_source()
{
    if (g_app.phase >= PHASE_GUEST_ROOM_LEFT_DIALOG && g_app.phase <= PHASE_KITCHEN_AUNT_DIALOG)
    {
        return PAL_DIALOG_SOURCE_GUEST_LEFT + (g_app.phase - PHASE_GUEST_ROOM_LEFT_DIALOG);
    }
    return -1;
}

/* 更新旧档记录槽位菜单：上下选择 1-5 记录，回车读取，B 返回主菜单。 */
void update_load_slot_phase()
{
    int result;

    draw_load_slot_screen();
    if (g_load_slot_key_lock)
    {
        if (!CheckKey(KEY_ENTER) && !CheckKey(KEY_UP) && !CheckKey(KEY_DOWN) && !CheckKey(KEY_B))
        {
            g_load_slot_key_lock = 0;
        }
        return;
    }

    if (CheckKey(KEY_UP))
    {
        g_load_slot_key_lock = 1;
        g_load_slot_sel = g_load_slot_sel - 1;
        if (g_load_slot_sel < 1)
        {
            g_load_slot_sel = 5;
        }
        return;
    }
    if (CheckKey(KEY_DOWN))
    {
        g_load_slot_key_lock = 1;
        g_load_slot_sel = g_load_slot_sel + 1;
        if (g_load_slot_sel > 5)
        {
            g_load_slot_sel = 1;
        }
        return;
    }
    if (CheckKey(KEY_B))
    {
        g_load_slot_key_lock = 1;
        g_app.phase = 2;
        return;
    }
    if (CheckKey(KEY_ENTER))
    {
        g_load_slot_key_lock = 1;
        result = load_selected_save_slot(g_load_slot_sel);
        if (result == -1)
        {
            set_load_notice(LOAD_NOTICE_NO_SAVE);
        }
        else if (result == -2)
        {
            set_load_notice(LOAD_NOTICE_NO_COMPAT);
        }
    }
}

/* 更新旧档提示页：按回车返回记录页。 */
void update_load_notice_phase()
{
    draw_load_notice_screen();
    if (g_load_notice_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_load_notice_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_load_notice_key_lock = 1;
        g_load_notice_code = LOAD_NOTICE_NONE;
        g_app.phase = PHASE_LOAD_SLOT;
    }
}

void update_save_slot_phase()
{
    int result;

    draw_save_slot_screen();
    if (g_load_slot_key_lock)
    {
        if (!CheckKey(KEY_ENTER) && !CheckKey(KEY_UP) && !CheckKey(KEY_DOWN) && !CheckKey(KEY_B))
        {
            g_load_slot_key_lock = 0;
        }
        return;
    }

    if (CheckKey(KEY_UP))
    {
        g_load_slot_key_lock = 1;
        g_load_slot_sel = g_load_slot_sel - 1;
        if (g_load_slot_sel < 1) g_load_slot_sel = 5;
        return;
    }
    if (CheckKey(KEY_DOWN))
    {
        g_load_slot_key_lock = 1;
        g_load_slot_sel = g_load_slot_sel + 1;
        if (g_load_slot_sel > 5) g_load_slot_sel = 1;
        return;
    }
    if (CheckKey(KEY_B))
    {
        g_load_slot_key_lock = 1;
        g_story_hub_key_lock = 1;
        g_app.phase = PHASE_INN_HUB;
        return;
    }
    if (CheckKey(KEY_ENTER))
    {
        g_load_slot_key_lock = 1;
        result = save_game(g_load_slot_sel);
        if (result == 0) set_save_notice(SAVE_NOTICE_OK);
        else set_save_notice(SAVE_NOTICE_FAIL);
    }
}

void update_save_notice_phase()
{
    draw_save_notice_screen();
    if (g_save_notice_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_save_notice_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_save_notice_key_lock = 1;
        g_save_notice_code = SAVE_NOTICE_NONE;
        g_story_hub_key_lock = 1;
        g_app.phase = PHASE_INN_HUB;
    }
}

/* 根据当前 phase 分发运行时更新逻辑，main() 只保留主循环骨架 */
void update_current_phase()
{
    int source;

    log_phase_change_if_needed();
    if (g_app.phase == PHASE_LOGO)
    {
        update_logo_phase();
    }
    else if (g_app.phase == PHASE_SPLASH)
    {
        update_splash_phase();
    }
    else if (g_app.phase == PHASE_MENU)
    {
        update_menu_phase();
    }
    else if (g_app.phase == PHASE_DREAM)
    {
        update_dream_phase();
    }
    else if (g_app.phase == PHASE_STORY_INTRO)
    {
        update_story_intro_phase();
    }
    else if (g_app.phase == PHASE_INN_HUB)
    {
        update_inn_hub_phase();
    }
    else if (g_app.phase == PHASE_LOAD_SLOT)
    {
        update_load_slot_phase();
    }
    else if (g_app.phase == PHASE_LOAD_NOTICE)
    {
        update_load_notice_phase();
    }
    else if (g_app.phase == PHASE_SAVE_SLOT)
    {
        update_save_slot_phase();
    }
    else if (g_app.phase == PHASE_SAVE_NOTICE)
    {
        update_save_notice_phase();
    }
    else if ((source = current_phase_dialog_source()) >= 0)
    {
        update_source_dialog_phase(source);
    }
    else
    {
        update_story_segment_phase();
    }
}

/* 程序主函数：初始化图形模式，加载素材，运行包含所有阶段的游戏主循环 */
int main()
{
    SetGraphMode(4);
    SetFgColor(0);
    SetBgColor(15);
    g_app.running = 1;
    g_app.frame = 0;
    g_app.image_ready = 0;
    g_app.image_error = 0;
    g_app.phase = PHASE_LOGO;
    g_app.img_pos = SCREEN_H;
    g_app.title_height = 0;
    g_app.fade_level = 15;
    g_app.decode_len = 0;
    g_app.sample0 = 0;
    g_app.sample1 = 0;
    g_app.sample2 = 0;
    g_app.start_ms = Getms();
    g_app.debug_loop_once = 0;
    g_app.debug_count_once = 0;
    g_app.lit0 = 0;
    g_app.lit1 = 0;
    g_app.lit2 = 0;
    g_app.lit3 = 0;
    g_app.menu_sel = 0;
    g_app.logo_frame = 0;
    g_app.logo_hold = 0;
    g_app.branch_sel = -1;
    g_app.branch_fade = 15;
    g_app.dream_frame = 0;
    g_app.story_frame = -1;
    g_splash_fadeout_frame = 0;
    g_splash_white_hold_frame = 0;
    g_intro_anim_key_lock = 0;
    g_story_anim_start_frame = 0;
    g_story_hub_key_lock = 1;
    g_inn_nav_key_lock = 0;
    g_inn_help_toggle_lock = 0;
    g_inn_help_hidden = 0;
    g_inn_scene_transition_lock = 0;
    g_story_idle_frames = 0;
    g_last_logged_phase = -999;
    g_logged_source_palspr = 0;
    g_logged_source_palmap = 0;
    g_logged_source_palfbp = 0;
    g_logged_source_palmsg = 0;
    g_logged_source_palscr = 0;
    g_logged_fallback_palmap = 0;
    g_load_slot_sel = 1;
    g_load_slot_key_lock = 0;
    g_load_notice_code = LOAD_NOTICE_NONE;
    g_load_notice_key_lock = 0;
    g_save_notice_code = SAVE_NOTICE_NONE;
    g_save_notice_key_lock = 0;
    g_inn_actor_dir = 0;
    g_inn_actor_frame = 0;
    g_inn_actor_moving = 0;
    g_inn_stair_auto_steps = 0;
    g_inn_stair_auto_dir = 0;
    g_inn_stair_trigger_lock = 0;
    g_inn_stair_start_x = 0;
    g_inn_stair_start_y = 0;
    g_inn_stair_target_x = 0;
    g_inn_stair_target_y = 0;
    g_inn_auto_walk_active = 0;
    g_inn_auto_walk_target_x = 0;
    g_inn_auto_walk_target_y = 0;
    g_inn_auto_walk_final_dir = 0;
    g_story_flags = 0;
    g_task_items = 0;
    g_task_cash = 0;
    init_pal_scenes();
    init_pal_hall_pan_variants();
    init_pal_scene_transfers();
    init_pal_scene_auto_triggers();
    init_pal_trigger_targets();
    init_inn_script_tables();
    pal_autoscript_reset();
    run_inn_script(INN_SCRIPT_ID_RESET);
    init_cranes();

    log_line("Loading prebaked assets...");
    if (load_prebaked_assets() != 0)
    {
        g_app.image_error = 1;
    }
    else
    {
        prepare_menu_masks();
        g_app.image_ready = 1;
    }
    clear_screen_buf(15);
    while (g_app.running)
    {
        if (g_app.image_ready)
        {
            update_current_phase();
        }
        else
        {
            draw_error_screen();
        }

        Refresh();
        Delay(frame_delay_ms());
        g_app.frame = g_app.frame + 1;

        if (CheckKey(KEY_B))
        {
            if (g_app.phase != PHASE_LOAD_SLOT && g_app.phase != PHASE_LOAD_NOTICE)
            {
                g_app.running = 0;
            }
        }
    }

    return 0;
}
