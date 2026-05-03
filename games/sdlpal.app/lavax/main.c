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
#define PHASE_LOAD_SLOT 13
#define PHASE_LOAD_NOTICE 14
#define PHASE_GUEST_ROOM_LEFT_DIALOG 15
#define PHASE_GUEST_ROOM_RIGHT_DIALOG 16
#define PHASE_KITCHEN_AUNT_DIALOG 17
#define LOAD_NOTICE_NONE 0
#define LOAD_NOTICE_NO_SAVE 1
#define LOAD_NOTICE_NO_COMPAT 2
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
#define SPLASH_FPS 12
#define MENU_FPS 10
#define SPLASH_FRAME_DELAY_MS (1000 / SPLASH_FPS)
#define MENU_FRAME_DELAY_MS (1000 / MENU_FPS)
#define SPLASH_BG_FADEOUT_FRAMES (SPLASH_FPS * 3)
#define SPLASH_WHITE_HOLD_FRAMES (SPLASH_FPS * 3)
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
#define STORY_FACE_W 48
#define STORY_FACE_H 52
#define STORY_FACE_STRIDE 24
#define STORY_FACE_BYTES (STORY_FACE_STRIDE * STORY_FACE_H)
#define STORY_FACE_MAX_COUNT 16
#define STORY_ACTOR_W 12
#define STORY_ACTOR_H 32
#define STORY_ACTOR_STRIDE 6
#define STORY_ACTOR_BYTES (STORY_ACTOR_STRIDE * STORY_ACTOR_H)
#define STORY_ACTOR_FRAME_COUNT 12
#define STORY_ACTOR_ANCHOR_X 0
#define STORY_ACTOR_ANCHOR_Y 1
#define KITCHEN_SERVE_W 20
#define KITCHEN_SERVE_H 12
#define KITCHEN_SERVE_STRIDE 10
#define KITCHEN_SERVE_BYTES (KITCHEN_SERVE_STRIDE * KITCHEN_SERVE_H)
#define INN_NPC_W 28
#define INN_NPC_H 36
#define INN_NPC_STRIDE 14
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
#define INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_X 1616
#define INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_Y 1484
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
#define INN_SCRIPT_ID_RESET 0
#define INN_SCRIPT_ID_TRIGGER_ROOM 1
#define INN_SCRIPT_ID_TRIGGER_HALL 2
#define INN_SCRIPT_ID_FINISH_HALL 3
#define INN_SCRIPT_ID_FINISH_TASK 4
#define INN_SCRIPT_ID_FINISH_SERVE 5
#define INN_SCRIPT_ID_FINISH_DRUNK 6
#define INN_SCRIPT_ID_FINISH_SHRIMP 7
#define INN_SCRIPT_ID_FINISH_LINGER 8
#define INN_SCRIPT_WORDS 4
#define INN_SCRIPT_COUNT_RESET 27
#define INN_SCRIPT_COUNT_TRIGGER_ROOM 4
#define INN_SCRIPT_COUNT_TRIGGER_HALL 23
#define INN_SCRIPT_COUNT_FINISH_HALL 13
#define INN_SCRIPT_COUNT_FINISH_TASK 3
#define INN_SCRIPT_COUNT_FINISH_SERVE 19
#define INN_SCRIPT_COUNT_FINISH_DRUNK 5
#define INN_SCRIPT_COUNT_FINISH_SHRIMP 8
#define INN_SCRIPT_COUNT_FINISH_LINGER 7
#define INN_SEGMENT_DEF_COUNT 6
#define INN_FINISH_SCRIPT_COUNT 6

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

struct AppState g_app;
char g_palette_buf[1536];
char g_gray_palette[256];
char g_menu_gray_palette[256];
char g_chunk_buf[36000];
char g_fade_table[16 * 256];
char g_fade_white_table[16 * 256];
char g_fbp_up_buf[SCREEN_BYTES];
char g_fbp_down_buf[SCREEN_BYTES];
char g_menu_bg_buf[SCREEN_BYTES];
char g_screen_buf[SCREEN_BYTES];
char g_task_backdrop_buf[SCREEN_BYTES];
char g_title_buf[TITLE_P4_BYTES];
char g_title_mask_buf[TITLE_P4_BYTES];
char g_crane_small_buf[8][CRANE_SMALL_BYTES];
char g_crane_mid_buf[8][CRANE_MID_BYTES];
char g_crane_large_buf[8][CRANE_LARGE_BYTES];
char g_story_face_buf[STORY_FACE_MAX_COUNT * STORY_FACE_BYTES];
char g_story_face_mask_buf[STORY_FACE_MAX_COUNT * STORY_FACE_BYTES];
char g_story_actor_buf[STORY_ACTOR_FRAME_COUNT * STORY_ACTOR_BYTES];
char g_story_actor_mask_buf[STORY_ACTOR_FRAME_COUNT * STORY_ACTOR_BYTES];
char g_kitchen_serve_buf[KITCHEN_SERVE_BYTES];
char g_kitchen_serve_mask_buf[KITCHEN_SERVE_BYTES];
char g_story_overlay_buf[SCREEN_BYTES];
char g_story_overlay_mask_buf[SCREEN_BYTES];
char g_inn_npc_buf[INN_NPC_FRAME_COUNT * INN_NPC_BYTES];
char g_inn_npc_mask_buf[INN_NPC_FRAME_COUNT * INN_NPC_BYTES];
char g_room_intro_pan_buf[ROOM_PAN_MAX_BYTES];
char g_room_nudge_pan_buf[ROOM_PAN_MAX_BYTES];
char g_storage_room_pan_buf[ROOM_PAN_MAX_BYTES];
char g_aunt_room_pan_buf[ROOM_PAN_MAX_BYTES];
char g_kitchen_room_pan_buf[ROOM_PAN_MAX_BYTES];
char g_hall_pan_buf[HALL_PAN_MAX_BYTES];
char g_menu_new_mask[MENU_NEW_W * MENU_FONT_H];
char g_menu_old_mask[MENU_OLD_W * MENU_FONT_H];
char g_menu_arrow_mask[MENU_ARROW_W * MENU_FONT_H];
char g_menu_mask_capture_bg[MENU_MASK_CAPTURE_BYTES];
int g_yj1_left[321];
int g_yj1_right[321];
char g_yj1_value[321];
char g_yj1_leaf[321];
int g_intro_step;
int g_intro_key_lock;
int g_nudge_step;
int g_nudge_key_lock;
int g_hall_step;
int g_hall_key_lock;
int g_task_step;
int g_task_key_lock;
int g_serve_step;
int g_serve_key_lock;
int g_drunk_step;
int g_drunk_key_lock;
int g_drunk_repeat_only;
int g_shrimp_step;
int g_shrimp_key_lock;
int g_linger_step;
int g_linger_key_lock;
int g_guest_room_left_step;
int g_guest_room_left_key_lock;
int g_guest_room_right_step;
int g_guest_room_right_key_lock;
int g_kitchen_aunt_key_lock;
int g_serve_room_drop_anim_active;
int g_story_hub_key_lock;
int g_intro_anim_key_lock;
int g_inn_nav_key_lock;
int g_inn_help_toggle_lock;
int g_inn_help_hidden;
int g_story_anim_start_frame;
int g_story_idle_frames;
int g_inn_area;
int g_inn_pos_x;
int g_inn_pos_y;
int g_inn_world_x;
int g_inn_world_y;
int g_inn_actor_dir;
int g_inn_actor_frame;
int g_inn_actor_moving;
int g_inn_stair_auto_steps;
int g_inn_stair_auto_dir;
int g_inn_stair_trigger_lock;
int g_inn_stair_start_x;
int g_inn_stair_start_y;
int g_inn_stair_target_x;
int g_inn_stair_target_y;
int g_inn_auto_walk_active;
int g_inn_auto_walk_target_x;
int g_inn_auto_walk_target_y;
int g_inn_auto_walk_final_dir;
int g_story_flags;
int g_task_items;
int g_task_cash;
int g_inn_object_visible[5];
int g_inn_object_dir[5];
int g_inn_object_x[5];
int g_inn_object_y[5];
int g_inn_object_target_x[5];
int g_inn_object_target_y[5];
int g_inn_object_motion_dir[5];
int g_loaded_hall_pan_key;
int g_room_intro_pan_content_h;
int g_room_nudge_pan_content_h;
int g_storage_room_pan_content_h;
int g_aunt_room_pan_content_h;
int g_kitchen_room_pan_content_h;
int g_hall_pan_content_h;
int g_splash_fadeout_frame;
int g_splash_white_hold_frame;
int g_load_slot_sel;
int g_load_slot_key_lock;
int g_load_notice_code;
int g_load_notice_key_lock;
int g_inn_scene_transition_lock;
int g_task_backdrop_valid;
int g_inn_script_reset[] = {
    INN_SCRIPT_SET_FLAG, STORY_FLAG_NUDGE_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_HALL_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_TASK_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_DRUNK_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SHRIMP_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_LINGER_DONE, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_KITCHEN_HELP_READY, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_TABLE_READY, 0, 0,
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 0, 0,
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_SHRIMP, 0, 0,
    INN_SCRIPT_SET_TASK_CASH, 0, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 0, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_DRUNK, 0, 0,
    INN_SCRIPT_SET_AREA, INN_AREA_ROOM, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_trigger_room[] = {
    INN_SCRIPT_IF_FLAG, STORY_FLAG_NUDGE_DONE, 1, 3,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_NUDGE_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_NUDGE, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_trigger_hall[] = {
    INN_SCRIPT_IF_FLAG, STORY_FLAG_HALL_DONE, 0, 4,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_TASK_DONE, 0, 7,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_DONE, 1, 10,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_HALL_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_HALL, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_TASK_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_TASK, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_DRUNK_DONE, 1, 14,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_DRUNK_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_DRUNK, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_SHRIMP_DONE, 1, 18,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SHRIMP_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_SHRIMP, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_LINGER_DONE, 1, 22,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_LINGER_DONE, 1, 0,
    INN_SCRIPT_START_SEGMENT, INN_SEGMENT_LINGER, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_hall[] = {
    INN_SCRIPT_SET_TASK_CASH, 500, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_DRUNK, 0, 0,
    INN_SCRIPT_SET_AREA, INN_AREA_HALL, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_task[] = {
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_serve[] = {
    INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 0, 7,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 0, 10,
    INN_SCRIPT_IF_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 0, 13,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 1, 0,
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_PROMPT_DONE, 1, 0,
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_LEADER_DONE, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_ROOM_DONE, 1, 0,
    INN_SCRIPT_SET_FLAG, STORY_FLAG_SERVE_DONE, 1, 0,
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_drunk[] = {
    INN_SCRIPT_SET_TASK_ITEM, TASK_ITEM_WINE, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_DRUNK, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_AUNT, 1, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_shrimp[] = {
    INN_SCRIPT_SET_TASK_CASH, 50, 0, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 2, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_script_finish_linger[] = {
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LEADER, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_VISIBLE, INN_OBJECT_FOOD_LACKEY, 1, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LEADER, 2, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_LACKEY, 3, 0,
    INN_SCRIPT_SET_OBJECT_DIR, INN_OBJECT_FOOD_LACKEY, 0, 0,
    INN_SCRIPT_END, 0, 0, 0,
};
int g_inn_segment_ids[] = {
    INN_SEGMENT_NUDGE,
    INN_SEGMENT_HALL,
    INN_SEGMENT_TASK,
    INN_SEGMENT_DRUNK,
    INN_SEGMENT_SHRIMP,
    INN_SEGMENT_LINGER,
};
int g_inn_segment_phases[] = {
    6,
    7,
    8,
    10,
    11,
    12,
};
int g_inn_finish_phases[] = {
    7,
    8,
    9,
    10,
    11,
    12,
};
int g_inn_finish_script_ids[] = {
    INN_SCRIPT_ID_FINISH_HALL,
    INN_SCRIPT_ID_FINISH_TASK,
    INN_SCRIPT_ID_FINISH_SERVE,
    INN_SCRIPT_ID_FINISH_DRUNK,
    INN_SCRIPT_ID_FINISH_SHRIMP,
    INN_SCRIPT_ID_FINISH_LINGER,
};

/* 在屏幕缓冲区写入单个像素 */
void put_screen_pixel(int x, int y, int color);
/* 在屏幕缓冲区填充矩形区域 */
void fill_screen_rect(int x0, int y0, int x1, int y1, int color);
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
/* 加载 P2 格式全屏图片（精确屏幕尺寸） */
int load_raw_p2_exact(char *filename, char *dst);
/* 加载 P2 格式图片到指定大小的表面 */
int load_raw_p2_surface(char *filename, char *dst, int width, int height);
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
int load_story_overlay_frame(char *filename, int frame, char *dst);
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
/* 绘制故事分支画面（带淡入淡出） */
void draw_story_branch_screen();
/* 在当前故事画面上叠加一张全屏 overlay/mask */
void draw_story_overlay_screen(char *overlay_name, char *mask_name, int frame);
/* 绘制故事对白框（支持头像、居中、上下位置） */
void draw_story_dialog_box(int top, int face_id, char *speaker, char *line0, char *line1, char *line2, char *line3);
/* 绘制客栈开场对白画面（定义在 story_intro_data.inc） */
void draw_story_intro_screen();
/* 绘制叫醒剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_nudge_screen();
/* 绘制大厅剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_hall_screen();
/* 绘制接任务剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_task_screen();
/* 绘制送菜剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_serve_screen();
/* 绘制醉道人剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_drunk_screen();
/* 绘制卖虾剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_shrimp_screen();
/* 绘制留宿剧情对白画面（定义在 story_intro_data.inc） */
void draw_story_linger_screen();
/* 绘制客房一对白画面 */
void draw_guest_room_left_screen();
/* 绘制客房二对白画面 */
void draw_guest_room_right_screen();
/* 绘制厨房里李大娘拦住主角的对白 */
void draw_kitchen_aunt_dialog_screen();
/* 绘制厨房里李大娘交代送菜的原地对白 */
void draw_serve_prompt_in_place();
/* 绘制客房一里苗人头领接酒菜的原地对白 */
void draw_serve_leader_in_place();
/* 绘制客房二里送酒菜后的原地对白 */
void draw_serve_room_in_place();
/* 绘制当前客栈场景并叠加道士对白，不切固定分镜位置 */
void draw_drunk_dialog_in_place();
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
/* 绘制事件触发调试信息框 */
void draw_inn_trigger_debug_box();
/* 绘制 2.5D 斜 45 度方向指南针 */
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
/* 获取当前房间的可行走遮罩 */
char *current_room_walk_mask();
/* 获取当前房间的覆盖遮罩 */
char *current_room_overlay_mask();
/* 获取当前场景的可行走覆盖遮罩 */
char *current_walk_overlay_mask();
/* 获取当前房间的背景大图缓冲区 */
char *current_room_pan_buf();
/* 计算当前应加载的大厅背景索引 */
int current_hall_pan_key();
/* 确保当前需要的大厅背景已加载 */
int ensure_hall_pan_loaded();
/* 判断当前是否处于房间模式（大厅剧情未完成） */
int room_hub_mode();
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
/* 计算当前大厅视口 Y 坐标（世界坐标，含边界裁剪） */
int current_hall_view_y();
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
/* 绘制客栈交互界面（背景+UI） */
void draw_inn_interact_screen();
/* 重置所有剧情进度和状态 */
void reset_story_progress();
/* 进入客栈自由探索模式 */
void enter_inn_hub();
/* 触发下一段剧情 */
void start_next_inn_story();
/* 结束侧房内的临时对白并回到房间探索 */
void finish_guest_room_dialog();
/* 启动送菜任务流程 */
void start_serve_flow();
/* 获取送菜任务流程的最后一页步数 */
int serve_flow_last_page();
/* 获取送菜任务的当前阶段 */
int serve_flow_stage();
/* 检测是否有方向键按下 */
int inn_nav_key_down();
/* 检测屏幕坐标是否在可行走区域（旧版硬编码） */
int inn_walkable_pos(int x, int y);
/* 根据当前世界坐标同步判定所在区域 */
void sync_inn_area_from_pos();
/* 根据区域设置主角的锚点世界坐标和屏幕位置 */
void set_inn_anchor_for_area(int area);
/* 启动楼梯自动移动（记录起点，沿整段直线推进） */
void begin_inn_stair_auto(int dir, int target_x, int target_y);
/* 启动大厅里的自动走位（用于大厅对白结束后的定点落位） */
void begin_inn_auto_walk(int target_x, int target_y, int final_dir);
/* 统一的门口场景切换触发判定 */
int scene_transfer_trigger_hit(int world_x, int world_y, int trigger_x, int trigger_y);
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
/* 判断客房二送菜是否到达自动接近触发点 */
int aunt_room_serve_auto_trigger_ready();
/* 启动李大娘从楼上梯口下楼去厨房的路线 */
void begin_aunt_descend_to_kitchen();
/* 判断是否满足房间自动转场条件 */
int room_auto_transition_ready();
/* 判断是否满足大厅到柴房的自动切换条件 */
int hall_storage_room_transition_ready();
/* 判断是否满足大厅到李大娘卧室的自动切换条件 */
int hall_aunt_room_transition_ready();
/* 判断是否满足大厅到李逍遥卧室的自动切换条件 */
int hall_player_room_transition_ready();
/* 判断是否满足大厅到厨房的自动切换条件 */
int hall_kitchen_room_transition_ready();
/* 判断是否满足柴房返回大厅的自动切换条件 */
int storage_room_exit_ready();
/* 判断是否满足李大娘卧室返回大厅的自动切换条件 */
int aunt_room_exit_ready();
/* 判断是否满足李逍遥卧室返回大厅的自动切换条件 */
int player_room_exit_ready();
/* 判断是否满足厨房返回大厅的自动切换条件 */
int kitchen_room_exit_ready();
/* 判断是否满足大厅入口自动触发李大娘和苗人对话 */
int corridor_auto_trigger_ready();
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
/* 获取指定脚本的操作数组指针 */
int *inn_script_ops(int script_id);
/* 获取指定脚本的操作数量 */
int inn_script_count(int script_id);
/* 启动指定剧情片段 */
void start_story_segment(int segment);
/* 结束当前剧情阶段并执行对应完成脚本 */
void finish_current_story_phase();
/* 处理固定对白阶段的回车翻页与段末收尾 */
void update_story_page_input(int *step, int *key_lock, int last_step);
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
int save_header_supported(struct SaveHeader *header);
/* 按当前最小实现映射并载入一个兼容旧档 */
int apply_compatible_save(struct SaveHeader *header);
/* 读取指定记录槽位 */
int load_selected_save_slot(int slot);
/* 绘制旧档记录槽位菜单 */
void draw_load_slot_screen();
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
/* 更新客房一对白阶段 */
void update_guest_room_left_phase();
/* 更新客房二对白阶段 */
void update_guest_room_right_phase();
/* 更新厨房里李大娘的单页对白 */
void update_kitchen_aunt_dialog_phase();
/* 更新旧档记录槽位菜单 */
void update_load_slot_phase();
/* 更新旧档提示页 */
void update_load_notice_phase();
/* 根据当前 phase 分发到对应更新函数 */
void update_current_phase();

#include "story_intro_data.inc"

/* 绘制客房一对白：苗人嫌累，只想早点休息。 */
void draw_guest_room_left_screen()
{
    draw_room_pan_background();
    draw_inn_actor();
    draw_story_dialog_box(1, 59, "苗人：", "呵～累了，想早点休息", 0, 0, 0);
}

/* 绘制客房二对白：靠近哪个随从，就只说那个人的一句。 */
void draw_guest_room_right_screen()
{
    draw_room_pan_background();
    draw_inn_actor();
    if (g_guest_room_right_step == INN_OBJECT_FOOD_LACKEY)
    {
        draw_story_dialog_box(1, 60, "苗人随从乙：", "喂！店小二，大爷们饿了", "快点把酒菜送上来", 0, 0);
    }
    else
    {
        draw_story_dialog_box(1, 60, "苗人随从甲：", "呵．．累了，想早点睡", 0, 0, 0);
    }
}

/* 绘制厨房对白：乞丐还没打发前，李大娘只会催李逍遥先去处理门口的事。 */
void draw_kitchen_aunt_dialog_screen()
{
    draw_room_pan_background();
    draw_inn_walkable_overlay();
    draw_inn_actor();
    if (story_flag(STORY_FLAG_KITCHEN_HELP_READY))
    {
        draw_story_dialog_box(1, 55, "李大娘：", "逍遥！快把桌上的酒菜端上楼去！", 0, 0, 0);
    }
    else
    {
        draw_story_dialog_box(1, 55, "李大娘：", "门口那个乞丐赶走了没有？", 0, 0, 0);
    }
}

/* 李大娘在厨房交代送菜时，直接在当前厨房场景原地对白。 */
void draw_serve_prompt_in_place()
{
    draw_room_pan_background();
    draw_inn_actor();
    draw_story_dialog_box(1, 55, "李大娘：", "对了！就是那盘", "赶快端去给楼上的客倌", 0, 0);
}

/* 送酒菜给苗人头领时，直接在客房一原地对白。 */
void draw_serve_leader_in_place()
{
    draw_room_pan_background();
    draw_inn_actor();
    draw_story_dialog_box(1, 59, "苗人头领：", "送酒菜来啊？我还不饿，你先", "拿到隔璧给我的手下们吃", 0, 0);
}

/* 客房二阶段的原地对白与摆盘后对话。 */
void draw_serve_room_in_place()
{
    draw_room_pan_background();
    draw_inn_walkable_overlay();
    if (g_serve_step >= 4)
    {
        draw_aunt_room_serve_sprite();
    }
    draw_inn_actor();

    if (g_serve_step == 2)
    {
        draw_story_dialog_box(1, 0, "李逍遥：", "两位大爷！酒菜送来了", 0, 0, 0);
    }
    else if (g_serve_step == 3)
    {
        draw_story_dialog_box(1, 0, 0, "拿进来！", 0, 0, 0);
    }
    else if (g_serve_step == 4)
    {
        draw_story_dialog_box(1, 60, "苗人喽啰：", "嗯～这是什么酒呀？", "一点味道也没有！", 0, 0);
    }
    else if (g_serve_step == 5)
    {
        draw_story_dialog_box(0, 1, "李逍遥：", "哦！大爷您有所不知，此酒乃", "本地的名产～桂花酒，清香甘", "醇无比，连当朝的贵妃娘娘都", "爱喝的不得了呢！");
    }
    else if (g_serve_step == 6)
    {
        draw_story_dialog_box(1, 60, "苗人喽啰：", "拿走！拿走！我们喝惯烈酒", "才不要娘们喝的酒。", 0, 0);
    }
    else if (g_serve_step == 7)
    {
        draw_story_dialog_box(0, 6, "李逍遥：", "那么．．小的再给您換一壶来", 0, 0, 0);
    }
    else if (g_serve_step == 8)
    {
        draw_story_dialog_box(1, 60, "苗人喽啰：", "不必了！咱们自己有带酒。", 0, 0, 0);
    }
    else
    {
        draw_story_dialog_box(2, 0, 0, "\"李逍遥把桂花酒收在怀里\"", 0, 0, 0);
    }
}

/*
 * 道士对白时沿用当前客栈自由移动场景，避免跳到固定 story branch 视口。
 * 对白文本仍沿用原来的分页内容，只把底图改成当前所在位置。
 */
void draw_drunk_dialog_in_place()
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

    if (g_drunk_step == 0)
    {
        draw_story_dialog_box(0, 1, "李逍遥：", "去去去！", "我们也很穷，没钱分给你", 0, 0);
    }
    else if (g_drunk_step == 1)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "我不是要钱，我只想讨些酒喝", "小兄弟～拜托一下嘛．．", "给我一点酒吧", 0);
    }
    else if (g_drunk_step == 2)
    {
        draw_story_dialog_box(0, 7, "李逍遥：", "不成！不成！给婶婶知道了", "我准挨骂，你赶快走吧！", 0, 0);
    }
    else if (g_drunk_step == 3)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "哎呀！没酒喝我一步也走不动", "你就行行好吧．．", 0, 0);
    }
    else if (g_drunk_step == 4)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "拜托嘛～小兄弟．．", "我只要喝一小口酒就行了", 0, 0);
    }
    else if (g_drunk_step == 5)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "酒．．求求你．．一口就好", 0, 0, 0);
    }
    else if (g_drunk_step == 6)
    {
        draw_story_dialog_box(0, 8, "李逍遥：", "没见过这么赖皮的酒鬼", 0, 0, 0);
    }
    else if (g_drunk_step == 7)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "酒．．求求你．．给我酒．．", 0, 0, 0);
    }
    else if (g_drunk_step == 8)
    {
        draw_story_dialog_box(0, 1, "李逍遥：", "不行不行～这是给客人喝的", 0, 0, 0);
    }
    else if (g_drunk_step == 9)
    {
        draw_story_dialog_box(1, 0, 0, "一口．．喝一口．．就好", 0, 0, 0);
    }
    else if (g_drunk_step == 10)
    {
        draw_story_dialog_box(0, 1, "李逍遥：", "看你可怜，就给你喝一口吧", "喂～只能喝一口喔！", 0, 0);
    }
    else if (g_drunk_step == 11)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "啊．．．．好酒！", 0, 0, 0);
    }
    else if (g_drunk_step == 12)
    {
        draw_story_dialog_box(0, 10, "李逍遥：", "哎呀．．你怎么喝光了！", 0, 0, 0);
    }
    else if (g_drunk_step == 13)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "嗝～我一口就是那么大口", "真是不好意思．．", 0, 0);
    }
    else if (g_drunk_step == 14)
    {
        draw_story_dialog_box(0, 5, "李逍遥：", "你．．．你要赔我！", 0, 0, 0);
    }
    else if (g_drunk_step == 15)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "呵呵．．要钱我可没有", "你不是很想学剑吗？", 0, 0);
    }
    else if (g_drunk_step == 16)
    {
        draw_story_dialog_box(0, 10, "李逍遥：", "你怎么知道？", 0, 0, 0);
    }
    else if (g_drunk_step == 17)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "看在酒的份上", "贫道可以破例指点你几招", 0, 0);
    }
    else if (g_drunk_step == 18)
    {
        draw_story_dialog_box(0, 2, "李逍遥：", "．．你．．你要教我剑法？？", 0, 0, 0);
    }
    else if (g_drunk_step == 19)
    {
        draw_story_dialog_box(0, 9, "李逍遥：", "老伯．．您别逗我了", "您还是快走吧，要是给我婶婶", "知道我拿酒给你喝，准骂人的", 0);
    }
    else if (g_drunk_step == 20)
    {
        draw_story_dialog_box(1, 37, "醉道士：", "哈哈哈！那就明晚三更", "十里坡\"山神庙\"。不见不散！", 0, 0);
    }
    else if (g_drunk_step == 21)
    {
        draw_story_dialog_box(2, 0, 0, "\"醉道士话说完一溜烟地", "就不见了．．\"", 0, 0);
    }
    else if (g_drunk_step == 22)
    {
        draw_story_dialog_box(0, 2, 0, "咦～人呢？", 0, 0, 0);
    }
    else
    {
        draw_story_drunk_screen();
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

/* 从文件精确读取指定字节数到缓冲区 */
int load_raw_exact(char *filename, char *dst, int bytes)
{
    LAVA_FILE_HANDLE fp;
    int i;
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

/* 加载所有预处理素材资源（logo/dream/splash/menu/仙鹤/房间/大厅等） */
int load_prebaked_assets()
{
    int i;
    char filename[32];

    if (check_file_exists("logo.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("dream.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("story_seq.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("story_faces.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("story_faces_mask.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("story_actor.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("story_actor_mask.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("kitchen_serve.p4") != 0 || check_file_exists("kitchen_serve_mask.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("intro_overlay.p4") != 0 || check_file_exists("intro_overlay_mask.p4") != 0 ||
        check_file_exists("nudge_overlay.p4") != 0 || check_file_exists("nudge_overlay_mask.p4") != 0 ||
        check_file_exists("hall_overlay.p4") != 0 || check_file_exists("hall_overlay_mask.p4") != 0 ||
        check_file_exists("task_overlay.p4") != 0 || check_file_exists("task_overlay_mask.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("inn_npc.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("inn_npc_mask.p4") != 0)
    {
        return -1;
    }
    if (check_file_exists("room_intro_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("room_nudge_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("storage_room_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("aunt_room_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("corridor_room_left_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_reward_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_task_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_serve_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_drunk_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_shrimp_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_linger_leader_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_linger_lackey_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("hall_linger_food_hub_big.p2") != 0)
    {
        return -1;
    }
    if (check_file_exists("title_mask.p4") != 0)
    {
        return -1;
    }
    g_app.story_frame = -1;
    set_story_branch_frame(0);
    if (g_app.story_frame < 0)
    {
        return -1;
    }

    if (load_raw_p2_exact("splash_up.p2", g_fbp_up_buf) != 0)
    {
        return -1;
    }
    if (load_raw_p2_exact("splash_down.p2", g_fbp_down_buf) != 0)
    {
        return -1;
    }
    if (load_raw_p2_exact("menu_bg.p2", g_menu_bg_buf) != 0)
    {
        return -1;
    }
    if (load_raw_exact("title.p4", g_title_buf, TITLE_P4_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("title_mask.p4", g_title_mask_buf, TITLE_P4_BYTES) != 0)
    {
        return -1;
    }
    if (STORY_FACE_COUNT > STORY_FACE_MAX_COUNT)
    {
        log_line("story face count overflow");
        return -1;
    }
    if (load_raw_exact("story_faces.p4", g_story_face_buf, STORY_FACE_COUNT * STORY_FACE_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("story_faces_mask.p4", g_story_face_mask_buf, STORY_FACE_COUNT * STORY_FACE_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("story_actor.p4", g_story_actor_buf, STORY_ACTOR_FRAME_COUNT * STORY_ACTOR_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("story_actor_mask.p4", g_story_actor_mask_buf, STORY_ACTOR_FRAME_COUNT * STORY_ACTOR_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("kitchen_serve.p4", g_kitchen_serve_buf, KITCHEN_SERVE_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("kitchen_serve_mask.p4", g_kitchen_serve_mask_buf, KITCHEN_SERVE_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("inn_npc.p4", g_inn_npc_buf, INN_NPC_FRAME_COUNT * INN_NPC_BYTES) != 0)
    {
        return -1;
    }
    if (load_raw_exact("inn_npc_mask.p4", g_inn_npc_mask_buf, INN_NPC_FRAME_COUNT * INN_NPC_BYTES) != 0)
    {
        return -1;
    }
    if (ROOM_INTRO_PAN_W > ROOM_PAN_MAX_W || ROOM_INTRO_PAN_H > ROOM_PAN_MAX_H ||
        ROOM_NUDGE_PAN_W > ROOM_PAN_MAX_W || ROOM_NUDGE_PAN_H > ROOM_PAN_MAX_H ||
        STORAGE_ROOM_PAN_W > ROOM_PAN_MAX_W || STORAGE_ROOM_PAN_H > ROOM_PAN_MAX_H ||
        AUNT_ROOM_PAN_W > ROOM_PAN_MAX_W || AUNT_ROOM_PAN_H > ROOM_PAN_MAX_H ||
        CORRIDOR_ROOM_LEFT_PAN_W > ROOM_PAN_MAX_W || CORRIDOR_ROOM_LEFT_PAN_H > ROOM_PAN_MAX_H ||
        HALL_PAN_W > HALL_PAN_MAX_W || HALL_PAN_H > HALL_PAN_MAX_H)
    {
        log_line("room pan surface overflow");
        return -1;
    }
    if (load_raw_p2_surface("room_intro_hub_big.p2", g_room_intro_pan_buf, ROOM_INTRO_PAN_W, ROOM_INTRO_PAN_H) != 0)
    {
        return -1;
    }
    g_room_intro_pan_content_h = scan_pan_content_height(g_room_intro_pan_buf, ROOM_INTRO_PAN_W, ROOM_INTRO_PAN_H);
    if (load_raw_p2_surface("room_nudge_hub_big.p2", g_room_nudge_pan_buf, ROOM_NUDGE_PAN_W, ROOM_NUDGE_PAN_H) != 0)
    {
        return -1;
    }
    g_room_nudge_pan_content_h = scan_pan_content_height(g_room_nudge_pan_buf, ROOM_NUDGE_PAN_W, ROOM_NUDGE_PAN_H);
    if (load_raw_p2_surface("storage_room_big.p2", g_storage_room_pan_buf, STORAGE_ROOM_PAN_W, STORAGE_ROOM_PAN_H) != 0)
    {
        return -1;
    }
    g_storage_room_pan_content_h = scan_pan_content_height(g_storage_room_pan_buf, STORAGE_ROOM_PAN_W, STORAGE_ROOM_PAN_H);
    if (load_raw_p2_surface("aunt_room_big.p2", g_aunt_room_pan_buf, AUNT_ROOM_PAN_W, AUNT_ROOM_PAN_H) != 0)
    {
        return -1;
    }
    g_aunt_room_pan_content_h = scan_pan_content_height(g_aunt_room_pan_buf, AUNT_ROOM_PAN_W, AUNT_ROOM_PAN_H);
    if (load_raw_p2_surface("corridor_room_left_big.p2", g_kitchen_room_pan_buf, CORRIDOR_ROOM_LEFT_PAN_W, CORRIDOR_ROOM_LEFT_PAN_H) != 0)
    {
        return -1;
    }
    g_kitchen_room_pan_content_h = scan_pan_content_height(g_kitchen_room_pan_buf, CORRIDOR_ROOM_LEFT_PAN_W, CORRIDOR_ROOM_LEFT_PAN_H);
    g_loaded_hall_pan_key = -1;

    for (i = 0; i < 8; i++)
    {
        sprintf(filename, "crane_s%d.p4", i);
        if (load_raw_exact(filename, g_crane_small_buf[i], CRANE_SMALL_BYTES) != 0)
        {
            return -1;
        }

        sprintf(filename, "crane_m%d.p4", i);
        if (load_raw_exact(filename, g_crane_mid_buf[i], CRANE_MID_BYTES) != 0)
        {
            return -1;
        }

        sprintf(filename, "crane_l%d.p4", i);
        if (load_raw_exact(filename, g_crane_large_buf[i], CRANE_LARGE_BYTES) != 0)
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

/* 从 story_seq.p2 加载故事分支画面的指定帧到临时缓冲区 */
int load_story_branch_frame(int frame)
{
    LAVA_FILE_HANDLE fp;
    int i;
    int c;
    long offset;

    fp = fopen("story_seq.p2", "rb");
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
        g_chunk_buf[i * 2] = ((((c >> 6) & 3) * 5) << 4) | (((c >> 4) & 3) * 5);
        g_chunk_buf[i * 2 + 1] = ((((c >> 2) & 3) * 5) << 4) | ((c & 3) * 5);
    }
    fclose(fp);
    return 0;
}

/* 从多帧 p4 文件加载一张全屏 overlay/mask。 */
int load_story_overlay_frame(char *filename, int frame, char *dst)
{
    LAVA_FILE_HANDLE fp;
    int i;
    int c;
    long offset;

    fp = fopen(filename, "rb");
    if (fp == 0)
    {
        return -1;
    }

    offset = (long)frame * SCREEN_BYTES;
    fseek(fp, offset, SEEK_SET);
    for (i = 0; i < SCREEN_BYTES; i++)
    {
        c = getc(fp);
        if (c < 0)
        {
            fclose(fp);
            return -1;
        }
        dst[i] = c;
    }
    fclose(fp);
    return 0;
}

/* 解析故事 overlay 帧号：首幕第 15 页在停留期间自动播李大娘离房四帧。 */
int resolve_story_overlay_frame(int frame)
{
    int idx;

    if (g_app.phase == 4 && g_intro_step == 15 && frame == 15)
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
    if (g_app.story_frame == frame)
    {
        return;
    }
    if (load_story_branch_frame(frame) == 0)
    {
        g_app.story_frame = frame;
    }
}

/* 解析故事分支帧号，对特殊步进替换为角色走动动画帧 */
int resolve_story_branch_frame(int frame)
{
    if (g_app.phase == 4 && g_intro_step == 19 && frame == 9)
    {
        return current_intro_walkout_frame();
    }
    if (g_app.phase == 4 && g_intro_step == 15 && frame == 5)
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
void draw_story_overlay_screen(char *overlay_name, char *mask_name, int frame)
{
    frame = resolve_story_overlay_frame(frame);

    if (load_story_overlay_frame(mask_name, frame, g_story_overlay_mask_buf) != 0)
    {
        return;
    }
    if (load_story_overlay_frame(overlay_name, frame, g_story_overlay_buf) != 0)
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

/* 根据 face_id 查找角色头像在预加载数据中的指针 */
char *story_face_ptr(int face_id)
{
    int i;

    for (i = 0; i < STORY_FACE_COUNT; i++)
    {
        if (g_story_face_ids[i] == face_id)
        {
            return g_story_face_buf + i * STORY_FACE_BYTES;
        }
    }
    return 0;
}

/* 根据 face_id 查找角色头像遮罩在预加载数据中的指针 */
char *story_face_mask_ptr(int face_id)
{
    int i;

    for (i = 0; i < STORY_FACE_COUNT; i++)
    {
        if (g_story_face_ids[i] == face_id)
        {
            return g_story_face_mask_buf + i * STORY_FACE_BYTES;
        }
    }
    return 0;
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

/* 绘制操作提示框（两行白色文字在半透明底板上） */
void draw_story_hint_box(char *line0, char *line1)
{
    int box_x0;
    int box_x1;

    if (g_app.phase == 5 && g_inn_help_hidden)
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

    if (g_app.phase == 5 && g_inn_help_hidden)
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

    if (g_app.phase == 5 && g_inn_help_hidden)
    {
        return;
    }

    SetBgColor(0);
    SetFgColor(15);
    box_x = 0;
    sprintf(line0, "目标:%s", current_inn_trigger_name());
    TextOut(box_x, 2, line0, 0x0c);
    if (corridor_hub_mode())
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
    int talk_object;
    int trigger_ok;
    int target_world_x;
    int target_world_y;
    int player_tx;
    int player_ty;
    int player_h;
    int door_tx;
    int door_ty;
    int door_h;
    char line0[24];
    char line1[24];
    char line2[24];

    if (g_app.phase == 5 && g_inn_help_hidden)
    {
        return;
    }

    cx = g_inn_world_x;
    cy = g_inn_world_y;

    if (room_hub_mode() && !story_flag(STORY_FLAG_NUDGE_DONE))
    {
        tx = INN_ROOM_WORLD_X;
        ty = INN_ROOM_WORLD_Y;
    }
    else if (room_hub_mode())
    {
        tx = INN_ROOM_DOOR_WORLD_X;
        ty = INN_ROOM_DOOR_WORLD_Y;
    }
    else if (corridor_hub_mode())
    {
        tx = INN_CORRIDOR_HALL_WORLD_X;
        ty = INN_CORRIDOR_HALL_WORLD_Y;
    }
    else if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        tx = g_inn_object_x[INN_OBJECT_AUNT];
        ty = g_inn_object_y[INN_OBJECT_AUNT];
    }
    else if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
        {
            tx = INN_DRUNK_TALK_WORLD_X;
            ty = INN_DRUNK_TALK_WORLD_Y;
        }
        else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            if (kitchen_room_mode())
            {
                if (story_flag(STORY_FLAG_SERVE_TABLE_READY))
                {
                    tx = INN_KITCHEN_TABLE_WORLD_X;
                    ty = INN_KITCHEN_TABLE_WORLD_Y;
                }
                else
                {
                    tx = INN_KITCHEN_AUNT_WORLD_X;
                    ty = INN_KITCHEN_AUNT_WORLD_Y;
                }
            }
            else
            {
                tx = INN_KITCHEN_DOOR_WORLD_X;
                ty = INN_KITCHEN_DOOR_WORLD_Y;
            }
        }
        else if (serve_flow_stage() == 1)
        {
            if (storage_room_mode())
            {
                tx = INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
                ty = INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
            }
            else
            {
                tx = INN_GUEST_ROOM_LEFT_DOOR_WORLD_X;
                ty = INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y;
            }
        }
        else if (serve_flow_stage() == 2)
        {
            if (aunt_room_mode())
            {
                tx = INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X;
                ty = INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y;
            }
            else
            {
                tx = INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X;
                ty = INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y;
            }
        }
        else
        {
            tx = INN_STAIRS_WORLD_X;
            ty = INN_STAIRS_WORLD_Y;
        }
    }
    else if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        tx = g_inn_object_x[INN_OBJECT_DRUNK];
        ty = g_inn_object_y[INN_OBJECT_DRUNK];
    }
    else if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        tx = g_inn_object_x[INN_OBJECT_AUNT];
        ty = g_inn_object_y[INN_OBJECT_AUNT];
    }
    else
    {
        tx = g_inn_object_x[INN_OBJECT_LEADER];
        ty = g_inn_object_y[INN_OBJECT_LEADER];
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
        target_world_x = tx;
        target_world_y = ty;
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

    TextOut(27, 90, "N", 0x0c);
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

/* 判断当前是否处于任一室内房间模式。 */
int indoor_room_mode()
{
    return room_hub_mode() || storage_room_mode() || aunt_room_mode() || player_room_mode() || kitchen_room_mode();
}

/* 计算当前房间视口 X 世界坐标（跟随主角，含边界裁剪） */
int current_room_view_x()
{
    int view_x;
    int min_view_x;
    int max_view_x;

    view_x = g_inn_world_x - 160;
    if (storage_room_mode())
    {
        min_view_x = STORAGE_ROOM_PAN_VIEW_X;
        max_view_x = STORAGE_ROOM_PAN_MAX_VIEW_X;
    }
    else if (aunt_room_mode())
    {
        min_view_x = AUNT_ROOM_PAN_VIEW_X;
        max_view_x = AUNT_ROOM_PAN_MAX_VIEW_X;
    }
    else if (player_room_mode())
    {
        min_view_x = ROOM_NUDGE_PAN_VIEW_X;
        max_view_x = ROOM_NUDGE_PAN_MAX_VIEW_X;
    }
    else if (kitchen_room_mode())
    {
        min_view_x = CORRIDOR_ROOM_LEFT_PAN_VIEW_X;
        max_view_x = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_X;
    }
    else if (kitchen_room_mode())
    {
        min_view_x = CORRIDOR_ROOM_LEFT_PAN_VIEW_X;
        max_view_x = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_X;
    }
    else if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        min_view_x = ROOM_INTRO_PAN_VIEW_X;
        max_view_x = ROOM_INTRO_PAN_MAX_VIEW_X;
    }
    else
    {
        min_view_x = ROOM_NUDGE_PAN_VIEW_X;
        max_view_x = ROOM_NUDGE_PAN_MAX_VIEW_X;
    }

    if (view_x < min_view_x)
    {
        view_x = min_view_x;
    }
    if (view_x > max_view_x)
    {
        view_x = max_view_x;
    }
    return view_x;
}

/* 计算当前房间视口 Y 世界坐标（跟随主角，含边界裁剪） */
int current_room_view_y()
{
    int view_y;
    int min_view_y;
    int max_view_y;

    view_y = g_inn_world_y - 112;
    if (storage_room_mode())
    {
        min_view_y = STORAGE_ROOM_PAN_VIEW_Y;
        max_view_y = STORAGE_ROOM_PAN_MAX_VIEW_Y;
    }
    else if (aunt_room_mode())
    {
        min_view_y = AUNT_ROOM_PAN_VIEW_Y;
        max_view_y = AUNT_ROOM_PAN_MAX_VIEW_Y;
    }
    else if (player_room_mode())
    {
        min_view_y = ROOM_NUDGE_PAN_VIEW_Y;
        max_view_y = ROOM_NUDGE_PAN_MAX_VIEW_Y;
    }
    else if (kitchen_room_mode())
    {
        min_view_y = CORRIDOR_ROOM_LEFT_PAN_VIEW_Y;
        max_view_y = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_Y;
    }
    else if (kitchen_room_mode())
    {
        min_view_y = CORRIDOR_ROOM_LEFT_PAN_VIEW_Y;
        max_view_y = CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_Y;
    }
    else if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        min_view_y = ROOM_INTRO_PAN_VIEW_Y;
        max_view_y = ROOM_INTRO_PAN_MAX_VIEW_Y;
    }
    else
    {
        min_view_y = ROOM_NUDGE_PAN_VIEW_Y;
        max_view_y = ROOM_NUDGE_PAN_MAX_VIEW_Y;
    }

    if (view_y < min_view_y)
    {
        view_y = min_view_y;
    }
    if (view_y > max_view_y)
    {
        view_y = max_view_y;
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

/* 获取当前房间的可行走遮罩数据（根据剧情阶段选择） */
char *current_room_walk_mask()
{
    if (storage_room_mode())
    {
        return g_storage_room_walk_mask;
    }
    if (aunt_room_mode())
    {
        return g_aunt_room_walk_mask;
    }
    if (player_room_mode())
    {
        return g_room_nudge_walk_mask;
    }
    if (kitchen_room_mode())
    {
        return g_corridor_room_left_walk_mask;
    }
    if (kitchen_room_mode())
    {
        return g_corridor_room_left_walk_mask;
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        /*
         * g_room_intro_walk_mask 是开场房间状态的预烘焙可走位 bitmask。
         * room_walkable_world() 会把世界坐标换算成 mask 坐标后按 bit 取值：1 可走，0 不可走。
         */
        return g_room_intro_walk_mask;
    }
    return g_room_nudge_walk_mask;
}

/* 获取当前房间的覆盖层遮罩数据（根据剧情阶段选择） */
char *current_room_overlay_mask()
{
    if (storage_room_mode())
    {
        return g_storage_room_overlay_mask;
    }
    if (aunt_room_mode())
    {
        return g_aunt_room_overlay_mask;
    }
    if (player_room_mode())
    {
        return g_room_nudge_overlay_mask;
    }
    if (kitchen_room_mode())
    {
        return g_corridor_room_left_overlay_mask;
    }
    if (kitchen_room_mode())
    {
        return g_corridor_room_left_overlay_mask;
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        return g_room_intro_overlay_mask;
    }
    return g_room_nudge_overlay_mask;
}

/* 获取当前场景的覆盖层遮罩数据（房间或大厅/走廊） */
char *current_walk_overlay_mask()
{
    if (indoor_room_mode())
    {
        return current_room_overlay_mask();
    }
    if (corridor_hub_mode())
    {
        return g_hall_overlay_mask;
    }
    return g_hall_overlay_mask;
}

/* 获取当前房间的背景大图缓冲区指针（根据剧情阶段选择） */
char *current_room_pan_buf()
{
    if (storage_room_mode())
    {
        return g_storage_room_pan_buf;
    }
    if (aunt_room_mode())
    {
        return g_aunt_room_pan_buf;
    }
    if (player_room_mode())
    {
        return g_room_nudge_pan_buf;
    }
    if (kitchen_room_mode())
    {
        return g_kitchen_room_pan_buf;
    }
    if (kitchen_room_mode())
    {
        return g_kitchen_room_pan_buf;
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        return g_room_intro_pan_buf;
    }
    return g_room_nudge_pan_buf;
}

/* 根据剧情进度计算当前应加载的大厅背景索引号 */
int current_hall_pan_key()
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

/* 确保当前需要的大厅背景已加载到缓冲区（按需加载，带缓存） */
int ensure_hall_pan_loaded()
{
    int key;

    key = current_hall_pan_key();
    if (key == g_loaded_hall_pan_key)
    {
        return 0;
    }

    if (key == 0)
    {
        if (load_raw_p2_surface("hall_reward_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 1)
    {
        if (load_raw_p2_surface("hall_task_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 2)
    {
        if (load_raw_p2_surface("hall_serve_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 3)
    {
        if (load_raw_p2_surface("hall_drunk_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 4)
    {
        if (load_raw_p2_surface("hall_shrimp_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 5)
    {
        if (load_raw_p2_surface("hall_linger_leader_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (key == 6)
    {
        if (load_raw_p2_surface("hall_linger_lackey_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
        {
            return -1;
        }
    }
    else if (load_raw_p2_surface("hall_linger_food_hub_big.p2", g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H) != 0)
    {
        return -1;
    }

    g_hall_pan_content_h = scan_pan_content_height(g_hall_pan_buf, HALL_PAN_W, HALL_PAN_H);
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
    int view_x;

    view_x = g_inn_world_x - 160;
    if (view_x < HALL_PAN_VIEW_X)
    {
        view_x = HALL_PAN_VIEW_X;
    }
    if (view_x > HALL_PAN_MAX_VIEW_X)
    {
        view_x = HALL_PAN_MAX_VIEW_X;
    }
    return view_x;
}

/* 计算当前大厅视口 Y 世界坐标（跟随主角，含边界裁剪） */
int current_hall_view_y()
{
    int view_y;

    view_y = g_inn_world_y - 112;
    if (view_y < HALL_PAN_VIEW_Y)
    {
        view_y = HALL_PAN_VIEW_Y;
    }
    if (view_y > HALL_PAN_MAX_VIEW_Y)
    {
        view_y = HALL_PAN_MAX_VIEW_Y;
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
    int min_x;
    int min_y;
    int width;
    int height;
    int mask_x;
    int mask_y;

    if (storage_room_mode())
    {
        min_x = STORAGE_ROOM_MASK_MIN_X;
        min_y = STORAGE_ROOM_MASK_MIN_Y;
        width = STORAGE_ROOM_MASK_W;
        height = STORAGE_ROOM_MASK_H;
    }
    else if (aunt_room_mode())
    {
        min_x = AUNT_ROOM_MASK_MIN_X;
        min_y = AUNT_ROOM_MASK_MIN_Y;
        width = AUNT_ROOM_MASK_W;
        height = AUNT_ROOM_MASK_H;
    }
    else if (player_room_mode())
    {
        min_x = ROOM_NUDGE_MASK_MIN_X;
        min_y = ROOM_NUDGE_MASK_MIN_Y;
        width = ROOM_NUDGE_MASK_W;
        height = ROOM_NUDGE_MASK_H;
    }
    else if (kitchen_room_mode())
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
        min_x = CORRIDOR_ROOM_LEFT_MASK_MIN_X;
        min_y = CORRIDOR_ROOM_LEFT_MASK_MIN_Y;
        width = CORRIDOR_ROOM_LEFT_MASK_W;
        height = CORRIDOR_ROOM_LEFT_MASK_H;
    }
    else if (kitchen_room_mode())
    {
        min_x = CORRIDOR_ROOM_LEFT_MASK_MIN_X;
        min_y = CORRIDOR_ROOM_LEFT_MASK_MIN_Y;
        width = CORRIDOR_ROOM_LEFT_MASK_W;
        height = CORRIDOR_ROOM_LEFT_MASK_H;
    }
    else if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        min_x = ROOM_INTRO_MASK_MIN_X;
        min_y = ROOM_INTRO_MASK_MIN_Y;
        width = ROOM_INTRO_MASK_W;
        height = ROOM_INTRO_MASK_H;
    }
    else
    {
        min_x = ROOM_NUDGE_MASK_MIN_X;
        min_y = ROOM_NUDGE_MASK_MIN_Y;
        width = ROOM_NUDGE_MASK_W;
        height = ROOM_NUDGE_MASK_H;
    }

    if (world_x < min_x || world_y < min_y)
    {
        return 0;
    }

    mask_x = (world_x - min_x) / 2;
    mask_y = world_y - min_y;
    if (mask_x < 0 || mask_x >= width || mask_y < 0 || mask_y >= height)
    {
        return 0;
    }

    return get_packed_bit(current_room_walk_mask(), (long)mask_y * width + mask_x);
}

/* 检测大厅世界坐标是否在可行走区域（通过位遮罩判定） */
int hall_walkable_world(int world_x, int world_y)
{
    int mask_x;
    int mask_y;
    long bit_index;

    if (world_x < HALL_MASK_MIN_X || world_y < HALL_MASK_MIN_Y)
    {
        return 0;
    }

    mask_x = (world_x - HALL_MASK_MIN_X) / 2;
    mask_y = world_y - HALL_MASK_MIN_Y;
    if (mask_x < 0 || mask_x >= HALL_MASK_W || mask_y < 0 || mask_y >= HALL_MASK_H)
    {
        return 0;
    }

    bit_index = (long)mask_y * HALL_MASK_W + mask_x;
    return get_packed_bit(g_hall_walk_mask, bit_index);
}

/* 绘制房间背景大图（从预烘焙全景图裁剪视口区域） */
void draw_room_pan_background()
{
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

    src = current_room_pan_buf();
    if (storage_room_mode())
    {
        src_w = STORAGE_ROOM_PAN_W;
        src_h = STORAGE_ROOM_PAN_H;
        crop_x = (current_room_view_x() - STORAGE_ROOM_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - STORAGE_ROOM_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_storage_room_pan_content_h;
    }
    else if (aunt_room_mode())
    {
        src_w = AUNT_ROOM_PAN_W;
        src_h = AUNT_ROOM_PAN_H;
        crop_x = (current_room_view_x() - AUNT_ROOM_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - AUNT_ROOM_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_aunt_room_pan_content_h;
    }
    else if (player_room_mode())
    {
        src_w = ROOM_NUDGE_PAN_W;
        src_h = ROOM_NUDGE_PAN_H;
        crop_x = (current_room_view_x() - ROOM_NUDGE_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - ROOM_NUDGE_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_room_nudge_pan_content_h;
    }
    else if (kitchen_room_mode())
    {
        src_w = CORRIDOR_ROOM_LEFT_PAN_W;
        src_h = CORRIDOR_ROOM_LEFT_PAN_H;
        crop_x = (current_room_view_x() - CORRIDOR_ROOM_LEFT_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - CORRIDOR_ROOM_LEFT_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_kitchen_room_pan_content_h;
    }
    else if (kitchen_room_mode())
    {
        src_w = CORRIDOR_ROOM_LEFT_PAN_W;
        src_h = CORRIDOR_ROOM_LEFT_PAN_H;
        crop_x = (current_room_view_x() - CORRIDOR_ROOM_LEFT_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - CORRIDOR_ROOM_LEFT_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_kitchen_room_pan_content_h;
    }
    else if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        src_w = ROOM_INTRO_PAN_W;
        src_h = ROOM_INTRO_PAN_H;
        crop_x = (current_room_view_x() - ROOM_INTRO_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - ROOM_INTRO_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_room_intro_pan_content_h;
    }
    else
    {
        src_w = ROOM_NUDGE_PAN_W;
        src_h = ROOM_NUDGE_PAN_H;
        crop_x = (current_room_view_x() - ROOM_NUDGE_PAN_VIEW_X) * SCREEN_W / FBP_W;
        crop_y = (current_room_view_y() - ROOM_NUDGE_PAN_VIEW_Y) * SCREEN_H / FBP_H;
        src_content_h = g_room_nudge_pan_content_h;
    }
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

    src_stride = (HALL_PAN_W + 1) / 2;
    crop_x = (current_hall_view_x() - HALL_PAN_VIEW_X) * SCREEN_W / FBP_W;
    crop_y = (current_hall_view_y() - HALL_PAN_VIEW_Y) * SCREEN_H / FBP_H;

    for (y = 0; y < SCREEN_H; y++)
    {
        for (x = 0; x < SCREEN_W; x++)
        {
            sx = crop_x + x;
            sy = crop_y + y;
            if (sx < 0 || sx >= HALL_PAN_W || sy < 0 || sy >= g_hall_pan_content_h)
            {
                color = 15;
            }
            else
            {
                color = get_packed_pixel(g_hall_pan_buf, src_stride, sx, sy);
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
    int draw_bottom[INN_OBJECT_COUNT + 1];
    int order[INN_OBJECT_COUNT + 1];
    int count;
    int obj_x;
    int obj_y;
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
        for (i = 0; i < INN_OBJECT_COUNT; i++)
        {
            if (!inn_object_visible(i))
            {
                continue;
            }
            if (storage_room_mode() && i != INN_OBJECT_LEADER)
            {
                continue;
            }
            if (storage_room_mode() && !inn_object_in_storage_room(i))
            {
                continue;
            }
            if (aunt_room_mode() && i != INN_OBJECT_LACKEY && i != INN_OBJECT_FOOD_LACKEY)
            {
                continue;
            }
            if (aunt_room_mode() && !inn_object_in_aunt_room(i))
            {
                continue;
            }
            if (kitchen_room_mode() && (i != INN_OBJECT_AUNT || story_flag(STORY_FLAG_SERVE_DONE)))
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

            obj_x = room_world_to_screen_x(g_inn_object_x[i]);
            obj_y = room_world_to_screen_y(g_inn_object_y[i]);
            draw_w[count] = INN_NPC_W;
            draw_h[count] = INN_NPC_H;
            draw_x[count] = obj_x - INN_NPC_W / 2;
            draw_y[count] = obj_y + 1 - INN_NPC_H;
            draw_bottom[count] = obj_y + 1;
            count = count + 1;
        }
    }
    else if (!indoor_room_mode())
    {
        for (i = 0; i < INN_OBJECT_COUNT; i++)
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

            obj_x = hall_world_to_screen_x(g_inn_object_x[i]);
            obj_y = hall_world_to_screen_y(g_inn_object_y[i]);
            draw_w[count] = INN_NPC_W;
            draw_h[count] = INN_NPC_H;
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
        blit_packed_sprite_clip_h_nofade(mask_ptr[j], draw_w[j], draw_h[j], draw_w[j] / 2, draw_h[j], draw_x[j], draw_y[j]);
        blit_packed_sprite_clip_h_nofade(sprite_ptr[j], draw_w[j], draw_h[j], draw_w[j] / 2, draw_h[j], draw_x[j], draw_y[j]);
    }
    WriteBlock(0, 0, SCREEN_W, SCREEN_H, 1, g_screen_buf);
}

/* 绘制当前场景的可行走区域覆盖层（房间/走廊/大厅） */
void draw_inn_walkable_overlay()
{
    int in_room;
    int in_corridor;
    char *mask;
    int view_x;
    int view_y;
    int min_x;
    int min_y;
    int width;
    int height;
    int start_x;
    int end_x;
    int start_y;
    int end_y;
    int world_x;
    int world_y;
    int mask_x;
    int mask_y;
    long bit_index;
    int draw_point;
    int sx;
    int sy;
    int color;

    if (g_app.phase == 5 && g_inn_help_hidden)
    {
        return;
    }

    in_room = indoor_room_mode();
    in_corridor = corridor_hub_mode();
    if (in_room)
    {
        mask = current_room_walk_mask();
        view_x = current_room_view_x();
        view_y = current_room_view_y();
        if (storage_room_mode())
        {
            min_x = STORAGE_ROOM_MASK_MIN_X;
            min_y = STORAGE_ROOM_MASK_MIN_Y;
            width = STORAGE_ROOM_MASK_W;
            height = STORAGE_ROOM_MASK_H;
        }
        else if (aunt_room_mode())
        {
            min_x = AUNT_ROOM_MASK_MIN_X;
            min_y = AUNT_ROOM_MASK_MIN_Y;
            width = AUNT_ROOM_MASK_W;
            height = AUNT_ROOM_MASK_H;
        }
        else if (!story_flag(STORY_FLAG_NUDGE_DONE))
        {
            min_x = ROOM_INTRO_MASK_MIN_X;
            min_y = ROOM_INTRO_MASK_MIN_Y;
            width = ROOM_INTRO_MASK_W;
            height = ROOM_INTRO_MASK_H;
        }
        else
        {
            min_x = ROOM_NUDGE_MASK_MIN_X;
            min_y = ROOM_NUDGE_MASK_MIN_Y;
            width = ROOM_NUDGE_MASK_W;
            height = ROOM_NUDGE_MASK_H;
        }
    }
    else if (in_corridor)
    {
        mask = g_hall_walk_mask;
        view_x = current_hall_view_x();
        view_y = current_hall_view_y();
        min_x = HALL_MASK_MIN_X;
        min_y = HALL_MASK_MIN_Y;
        width = HALL_MASK_W;
        height = HALL_MASK_H;
    }
    else
    {
        mask = g_hall_walk_mask;
        view_x = current_hall_view_x();
        view_y = current_hall_view_y();
        min_x = HALL_MASK_MIN_X;
        min_y = HALL_MASK_MIN_Y;
        width = HALL_MASK_W;
        height = HALL_MASK_H;
    }

    start_x = view_x;
    if (start_x < min_x)
    {
        start_x = min_x;
    }
    end_x = view_x + FBP_W;
    if (end_x > min_x + (width - 1) * 2)
    {
        end_x = min_x + (width - 1) * 2;
    }
    if (((start_x - min_x) & 1) != 0)
    {
        start_x = start_x + 1;
    }

    start_y = view_y - 10;
    if (start_y < min_y)
    {
        start_y = min_y;
    }
    end_y = view_y - 10 + FBP_H;
    if (end_y > min_y + height - 1)
    {
        end_y = min_y + height - 1;
    }

    for (world_y = start_y; world_y <= end_y; world_y++)
    {
        for (world_x = start_x; world_x <= end_x; world_x = world_x + 2)
        {
            if (in_corridor && !hall_walkable_world(world_x, world_y))
            {
                continue;
            }
            if (!in_room && !in_corridor && !hall_walkable_world(world_x, world_y))
            {
                continue;
            }

            mask_x = (world_x - min_x) / 2;
            mask_y = world_y - min_y;
            bit_index = mask_y * width + mask_x;
            if (!get_packed_bit(mask, bit_index))
            {
                continue;
            }

            draw_point = 0;
            /*
             * 这里的 walk mask 不是 0 度正交网格，而是按菱形半格连通：
             * 邻接方向对应 world-space 的 (-2,-1)/(+2,-1)/(-2,+1)/(+2,+1)。
             * 用上下左右去判边界会把内部点也误判成边界，导致满屏雪花点。
             */
            if (mask_x <= 0 || mask_y <= 0 || !get_packed_bit(mask, bit_index - width - 1) ||
                mask_x + 1 >= width || mask_y <= 0 || !get_packed_bit(mask, bit_index - width + 1) ||
                mask_x <= 0 || mask_y + 1 >= height || !get_packed_bit(mask, bit_index + width - 1) ||
                mask_x + 1 >= width || mask_y + 1 >= height || !get_packed_bit(mask, bit_index + width + 1))
            {
                draw_point = 1;
            }

            if (!draw_point)
            {
                continue;
            }

            sx = (world_x - view_x) * SCREEN_W / FBP_W;
            sy = (world_y - view_y + 10) * SCREEN_H / FBP_H;
            if (sx < 0 || sx >= SCREEN_W || sy < 0 || sy >= SCREEN_H)
            {
                continue;
            }

            if (((sx ^ sy) & 1) != 0)
            {
                continue;
            }

            color = get_packed_pixel(g_screen_buf, SCREEN_STRIDE, sx, sy);
            if (color >= 8)
            {
                color = color - 4;
            }
            else
            {
                color = color + 4;
            }
            put_screen_pixel(sx, sy, color);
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
char *story_actor_mask_ptr(int frame_idx)
{
    if (frame_idx < 0 || frame_idx >= STORY_ACTOR_FRAME_COUNT)
    {
        frame_idx = 0;
    }
    return g_story_actor_mask_buf + frame_idx * STORY_ACTOR_BYTES;
}

/* 获取指定帧索引的主角精灵数据指针（朝向*3+帧号） */
char *story_actor_ptr(int frame_idx)
{
    if (frame_idx < 0 || frame_idx >= STORY_ACTOR_FRAME_COUNT)
    {
        frame_idx = 0;
    }
    return g_story_actor_buf + frame_idx * STORY_ACTOR_BYTES;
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
    g_inn_area = area;
    if (area == INN_AREA_ROOM)
    {
        g_inn_pos_x = INN_ROOM_POS_X;
        g_inn_pos_y = INN_ROOM_POS_Y;
        g_inn_world_x = INN_ROOM_WORLD_X;
        g_inn_world_y = INN_ROOM_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_CORRIDOR)
    {
        g_inn_pos_x = INN_CORRIDOR_POS_X;
        g_inn_pos_y = INN_CORRIDOR_POS_Y;
        g_inn_world_x = INN_CORRIDOR_DOOR_WORLD_X;
        g_inn_world_y = INN_CORRIDOR_DOOR_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_STAIRS)
    {
        g_inn_pos_x = INN_STAIRS_POS_X;
        g_inn_pos_y = INN_STAIRS_POS_Y;
        g_inn_world_x = INN_STAIRS_WORLD_X;
        g_inn_world_y = INN_STAIRS_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_STORAGE_ROOM)
    {
        g_inn_pos_x = INN_ROOM_POS_X;
        g_inn_pos_y = INN_ROOM_POS_Y;
        g_inn_world_x = INN_STORAGE_ROOM_WORLD_X;
        g_inn_world_y = INN_STORAGE_ROOM_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_AUNT_ROOM)
    {
        g_inn_pos_x = INN_ROOM_POS_X;
        g_inn_pos_y = INN_ROOM_POS_Y;
        g_inn_world_x = INN_AUNT_ROOM_WORLD_X;
        g_inn_world_y = INN_AUNT_ROOM_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_CORRIDOR_ROOM_LEFT)
    {
        g_inn_pos_x = INN_ROOM_POS_X;
        g_inn_pos_y = INN_ROOM_POS_Y;
        g_inn_world_x = INN_CORRIDOR_ROOM_LEFT_WORLD_X;
        g_inn_world_y = INN_CORRIDOR_ROOM_LEFT_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else if (area == INN_AREA_KITCHEN)
    {
        g_inn_pos_x = INN_ROOM_POS_X;
        g_inn_pos_y = INN_ROOM_POS_Y;
        g_inn_world_x = INN_KITCHEN_WORLD_X;
        g_inn_world_y = INN_KITCHEN_WORLD_Y;
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
    }
    else
    {
        g_inn_pos_x = INN_HALL_POS_X;
        g_inn_pos_y = INN_HALL_POS_Y;
        if (!hall_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = INN_HALL_WORLD_X;
            g_inn_world_y = INN_HALL_WORLD_Y;
        }
        g_inn_stair_auto_steps = 0;
        g_inn_stair_auto_dir = 0;
        g_inn_stair_trigger_lock = 0;
        g_inn_stair_start_x = 0;
        g_inn_stair_start_y = 0;
        g_inn_stair_target_x = 0;
        g_inn_stair_target_y = 0;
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
    return abs(world_x - trigger_x) <= 15 && abs(world_y - trigger_y) <= 12;
}

/* 判断苗人首领是否已经切进客房一。 */
int inn_object_in_storage_room(int object_id)
{
    return object_id == INN_OBJECT_LEADER &&
        g_inn_object_target_x[object_id] == INN_GUEST_ROOM_LEFT_LEADER_WORLD_X &&
        g_inn_object_target_y[object_id] == INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
}

/* 标记苗人随从是否已经进到客房二，避免在大厅里反复重生再走一遍。 */
int inn_object_in_aunt_room(int object_id)
{
    if (object_id == INN_OBJECT_LACKEY)
    {
        return g_inn_object_target_x[object_id] == INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X &&
            g_inn_object_target_y[object_id] == INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
    }
    if (object_id == INN_OBJECT_FOOD_LACKEY)
    {
        return g_inn_object_target_x[object_id] == INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X &&
            g_inn_object_target_y[object_id] == INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
    }
    return 0;
}

/* 判断李大娘是否已经切进厨房。 */
int inn_object_in_kitchen(int object_id)
{
    return object_id == INN_OBJECT_AUNT &&
        g_inn_object_target_x[object_id] == INN_KITCHEN_AUNT_WORLD_X &&
        g_inn_object_target_y[object_id] == INN_KITCHEN_AUNT_WORLD_Y;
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
        lackey_dist = abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_LACKEY]) +
            abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_LACKEY]) * 2;
    }
    if (inn_object_visible(INN_OBJECT_FOOD_LACKEY) && inn_object_in_aunt_room(INN_OBJECT_FOOD_LACKEY))
    {
        food_dist = abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_FOOD_LACKEY]) +
            abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_FOOD_LACKEY]) * 2;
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
            g_inn_object_x[INN_OBJECT_LACKEY], g_inn_object_y[INN_OBJECT_LACKEY],
            INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
    near_food = inn_object_visible(INN_OBJECT_FOOD_LACKEY) &&
        inn_object_in_aunt_room(INN_OBJECT_FOOD_LACKEY) &&
        inn_near_pos(g_inn_world_x, g_inn_world_y,
            g_inn_object_x[INN_OBJECT_FOOD_LACKEY], g_inn_object_y[INN_OBJECT_FOOD_LACKEY],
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
    spawned_from_entry = 0;
    if (!inn_object_visible(object_id))
    {
        g_inn_object_x[object_id] = 0;
        g_inn_object_y[object_id] = 0;
        g_inn_object_target_x[object_id] = 0;
        g_inn_object_target_y[object_id] = 0;
        g_inn_object_motion_dir[object_id] = 0;
        return;
    }

    g_inn_object_target_x[object_id] = inn_object_base_x(object_id);
    g_inn_object_target_y[object_id] = inn_object_base_y(object_id);
    if (g_inn_object_x[object_id] == 0 && g_inn_object_y[object_id] == 0)
    {
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            g_inn_object_x[object_id] = g_inn_object_target_x[object_id];
            g_inn_object_y[object_id] = g_inn_object_target_y[object_id];
        }
        else
        {
            inn_object_entry_target(object_id, &spawn_x, &spawn_y);
            g_inn_object_x[object_id] = spawn_x;
            g_inn_object_y[object_id] = spawn_y;
            spawned_from_entry = 1;
        }
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        g_inn_object_motion_dir[object_id] = 0;
    }
    else if (inn_object_uses_stairs_route(object_id))
    {
        if (spawned_from_entry || g_inn_object_motion_dir[object_id] == 1)
        {
            g_inn_object_motion_dir[object_id] = 1;
        }
        else
        {
            g_inn_object_motion_dir[object_id] = 0;
        }
    }
    else
    {
        g_inn_object_motion_dir[object_id] = 0;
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
            if (inn_object_uses_stairs_route(i) && g_inn_object_motion_dir[i] == 1)
            {
                g_inn_object_target_x[i] = INN_STAIRS_WORLD_X;
                g_inn_object_target_y[i] = INN_STAIRS_WORLD_Y;
            }
            else
            {
                g_inn_object_target_x[i] = inn_object_base_x(i);
                g_inn_object_target_y[i] = inn_object_base_y(i);
            }
        }
        else if (inn_object_visible(i))
        {
            inn_object_exit_target(i, &exit_x, &exit_y);
            g_inn_object_target_x[i] = exit_x;
            g_inn_object_target_y[i] = exit_y;
        }
        else
        {
            continue;
        }

        if (g_inn_object_x[i] == g_inn_object_target_x[i] && g_inn_object_y[i] == g_inn_object_target_y[i])
        {
            if (desired_visible && inn_object_uses_stairs_route(i) && g_inn_object_motion_dir[i] == 1)
            {
                g_inn_object_motion_dir[i] = 0;
                continue;
            }
            if (desired_visible &&
                i == INN_OBJECT_LEADER &&
                ((!story_flag(STORY_FLAG_TASK_DONE)) ||
                 (!story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_LEADER_DONE))) &&
                scene_transfer_trigger_hit(g_inn_object_x[i], g_inn_object_y[i],
                    INN_GUEST_ROOM_LEFT_DOOR_WORLD_X, INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y))
            {
                g_inn_object_x[i] = INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
                g_inn_object_y[i] = INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
                g_inn_object_target_x[i] = INN_GUEST_ROOM_LEFT_LEADER_WORLD_X;
                g_inn_object_target_y[i] = INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y;
                g_inn_object_dir[i] = 2;
                continue;
            }
            if (desired_visible && !story_flag(STORY_FLAG_TASK_DONE) &&
                (i == INN_OBJECT_LACKEY || i == INN_OBJECT_FOOD_LACKEY) &&
                scene_transfer_trigger_hit(g_inn_object_x[i], g_inn_object_y[i],
                    INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X, INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y))
            {
                if (i == INN_OBJECT_LACKEY)
                {
                    g_inn_object_x[i] = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
                    g_inn_object_y[i] = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
                    g_inn_object_target_x[i] = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_X;
                    g_inn_object_target_y[i] = INN_GUEST_ROOM_RIGHT_LACKEY_WORLD_Y;
                    g_inn_object_dir[i] = 2;
                }
                else
                {
                    g_inn_object_x[i] = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
                    g_inn_object_y[i] = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
                    g_inn_object_target_x[i] = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_X;
                    g_inn_object_target_y[i] = INN_GUEST_ROOM_RIGHT_FOOD_LACKEY_WORLD_Y;
                    g_inn_object_dir[i] = 0;
                }
                continue;
            }
            if (desired_visible && !story_flag(STORY_FLAG_SERVE_DONE) &&
                i == INN_OBJECT_AUNT &&
                scene_transfer_trigger_hit(g_inn_object_x[i], g_inn_object_y[i],
                    INN_KITCHEN_DOOR_WORLD_X, INN_KITCHEN_DOOR_WORLD_Y))
            {
                g_inn_object_x[i] = INN_KITCHEN_AUNT_WORLD_X;
                g_inn_object_y[i] = INN_KITCHEN_AUNT_WORLD_Y;
                g_inn_object_target_x[i] = INN_KITCHEN_AUNT_WORLD_X;
                g_inn_object_target_y[i] = INN_KITCHEN_AUNT_WORLD_Y;
                g_inn_object_dir[i] = 2;
                continue;
            }
            if (!desired_visible)
            {
                set_inn_object_visible(i, 0);
                continue;
            }
            g_inn_object_dir[i] = inn_object_idle_dir(i);
            continue;
        }

        move_x = 0;
        move_y = 0;
        if (g_inn_object_target_x[i] > g_inn_object_x[i])
        {
            move_x = INN_WALK_SPEED;
        }
        else if (g_inn_object_target_x[i] < g_inn_object_x[i])
        {
            move_x = -INN_WALK_SPEED;
        }
        if (g_inn_object_target_y[i] > g_inn_object_y[i])
        {
            move_y = INN_WALK_RISE;
        }
        else if (g_inn_object_target_y[i] < g_inn_object_y[i])
        {
            move_y = -INN_WALK_RISE;
        }

        if (abs(g_inn_object_target_x[i] - g_inn_object_x[i]) < INN_WALK_SPEED)
        {
            move_x = g_inn_object_target_x[i] - g_inn_object_x[i];
        }
        if (abs(g_inn_object_target_y[i] - g_inn_object_y[i]) < INN_WALK_RISE)
        {
            move_y = g_inn_object_target_y[i] - g_inn_object_y[i];
        }

        next_x = g_inn_object_x[i] + move_x;
        next_y = g_inn_object_y[i] + move_y;
        if (hall_walkable_world(next_x, next_y))
        {
            g_inn_object_x[i] = next_x;
            g_inn_object_y[i] = next_y;
        }
        else
        {
            g_inn_object_x[i] = g_inn_object_target_x[i];
            g_inn_object_y[i] = g_inn_object_target_y[i];
        }

        if (move_x < 0 && move_y < 0)
        {
            g_inn_object_dir[i] = 1;
        }
        else if (move_x > 0 && move_y < 0)
        {
            g_inn_object_dir[i] = 2;
        }
        else if (move_x < 0 && move_y > 0)
        {
            g_inn_object_dir[i] = 0;
        }
        else if (move_x > 0 && move_y > 0)
        {
            g_inn_object_dir[i] = 3;
        }

        if (g_inn_object_x[i] == g_inn_object_target_x[i] && g_inn_object_y[i] == g_inn_object_target_y[i])
        {
            if (!desired_visible)
            {
                set_inn_object_visible(i, 0);
            }
            else
            {
                g_inn_object_dir[i] = inn_object_idle_dir(i);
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
        if (abs(g_inn_object_x[i] - x) + abs(g_inn_object_y[i] - y) * 2 < 16)
        {
            return 1;
        }
    }
    return 0;
}

/* 获取当前事件触发点的屏幕 X 坐标（根据剧情进度确定目标） */
int current_inn_trigger_x()
{
    int talk_object;

    if (storage_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            return room_world_to_screen_x(INN_GUEST_ROOM_LEFT_LEADER_WORLD_X);
        }
        return room_world_to_screen_x(INN_STORAGE_ROOM_EXIT_WORLD_X);
    }
    if (aunt_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            return room_world_to_screen_x(INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X);
        }
        talk_object = nearest_aunt_room_talk_object();
        if (talk_object >= 0)
        {
            return room_world_to_screen_x(g_inn_object_x[talk_object]);
        }
        return room_world_to_screen_x(INN_AUNT_ROOM_EXIT_WORLD_X);
    }
    if (player_room_mode())
    {
        return room_world_to_screen_x(INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_X);
    }
    if (kitchen_room_mode())
    {
        if (story_flag(STORY_FLAG_TASK_DONE) && !story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                return room_world_to_screen_x(INN_KITCHEN_TABLE_WORLD_X);
            }
            return room_world_to_screen_x(INN_KITCHEN_AUNT_WORLD_X);
        }
        return room_world_to_screen_x(INN_KITCHEN_EXIT_WORLD_X);
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        if (room_hub_mode())
        {
            return room_world_to_screen_x(INN_ROOM_WORLD_X);
        }
        return INN_ROOM_POS_X;
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        if (room_hub_mode())
        {
            return room_world_to_screen_x(INN_ROOM_DOOR_WORLD_X);
        }
        return hall_world_to_screen_x(INN_CORRIDOR_HALL_WORLD_X);
    }
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return hall_world_to_screen_x(g_inn_object_x[INN_OBJECT_AUNT]);
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            return hall_world_to_screen_x(INN_KITCHEN_DOOR_WORLD_X);
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            if (storage_room_mode())
            {
                return room_world_to_screen_x(INN_GUEST_ROOM_LEFT_LEADER_WORLD_X);
            }
            return hall_world_to_screen_x(INN_GUEST_ROOM_LEFT_DOOR_WORLD_X);
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            if (aunt_room_mode())
            {
                talk_object = nearest_aunt_room_talk_object();
                if (talk_object >= 0)
                {
                    return room_world_to_screen_x(g_inn_object_x[talk_object]);
                }
            }
            return hall_world_to_screen_x(INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X);
        }
        return hall_world_to_screen_x(INN_DRUNK_TALK_WORLD_X);
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return hall_world_to_screen_x(g_inn_object_x[INN_OBJECT_DRUNK]);
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return hall_world_to_screen_x(g_inn_object_x[INN_OBJECT_AUNT]);
    }
    return hall_world_to_screen_x(g_inn_object_x[INN_OBJECT_LEADER]);
}

/* 获取当前事件触发点的屏幕 Y 坐标 */
int current_inn_trigger_y()
{
    int talk_object;

    if (storage_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            return room_world_to_screen_y(INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y);
        }
        return room_world_to_screen_y(INN_STORAGE_ROOM_EXIT_WORLD_Y);
    }
    if (aunt_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            return room_world_to_screen_y(INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y);
        }
        talk_object = nearest_aunt_room_talk_object();
        if (talk_object >= 0)
        {
            return room_world_to_screen_y(g_inn_object_y[talk_object]);
        }
        return room_world_to_screen_y(INN_AUNT_ROOM_EXIT_WORLD_Y);
    }
    if (player_room_mode())
    {
        return room_world_to_screen_y(INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_Y);
    }
    if (kitchen_room_mode())
    {
        if (story_flag(STORY_FLAG_TASK_DONE) && !story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                return room_world_to_screen_y(INN_KITCHEN_TABLE_WORLD_Y);
            }
            return room_world_to_screen_y(INN_KITCHEN_AUNT_WORLD_Y);
        }
        return room_world_to_screen_y(INN_KITCHEN_EXIT_WORLD_Y);
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        if (room_hub_mode())
        {
            return room_world_to_screen_y(INN_ROOM_WORLD_Y);
        }
        return INN_ROOM_POS_Y;
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        if (room_hub_mode())
        {
            return room_world_to_screen_y(INN_ROOM_DOOR_WORLD_Y);
        }
        return hall_world_to_screen_y(INN_CORRIDOR_HALL_WORLD_Y);
    }
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return hall_world_to_screen_y(g_inn_object_y[INN_OBJECT_AUNT]);
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            return hall_world_to_screen_y(INN_KITCHEN_DOOR_WORLD_Y);
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            if (storage_room_mode())
            {
                return room_world_to_screen_y(INN_GUEST_ROOM_LEFT_LEADER_WORLD_Y);
            }
            return hall_world_to_screen_y(INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y);
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            if (aunt_room_mode())
            {
                talk_object = nearest_aunt_room_talk_object();
                if (talk_object >= 0)
                {
                    return room_world_to_screen_y(g_inn_object_y[talk_object]);
                }
            }
            return hall_world_to_screen_y(INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y);
        }
        return hall_world_to_screen_y(INN_DRUNK_TALK_WORLD_Y);
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return hall_world_to_screen_y(g_inn_object_y[INN_OBJECT_DRUNK]);
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return hall_world_to_screen_y(g_inn_object_y[INN_OBJECT_AUNT]);
    }
    return hall_world_to_screen_y(g_inn_object_y[INN_OBJECT_LEADER]);
}

/* 获取当前事件触发点的中文名称（床边/房门/大厅/婶婶/楼梯口/道士/苗人） */
char *current_inn_trigger_name()
{
    int talk_object;

    if (storage_room_mode() || aunt_room_mode() || player_room_mode() || kitchen_room_mode())
    {
        if (storage_room_mode())
        {
            if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
            {
                return "苗人头领";
            }
            return "客房一门口";
        }
        if (aunt_room_mode())
        {
            if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
            {
                return "客房二里侧";
            }
            talk_object = nearest_aunt_room_talk_object();
            if (talk_object == INN_OBJECT_FOOD_LACKEY)
            {
                return "苗人随从乙";
            }
            if (talk_object == INN_OBJECT_LACKEY)
            {
                return "苗人随从甲";
            }
            return "客房二门口";
        }
        if (kitchen_room_mode())
        {
            if (story_flag(STORY_FLAG_TASK_DONE) && !story_flag(STORY_FLAG_SERVE_DONE) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
            {
                if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && story_flag(STORY_FLAG_SERVE_TABLE_READY))
                {
                    return "酒菜桌";
                }
                return "李大娘";
            }
            return "厨房门口";
        }
        return "卧室门口";
    }
    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        return "床边";
    }
    if (!story_flag(STORY_FLAG_HALL_DONE))
    {
        return room_hub_mode() ? "房门" : "楼梯口";
    }
    if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        return "婶婶";
    }
    if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            return "厨房";
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            return "苗人头领";
        }
        if (story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            return "苗人随从";
        }
        return "道士";
    }
    if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        return "道士";
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return "婶婶";
    }
    return "苗人";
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
                return aunt_room_serve_auto_trigger_ready();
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
        return abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_AUNT]) + abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_AUNT]) * 2 <= 42;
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
        return abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_DRUNK]) + abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_DRUNK]) * 2 <= 42;
    }
    if (!story_flag(STORY_FLAG_SHRIMP_DONE))
    {
        return abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_AUNT]) + abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_AUNT]) * 2 <= 42;
    }

    return abs(g_inn_world_x - g_inn_object_x[INN_OBJECT_LEADER]) + abs(g_inn_world_y - g_inn_object_y[INN_OBJECT_LEADER]) * 2 <= 42;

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

/* 客房二送菜是接近触发：走到 1264,1096 后自动开场。 */
int aunt_room_serve_auto_trigger_ready()
{
    return aunt_room_mode() && !story_flag(STORY_FLAG_SERVE_DONE) &&
        story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2 &&
        inn_near_pos(g_inn_world_x, g_inn_world_y,
            INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_X, INN_GUEST_ROOM_RIGHT_SERVE_TRIGGER_WORLD_Y,
            INN_INTERACT_RADIUS_X, INN_INTERACT_RADIUS_Y);
}

/* 不再把李大娘硬塞进厨房，统一从楼上梯口切进来再走下楼。 */
void begin_aunt_descend_to_kitchen()
{
    set_inn_object_visible(INN_OBJECT_AUNT, 1);
    g_inn_object_x[INN_OBJECT_AUNT] = INN_UPSTAIRS_STAIR_WORLD_X;
    g_inn_object_y[INN_OBJECT_AUNT] = INN_UPSTAIRS_STAIR_WORLD_Y;
    g_inn_object_target_x[INN_OBJECT_AUNT] = INN_UPSTAIRS_STAIR_WORLD_X;
    g_inn_object_target_y[INN_OBJECT_AUNT] = INN_UPSTAIRS_STAIR_WORLD_Y;
    g_inn_object_dir[INN_OBJECT_AUNT] = 1;
    g_inn_object_motion_dir[INN_OBJECT_AUNT] = 1;
    g_loaded_hall_pan_key = -1;
}

/* 判断是否满足房间到走廊的自动转场条件（叫醒完成+站在门口） */
int room_auto_transition_ready()
{
    return room_hub_mode() && story_flag(STORY_FLAG_NUDGE_DONE) && player_can_trigger_story();
}

/* 判断大厅里是否踩到柴房门点。 */
int hall_storage_room_transition_ready()
{
    return g_inn_area == INN_AREA_HALL &&
        scene_transfer_trigger_hit(g_inn_world_x, g_inn_world_y,
            INN_GUEST_ROOM_LEFT_DOOR_WORLD_X, INN_GUEST_ROOM_LEFT_DOOR_WORLD_Y);
}

/* 判断大厅里是否踩到李大娘卧室门点。 */
int hall_aunt_room_transition_ready()
{
    return g_inn_area == INN_AREA_HALL &&
        scene_transfer_trigger_hit(g_inn_world_x, g_inn_world_y,
            INN_GUEST_ROOM_RIGHT_DOOR_WORLD_X, INN_GUEST_ROOM_RIGHT_DOOR_WORLD_Y);
}

/* 判断大厅里是否踩到李逍遥卧室门点。 */
int hall_player_room_transition_ready()
{
    return g_inn_area == INN_AREA_HALL &&
        scene_transfer_trigger_hit(g_inn_world_x, g_inn_world_y,
            INN_PLAYER_ROOM_DOOR_WORLD_X, INN_PLAYER_ROOM_DOOR_WORLD_Y);
}

/* 判断大厅里是否踩到厨房门点。 */
int hall_kitchen_room_transition_ready()
{
    return g_inn_area == INN_AREA_HALL &&
        scene_transfer_trigger_hit(g_inn_world_x, g_inn_world_y,
            INN_KITCHEN_DOOR_WORLD_X, INN_KITCHEN_DOOR_WORLD_Y);
}

/* 判断是否已走到柴房内返回大厅的门点。 */
int storage_room_exit_ready()
{
    return storage_room_mode() &&
        abs(g_inn_world_x - INN_STORAGE_ROOM_EXIT_WORLD_X) + abs(g_inn_world_y - INN_STORAGE_ROOM_EXIT_WORLD_Y) * 2 <= INN_SIDE_ROOM_TRIGGER_DIST;
}

/* 判断是否已走到李大娘卧室内返回大厅的门点。 */
int aunt_room_exit_ready()
{
    return aunt_room_mode() &&
        abs(g_inn_world_x - INN_AUNT_ROOM_EXIT_WORLD_X) + abs(g_inn_world_y - INN_AUNT_ROOM_EXIT_WORLD_Y) * 2 <= INN_SIDE_ROOM_TRIGGER_DIST;
}

/* 判断是否已走到李逍遥卧室内返回大厅的门点。 */
int player_room_exit_ready()
{
    return player_room_mode() &&
        abs(g_inn_world_x - INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_X) + abs(g_inn_world_y - INN_CORRIDOR_ROOM_LEFT_EXIT_WORLD_Y) * 2 <= INN_SIDE_ROOM_TRIGGER_DIST;
}

/* 判断是否已走到厨房内返回大厅的门点。 */
int kitchen_room_exit_ready()
{
    return kitchen_room_mode() &&
        abs(g_inn_world_x - INN_KITCHEN_EXIT_WORLD_X) + abs(g_inn_world_y - INN_KITCHEN_EXIT_WORLD_Y) * 2 <= INN_SIDE_ROOM_TRIGGER_DIST;
}

/* 判断是否满足大厅入口自动触发条件（靠近楼梯口就直接接李大娘和苗人对话） */
int corridor_auto_trigger_ready()
{
    return corridor_hub_mode() && player_can_trigger_story();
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
        g_inn_object_visible[object_id] = visible;
        sync_inn_object_state(object_id);
    }
}

/* 设置 NPC 朝向（0=下 1=左 2=上 3=右） */
void set_inn_object_dir(int object_id, int direction)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        g_inn_object_dir[object_id] = direction;
    }
}

/* 获取 NPC 是否可见 */
int inn_object_visible(int object_id)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        return g_inn_object_visible[object_id];
    }
    return 0;
}

/* 获取 NPC 当前朝向 */
int inn_object_dir(int object_id)
{
    if (object_id >= 0 && object_id < INN_OBJECT_COUNT)
    {
        return g_inn_object_dir[object_id];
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

    if (g_inn_object_x[object_id] != g_inn_object_target_x[object_id] ||
        g_inn_object_y[object_id] != g_inn_object_target_y[object_id])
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

    frame_idx = inn_object_frame_idx(object_id);
    if (frame_idx < 0 || frame_idx >= INN_NPC_FRAME_COUNT)
    {
        return 0;
    }
    return g_inn_npc_buf + frame_idx * INN_NPC_BYTES;
}

/* 获取大厅 NPC 预烘焙遮罩数据指针 */
char *inn_object_mask_ptr(int object_id)
{
    int frame_idx;

    frame_idx = inn_object_frame_idx(object_id);
    if (frame_idx < 0 || frame_idx >= INN_NPC_FRAME_COUNT)
    {
        return 0;
    }
    return g_inn_npc_mask_buf + frame_idx * INN_NPC_BYTES;
}

/* 获取指定脚本 ID 对应的操作数组指针 */
int *inn_script_ops(int script_id)
{
    if (script_id == INN_SCRIPT_ID_RESET)
    {
        return g_inn_script_reset;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_ROOM)
    {
        return g_inn_script_trigger_room;
    }
    if (script_id == INN_SCRIPT_ID_TRIGGER_HALL)
    {
        return g_inn_script_trigger_hall;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_HALL)
    {
        return g_inn_script_finish_hall;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_TASK)
    {
        return g_inn_script_finish_task;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SERVE)
    {
        return g_inn_script_finish_serve;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_DRUNK)
    {
        return g_inn_script_finish_drunk;
    }
    if (script_id == INN_SCRIPT_ID_FINISH_SHRIMP)
    {
        return g_inn_script_finish_shrimp;
    }
    return g_inn_script_finish_linger;
}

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
    return INN_SCRIPT_COUNT_FINISH_LINGER;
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
    int *script;

    script = inn_script_ops(script_id);
    count = inn_script_count(script_id);
    pc = 0;
    while (pc < count)
    {
        op = script[pc * INN_SCRIPT_WORDS + 0];
        a = script[pc * INN_SCRIPT_WORDS + 1];
        b = script[pc * INN_SCRIPT_WORDS + 2];
        c = script[pc * INN_SCRIPT_WORDS + 3];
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
            set_inn_anchor_for_area(a);
        }
        else if (op == INN_SCRIPT_SET_TASK_ITEM)
        {
            set_task_item(a, b);
        }
        else if (op == INN_SCRIPT_SET_TASK_CASH)
        {
            set_task_cash(a);
        }
        else if (op == INN_SCRIPT_START_SEGMENT)
        {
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
    g_intro_step = 0;
    g_intro_key_lock = 1;
    g_intro_anim_key_lock = 0;
    g_story_anim_start_frame = 0;
    g_nudge_step = 0;
    g_nudge_key_lock = 0;
    g_hall_step = 0;
    g_hall_key_lock = 0;
    g_task_step = 0;
    g_task_key_lock = 0;
    g_serve_step = 0;
    g_serve_key_lock = 0;
    g_drunk_step = 0;
    g_drunk_key_lock = 0;
    g_drunk_repeat_only = 0;
    g_shrimp_step = 0;
    g_shrimp_key_lock = 0;
    g_linger_step = 0;
    g_linger_key_lock = 0;
    g_guest_room_left_step = 0;
    g_guest_room_left_key_lock = 0;
    g_guest_room_right_step = 0;
    g_guest_room_right_key_lock = 0;
    g_kitchen_aunt_key_lock = 0;
    g_serve_room_drop_anim_active = 0;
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
    run_inn_script(INN_SCRIPT_ID_RESET);
    sync_all_inn_objects();
}

/* 进入客栈自由探索模式（phase=5，带淡入） */
void enter_inn_hub()
{
    g_app.branch_fade = 15;
    g_story_hub_key_lock = 1;
    g_inn_help_toggle_lock = 1;
    g_app.phase = 5;
}

/* 触发下一段剧情（根据位置和进度选择房间/大厅/送菜脚本） */
void start_next_inn_story()
{
    if (!player_can_trigger_story())
    {
        return;
    }

    if (!story_flag(STORY_FLAG_NUDGE_DONE))
    {
        run_inn_script(INN_SCRIPT_ID_TRIGGER_ROOM);
    }
    else if (storage_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() == 1)
        {
            start_serve_flow();
        }
        else
        {
            g_guest_room_left_step = 0;
            g_guest_room_left_key_lock = 1;
            g_app.phase = PHASE_GUEST_ROOM_LEFT_DIALOG;
        }
    }
    else if (aunt_room_mode())
    {
        if (!story_flag(STORY_FLAG_SERVE_DONE) && story_flag(STORY_FLAG_SERVE_PROMPT_DONE) && serve_flow_stage() >= 2)
        {
            start_serve_flow();
        }
        else
        {
            g_guest_room_right_step = aunt_room_talk_object();
            if (g_guest_room_right_step >= 0)
            {
                g_guest_room_right_key_lock = 1;
                g_app.phase = PHASE_GUEST_ROOM_RIGHT_DIALOG;
            }
        }
    }
    else if (kitchen_room_mode())
    {
        if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY) || !story_flag(STORY_FLAG_SERVE_TABLE_READY))
        {
            g_kitchen_aunt_key_lock = 1;
            g_app.phase = PHASE_KITCHEN_AUNT_DIALOG;
        }
        else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            start_serve_flow();
        }
    }
    else if (corridor_hub_mode())
    {
        run_inn_script(INN_SCRIPT_ID_TRIGGER_HALL);
    }
    else if (!story_flag(STORY_FLAG_TASK_DONE))
    {
        run_inn_script(INN_SCRIPT_ID_TRIGGER_HALL);
    }
    else if (!story_flag(STORY_FLAG_SERVE_DONE))
    {
        if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
        {
            g_drunk_step = 1;
            g_drunk_key_lock = 1;
            g_drunk_repeat_only = 1;
            g_app.phase = 10;
        }
    }
    else if (g_inn_area == INN_AREA_HALL)
    {
        run_inn_script(INN_SCRIPT_ID_TRIGGER_HALL);
    }
}

/* 启动送菜任务流程（根据已完成阶段设置起始步骤） */
void start_serve_flow()
{
    if (serve_flow_stage() <= 0)
    {
        g_serve_step = 0;
    }
    else if (serve_flow_stage() == 1)
    {
        g_serve_step = 1;
    }
    else if (serve_flow_stage() == 2)
    {
        g_serve_step = 2;
    }
    else
    {
        g_serve_step = 10;
    }

    g_serve_key_lock = 1;
    g_app.phase = 9;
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
    int i;

    if (segment == INN_SEGMENT_SERVE)
    {
        start_serve_flow();
        return;
    }

    for (i = 0; i < INN_SEGMENT_DEF_COUNT; i++)
    {
        if (g_inn_segment_ids[i] == segment)
        {
            if (segment == INN_SEGMENT_NUDGE)
            {
                g_nudge_step = 0;
                g_nudge_key_lock = 1;
            }
            else if (segment == INN_SEGMENT_HALL)
            {
                g_hall_step = 0;
                g_hall_key_lock = 1;
            }
            else if (segment == INN_SEGMENT_TASK)
            {
                g_task_step = 0;
                g_task_key_lock = 1;
            }
            else if (segment == INN_SEGMENT_DRUNK)
            {
                g_drunk_step = 0;
                g_drunk_key_lock = 1;
                g_drunk_repeat_only = 0;
            }
            else if (segment == INN_SEGMENT_SHRIMP)
            {
                g_shrimp_step = 0;
                g_shrimp_key_lock = 1;
            }
            else if (segment == INN_SEGMENT_LINGER)
            {
                g_linger_step = 0;
                g_linger_key_lock = 1;
            }
            g_app.phase = g_inn_segment_phases[i];
            return;
        }
    }
}

/* 结束当前剧情阶段：执行对应完成脚本然后回到客栈探索模式 */
void finish_current_story_phase()
{
    int i;
    int phase;

    phase = g_app.phase;
    for (i = 0; i < INN_FINISH_SCRIPT_COUNT; i++)
    {
        if (g_inn_finish_phases[i] == g_app.phase)
        {
            run_inn_script(g_inn_finish_script_ids[i]);
            break;
        }
    }
    if (phase == 8)
    {
        begin_aunt_descend_to_kitchen();
    }
    enter_inn_hub();
}

/* 结束客房内的临时对白，回到当前房间探索。 */
void finish_guest_room_dialog()
{
    g_story_hub_key_lock = 1;
    g_app.phase = 5;
}

/* 处理固定对白阶段的回车翻页：按下回车前进一页，最后一页触发段末收尾 */
void update_story_page_input(int *step, int *key_lock, int last_step)
{
    if (*key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            *key_lock = 0;
        }
        return;
    }

    if (!CheckKey(KEY_ENTER))
    {
        return;
    }

    *key_lock = 1;
    if (*step < last_step)
    {
        *step = *step + 1;
    }
    else
    {
        finish_current_story_phase();
    }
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
            draw_story_hint_box("走到苗人头领身边按回车", "送酒菜");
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
            draw_story_hint_box("接近房里一点", "把酒菜送进去");
        }
        else
        {
            draw_story_hint_box("靠近随从按回车", "走到门口回二楼走廊");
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
            draw_story_hint_box("走到李大娘身边按回车", "她在问乞丐赶走了没有");
        }
        else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
        {
            draw_story_hint_box("走到李大娘身边按回车", "她会叫你去端酒菜");
        }
        else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
        {
            draw_story_hint_box("走到桌边按回车", "任务:端起酒菜");
        }
        else if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            draw_story_hint_box("走到厨房门口", "把酒菜送到二楼苗人那里");
        }
        else
        {
            draw_story_hint_box("走到厨房门口", "回客栈大厅");
        }
    }
    else if (corridor_hub_mode())
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅入口");
        draw_story_hint_box("走到楼梯口", "李大娘和苗人对话");
    }
    else if (g_inn_area == INN_AREA_STAIRS)
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("楼梯口");
        if (!story_flag(STORY_FLAG_HALL_DONE))
        {
            draw_story_hint_box("方向键走到楼梯口", "再往前去大厅帮忙");
        }
        else if (!story_flag(STORY_FLAG_TASK_DONE))
        {
            draw_story_hint_box("方向键走到楼梯口", "婶婶还在大厅等你");
        }
        else if (!story_flag(STORY_FLAG_SERVE_DONE))
        {
            if (!story_flag(STORY_FLAG_KITCHEN_HELP_READY))
            {
                draw_story_hint_box("方向键走到门口", "在道士面前按回车");
            }
            else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                draw_story_hint_box("方向键去厨房", "先去找李大娘领差事");
            }
            else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
            {
                draw_story_hint_box("方向键去厨房", "先把酒菜端起来");
            }
            else
            {
                draw_story_hint_box("方向键走楼梯上二楼", "给苗人送酒菜");
            }
        }
        else
        {
            draw_story_hint_box("方向键在客栈里走动", "楼上暂时忙完了");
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
                draw_story_hint_box("走到道士前按回车", "先把门口乞丐打发走");
            }
            else if (!story_flag(STORY_FLAG_SERVE_TABLE_READY))
            {
                draw_story_hint_box("去厨房找李大娘", "任务:先听她交代送菜");
            }
            else if (!story_flag(STORY_FLAG_SERVE_PROMPT_DONE))
            {
                draw_story_hint_box("去厨房找李大娘", "任务:端起酒菜");
            }
            else
            {
                draw_story_hint_box("上二楼找苗人", "任务:送酒菜并对话");
            }
        }
    else if (!story_flag(STORY_FLAG_DRUNK_DONE))
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("走到大厅门口按回车", "去门口看看");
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
        draw_story_hint_box("走到大厅里按回车", "继续留店里");
    }
    else
    {
        draw_hall_pan_background();
        draw_inn_walkable_overlay();
        draw_inn_actor();
        draw_inn_area_badge("大厅");
        draw_story_hint_box("方向键在客栈里走动", "按 B 退出，后续再接");
    }
    draw_task_state_box();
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

/* 当前旧档读入只支持客栈范围：scene 1 房间/柴房、scene 2 李大娘卧室、scene 3 大厅。 */
int save_header_supported(struct SaveHeader *header)
{
    if (header->scene_num == 1)
    {
        if (header->view_x >= ROOM_INTRO_PAN_VIEW_X &&
            header->view_x <= ROOM_INTRO_PAN_MAX_VIEW_X &&
            header->view_y >= ROOM_INTRO_PAN_VIEW_Y &&
            header->view_y <= ROOM_INTRO_PAN_MAX_VIEW_Y)
        {
            return 1;
        }
        return header->view_x >= STORAGE_ROOM_PAN_VIEW_X &&
            header->view_x <= STORAGE_ROOM_PAN_MAX_VIEW_X &&
            header->view_y >= STORAGE_ROOM_PAN_VIEW_Y &&
            header->view_y <= STORAGE_ROOM_PAN_MAX_VIEW_Y;
    }
    if (header->scene_num == 2)
    {
        return header->view_x >= AUNT_ROOM_PAN_VIEW_X &&
            header->view_x <= AUNT_ROOM_PAN_MAX_VIEW_X &&
            header->view_y >= AUNT_ROOM_PAN_VIEW_Y &&
            header->view_y <= AUNT_ROOM_PAN_MAX_VIEW_Y;
    }
    if (header->scene_num == 3)
    {
        return header->view_x >= HALL_PAN_VIEW_X &&
            header->view_x <= HALL_PAN_MAX_VIEW_X &&
            header->view_y >= HALL_PAN_VIEW_Y &&
            header->view_y <= HALL_PAN_MAX_VIEW_Y;
    }
    return 0;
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
int apply_compatible_save(struct SaveHeader *header)
{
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

    if (header->scene_num == 1)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        if (header->view_x >= STORAGE_ROOM_PAN_VIEW_X && header->view_x <= STORAGE_ROOM_PAN_MAX_VIEW_X)
        {
            g_inn_area = INN_AREA_STORAGE_ROOM;
        }
        else
        {
            g_inn_area = INN_AREA_ROOM;
        }
        g_inn_world_x = header->view_x + 160;
        g_inn_world_y = header->view_y + 112;
        if (!room_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            if (g_inn_area == INN_AREA_STORAGE_ROOM)
            {
                g_inn_world_x = INN_STORAGE_ROOM_WORLD_X;
                g_inn_world_y = INN_STORAGE_ROOM_WORLD_Y;
            }
            else
            {
                g_inn_world_x = INN_ROOM_WORLD_X;
                g_inn_world_y = INN_ROOM_WORLD_Y;
            }
        }
    }
    else if (header->scene_num == 2)
    {
        set_story_flag(STORY_FLAG_NUDGE_DONE, 1);
        g_inn_area = INN_AREA_AUNT_ROOM;
        g_inn_world_x = header->view_x + 160;
        g_inn_world_y = header->view_y + 112;
        if (!room_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = INN_AUNT_ROOM_WORLD_X;
            g_inn_world_y = INN_AUNT_ROOM_WORLD_Y;
        }
    }
    else if (header->scene_num == 3)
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
        g_inn_area = INN_AREA_HALL;
        g_inn_world_x = header->view_x + 160;
        g_inn_world_y = header->view_y + 112;
        if (!hall_walkable_world(g_inn_world_x, g_inn_world_y))
        {
            g_inn_world_x = INN_HALL_WORLD_X;
            g_inn_world_y = INN_HALL_WORLD_Y;
        }
        sync_inn_area_from_pos();
        if (g_inn_area != INN_AREA_HALL && g_inn_area != INN_AREA_STAIRS)
        {
            g_inn_area = INN_AREA_HALL;
        }
    }
    else
    {
        return -1;
    }

    sync_all_inn_objects();
    enter_inn_hub();
    return 0;
}

/* 读取指定记录槽位：文件缺失返回 -1，不在当前支持范围内返回 -2。 */
int load_selected_save_slot(int slot)
{
    struct SaveHeader header;
    char line[64];
    if (read_save_header(slot, &header) != 0)
    {
        return -1;
    }
    if (!save_header_supported(&header))
    {
        return -2;
    }
    sprintf(line, "load save: slot=%d scene=%d", header.slot, header.scene_num);
    log_line(line);
    return apply_compatible_save(&header);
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

    copy_packed_screen(g_menu_bg_buf);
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

/* 绘制旧档提示页：说明当前没有该记录，或该旧档超出当前客栈实现范围。 */
void draw_load_notice_screen()
{
    copy_packed_screen(g_menu_bg_buf);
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

    for (y = 0; y < SCREEN_H; y++)
    {
        if (y < split_y)
        {
            srcbuf = g_fbp_up_buf;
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

    for (i = 0; i < 9; i++)
    {
        if (i < 3)
        {
            blit_packed_sprite_fade(
                g_crane_small_buf[g_app.crane_f[i] & 7],
                CRANE_SMALL_W,
                CRANE_SMALL_H,
                CRANE_SMALL_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
        else if (i < 6)
        {
            blit_packed_sprite_fade(
                g_crane_mid_buf[g_app.crane_f[i] & 7],
                CRANE_MID_W,
                CRANE_MID_H,
                CRANE_MID_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
        else
        {
            blit_packed_sprite_fade(
                g_crane_large_buf[g_app.crane_f[i] & 7],
                CRANE_LARGE_W,
                CRANE_LARGE_H,
                CRANE_LARGE_STRIDE,
                g_app.crane_x[i] / 2,
                g_app.crane_y[i] * SCREEN_H / FBP_H);
        }
    }

    blit_packed_sprite_clip_h_nofade(
        g_title_mask_buf,
        TITLE_P4_W,
        TITLE_P4_H,
        TITLE_P4_STRIDE,
        g_app.title_height * TITLE_P4_H / TITLE_H,
        120,
        8);

    blit_packed_sprite_clip_h_nofade(
        g_title_buf,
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

    copy_packed_screen(g_menu_bg_buf);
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
    if (g_app.phase == 0)
    {
        return LOGO_FRAME_DELAY_MS;
    }
    if (g_app.phase == 1)
    {
        return SPLASH_FRAME_DELAY_MS;
    }
    if (g_app.phase == 3)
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
        g_app.phase = 1;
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
        g_app.phase = 1;
    }
}

/* 更新 Splash 阶段：推进卷帘、仙鹤、标题和淡入动画 */
void update_splash_phase()
{
    int i;

    if (intro_anim_skip_pressed())
    {
        g_app.phase = 2;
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
            g_app.phase = 2;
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

    if (g_app.phase == 1 && g_app.img_pos <= 1 && g_app.title_height >= TITLE_H && g_app.fade_level == 0)
    {
        g_splash_fadeout_frame = 1;
        g_splash_white_hold_frame = 0;
    }
}

/* 更新主菜单阶段：处理上下选择与回车进入新的故事 */
void update_menu_phase()
{
    draw_menu_screen();
    if (g_intro_anim_key_lock && !CheckKey(KEY_ENTER))
    {
        g_intro_anim_key_lock = 0;
    }
    if (CheckKey(KEY_UP))
    {
        g_app.menu_sel = 0;
    }
    if (CheckKey(KEY_DOWN))
    {
        g_app.menu_sel = 1;
    }
    if (!g_intro_anim_key_lock && CheckKey(KEY_ENTER))
    {
        g_app.branch_sel = g_app.menu_sel;
        if (g_app.menu_sel == 0)
        {
            g_app.dream_frame = 0;
            reset_story_progress();
            g_app.branch_fade = 15;
            /* Require releasing Enter before dream-skip can fire. */
            g_intro_anim_key_lock = 1;
            g_app.phase = 3;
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
        g_app.phase = 4;
        g_intro_key_lock = 1;
    }
    else if (g_app.dream_frame < DREAM_FRAMES - 1)
    {
        g_app.dream_frame = g_app.dream_frame + 1;
    }
    else
    {
        g_app.phase = 4;
        g_intro_key_lock = 1;
    }
}

/* 更新开场房间对白阶段：推进分页并在结束后进入客栈枢纽 */
void update_story_intro_phase()
{
    if (g_app.branch_fade > 0)
    {
        g_app.branch_fade = g_app.branch_fade - 1;
    }
    draw_story_intro_screen();
    if (g_intro_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_intro_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_intro_key_lock = 1;
        if (g_intro_step < STORY_INTRO_PAGES - 1)
        {
            g_intro_step = g_intro_step + 1;
            g_story_anim_start_frame = g_app.frame;
        }
        else
        {
            g_story_idle_frames = 0;
            g_app.phase = 5;
        }
    }
}

/* 更新客栈枢纽阶段：处理自由移动、楼梯切换和剧情触发 */
void update_inn_hub_phase()
{
    if (g_app.branch_fade > 0)
    {
        g_app.branch_fade = g_app.branch_fade - 1;
    }
    update_inn_objects();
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
        if (!hall_storage_room_transition_ready() && !hall_aunt_room_transition_ready() && !hall_player_room_transition_ready() && !hall_kitchen_room_transition_ready() &&
            !storage_room_exit_ready() && !aunt_room_exit_ready() && !player_room_exit_ready() && !kitchen_room_exit_ready())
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
    if (!g_inn_scene_transition_lock && storage_room_exit_ready())
    {
        g_inn_scene_transition_lock = 1;
        g_inn_area = INN_AREA_HALL;
        g_inn_world_x = INN_STORAGE_HALL_RETURN_WORLD_X;
        g_inn_world_y = INN_STORAGE_HALL_RETURN_WORLD_Y;
        g_inn_actor_dir = 0;
    }
    else if (!g_inn_scene_transition_lock && aunt_room_exit_ready())
    {
        g_inn_scene_transition_lock = 1;
        g_inn_area = INN_AREA_HALL;
        g_inn_world_x = INN_AUNT_ROOM_HALL_RETURN_WORLD_X;
        g_inn_world_y = INN_AUNT_ROOM_HALL_RETURN_WORLD_Y;
        g_inn_actor_dir = 0;
    }
    else if (!g_inn_scene_transition_lock && player_room_exit_ready())
    {
        g_inn_scene_transition_lock = 1;
        g_inn_area = INN_AREA_HALL;
        g_inn_world_x = INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_X;
        g_inn_world_y = INN_CORRIDOR_ROOM_LEFT_HALL_RETURN_WORLD_Y;
        g_inn_actor_dir = 0;
    }
    else if (!g_inn_scene_transition_lock && kitchen_room_exit_ready())
    {
        g_inn_scene_transition_lock = 1;
        g_inn_area = INN_AREA_HALL;
        g_inn_world_x = INN_KITCHEN_HALL_RETURN_WORLD_X;
        g_inn_world_y = INN_KITCHEN_HALL_RETURN_WORLD_Y;
        g_inn_actor_dir = 0;
    }
    else if (!g_inn_scene_transition_lock && hall_storage_room_transition_ready())
    {
        g_inn_scene_transition_lock = 1;
        set_inn_anchor_for_area(INN_AREA_STORAGE_ROOM);
    }
    else if (!g_inn_scene_transition_lock && hall_aunt_room_transition_ready())
    {
        g_inn_scene_transition_lock = 1;
        set_inn_anchor_for_area(INN_AREA_AUNT_ROOM);
    }
    else if (!g_inn_scene_transition_lock && hall_player_room_transition_ready())
    {
        g_inn_scene_transition_lock = 1;
        set_inn_anchor_for_area(INN_AREA_CORRIDOR_ROOM_LEFT);
    }
    else if (!g_inn_scene_transition_lock && hall_kitchen_room_transition_ready())
    {
        g_inn_scene_transition_lock = 1;
        set_inn_anchor_for_area(INN_AREA_KITCHEN);
    }
    else if (aunt_room_serve_auto_trigger_ready())
    {
        g_story_hub_key_lock = 1;
        start_next_inn_story();
    }
    else if (room_auto_transition_ready())
    {
        g_story_hub_key_lock = 1;
        set_inn_anchor_for_area(INN_AREA_CORRIDOR);
    }
    else if (corridor_auto_trigger_ready())
    {
        g_story_hub_key_lock = 1;
        start_next_inn_story();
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
void update_story_segment_phase()
{
    if (g_app.phase == 6)
    {
        draw_story_nudge_screen();
        update_story_page_input(&g_nudge_step, &g_nudge_key_lock, STORY_NUDGE_PAGES - 1);
    }
    else if (g_app.phase == 7)
    {
        draw_story_hall_screen();
        update_story_page_input(&g_hall_step, &g_hall_key_lock, STORY_HALL_PAGES - 1);
    }
    else if (g_app.phase == 8)
    {
        draw_story_task_screen();
        update_story_page_input(&g_task_step, &g_task_key_lock, STORY_TASK_PAGES - 1);
    }
    else if (g_app.phase == 9)
    {
        if (g_serve_step == 0 && kitchen_room_mode())
        {
            draw_serve_prompt_in_place();
        }
        else if (g_serve_step == 1 && storage_room_mode())
        {
            draw_serve_leader_in_place();
        }
        else if (aunt_room_mode() && g_serve_step >= 2 && g_serve_step <= 9)
        {
            if (g_serve_step == 4 && g_serve_room_drop_anim_active && g_inn_auto_walk_active)
            {
                draw_room_pan_background();
                draw_inn_walkable_overlay();
                draw_inn_actor();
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
                    g_serve_room_drop_anim_active = 0;
                    g_inn_object_x[INN_OBJECT_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_X;
                    g_inn_object_y[INN_OBJECT_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_Y;
                    g_inn_object_target_x[INN_OBJECT_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_X;
                    g_inn_object_target_y[INN_OBJECT_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_LACKEY_WORLD_Y;
                    g_inn_object_dir[INN_OBJECT_LACKEY] = 3;
                    g_inn_object_x[INN_OBJECT_FOOD_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_X;
                    g_inn_object_y[INN_OBJECT_FOOD_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_Y;
                    g_inn_object_target_x[INN_OBJECT_FOOD_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_X;
                    g_inn_object_target_y[INN_OBJECT_FOOD_LACKEY] = INN_GUEST_ROOM_RIGHT_GATHER_FOOD_WORLD_Y;
                    g_inn_object_dir[INN_OBJECT_FOOD_LACKEY] = 1;
                    g_serve_key_lock = 1;
                }
            }
            else
            {
                draw_serve_room_in_place();
            }
        }
        else
        {
            draw_story_serve_screen();
        }

        if (aunt_room_mode() && g_serve_step == 3)
        {
            if (g_serve_key_lock)
            {
                if (!CheckKey(KEY_ENTER))
                {
                    g_serve_key_lock = 0;
                }
            }
            else if (CheckKey(KEY_ENTER))
            {
                g_serve_key_lock = 1;
                g_serve_step = 4;
                g_serve_room_drop_anim_active = 1;
                begin_inn_auto_walk(INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_X,
                    INN_GUEST_ROOM_RIGHT_SERVE_DROP_WORLD_Y, 2);
            }
        }
        else if (!(aunt_room_mode() && g_serve_step == 4 && g_serve_room_drop_anim_active && g_inn_auto_walk_active))
        {
            update_story_page_input(&g_serve_step, &g_serve_key_lock, serve_flow_last_page());
        }
    }
    else if (g_app.phase == 10)
    {
        draw_drunk_dialog_in_place();
        if (g_drunk_key_lock)
        {
            if (!CheckKey(KEY_ENTER))
            {
                g_drunk_key_lock = 0;
            }
        }
        else if (CheckKey(KEY_ENTER))
        {
            g_drunk_key_lock = 1;
            if (g_drunk_repeat_only)
            {
                if (g_drunk_step < 9)
                {
                    g_drunk_step = g_drunk_step + 1;
                }
                else
                {
                    set_story_flag(STORY_FLAG_KITCHEN_HELP_READY, 1);
                    begin_aunt_descend_to_kitchen();
                    g_drunk_repeat_only = 0;
                    finish_guest_room_dialog();
                }
            }
            else if (g_drunk_step < STORY_DRUNK_PAGES - 1)
            {
                g_drunk_step = g_drunk_step + 1;
            }
            else
            {
                finish_current_story_phase();
            }
        }
    }
    else if (g_app.phase == 11)
    {
        draw_story_shrimp_screen();
        update_story_page_input(&g_shrimp_step, &g_shrimp_key_lock, STORY_SHRIMP_PAGES - 1);
    }
    else
    {
        draw_story_linger_screen();
        update_story_page_input(&g_linger_step, &g_linger_key_lock, STORY_LINGER_PAGES - 1);
    }
}

/* 更新客房一对白阶段。 */
void update_guest_room_left_phase()
{
    draw_guest_room_left_screen();
    if (g_guest_room_left_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_guest_room_left_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_guest_room_left_key_lock = 1;
        finish_guest_room_dialog();
    }
}

/* 更新客房二对白阶段。 */
void update_guest_room_right_phase()
{
    draw_guest_room_right_screen();
    if (g_guest_room_right_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_guest_room_right_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_guest_room_right_key_lock = 1;
        finish_guest_room_dialog();
    }
}

/* 更新厨房里李大娘的单页对白。 */
void update_kitchen_aunt_dialog_phase()
{
    draw_kitchen_aunt_dialog_screen();
    if (g_kitchen_aunt_key_lock)
    {
        if (!CheckKey(KEY_ENTER))
        {
            g_kitchen_aunt_key_lock = 0;
        }
    }
    else if (CheckKey(KEY_ENTER))
    {
        g_kitchen_aunt_key_lock = 1;
        if (story_flag(STORY_FLAG_KITCHEN_HELP_READY) && !story_flag(STORY_FLAG_SERVE_TABLE_READY))
        {
            set_story_flag(STORY_FLAG_SERVE_TABLE_READY, 1);
        }
        finish_guest_room_dialog();
    }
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

/* 根据当前 phase 分发运行时更新逻辑，main() 只保留主循环骨架 */
void update_current_phase()
{
    if (g_app.phase == 0)
    {
        update_logo_phase();
    }
    else if (g_app.phase == 1)
    {
        update_splash_phase();
    }
    else if (g_app.phase == 2)
    {
        update_menu_phase();
    }
    else if (g_app.phase == 3)
    {
        update_dream_phase();
    }
    else if (g_app.phase == 4)
    {
        update_story_intro_phase();
    }
    else if (g_app.phase == 5)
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
    else if (g_app.phase == PHASE_GUEST_ROOM_LEFT_DIALOG)
    {
        update_guest_room_left_phase();
    }
    else if (g_app.phase == PHASE_GUEST_ROOM_RIGHT_DIALOG)
    {
        update_guest_room_right_phase();
    }
    else if (g_app.phase == PHASE_KITCHEN_AUNT_DIALOG)
    {
        update_kitchen_aunt_dialog_phase();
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
    g_app.phase = 0;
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
    g_intro_step = 0;
    g_intro_key_lock = 0;
    g_intro_anim_key_lock = 0;
    g_story_anim_start_frame = 0;
    g_nudge_step = 0;
    g_nudge_key_lock = 0;
    g_hall_step = 0;
    g_hall_key_lock = 0;
    g_task_step = 0;
    g_task_key_lock = 0;
    g_serve_step = 0;
    g_serve_key_lock = 0;
    g_drunk_step = 0;
    g_drunk_key_lock = 0;
    g_drunk_repeat_only = 0;
    g_shrimp_step = 0;
    g_shrimp_key_lock = 0;
    g_linger_step = 0;
    g_linger_key_lock = 0;
    g_guest_room_left_step = 0;
    g_guest_room_left_key_lock = 0;
    g_guest_room_right_step = 0;
    g_guest_room_right_key_lock = 0;
    g_story_hub_key_lock = 1;
    g_inn_nav_key_lock = 0;
    g_inn_help_toggle_lock = 0;
    g_inn_help_hidden = 0;
    g_inn_scene_transition_lock = 0;
    g_story_idle_frames = 0;
    g_load_slot_sel = 1;
    g_load_slot_key_lock = 0;
    g_load_notice_code = LOAD_NOTICE_NONE;
    g_load_notice_key_lock = 0;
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
