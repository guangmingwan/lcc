/**
 * @file lava.c
 * @brief LavaX 铏氭嫙鏈哄瓧鑺傜爜瑙ｉ噴鍣ㄦ牳蹇?
 * 
 * 鏈枃浠舵槸 LavaX 铏氭嫙鏈虹殑鏍稿績缁勪欢锛岃礋璐ｈВ閲婃墽琛岀紪璇戝櫒鐢熸垚鐨勫瓧鑺傜爜銆?
 * 涓昏鍔熻兘鍖呮嫭锛?
 * - 瀛楄妭鐮佽幏鍙栦笌鍒嗗彂鎵ц
 * - 杩愮畻鏍堢鐞嗭紙鍏ユ爤銆佸嚭鏍堛€佺畻鏈繍绠楋級
 * - 绋嬪簭娴佺▼鎺у埗锛堣烦杞€佸嚱鏁拌皟鐢ㄣ€佽繑鍥烇級
 * - 鍐呭瓨璁块棶锛堝叏灞€鍙橀噺銆佸眬閮ㄥ彉閲忋€佹暟缁勩€佹寚閽堬級
 * - 绯荤粺璋冪敤澶勭悊锛堝浘褰€佹枃浠躲€佽緭鍏ヨ緭鍑虹瓑锛?
 * - 浠诲姟鍒囨崲涓庡绋嬪簭鏀寔
 * 
 * 瀛楄妭鐮佹寚浠ら泦锛?
 * - 鎸囦护鐮?0x00-0x7F: 鍩虹鎸囦护锛堝叆鏍堛€佽繍绠椼€佽烦杞瓑锛夛紝閫氳繃 codes[] 鏁扮粍鍒嗗彂
 * - 鎸囦护鐮?0x80-0xFF: 绯荤粺璋冪敤鎸囦护锛岄€氳繃 codes2[] 鏁扮粍鍒嗗彂
 * 
 * 鏁版嵁绫诲瀷鏀寔锛?
 * - char: 8浣嶆棤绗﹀彿鏁存暟
 * - int: 16浣嶆湁绗﹀彿鏁存暟
 * - long: 32浣嶆湁绗﹀彿鏁存暟
 * - float: 32浣?IEEE 娴偣鏁?
 * - addr: 32浣嶅唴瀛樺湴鍧€
 * 
 * 鍐呭瓨妯″瀷锛?
 * - 鏀寔涓ょ鍦板潃瀹藉害锛?6浣嶅拰24浣嶏紙鐢辩紪璇戞椂鐨?RamBits 鍐冲畾锛?
 * - 铏氭嫙 RAM 閫氳繃 lRam 鎸囬拡璁块棶锛屾敮鎸侀潪瀵归綈璁块棶
 * 
 * @author LavaX Team
 * @date 2024
 */
#include "../common/platform.h"   /* 璺ㄥ钩鍙版敮鎸侊紝Windows涓婾TF-8杞珿BK */
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "myctype.h"
#include <stdio.h>
#include <stdlib.h>
#include "define.h"
#include "lava_rt.h"
#include "../common/ldb.h"             /* 璋冭瘯绗﹀彿鍔犺浇妯″潡 */

/**
 * @brief 绂佺敤 RAM 瀵归綈璁块棶浼樺寲
 * 
 * 璁句负 1 鏃朵娇鐢ㄩ€愬瓧鑺傝鍙?鍐欏叆锛岀‘淇濆湪闈炲榻愬湴鍧€涓婁篃鑳芥纭伐浣?
 */
#define NO_RAM_ALIGN 1

/**
 * @brief 瀛楄妭鐮佸鐞嗗嚱鏁版寚閽堢被鍨?
 * 
 * 姣忎釜瀛楄妭鐮佹寚浠ゅ搴斾竴涓棤鍙傛暟鏃犺繑鍥炲€肩殑澶勭悊鍑芥暟
 */
typedef void (*CODES)();

/** @brief 閫昏緫鐪熷€?(32浣嶅叏1) */
#define LTRUE 0xffffffff

/** @brief 閫昏緫鍋囧€?(32浣嶅叏0) */
#define LFALSE 0

/** @brief 鍛戒护琛屽弬鏁板瓨鍌ㄥ湴鍧€鍋忕Щ */
#define CMDLINE	0x700

/* ========== 澶栭儴鍙橀噺澹版槑 ========== */

/** @brief 寮哄埗閫€鍑烘爣蹇楋紝璁句负1鏃惰櫄鎷熸満閫€鍑轰富寰幆 */
extern int force_exit_lav;

/** @brief 鍗曠▼搴忔ā寮忔爣蹇楋紝璁句负1鏃剁▼搴忛€€鍑哄悗鐩存帴缁撴潫铏氭嫙鏈?*/
extern int single_program_mode;

/** @brief 璇︾粏妯″紡鏍囧織锛岃涓?鏃舵墍鏈夎皟璇曚俊鎭緭鍑哄埌鎺у埗鍙?*/
extern int verbose_mode;

/** @brief GBK 杞?UTF-8 鍑芥暟澹版槑锛堢敤浜庢帶鍒跺彴杈撳嚭涓枃锛?*/
extern int gb_to_utf8(char* gb, char* utf8);

/* ========== 鍏ㄥ眬鍙橀噺瀹氫箟 ========== */

/** @brief 鏂囨湰缂撳啿鍖哄湴鍧€锛堢敤浜庢帶鍒跺彴鏂囨湰鏄剧ず锛?*/
a32 TextBuffer;

/** @brief 瀛楃涓叉爤璧峰鍦板潃 */
a32 string_stack;

/** @brief 姹傚€兼爤璧峰鍦板潃锛堝瓨鏀句复鏃惰绠楃粨鏋滐級 */
a32 eval_stack;

/** @brief 閫氱敤妯″紡缂撳啿鍖猴紙鐢ㄤ簬瀛椾綋娓叉煋銆佸浘褰㈠潡鎿嶄綔绛夛級 */
byte patbuf[0x400];

/** @brief RAM 鍩哄湴鍧€鎸囬拡锛堢敤浜庢煇浜涢渶瑕佺粷瀵瑰湴鍧€鐨勬搷浣滐級 */
byte *ram_base;

/** @brief LavaX 瀛楄妭鐮佺▼搴忚捣濮嬪湴鍧€鎸囬拡 */
byte *pLAVA;

/**
 * @brief 姝ｅ鸡鍑芥暟鏌ヨ〃 (sin90[angle] = sin(angle) * 1024)
 * 
 * 瀛樺偍瑙掑害 0-90 搴︾殑姝ｅ鸡鍊间箻浠?1024 鍚庣殑鏁存暟缁撴灉銆?
 * 鐢ㄤ簬蹇€熻绠楁暣鏁拌搴︾殑姝ｅ鸡鍊硷紝閬垮厤娴偣杩愮畻銆?
 * 浣跨敤鏂规硶锛歴in(胃) 鈮?sin90[胃 % 360] / 1024
 */
const word sin90[]={
	0,18,36,54,71,89,107,125,
	143,160,178,195,213,230,248,265,
	282,299,316,333,350,367,384,400,
	416,433,449,465,481,496,512,527,
	543,558,573,587,602,616,630,644,
	658,672,685,698,711,724,737,749,
	761,773,784,796,807,818,828,839,
	849,859,868,878,887,896,904,912,
	920,928,935,943,949,956,962,968,
	974,979,984,989,994,998,1002,1005,
	1008,1011,1014,1016,1018,1020,1022,1023,
	1023,1024,1024
};

/**
 * @brief CRC16 鏌ヨ〃 1 (浣庡瓧鑺傚鐞?
 * 
 * 鐢ㄤ簬璁＄畻鏁版嵁鐨?CRC16 鏍￠獙鐮侊紝閰嶅悎 crc2 琛ㄤ娇鐢ㄣ€?
 */
const byte crc1[256]={
	0x0,0x21,0x42,0x63,0x84,0xa5,0xc6,0xe7,
	0x8,0x29,0x4a,0x6b,0x8c,0xad,0xce,0xef,
	0x31,0x10,0x73,0x52,0xb5,0x94,0xf7,0xd6,
	0x39,0x18,0x7b,0x5a,0xbd,0x9c,0xff,0xde,
	0x62,0x43,0x20,0x1,0xe6,0xc7,0xa4,0x85,
	0x6a,0x4b,0x28,0x9,0xee,0xcf,0xac,0x8d,
	0x53,0x72,0x11,0x30,0xd7,0xf6,0x95,0xb4,
	0x5b,0x7a,0x19,0x38,0xdf,0xfe,0x9d,0xbc,
	0xc4,0xe5,0x86,0xa7,0x40,0x61,0x2,0x23,
	0xcc,0xed,0x8e,0xaf,0x48,0x69,0xa,0x2b,
	0xf5,0xd4,0xb7,0x96,0x71,0x50,0x33,0x12,
	0xfd,0xdc,0xbf,0x9e,0x79,0x58,0x3b,0x1a,
	0xa6,0x87,0xe4,0xc5,0x22,0x3,0x60,0x41,
	0xae,0x8f,0xec,0xcd,0x2a,0xb,0x68,0x49,
	0x97,0xb6,0xd5,0xf4,0x13,0x32,0x51,0x70,
	0x9f,0xbe,0xdd,0xfc,0x1b,0x3a,0x59,0x78,
	0x88,0xa9,0xca,0xeb,0xc,0x2d,0x4e,0x6f,
	0x80,0xa1,0xc2,0xe3,0x4,0x25,0x46,0x67,
	0xb9,0x98,0xfb,0xda,0x3d,0x1c,0x7f,0x5e,
	0xb1,0x90,0xf3,0xd2,0x35,0x14,0x77,0x56,
	0xea,0xcb,0xa8,0x89,0x6e,0x4f,0x2c,0xd,
	0xe2,0xc3,0xa0,0x81,0x66,0x47,0x24,0x5,
	0xdb,0xfa,0x99,0xb8,0x5f,0x7e,0x1d,0x3c,
	0xd3,0xf2,0x91,0xb0,0x57,0x76,0x15,0x34,
	0x4c,0x6d,0xe,0x2f,0xc8,0xe9,0x8a,0xab,
	0x44,0x65,0x6,0x27,0xc0,0xe1,0x82,0xa3,
	0x7d,0x5c,0x3f,0x1e,0xf9,0xd8,0xbb,0x9a,
	0x75,0x54,0x37,0x16,0xf1,0xd0,0xb3,0x92,
	0x2e,0xf,0x6c,0x4d,0xaa,0x8b,0xe8,0xc9,
	0x26,0x7,0x64,0x45,0xa2,0x83,0xe0,0xc1,
	0x1f,0x3e,0x5d,0x7c,0x9b,0xba,0xd9,0xf8,
	0x17,0x36,0x55,0x74,0x93,0xb2,0xd1,0xf0
};

/**
 * @brief CRC16 鏌ヨ〃 2 (楂樺瓧鑺傚鐞?
 * 
 * 鐢ㄤ簬璁＄畻鏁版嵁鐨?CRC16 鏍￠獙鐮侊紝閰嶅悎 crc1 琛ㄤ娇鐢ㄣ€?
 */
const byte crc2[256]={
	0x0,0x10,0x20,0x30,0x40,0x50,0x60,0x70,
	0x81,0x91,0xa1,0xb1,0xc1,0xd1,0xe1,0xf1,
	0x12,0x2,0x32,0x22,0x52,0x42,0x72,0x62,
	0x93,0x83,0xb3,0xa3,0xd3,0xc3,0xf3,0xe3,
	0x24,0x34,0x4,0x14,0x64,0x74,0x44,0x54,
	0xa5,0xb5,0x85,0x95,0xe5,0xf5,0xc5,0xd5,
	0x36,0x26,0x16,0x6,0x76,0x66,0x56,0x46,
	0xb7,0xa7,0x97,0x87,0xf7,0xe7,0xd7,0xc7,
	0x48,0x58,0x68,0x78,0x8,0x18,0x28,0x38,
	0xc9,0xd9,0xe9,0xf9,0x89,0x99,0xa9,0xb9,
	0x5a,0x4a,0x7a,0x6a,0x1a,0xa,0x3a,0x2a,
	0xdb,0xcb,0xfb,0xeb,0x9b,0x8b,0xbb,0xab,
	0x6c,0x7c,0x4c,0x5c,0x2c,0x3c,0xc,0x1c,
	0xed,0xfd,0xcd,0xdd,0xad,0xbd,0x8d,0x9d,
	0x7e,0x6e,0x5e,0x4e,0x3e,0x2e,0x1e,0xe,
	0xff,0xef,0xdf,0xcf,0xbf,0xaf,0x9f,0x8f,
	0x91,0x81,0xb1,0xa1,0xd1,0xc1,0xf1,0xe1,
	0x10,0x0,0x30,0x20,0x50,0x40,0x70,0x60,
	0x83,0x93,0xa3,0xb3,0xc3,0xd3,0xe3,0xf3,
	0x2,0x12,0x22,0x32,0x42,0x52,0x62,0x72,
	0xb5,0xa5,0x95,0x85,0xf5,0xe5,0xd5,0xc5,
	0x34,0x24,0x14,0x4,0x74,0x64,0x54,0x44,
	0xa7,0xb7,0x87,0x97,0xe7,0xf7,0xc7,0xd7,
	0x26,0x36,0x6,0x16,0x66,0x76,0x46,0x56,
	0xd9,0xc9,0xf9,0xe9,0x99,0x89,0xb9,0xa9,
	0x58,0x48,0x78,0x68,0x18,0x8,0x38,0x28,
	0xcb,0xdb,0xeb,0xfb,0x8b,0x9b,0xab,0xbb,
	0x4a,0x5a,0x6a,0x7a,0xa,0x1a,0x2a,0x3a,
	0xfd,0xed,0xdd,0xcd,0xbd,0xad,0x9d,0x8d,
	0x7c,0x6c,0x5c,0x4c,0x3c,0x2c,0x1c,0xc,
	0xef,0xff,0xcf,0xdf,0xaf,0xbf,0x8f,0x9f,
	0x6e,0x7e,0x4e,0x5e,0x2e,0x3e,0xe,0x1e
};

/* ========== 铏氭嫙鏈虹姸鎬佸彉閲?========== */

/** @brief 褰撳墠鎵ц鐨?LavaX 瀛楄妭鐮佹寚浠ゆ寚閽?*/
byte *lPC;

/** @brief 瑙嗛鍐呭瓨鎸囬拡锛堟樉绀虹紦鍐插尯锛?*/
byte *VRam;

/** @brief 浠诲姟鏍堬紙淇濆瓨琚寕璧蜂换鍔＄殑涓婁笅鏂囷級 */
struct TASK task[/*16*/8];

/** @brief 褰撳墠浠诲姟绾у埆锛?=Shell锛?+=琚?exec 璋冪敤鐨勫瓙绋嬪簭锛?*/
int task_lev;

/** @brief LavaX 铏氭嫙 RAM 鎸囬拡 */
byte *lRam;

/** @brief 姹傚€兼爤鏍堥《鎸囬拡锛堢浉瀵逛簬 eval_stack 鐨勫亸绉伙級 */
byte eval_top;

/** @brief 瀛楄妭鐮佸姞瀵嗗瘑閽ワ紙鐢ㄤ簬瑙ｅ瘑鍔犲瘑鐨勫瓧绗︿覆甯搁噺锛?*/
byte secret;

/** @brief 閫氱敤瀵勫瓨鍣?涓存椂鍙橀噺锛氱敤浜庡瓨鏀句粠姹傚€兼爤鍙栧嚭鐨勭涓€涓€?*/
int32_t a1;

/** @brief 閫氱敤瀵勫瓨鍣?涓存椂鍙橀噺锛氱敤浜庡瓨鏀句粠姹傚€兼爤鍙栧嚭鐨勭浜屼釜鍊?*/
int32_t a3;

/** @brief 鏉′欢璺宠浆缁撴灉缂撳瓨锛堥潪0=鐪燂紝0=鍋囷級 */
int32_t result;

/** @brief 闅忔満鏁扮瀛?*/
long seed;

/** @brief 瀛楃涓叉寚閽堝綋鍓嶄綅缃紙鐢ㄤ簬瀛楃涓插父閲忓瓨鍌級 */
a32 string_ptr;

/** @brief 灞€閮ㄥ彉閲忓熀鍧€鎸囬拡锛堝嚱鏁板抚鍩哄潃锛?*/
a32 local_bp;

/** @brief 灞€閮ㄦ爤鎸囬拡锛堝嚱鏁拌皟鐢ㄦ爤椤讹級 */
a32 local_sp;

/** @brief 鍦板潃浣嶅锛?6=64KB鍦板潃绌洪棿锛?4=16MB鍦板潃绌洪棿锛?2=4GB鍦板潃绌洪棿锛?*/
int RamBits;

/** @brief RAM 浣跨敤璺熻釜锛氳捣濮嬪湴鍧€ */
a32 ramuses;

/** @brief RAM 浣跨敤璺熻釜锛氱粨鏉熷湴鍧€ */
a32 ramusee;

/** @brief RAM 浣跨敤璺熻釜锛欰RM 鏍囧織 */
a32 ramarm;

/** @brief 瀹氭椂鍣ㄥ€硷紙姣锛?*/
unsigned long timed;

/** @brief 褰撳墠鍑芥暟 ID锛堢敤浜庤皟璇曪級 */
int cur_funcid=0;

/** @brief 鍑芥暟璋冪敤鏍堬紙璁板綍鍑芥暟璋冪敤鍘嗗彶锛?*/
int func_stack[1024];

/** @brief 琛屽彿璋冪敤鏍?*/
long line_stack[1024];

/** @brief 璋冪敤浣嶇疆琛屽彿鏍?*/
long call_line_stack[1024];

/** @brief 璋冪敤浣嶇疆 PC 鍦板潃鏍?*/
uint32_t call_addr_stack[1024];

/** @brief 璋冪敤浣嶇疆琛屽彿鏍堥《 */
int call_line_top;

/** @brief 鍑芥暟璋冪敤鏍堥《鎸囬拡 */
int func_top;

/** @brief 褰撳墠婧愮爜琛屽彿锛堢敤浜庤皟璇曪級 */
long d_line;

/** @brief 绛夊緟鎸夐敭鏍囧織 */
byte wait_key;

/** @brief 寤惰繜鏃堕棿锛堟绉掞級 */
long delay;

/** @brief 鏄惁鏀寔瑙︽懜绗旇緭鍏?*/
int have_pen;

/** @brief 鏄惁鏀寔閿洏杈撳叆 */
int have_keypad;

/** @brief 瑙︽懜绗?X 鍧愭爣 */
int pen_x;

/** @brief 瑙︽懜绗?Y 鍧愭爣 */
int pen_y;

/* ========== 鍥惧舰鐘舵€佸彉閲?========== */

/** @brief 鏃犵紦鍐插埛鏂版爣蹇楋紙1=绔嬪嵆鍒锋柊鍒板睆骞曪級 */
byte no_buf;

/** @brief 缁樺浘鍛戒护妯″紡锛?=鑳屾櫙鑹诧紝1=鍓嶆櫙鑹诧紝2=XOR锛?*/
byte lcmd;

/** @brief 鍙嶆樉鏍囧織锛堢敤浜庡瓧浣撻暅鍍忕炕杞級 */
byte negative;

/** @brief 褰撳墠缁樺浘 X 鍧愭爣 */
word xx;

/** @brief 褰撳墠缁樺浘 Y 鍧愭爣 */
word yy;

/** @brief 缁樺浘鐭╁舰宸︿笂瑙?X 鍧愭爣 */
word x0;

/** @brief 缁樺浘鐭╁舰宸︿笂瑙?Y 鍧愭爣 */
word Y0;

/** @brief 缁樺浘鐭╁舰鍙充笅瑙?X 鍧愭爣 */
word x1;

/** @brief 缁樺浘鐭╁舰鍙充笅瑙?Y 鍧愭爣 */
word Y1;

/** @brief 褰撳墠鍍忕礌鍦ㄦ樉瀛樹腑鐨勭嚎鎬у湴鍧€ */
a32 m1l;

/** @brief 褰撳墠鍥惧舰妯″紡锛?=鍗曡壊锛?=16鑹诧紝8=256鑹诧級 */
word graph_mode;

/** @brief 褰撳墠鑳屾櫙鑹?*/
word bgcolor;

/** @brief 褰撳墠鍓嶆櫙鑹?*/
word fgcolor;

/** @brief 鏂囨湰妯″紡鍏夋爣 X 鍧愭爣 */
byte scr_x;

/** @brief 鏂囨湰妯″紡鍏夋爣 Y 鍧愭爣 */
byte scr_y;

/** @brief 鏂囨湰灞忓箷妯″紡锛?=澶у瓧浣擄紝1=灏忓瓧浣擄級 */
byte scr_mode;

/** @brief 褰撳墠鏂囨湰灞忓箷琛屾暟 */
byte curr_RPS;

/** @brief 褰撳墠鏂囨湰灞忓箷鍒楁暟 */
byte curr_CPR;

/** @brief 鏂囨湰缂撳啿鍖哄亸绉婚噺 */
word scr_off;

/** @brief 灏忓瓧浣撴ā寮忎笂杈硅窛 */
byte small_up;

/** @brief 灏忓瓧浣撴ā寮忎笅杈硅窛 */
byte small_down;

/** @brief 灏忓瓧浣撴ā寮忓乏杈硅窛 */
byte small_left;

/** @brief 鏂囨湰琛屾樉绀烘帶鍒朵綅鎺╃爜锛堟煇浣嶄负1鍒欎笉鏄剧ず璇ヨ锛?*/
unsigned long line_mode;

/** @brief printf/sprintf 鍑芥暟鍙傛暟绱㈠紩 */
byte func_x;

/** @brief 瀛楄妭浣嶅弽杞煡琛紙鐢ㄤ簬闀滃儚缈昏浆瀛椾綋锛?*/
byte negative_tbl[256];

/* ========== 鏂囦欢鎿嶄綔鐘舵€佸彉閲?========== */

/** @brief 鏂囦欢鎵撳紑鐘舵€侊紙姣忎綅琛ㄧず涓€涓枃浠舵槸鍚︽墦寮€锛?*/
byte fhave[3];

/** @brief 鏂囦欢鎵撳紑妯″紡锛堣/鍐?杩藉姞绛夛級 */
byte fmode[3];

/** @brief 鏂囦欢澶у皬 */
a32 fsize[3];

/** @brief 鏂囦欢褰撳墠浣嶇疆鍋忕Щ */
a32 foffset[3];

/** @brief 褰撳墠鏂囦欢缂栧彿 */
int curr_fnum;

/** @brief 铏氭嫙鏂囦欢瀹屾暣璺緞鍚?*/
char VirtualFullName[I_MAX_PATH];

/** @brief 澶栭儴鍙橀噺锛?lav 鏂囦欢璺緞锛堟潵鑷?main.c锛?*/
extern char lavFilePath[];

/** @brief 澶栭儴鍙橀噺锛氱▼搴忓弬鏁帮紙鏉ヨ嚜 main.c锛?*/
extern char lavProgArgs[];

/* ========== 澶栭儴鍑芥暟澹版槑 ========== */

/** @brief 璇锋眰灞忓箷鍒锋柊锛堣缃埛鏂版爣蹇楋級 */
extern void LavaNeedRefresh();

/** @brief 鏍规嵁鎷奸煶鑾峰彇姹夊瓧 GB 鐮?*/
extern unsigned long GetGBCodeByPY( unsigned int pos, byte *InputBuffer, byte *OutBuffer );

/** @brief 娓呴櫎鎵€鏈夋寜閿姸鎬?*/
extern void clearAllKey();

/* ========== 鍓嶅悜鍑芥暟澹版槑 ========== */

void setscreen(int mode);
void get_val();
void put_val();

/* ========== 绫诲瀷杞崲鍑芥暟 ========== */

/**
 * @brief 灏嗘暣鏁扮殑浣嶆ā寮忚В閲婁负娴偣鏁?
 * 
 * 浣跨敤鑱斿悎浣撳疄鐜扮被鍨嬪弻鍏筹紝閬垮厤涓ユ牸鍒悕瑙勫垯闂銆?
 * 
 * @param i 瑕佽浆鎹㈢殑鏁存暟锛?2浣嶏級
 * @return float 鍏锋湁鐩稿悓浣嶆ā寮忕殑娴偣鏁?
 */
float i2f(int i)
{
	union {
		int ii;
		float ff;
	} t;
	t.ii=i;
	return t.ff;
}

/**
 * @brief 灏嗘诞鐐规暟鐨勪綅妯″紡瑙ｉ噴涓烘暣鏁?
 * 
 * 浣跨敤鑱斿悎浣撳疄鐜扮被鍨嬪弻鍏筹紝閬垮厤涓ユ牸鍒悕瑙勫垯闂銆?
 * 
 * @param f 瑕佽浆鎹㈢殑娴偣鏁?
 * @return int 鍏锋湁鐩稿悓浣嶆ā寮忕殑鏁存暟锛?2浣嶏級
 */
int f2i(float f)
{
	union {
		int ii;
		float ff;
	} t;
	t.ff=f;
	return t.ii;
}

/**
 * @brief 鐢熸垚瀛楄妭浣嶅弽杞煡琛?
 * 
 * 鍒濆鍖?negative_tbl[] 鏁扮粍锛屼娇 negative_tbl[i] 鐨勫€间负 i 鐨勪綅搴忓弽杞€?
 * 渚嬪锛歯egative_tbl[0x80] = 0x01
 * 
 * 鐢ㄤ簬瀹炵幇瀛椾綋/鍥惧舰鐨勬按骞抽暅鍍忕炕杞晥鏋溿€?
 */
void make_negative()
{
	int i;
	byte t;
	for (i=0;i<256;i++) {
		t=0;
		if (i&0x80) t|=1;
		if (i&0x40) t|=2;
		if (i&0x20) t|=4;
		if (i&0x10) t|=8;
		if (i&0x8) t|=0x10;
		if (i&0x4) t|=0x20;
		if (i&0x2) t|=0x40;
		if (i&0x1) t|=0x80;
		negative_tbl[i]=t;
	}
}

/**
 * @brief 璁剧疆绯荤粺 RAM 鍖哄煙鍦板潃
 * 
 * 鍒濆鍖栨枃鏈紦鍐插尯銆佸瓧绗︿覆鏍堛€佹眰鍊兼爤鐨勮捣濮嬪湴鍧€銆?
 * 杩欎簺鍦板潃鍦ㄧ▼搴忔墽琛屾湡闂翠繚鎸佷笉鍙樸€?
 */
void set_sys_ram()
{
	TextBuffer=		0x1400; // 鏂囨湰缂撳啿鍖猴紝鐢ㄤ簬鎺у埗鍙版枃鏈樉绀?
	string_stack=	0x1c00; // 瀛楃涓插父閲忓瓨鍌ㄥ尯
	eval_stack=		0x1b00; // 姹傚€兼爤锛屽瓨鏀句复鏃惰绠楃粨鏋?
}

/**
 * @brief 璋冩暣铏氭嫙灞忓箷绐楀彛澶у皬
 * 
 * 褰撳睆骞曞昂瀵稿彉鍖栨椂锛屾洿鏂板叏灞€鍙橀噺骞堕€氱煡绐楀彛绯荤粺璋冩暣銆?
 * 
 * @param width 鏂扮殑灞忓箷瀹藉害锛堝儚绱狅級
 * @param height 鏂扮殑灞忓箷楂樺害锛堝儚绱狅級
 * @param force 鏄惁寮哄埗鏇存柊锛堝嵆浣垮昂瀵哥浉鍚屼篃鏇存柊锛?
 */
void Adjust_Window(int width,int height,int force)
{
	if (width!=ScreenWidth || height!=ScreenHeight || force) {
		ScreenWidth=width;
		ScreenHeight=height;
		SetWindow();
	}
}

/**
 * @brief 閲嶇疆 LavaX 铏氭嫙鏈虹姸鎬?
 * 
 * 鍒濆鍖栬櫄鎷熸満鐨勫悇绉嶇姸鎬侊紝鍖呮嫭锛?
 * - 绋嬪簭璁℃暟鍣ㄦ寚鍚戝叆鍙ｇ偣
 * - RAM 鍦板潃浣嶅
 * - 鍥惧舰妯″紡鍜岃皟鑹叉澘
 * - 灞忓箷灏哄
 * - 杈撳叆璁惧閰嶇疆
 * - 闅忔満鏁扮瀛?
 * 
 * 姣忔鍔犺浇鏂扮▼搴忔椂閮戒細璋冪敤姝ゅ嚱鏁般€?
 */
void lavReset()
{
	word t1,t2,bak_gmode;

	/* 璁剧疆绋嬪簭璁℃暟鍣細璺宠繃 .lav 鏂囦欢澶达紙16瀛楄妭锛?*/
	lPC=pLAVA+16;
	
	/* 浠?.lav 鏂囦欢澶磋鍙栧湴鍧€浣嶅閰嶇疆 */
	if (*(pLAVA+8)&0x10) RamBits=32;      /* 32浣嶅湴鍧€绌洪棿 */
	else if (*(pLAVA+8)&0x80) RamBits=24; /* 24浣嶅湴鍧€绌洪棿 */
	else RamBits=16;                       /* 16浣嶅湴鍧€绌洪棿锛堥粯璁わ級 */
	
	/* 鍒濆鍖栨眰鍊兼爤鍜岃皟璇曠姸鎬?*/
	eval_top=0;
	d_line=-1;
	
	/* 鍒濆鍖?RAM 浣跨敤璺熻釜 */
	ramuses=0xf00000;
	ramusee=0x0;
	ramarm=1;
	
	/* 娓呯┖鍙橀噺鍖哄苟璁剧疆绯荤粺 RAM 鍦板潃 */
	if (RamBits>16) {
		memset(lRam+0x2000,0,(VRam+MY_DATA_SIZE)-(lRam+0x2000));
		set_sys_ram();
		string_ptr=string_stack;
	} else {
		memset(&lRam[0x2000],0,0xe000); /* 娓呭彉閲忓尯 */
		set_sys_ram();
		string_ptr=string_stack;
	}
	
	/* 鍒濆鍖栧浘褰㈢姸鎬?*/
	bgcolor=0;
	bak_gmode=graph_mode;
	
	/* 浠?.lav 鏂囦欢澶磋鍙栧浘褰㈡ā寮忛厤缃?*/
	switch (*(pLAVA+8)&0x60) {
	case 0x40:
		graph_mode=4;  /* 16鑹叉ā寮?*/
		fgcolor=15;
		break;
	case 0x60:
		graph_mode=8;  /* 256鑹叉ā寮?*/
		fgcolor=255;
		break;
	default:
		graph_mode=1;  /* 鍗曡壊妯″紡锛堥粯璁わ級 */
		fgcolor=15;
	}
	
	/* 浠?.lav 鏂囦欢澶磋鍙栬緭鍏ヨ澶囬厤缃?*/
	switch (*(pLAVA+8)&1) {
	case 1:
		have_pen=1;     /* 鏀寔瑙︽懜绗?*/
		have_keypad=0;
		break;
	default:
		have_pen=0;
		have_keypad=1;  /* 鏀寔閿洏锛堥粯璁わ級 */
	}
	
	/* 璁剧疆璋冭壊鏉?*/
	SetPalette();
	if (bak_gmode != graph_mode || pLAVA[10] < 240 / 16) {
		ClearNdsScreen();
	}
	
	/* 鍒濆鍖栬緭鍏ョ姸鎬?*/
	secret=0;
	memset((void*)cur_keyb,0,sizeof(cur_keyb));
	clearAllKey();
	lav_key=0;
	delay=0;
	wait_key=0;
	
	/* 浠?.lav 鏂囦欢澶磋鍙栧睆骞曞昂瀵革紙鍗曚綅锛?6鍍忕礌锛?*/
	t1=*(pLAVA+9)<<4;   /* 瀹藉害 */
	if (t1==0) t1=160;
	if (t1<32) t1=32;
	if (t1>LCD_WIDTH) t1=LCD_WIDTH;
	t2=*(pLAVA+10)<<4;  /* 楂樺害 */
	if (t2==0) t2=80;
	if (t2<32) t2=32;
	if (t2>LCD_HEIGHT) t2=LCD_HEIGHT;
	Adjust_Window(t1,t2,bak_gmode!=graph_mode);
	
	/* 鍒濆鍖栨枃鏈睆骞?*/
	line_mode=0;
	setscreen(0);
	
	/* 浣跨敤褰撳墠鏃堕棿鍒濆鍖栭殢鏈烘暟绉嶅瓙 */
	seed+=GetMillisecond_os();
	seed|=1;  /* 纭繚绉嶅瓙涓哄鏁?*/
	
	/* 鐢熸垚浣嶅弽杞煡琛?*/
	make_negative();
	
	/* 鍔犺浇璋冭瘯绗﹀彿鏂囦欢 (.ldb) */
	ldb_load(lavFilePath);
}

/**
 * @brief 绛夊緟鎵€鏈夋寜閿噴鏀?
 * 
 * 寰幆妫€娴嬮敭鐩樼姸鎬侊紝鐩村埌鎵€鏈夋寜閿兘閲婃斁涓烘銆?
 * 鐢ㄤ簬鍦ㄧ▼搴忓垏鎹㈡垨閫€鍑烘椂纭繚娌℃湁鎸夐敭琚瑙﹀彂銆?
 */
static void wait_no_key()
{
	int i,t;

	for (;;) {
		t=0;
		for (i=0;i<sizeof(cur_keyb);i++) t|=cur_keyb[i];
		if (!t) {
			break;
		}
	}
	lav_key=0;
}

/**
 * @brief 绯荤粺璋冪敤锛氶€€鍑哄綋鍓嶇▼搴?
 * 
 * 澶勭悊瀛楄妭鐮佹寚浠?TK_EXIT锛屽疄鐜扮▼搴忛€€鍑哄姛鑳姐€?
 * 濡傛灉鏄瓙浠诲姟锛堣 exec 璋冪敤锛夛紝鍒欒繑鍥炵埗浠诲姟缁х画鎵ц銆?
 * 濡傛灉鏄富浠诲姟锛屽垯閲嶇疆铏氭嫙鏈烘垨鐩存帴閫€鍑猴紙鍗曠▼搴忔ā寮忥級銆?
 * 
 * 閫€鍑虹爜浠庢眰鍊兼爤鑾峰彇锛岃繑鍥炵粰鐖朵换鍔°€?
 */
void c_exit()
{
	int ret_val;
	int force;

	/* 濡傛灉闇€瑕佸埛鏂颁笖鏈変换鍔″垏鎹紝鍏堝埛鏂板睆骞?*/
	if (NEED_REFRESH_ANY && task_lev) {
		/* 浠诲姟鍒囨崲鍙兘浼氭敼鍙樿皟鑹叉澘锛屾墍浠ュ簲璇ユ妸鏃х殑鍥惧儚鏁版嵁鍒峰睆 */
		HardwareRefresh();
	}
	
	/* 鑾峰彇閫€鍑虹爜 */
	get_val();
	ret_val=a1;
	wait_no_key();
	
	/* 濡傛灉鏄瓙浠诲姟锛屾仮澶嶇埗浠诲姟涓婁笅鏂?*/
	if (task_lev) {
		c_closeall(); /* 鍏抽棴褰撳墠浠诲姟鎵€鏈夋墦寮€鐨勬枃浠?*/
		free(pLAVA);
		task_lev--;
		
		/* 鎭㈠鐖朵换鍔＄殑鎵ц鐘舵€?*/
		lPC=task[task_lev].lPC;
		lRam=task[task_lev].lRam;
		eval_top=task[task_lev].eval_top;
		local_sp=task[task_lev].local_sp;
		local_bp=task[task_lev].local_bp;
		string_ptr=task[task_lev].string_ptr;
		RamBits=task[task_lev].RamBits;
		
		/* 鎭㈠鍥惧舰鐘舵€?*/
		force=graph_mode!=task[task_lev].graph_mode;
		graph_mode=task[task_lev].graph_mode;
		if (ScreenWidth!=task[task_lev].ScreenWidth || ScreenHeight!=task[task_lev].ScreenHeight || force)
			Adjust_Window(task[task_lev].ScreenWidth,task[task_lev].ScreenHeight,force);
		bgcolor=task[task_lev].bgcolor;
		fgcolor=task[task_lev].fgcolor;
		Load_Palette();
		LoadKeyCode();
		secret=task[task_lev].secret;
		strcpy(CD,task[task_lev].CD);
		strcpy(RootPath,task[task_lev].Root);
		set_sys_ram();
		pLAVA=task[task_lev].pLAVA;
		
		/* 灏嗛€€鍑虹爜鍘嬪叆姹傚€兼爤杩斿洖缁欑埗浠诲姟 */
		a1=ret_val;
		put_val();
		return;
	}
	
	/* 鍗曠▼搴忔ā寮忥細鐩存帴閫€鍑?*/
	if (single_program_mode) {
		force_exit_lav = 1;
		return;
	}
	
	/* Shell 妯″紡锛氶噸缃櫄鎷熸満锛岀瓑寰呬笅涓€涓▼搴?*/
	lavReset();
}

/**
 * @brief 姝ｅ父閫€鍑猴紙杩斿洖鐮?0锛?
 * 
 * 浠ラ€€鍑虹爜 0 璋冪敤 c_exit()锛岃〃绀虹▼搴忔甯哥粨鏉熴€?
 */
void good_exit()
{
	a1=0;
	put_val();
	c_exit();
}

/**
 * @brief 寮傚父閫€鍑猴紙杩斿洖鐮?-1锛?
 * 
 * 浠ラ€€鍑虹爜 -1 璋冪敤 c_exit()锛岃〃绀虹▼搴忓紓甯哥粓姝€?
 */
void bad_exit()
{
	a1=-1;
	put_val();
	c_exit();
}

/**
 * @brief 闄ら浂閿欒澶勭悊
 * 
 * 褰撴墽琛岄櫎娉曟垨鍙栨ā杩愮畻鏃堕亣鍒伴櫎鏁颁负闆剁殑鎯呭喌锛?
 * 娓呴櫎 RAM 浣跨敤鏍囧織锛堢‘淇濇棤娉曢€氳繃璁よ瘉锛夊苟寮傚父閫€鍑恒€?
 */
void div0_err()
{
	eprintf("閿欒锛氶櫎闆?\n");
	ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
	ramuses=0; /* 纭繚鏃犳硶閫氳繃璁よ瘉 */
	bad_exit();
}

/**
 * @brief 绌烘搷浣滈敊璇鐞?
 * 
 * 鐢ㄤ簬澶勭悊鏃犳晥鐨勫瓧鑺傜爜鎸囦护锛屽綋鍓嶄负绌哄疄鐜般€?
 */
void sn_err()
{
	;
}

/* ========== RAM 璁块棶鍑芥暟 ========== */

/**
 * @brief 浠庤櫄鎷?RAM 璇诲彇鍗曞瓧鑺?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @return byte 璇诲彇鐨勫瓧鑺傚€?
 */

byte lRamRead(a32 addr)
{
	/* 杈圭晫妫€鏌ワ細纭繚鍦板潃鍦ㄦ湁鏁堣寖鍥村唴 */
	if (addr >= MY_DATA_SIZE) {
		/* 鎵撳嵃璇︾粏鐨勯敊璇棩蹇?*/
		eprintf( "\n========== LavaX 铏氭嫙鏈哄唴瀛樿闂秺鐣?==========\n");
		eprintf( "[閿欒] lRamRead 瓒婄晫璁块棶\n");
		eprintf( "  璁块棶鍦板潃: 0x%08X (%u)\n", addr, addr);
		eprintf( "  鏈夋晥鑼冨洿: 0x00000000 - 0x%08X (%d 瀛楄妭)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf( "  瓒婄晫鍋忕Щ: %d 瀛楄妭\n", addr - MY_DATA_SIZE);
		eprintf( "\n[涓婁笅鏂囦俊鎭痌\n");
		eprintf( "  绋嬪簭璁℃暟鍣?PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf( "  褰撳墠鍑芥暟ID: %d\n", cur_funcid);
		eprintf( "  灞€閮ㄥ彉閲忓熀鍧€: 0x%08X\n", local_bp);
		eprintf( "  灞€閮ㄦ爤鎸囬拡: 0x%08X\n", local_sp);
		eprintf( "  姹傚€兼爤椤? 0x%02X\n", eval_top);
		eprintf( "  鍦板潃浣嶅: %d\n", RamBits);
		eprintf( "  浠诲姟灞傜骇: %d\n", task_lev);
		
		/* 鎵撳嵃 GDB 椋庢牸 backtrace */
		ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
		
		eprintf( "==============================================\n\n");
		
		/* 浼橀泤閫€鍑鸿櫄鎷熸満 */
		force_exit_lav = 1;
		return 0;
	}
	return lRam[addr];
}

/**
 * @brief 浠庤櫄鎷?RAM 璇诲彇 16 浣嶅瓧锛堝皬绔簭锛?
 * 
 * 鏍规嵁 NO_RAM_ALIGN 瀹忓喅瀹氭槸鍚︿娇鐢ㄥ榻愯闂€?
 * 闈炲榻愯闂€氳繃閫愬瓧鑺傝鍙栧疄鐜帮紝纭繚鍦ㄤ换鎰忓湴鍧€閮借兘姝ｇ‘宸ヤ綔銆?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @return short 璇诲彇鐨?16 浣嶆湁绗﹀彿鏁存暟
 */
short lRamRead2(a32 addr)
{
	/* 杈圭晫妫€鏌ワ細纭繚鍦板潃鍦ㄦ湁鏁堣寖鍥村唴 */
	if (addr + 1 >= MY_DATA_SIZE) {
		eprintf("\n========== LavaX 铏氭嫙鏈哄唴瀛樿闂秺鐣?==========\n");
		eprintf("[閿欒] lRamRead2 瓒婄晫璁块棶\n");
		eprintf("  璁块棶鍦板潃: 0x%08X - 0x%08X\n", addr, addr + 1);
		eprintf("  鏈夋晥鑼冨洿: 0x00000000 - 0x%08X (%d 瀛楄妭)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf("  瓒婄晫鍋忕Щ: %d 瀛楄妭\n", addr + 1 >= MY_DATA_SIZE ? (int)(addr + 1 - MY_DATA_SIZE) : 0);
		eprintf("\n[涓婁笅鏂囦俊鎭痌\n");
		eprintf("  绋嬪簭璁℃暟鍣?PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf("  褰撳墠鍑芥暟ID: %d\n", cur_funcid);
		eprintf("  灞€閮ㄥ彉閲忓熀鍧€: 0x%08X\n", local_bp);
		eprintf("  灞€閮ㄦ爤鎸囬拡: 0x%08X\n", local_sp);
		eprintf("  姹傚€兼爤椤? 0x%02X\n", eval_top);
		eprintf("  鍦板潃浣嶅: %d\n", RamBits);
		eprintf("  浠诲姟灞傜骇: %d\n", task_lev);
		
		/* 鎵撳嵃 GDB 椋庢牸 backtrace */
		ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
		
		eprintf("==============================================\n\n");
		force_exit_lav = 1;
		return 0;
	}
#if NO_RAM_ALIGN
	return lRam[addr]|(lRam[addr+1]<<8);
#else
	return *(short *)(lRam+addr);
#endif
}

/**
 * @brief 浠庤櫄鎷?RAM 璇诲彇 32 浣嶅弻瀛楋紙灏忕搴忥級
 * 
 * 鏍规嵁 NO_RAM_ALIGN 瀹忓喅瀹氭槸鍚︿娇鐢ㄥ榻愯闂€?
 * 闈炲榻愯闂€氳繃閫愬瓧鑺傝鍙栧疄鐜帮紝纭繚鍦ㄤ换鎰忓湴鍧€閮借兘姝ｇ‘宸ヤ綔銆?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @return int32_t 璇诲彇鐨?32 浣嶆湁绗﹀彿鏁存暟
 */
int32_t lRamRead4(a32 addr)
{
	/* 杈圭晫妫€鏌ワ細纭繚鍦板潃鍦ㄦ湁鏁堣寖鍥村唴 */
	if (addr + 3 >= MY_DATA_SIZE) {
		eprintf("\n========== LavaX 铏氭嫙鏈哄唴瀛樿闂秺鐣?==========\n");
		eprintf("[閿欒] lRamRead4 瓒婄晫璁块棶\n");
		eprintf("  璁块棶鍦板潃: 0x%08X - 0x%08X\n", addr, addr + 3);
		eprintf("  鏈夋晥鑼冨洿: 0x00000000 - 0x%08X (%d 瀛楄妭)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf("  瓒婄晫鍋忕Щ: %d 瀛楄妭\n", addr + 3 >= MY_DATA_SIZE ? (int)(addr + 3 - MY_DATA_SIZE) : 0);
		eprintf("\n[涓婁笅鏂囦俊鎭痌\n");
		eprintf("  绋嬪簭璁℃暟鍣?PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf("  褰撳墠鍑芥暟ID: %d\n", cur_funcid);
		eprintf("  灞€閮ㄥ彉閲忓熀鍧€: 0x%08X\n", local_bp);
		eprintf("  灞€閮ㄦ爤鎸囬拡: 0x%08X\n", local_sp);
		eprintf("  姹傚€兼爤椤? 0x%02X\n", eval_top);
		eprintf("  鍦板潃浣嶅: %d\n", RamBits);
		eprintf("  浠诲姟灞傜骇: %d\n", task_lev);
		
		/* 鎵撳嵃 GDB 椋庢牸 backtrace */
		ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
		
		eprintf("==============================================\n\n");
		force_exit_lav = 1;
		return 0;
	}
#if NO_RAM_ALIGN
	return lRam[addr]|(lRam[addr+1]<<8)|(lRam[addr+2]<<16)|(lRam[addr+3]<<24);
#else
	return *(int32_t *)(lRam+addr);
#endif
}

/**
 * @brief 鍚戣櫄鎷?RAM 鍐欏叆鍗曞瓧鑺?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @param t 瑕佸啓鍏ョ殑瀛楄妭鍊?
 */
void lRamWrite(a32 addr,byte t)
{
	lRam[addr]=t;
}

/**
 * @brief 鍚戣櫄鎷?RAM 鍐欏叆 16 浣嶅瓧锛堝皬绔簭锛?
 * 
 * 鏍规嵁 NO_RAM_ALIGN 瀹忓喅瀹氭槸鍚︿娇鐢ㄥ榻愯闂€?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @param t 瑕佸啓鍏ョ殑 16 浣嶅€?
 */
void lRamWrite2(a32 addr,short t)
{
#if NO_RAM_ALIGN
	lRam[addr]=(byte)t;
	lRam[addr+1]=t>>8;
#else
	*(short *)(lRam+addr)=t;
#endif
}

/**
 * @brief 鍚戣櫄鎷?RAM 鍐欏叆 32 浣嶅弻瀛楋紙灏忕搴忥級
 * 
 * 鏍规嵁 NO_RAM_ALIGN 瀹忓喅瀹氭槸鍚︿娇鐢ㄥ榻愯闂€?
 * 
 * @param addr 铏氭嫙鍐呭瓨鍦板潃
 * @param t 瑕佸啓鍏ョ殑 32 浣嶅€?
 */
void lRamWrite4(a32 addr,int32_t t)
{
#if NO_RAM_ALIGN
	lRam[addr]=(byte)t;
	lRam[addr+1]=(byte)(t>>8);
	lRam[addr+2]=(byte)(t>>16);
	lRam[addr+3]=t>>24;
#else
	*(int32_t *)(lRam+addr)=t;
#endif
}

/**
 * @brief 铏氭嫙鍐呭瓨鍧楀鍒?
 * 
 * 鍦ㄨ櫄鎷?RAM 绌洪棿鍐呭鍒跺唴瀛樺潡銆?
 * 
 * @param src 婧愬湴鍧€
 * @param obj 鐩爣鍦板潃
 * @param size 澶嶅埗瀛楄妭鏁?
 * @param src_du 婧愬湴鍧€绫诲瀷锛堟湭浣跨敤锛?
 * @param obj_du 鐩爣鍦板潃绫诲瀷锛堟湭浣跨敤锛?
 */
void lmemcpy(a32 src,a32 obj,int size,int src_du,int obj_du)
{
	if (size) {
		memcpy(lRam+src,lRam+obj,size);
	}
}

/* ========== 瀛楄妭鐮佽幏鍙栧嚱鏁?========== */

/**
 * @brief 鑾峰彇涓嬩竴涓瓧鑺傜爜鎸囦护
 * 
 * 浠庣▼搴忚鏁板櫒 lPC 鎸囧悜鐨勪綅缃鍙栦竴涓瓧鑺傦紝骞舵帹杩涚▼搴忚鏁板櫒銆?
 * 
 * @return byte 璇诲彇鐨勫瓧鑺傜爜
 */
byte getcode()
{
	return *(lPC++);
}

/**
 * @brief 浠庡瓧鑺傜爜鑾峰彇铏氭嫙鍦板潃锛堝叏灞€鍙橀噺鍦板潃锛?
 * 
 * 璇诲彇 2-3 瀛楄妭鐨勫湴鍧€鍋忕Щ閲忥紙鍙栧喅浜庡湴鍧€浣嶅锛夈€?
 * 
 * @return a32 璇诲彇鐨勮櫄鎷熷湴鍧€
 */
a32 get_vaddr()
{
	a32 t;
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	return t;
}

/**
 * @brief 浠庡瓧鑺傜爜鑾峰彇灞€閮ㄥ彉閲忓湴鍧€
 * 
 * 璇诲彇鍦板潃鍋忕Щ閲忓苟鍔犱笂灞€閮ㄥ彉閲忓熀鍧€锛坙ocal_bp锛夈€?
 * 
 * @return a32 璁＄畻鍚庣殑灞€閮ㄥ彉閲忓湴鍧€
 */
a32 get_lvaddr()
{
	a32 t;
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	return t+local_bp;
}

/**
 * @brief 浠庡瓧鑺傜爜鑾峰彇鍏ㄥ眬鏁扮粍鍏冪礌鍦板潃
 * 
 * 璇诲彇鍩哄湴鍧€锛屽苟浠庢眰鍊兼爤鑾峰彇绱㈠紩鍊硷紝璁＄畻鏈€缁堝湴鍧€銆?
 * 鐢ㄤ簬澶勭悊鍏ㄥ眬鏁扮粍鍏冪礌鐨勮闂€?
 * 
 * @return a32 鏁扮粍鍏冪礌鐨勮櫄鎷熷湴鍧€
 */
a32 get_gaddr()
{
	a32 t;
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	eval_top-=4;
	t+=lRam[eval_stack+eval_top]+(lRam[eval_stack+eval_top+1]<<8);
	if (RamBits>16) t+=lRam[eval_stack+eval_top+2]<<16;
	return t;
}

/**
 * @brief 浠庡瓧鑺傜爜鑾峰彇灞€閮ㄦ暟缁勫厓绱犲湴鍧€
 * 
 * 璇诲彇鍩哄湴鍧€锛屽姞涓婂眬閮ㄥ彉閲忓熀鍧€锛屽苟浠庢眰鍊兼爤鑾峰彇绱㈠紩鍊笺€?
 * 鐢ㄤ簬澶勭悊灞€閮ㄦ暟缁勫厓绱犵殑璁块棶銆?
 * 
 * @return a32 鏁扮粍鍏冪礌鐨勮櫄鎷熷湴鍧€
 */
a32 get_lgaddr()
{
	a32 t;
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	t+=local_bp;
	eval_top-=4;
	t+=lRam[eval_stack+eval_top]+(lRam[eval_stack+eval_top+1]<<8);
	if (RamBits>16) t+=lRam[eval_stack+eval_top+2]<<16;
	return t;
}

/* ========== 姹傚€兼爤鎿嶄綔鍑芥暟 ========== */

/**
 * @brief 浠庢眰鍊兼爤寮瑰嚭涓€涓?32 浣嶅€煎埌 a1
 * 
 * 灏嗘眰鍊兼爤椤剁殑 32 浣嶅€煎脊鍑哄苟瀛樺叆鍏ㄥ眬鍙橀噺 a1銆?
 */
void get_val()
{
	eval_top-=4;
	a1=*(int32_t *)(lRam+eval_stack+eval_top);
}

/**
 * @brief 浠庢眰鍊兼爤寮瑰嚭涓€涓?32 浣嶅€煎埌 a3
 * 
 * 灏嗘眰鍊兼爤椤剁殑 32 浣嶅€煎脊鍑哄苟瀛樺叆鍏ㄥ眬鍙橀噺 a3銆?
 */
void get_val2()
{
	eval_top-=4;
	a3=*(int32_t *)(lRam+eval_stack+eval_top);
}

/**
 * @brief 浠庢眰鍊兼爤寮瑰嚭涓や釜鍊硷紙鍏?a3 鍚?a1锛?
 * 
 * 鎸夐『搴忓脊鍑轰袱涓?32 浣嶅€硷紝鐢ㄤ簬浜屽厓杩愮畻銆?
 */
void get_vals()
{
	get_val2();
	get_val();
}

/**
 * @brief 灏?a1 鐨勫€煎帇鍏ユ眰鍊兼爤
 * 
 * 灏嗗叏灞€鍙橀噺 a1 鐨?32 浣嶅€煎帇鍏ユ眰鍊兼爤椤躲€?
 */
void put_val()
{
	*(int32_t *)(lRam+eval_stack+eval_top)=a1;
	eval_top+=4;
}

/**
 * @brief 灏嗗瓧绗︿覆鍦板潃鍘嬪叆姹傚€兼爤
 * 
 * 灏嗗綋鍓嶅瓧绗︿覆鎸囬拡 string_ptr 鐨勫€煎帇鍏ユ眰鍊兼爤锛?
 * 鐒跺悗璇ヤ綅缃彲鐢ㄤ簬瀛樺偍鏂扮殑瀛楃涓插父閲忋€?
 */
void put_string()
{
	lRam[eval_stack+eval_top++]=(byte)string_ptr;
	lRam[eval_stack+eval_top++]=(byte)(string_ptr>>8);
	if (RamBits>16)
		lRam[eval_stack+eval_top++]=(byte)(string_ptr>>16);
	else
		lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/* ========== 甯搁噺鍏ユ爤鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆瀛楃甯搁噺
 * 
 * 浠庡瓧鑺傜爜璇诲彇涓€涓瓧鑺傦紝浣滀负 32 浣嶅€煎帇鍏ユ眰鍊兼爤銆?
 */
void push_char()
{
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}


void push_int()
{
	byte t;
	lRam[eval_stack+eval_top++]=getcode();
	t=getcode();
	lRam[eval_stack+eval_top++]=t;
	/* 绗﹀彿鎵╁睍锛氬鏋滈珮浣嶄负璐燂紝鍒欓珮 16 浣嶅～鍏?0xff */
	if (t&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆闀挎暣鏁板父閲?
 * 
 * 浠庡瓧鑺傜爜璇诲彇鍥涗釜瀛楄妭锛屼綔涓?32 浣嶅€煎帇鍏ユ眰鍊兼爤銆?
 */
void push_long()
{
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬瀛楃鍙橀噺鍊?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇鍏ㄥ眬鍙橀噺鍦板潃锛岃鍙栧瓧绗﹀€煎苟鍘嬪叆姹傚€兼爤銆?
 */
void push_vchar()
{
	a32 t;
	t=get_vaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄥ瓧绗﹀彉閲忓€?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇灞€閮ㄥ彉閲忓湴鍧€锛岃鍙栧瓧绗﹀€煎苟鍘嬪叆姹傚€兼爤銆?
 */
void push_lvchar()
{
	a32 t;
	t=get_lvaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁存暟鍙橀噺鍊?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇鍏ㄥ眬鍙橀噺鍦板潃锛岃鍙栨暣鏁板€煎苟鍘嬪叆姹傚€兼爤锛堝甫绗﹀彿鎵╁睍锛夈€?
 */
void push_vint()
{
	a32 t;
	byte t2;
	t=get_vaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	/* 绗﹀彿鎵╁睍 */
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄦ暣鏁板彉閲忓€?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇灞€閮ㄥ彉閲忓湴鍧€锛岃鍙栨暣鏁板€煎苟鍘嬪叆姹傚€兼爤锛堝甫绗﹀彿鎵╁睍锛夈€?
 */
void push_lvint()
{
	a32 t;
	byte t2;
	t=get_lvaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	/* 绗﹀彿鎵╁睍 */
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬闀挎暣鏁板彉閲忓€?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇鍏ㄥ眬鍙橀噺鍦板潃锛岃鍙?32 浣嶅€煎苟鍘嬪叆姹傚€兼爤銆?
 */
void push_vlong()
{
	a32 t;
	t=get_vaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=lRamRead(t+2);
	lRam[eval_stack+eval_top++]=lRamRead(t+3);
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄩ暱鏁存暟鍙橀噺鍊?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇灞€閮ㄥ彉閲忓湴鍧€锛岃鍙?32 浣嶅€煎苟鍘嬪叆姹傚€兼爤銆?
 */
void push_lvlong()
{
	a32 t;
	t=get_lvaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=lRamRead(t+2);
	lRam[eval_stack+eval_top++]=lRamRead(t+3);
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁扮粍瀛楃鍏冪礌鍊?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇鍏ㄥ眬鏁扮粍鍩哄湴鍧€鍜岀储寮曪紝璇诲彇鍏冪礌鍊煎苟鍘嬪叆姹傚€兼爤銆?
 * 娉ㄦ剰锛氫笉鑳藉皢浠ｇ爜鍚堝苟涓轰竴琛岋紝鍥犱负 get_gaddr() 浼氭敼鍙?eval_top銆?
 */
void push_gchar()
{
	a32 t;
	/*
	 * 娉ㄦ剰锛氫笅涓ゅ彞浠ｇ爜涓嶅彲鍚堝苟涓簂Ram[eval_stack+eval_top++]=lRamRead(get_gaddr())
	 * 鍥犱负get_gaddr()浼氭敼鍙榚val_top锛岃€岀瓑寮忓乏杈圭敤鍒颁簡eval_top
	 * 鐢变簬nds缂栬瘧鍣ㄧ殑涓嶆伆褰撲紭鍖栵紝浼氫娇寰梕val_top鏈€缁堟瘮棰勬兂鍊煎4锛屼粠鑰岄€犳垚杩愮畻鏍堜笉骞宠　
	 * 浣嗘槸锛屽湪gba涓婄紪璇戝嵈鏄纭殑锛寁c涓婁篃姝ｇ‘
	 */
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄦ暟缁勫瓧绗﹀厓绱犲€?
 */
void push_lgchar()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁扮粍鏁存暟鍏冪礌鍊?
 */
void push_gint()
{
	a32 t;
	byte t2;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄦ暟缁勬暣鏁板厓绱犲€?
 */
void push_lgint()
{
	a32 t;
	byte t2;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁扮粍闀挎暣鏁板厓绱犲€?
 */
void push_glong()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=lRamRead(t+2);
	lRam[eval_stack+eval_top++]=lRamRead(t+3);
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄦ暟缁勯暱鏁存暟鍏冪礌鍊?
 */
void push_lglong()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=lRamRead(t+2);
	lRam[eval_stack+eval_top++]=lRamRead(t+3);
}

/* ========== 鏁扮粍鍦板潃鍏ユ爤鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁扮粍鍏冪礌鍦板潃
 * 
 * 璁＄畻鏁扮粍鍏冪礌鍦板潃骞跺帇鍏ユ眰鍊兼爤锛岃繑鍥炰竴涓寚閽堢被鍨嬪€笺€?
 */
void push_ax()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>24)&0xff);
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬瀛楃鏁扮粍鍏冪礌鍦板潃锛堝甫绫诲瀷鏍囪锛?
 * 
 * 鍘嬪叆鍦板潃骞舵爣璁扮被鍨嬩负 char 鎸囬拡锛堥珮瀛楄妭绫诲瀷鏍囪涓?1锛夈€?
 */
void push_achar()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=1;  /* 绫诲瀷鏍囪锛歝har 鎸囬拡 */
	} else {
		lRam[eval_stack+eval_top++]=1;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄥ瓧绗︽暟缁勫厓绱犲湴鍧€锛堝甫绫诲瀷鏍囪锛?
 */
void push_lachar()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=1;  /* 绫诲瀷鏍囪锛歝har 鎸囬拡 */
	} else {
		lRam[eval_stack+eval_top++]=1;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬鏁存暟鏁扮粍鍏冪礌鍦板潃锛堝甫绫诲瀷鏍囪锛?
 * 
 * 鍘嬪叆鍦板潃骞舵爣璁扮被鍨嬩负 int 鎸囬拡锛堥珮瀛楄妭绫诲瀷鏍囪涓?2锛夈€?
 */
void push_aint()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=2;  /* 绫诲瀷鏍囪锛歩nt 鎸囬拡 */
	} else {
		lRam[eval_stack+eval_top++]=2;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄦ暣鏁版暟缁勫厓绱犲湴鍧€锛堝甫绫诲瀷鏍囪锛?
 */
void push_laint()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=2;  /* 绫诲瀷鏍囪锛歩nt 鎸囬拡 */
	} else {
		lRam[eval_stack+eval_top++]=2;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆鍏ㄥ眬闀挎暣鏁版暟缁勫厓绱犲湴鍧€锛堝甫绫诲瀷鏍囪锛?
 */
void push_along()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16)
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
	else
		lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;  /* 绫诲瀷鏍囪锛歭ong 鎸囬拡锛堝€间负0锛?*/
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄩ暱鏁存暟鏁扮粍鍏冪礌鍦板潃锛堝甫绫诲瀷鏍囪锛?
 */
void push_lalong()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16)
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
	else
		lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆瀛楃涓插父閲?
 * 
 * 浠庡瓧鑺傜爜璇诲彇瀛楃涓诧紙鍙兘鍔犲瘑锛夛紝瑙ｅ瘑鍚庡瓨鍌ㄥ埌瀛楃涓插尯锛?
 * 骞跺皢鍏跺湴鍧€鍘嬪叆姹傚€兼爤銆?
 */
void push_string()
{
	byte t;
	put_string();
	for (;;) {
		t=getcode()^secret;  /* 涓庡瘑閽ュ紓鎴栬В瀵?*/
		lRam[string_ptr++]=t;
		if (t==0) break;
	}
	/* 瀛楃涓插尯寰幆浣跨敤 */
	if (string_ptr>=string_stack+768)
		string_ptr=string_stack;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍘嬪叆灞€閮ㄥ彉閲忓湴鍧€锛堢敤浜庡紩鐢ㄥ弬鏁帮級
 * 
 * 灏嗗眬閮ㄥ彉閲忓湴鍧€鍘嬪叆姹傚€兼爤锛岀敤浜庡紩鐢ㄥ弬鏁颁紶閫掋€?
 */
void push_llong()
{
	a32 t;
	t=get_vaddr()+local_bp;
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16)
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
	else
		lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/* ========== 鏈敮鎸佺殑鐗规€у鐞嗗嚱鏁?========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細_TEXT 瀹忥紙涓嶆敮鎸侊級
 * 
 * 杩斿洖 0 骞跺紓甯搁€€鍑猴紝琛ㄧず涓嶆敮鎸佹枃鏈ā寮忕浉鍏冲姛鑳姐€?
 */
void push_text()
{
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	ramuses=0; /* 纭繚鏃犳硶閫氳繃璁よ瘉 */
	bad_exit();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細_GRAPH 瀹忥紙涓嶆敮鎸侊級
 * 
 * 杩斿洖 0 骞跺紓甯搁€€鍑猴紝琛ㄧず涓嶆敮鎸佸浘褰㈡煡璇㈠姛鑳姐€?
 */
void push_graph()
{
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	ramuses=0;
	bad_exit();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細_GBUF 瀹忥紙涓嶆敮鎸侊級
 * 
 * 杩斿洖 0 骞跺紓甯搁€€鍑猴紝琛ㄧず涓嶆敮鎸佸浘褰㈢紦鍐插尯鏌ヨ鍔熻兘銆?
 */
void push_gbuf()
{
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	ramuses=0;
	bad_exit();
}

/* ========== 绠楁湳杩愮畻鍑芥暟 ========== */


/**
 * @brief 鑷/鑷噺杩愮畻鐨勯€氱敤澶勭悊
 * 
 * 浠庢眰鍊兼爤鑾峰彇鎸囬拡鍊硷紝瑙ｆ瀽鍦板潃鍜岀被鍨嬫爣璁帮紝
 * 鏍规嵁绫诲瀷浠庡唴瀛樿鍙栧€煎埌 a1銆?
 * 
 * 鎸囬拡鍊兼牸寮忥細
 * - 浣?16/24 浣嶏細鍐呭瓨鍦板潃
 * - 楂?7 浣嶏細绫诲瀷鏍囪锛?=char, 2=int, 4=long锛?
 * - 鏈€楂樹綅锛氭槸鍚︿负灞€閮ㄥ彉閲忔爣蹇?
 */

void push_sub0()
{
	get_val();
	a1=0-a1;
	put_val();
}

void inc_dec_com()
{
	long t;
	get_val2();
	if (RamBits>16) {
		t=(a3>>24)&0x7f;  /* 鎻愬彇绫诲瀷鏍囪 */
		if (a3&0x80000000) a3+=local_bp;  /* 灞€閮ㄥ彉閲忓湴鍧€璋冩暣 */
		a3&=0xffffff;
		/* 鏍规嵁绫诲瀷璇诲彇鐩稿簲澶у皬鐨勫€?*/
		if (t==1) a1=lRamRead(a3);      /* char: 1 瀛楄妭 */
		else if (t==2) a1=lRamRead2(a3); /* int: 2 瀛楄妭 */
		else a1=lRamRead4(a3);           /* long: 4 瀛楄妭 */
		a3|=t<<24;  /* 淇濆瓨绫诲瀷鏍囪 */
	} else {
		t=(a3>>16)&0x7f;
		if (a3&0x800000) a3+=local_bp;
		a3&=0xffff;
		if (t==1) a1=lRamRead(a3);
		else if (t==2) a1=lRamRead2(a3);
		else a1=lRamRead4(a3);
		a3|=t<<16;
	}
}

/**
 * @brief 淇濆瓨鑷/鑷噺鍚庣殑鍊煎埌鍐呭瓨
 * 
 * 鏍规嵁 a3 涓殑绫诲瀷鏍囪锛屽皢 a1 鐨勫€煎啓鍥炲唴瀛樸€?
 */
void inc_save()
{
	int t;
	if (RamBits>16) {
		t=(a3>>24)&0x7f;
		a3&=0xffffff;
	} else {
		t=(a3>>16)&0x7f;
		a3&=0xffff;
	}
	/* 鏍规嵁绫诲瀷鍐欏叆鐩稿簲澶у皬鐨勫€?*/
	if (t==1) lRamWrite(a3,(byte)(a1&0xff));
	else if (t==2) lRamWrite2(a3,(short)(a1&0xffff));
	else lRamWrite4(a3,a1);
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍓嶇疆鑷 (++x)
 * 
 * 鍏堣嚜澧炲啀杩斿洖鏂板€笺€?
 */
void cal_inc()
{
	inc_dec_com();
	a1++;
	put_val();
	inc_save();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍓嶇疆鑷噺 (--x)
 * 
 * 鍏堣嚜鍑忓啀杩斿洖鏂板€笺€?
 */
void cal_dec()
{
	inc_dec_com();
	a1--;
	put_val();
	inc_save();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍚庣疆鑷 (x++)
 * 
 * 杩斿洖鍘熷€煎悗鍐嶈嚜澧炪€?
 */
void cal_INC()
{
	inc_dec_com();
	put_val();  /* 鍏堝帇鍏ュ師鍊?*/
	a1++;
	inc_save();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍚庣疆鑷噺 (x--)
 * 
 * 杩斿洖鍘熷€煎悗鍐嶈嚜鍑忋€?
 */
void cal_DEC()
{
	inc_dec_com();
	put_val();  /* 鍏堝帇鍏ュ師鍊?*/
	a1--;
	inc_save();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細甯﹁嚜澧?鑷噺鐨勬暟缁勭储寮曡闂?
 * 
 * 澶勭悊绫讳技 a[i++] 鎴?a[++i] 鐨勫鍚堟搷浣溿€?
 * 瀛楄妭鐮佸弬鏁扮紪鐮佷簡绱㈠紩淇敼鏂瑰紡锛堝墠缃?鍚庣疆銆佸/鍑忥級銆?
 */
void cal_idx()
{
	byte t,t2;

	get_val2();
	t=getcode();
	if (t&0x80) a3+=local_bp;  /* 灞€閮ㄥ彉閲忚皟鏁?*/
	t2=t&0x1f;  /* 绫诲瀷澶у皬 */
	/* 鏍规嵁绫诲瀷璇诲彇鍊?*/
	if (t2==1) a1=lRamRead(a3);
	else if (t2==2) a1=lRamRead2(a3);
	else a1=lRamRead4(a3);
	/* 鏍规嵁淇敼鏂瑰紡澶勭悊 */
	t=(t>>5)&3;
	switch (t) {
	case 0:  /* 鍚庣疆鑷 */
		a1++;
		put_val();
		break;
	case 1:  /* 鍚庣疆鑷噺 */
		a1--;
		put_val();
		break;
	case 2:  /* 鍓嶇疆鑷 */
		put_val();
		a1++;
		break;
	case 3:  /* 鍓嶇疆鑷噺 */
		put_val();
		a1--;
		break;
	}
	/* 鍐欏洖淇敼鍚庣殑鍊?*/
	if (t2==1) lRamWrite(a3,(byte)(a1&0xff));
	else if (t2==2) lRamWrite2(a3,(short)(a1&0xffff));
	else lRamWrite4(a3,a1);
}

/* ========== 浜屽厓绠楁湳杩愮畻鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍔犳硶杩愮畻 (+)
 */
void cal_add()
{
	get_vals();
	a1+=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍑忔硶杩愮畻 (-)
 */
void cal_sub()
{
	get_vals();
	a1-=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細浣嶄笌杩愮畻 (&)
 */
void cal_and()
{
	get_vals();
	a1&=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細浣嶆垨杩愮畻 (|)
 */
void cal_or()
{
	get_vals();
	a1|=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細浣嶅彇鍙嶈繍绠?(~)
 */
void push_not()
{
	get_val();
	a1=a1^0xffffffff;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細浣嶅紓鎴栬繍绠?(^)
 */
void cal_xor()
{
	get_vals();
	a1^=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細閫昏緫涓庤繍绠?(&&)
 */
void cal_land()
{
	get_vals();
	if (a1 && a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細閫昏緫鎴栬繍绠?(||)
 */
void cal_lor()
{
	get_vals();
	if (a1 || a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細閫昏緫闈炶繍绠?(!)
 */
void cal_lnot()
{
	get_val();
	if (a1==0) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細涔樻硶杩愮畻 (*)
 */
void cal_mul()
{
	get_vals();
	a1*=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細闄ゆ硶杩愮畻 (/)
 */
void cal_div()
{
	get_vals();
	if (a3==0) div0_err();
	else a1/=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍙栨ā杩愮畻 (%)
 */
void cal_mod()
{
	get_vals();
	if (a3==0) div0_err();
	else a1%=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細宸︾Щ杩愮畻 (<<)
 */
void cal_lshift()
{
	get_vals();
	if (a3<0) a1=0;
	else if (a3==0) ;
	else a1<<=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍙崇Щ杩愮畻 (>>)
 * 
 * 浣跨敤鏃犵鍙峰彸绉伙紝纭繚閫昏緫鍙崇Щ琛屼负銆?
 */
void cal_rshift()
{
	get_vals();
	if (a3<0) a1=0;
	else if (a3==0) ;
	else a1=(uint32_t)a1>>a3;
	put_val();
}

/* ========== 姣旇緝杩愮畻鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鐩哥瓑姣旇緝 (==)
 */
void cal_equ()
{
	get_vals();
	if (a1==a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細涓嶇瓑姣旇緝 (!=)
 */
void cal_neq()
{
	get_vals();
	if (a1!=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細灏忎簬绛変簬姣旇緝 (<=)
 */
void cal_le()
{
	get_vals();
	if (a1<=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細澶т簬绛変簬姣旇緝 (>=)
 */
void cal_ge()
{
	get_vals();
	if (a1>=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細澶т簬姣旇緝 (>)
 */
void cal_great()
{
	get_vals();
	if (a1>a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細灏忎簬姣旇緝 (<)
 */
void cal_less()
{
	get_vals();
	if (a1<a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/* ========== 璧嬪€煎拰鎸囬拡杩愮畻鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璧嬪€艰繍绠?(=)
 * 
 * 浠庢眰鍊兼爤鑾峰彇鐩爣鍦板潃锛堝惈绫诲瀷鏍囪锛夊拰婧愬€硷紝鎵ц璧嬪€兼搷浣溿€?
 */

void c_let()
{
	long t,t1;
	get_vals();
	if (RamBits>16) {
		if (a1&0x80000000) t1=(a1+local_bp)&0xffffff;  /* 灞€閮ㄥ彉閲忓湴鍧€璋冩暣 */
		else t1=a1&0xffffff;
		t=(a1>>24)&0x7f;  /* 鎻愬彇绫诲瀷鏍囪 */
	} else {
		if (a1&0x800000) t1=(a1+local_bp)&0xffff;
		else t1=a1&0xffff;
		t=(a1>>16)&0x7f;
	}
	/* 鏍规嵁绫诲瀷鍐欏叆鐩稿簲澶у皬鐨勫€?*/
	if (t==1) lRamWrite(t1,(byte)(a3&0xff));
	else if (t==2) lRamWrite2(t1,(short)(a3&0xffff));
	else lRamWrite4(t1,a3);
	a1=a3;  /* 璧嬪€艰〃杈惧紡杩斿洖琚祴鐨勫€?*/
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鎵╁睍璧嬪€艰繍绠?
 * 
 * 浠庡瓧鑺傜爜鑾峰彇绫诲瀷淇℃伅锛屾墽琛岃祴鍊兼搷浣溿€?
 * 涓?c_let 绫讳技锛屼絾绫诲瀷淇℃伅浠庡瓧鑺傜爜涓幏鍙栬€岄潪浠庢寚閽堝€间腑瑙ｆ瀽銆?
 */
void c_letx()
{
	byte t;

	get_vals();
	t=getcode();
	if (t&0x80) a1+=local_bp;  /* 灞€閮ㄥ彉閲忔爣蹇?*/
	t&=0x7f;  /* 绫诲瀷澶у皬 */
	if (t==1) lRamWrite(a1,(byte)(a3&0xff));
	else if (t==2) lRamWrite2(a1,(short)(a3&0xffff));
	else lRamWrite4(a1,a3);
	a1=a3;
	put_val();
}

/* ========== 鎸囬拡瑙ｅ紩鐢ㄥ嚱鏁?========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細瀛楃鎸囬拡瑙ｅ紩鐢?(*p)
 * 
 * 灏嗘寚閽堝€艰涓哄湴鍧€锛岃鍙栦竴涓瓧鑺傜殑鍊笺€?
 */
void c_ptr()
{
	get_val();
	if (RamBits>16)
		a1&=0xffffff;
	else
		a1&=0xffff;
	a1=lRamRead(a1);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟鎸囬拡瑙ｅ紩鐢?
 * 
 * 璇诲彇涓や釜瀛楄妭鐨勫€煎苟甯︾鍙锋墿灞曘€?
 */
void c_iptr()
{
	get_val();
	if (RamBits>16)
		a1&=0xffffff;
	else
		a1&=0xffff;
	a1=lRamRead(a1)+(lRamRead(a1+1)<<8);
	a1&=0xffff;
	if (a1&0x8000) a1|=0xffff0000;  /* 绗﹀彿鎵╁睍 */
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細闀挎暣鏁版寚閽堣В寮曠敤
 * 
 * 璇诲彇鍥涗釜瀛楄妭鐨勫€笺€?
 */
void c_lptr()
{
	get_val();
	if (RamBits>16)
		a1&=0xffffff;
	else
		a1&=0xffff;
	a1=lRamRead(a1)+(lRamRead(a1+1)<<8)+(lRamRead(a1+2)<<16)+(lRamRead(a1+3)<<24);
	put_val();
}

/* ========== 鎸囬拡绫诲瀷杞崲鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細杞崲涓哄瓧绗︽寚閽?
 * 
 * 璁剧疆绫诲瀷鏍囪涓?char 鎸囬拡锛堝€间负 1锛夈€?
 */
void c_cptr()
{
	get_val();
	if (RamBits>16)
		a1=(a1&0xffffff)|0x1000000;
	else
		a1=(a1&0xffff)|0x10000;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細杞崲涓烘暣鏁版寚閽?
 * 
 * 璁剧疆绫诲瀷鏍囪涓?int 鎸囬拡锛堝€间负 2锛夈€?
 */
void c_ciptr()
{
	get_val();
	if (RamBits>16)
		a1=(a1&0xffffff)|0x2000000;
	else
		a1=(a1&0xffff)|0x20000;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細杞崲涓洪暱鏁存暟鎸囬拡
 * 
 * 璁剧疆绫诲瀷鏍囪涓?long 鎸囬拡锛堝€间负 4锛夈€?
 */
void c_clptr()
{
	get_val();
	if (RamBits>16)
		a1=(a1&0xffffff)|0x4000000;
	else
		a1=(a1&0xffff)|0x40000;
	put_val();
}

/**
 * @brief 浠庢眰鍊兼爤寮瑰嚭鍊煎埌缁撴灉鍙橀噺
 * 
 * 鐢ㄤ簬鏉′欢璺宠浆鎸囦护锛屼繚瀛樻瘮杈冪粨鏋溿€?
 */
void pop_val()
{
	get_val();
	result=a1;
}

/* ========== 璺宠浆鎸囦护澶勭悊鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏃犳潯浠惰烦杞?
 * 
 * 浠庡瓧鑺傜爜璇诲彇 3 瀛楄妭鐨勭洰鏍囧湴鍧€骞惰烦杞€?
 * 濡傛灉璺宠浆鍒板墠闈紙寰幆鍥炶烦锛夛紝鍒欏埛鏂板睆骞曘€?
 */
void c_jmp()
{
	long t;
	t=getcode();
	t+=getcode()<<8;
	t+=getcode()<<16;
	if (NEED_REFRESH_SYN_DELAY && pLAVA+t<lPC) {
		/* 寰€鍓嶈烦锛屼竴鑸槸鍦ㄤ竴涓惊鐜腑瀹屾垚涓€娆″惊鐜紝杩欐椂鍊欏鏋滄湁鍥惧儚鏈埛灞忥紝鍒欓渶瑕佹墽琛?*/
		HardwareRefresh();
	}
	lPC=pLAVA+t;
	if (CheckExitKey()) {
		good_exit();
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏉′欢璺宠浆锛堢粨鏋滀负闆舵椂璺宠浆锛?
 * 
 * 濡傛灉 result == 0锛屽垯鎵ц璺宠浆锛涘惁鍒欒烦杩囪烦杞湴鍧€瀛楄妭銆?
 */
void c_jmpe()
{
	if (result==0) {
		c_jmp();
	} else {
		/* 璺宠繃 3 瀛楄妭鐨勭洰鏍囧湴鍧€ */
		getcode();
		getcode();
		getcode();
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏉′欢璺宠浆锛堢粨鏋滈潪闆舵椂璺宠浆锛?
 * 
 * 濡傛灉 result != 0锛屽垯鎵ц璺宠浆锛涘惁鍒欒烦杩囪烦杞湴鍧€瀛楄妭銆?
 */
void c_jmpn()
{
	if (result) {
		c_jmp();
	} else {
		getcode();
		getcode();
		getcode();
	}
}

/* ========== 鍑芥暟璋冪敤鐩稿叧鎸囦护澶勭悊鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璁剧疆鏍堟寚閽?
 * 
 * 浠庡瓧鑺傜爜璇诲彇鏍堟寚閽堝€硷紝鐢ㄤ簬鍒濆鍖栧眬閮ㄦ爤銆?
 */
void set_sp()
{
	local_sp=getcode();
	local_sp+=getcode()<<8;
	if (RamBits>16) local_sp+=getcode()<<16;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍑芥暟璋冪敤
 * 
 * 淇濆瓨杩斿洖鍦板潃鍒版爤锛岀劧鍚庤烦杞埌鐩爣鍑芥暟銆?
 */
void c_call()
{
	long t;
	uint32_t call_addr;
	/* 淇濆瓨璋冪敤浣嶇疆鐨勮鍙峰拰 PC 鍦板潃 */
	if (call_line_top < 1024) {
		call_line_stack[call_line_top] = d_line;
		call_addr_stack[call_line_top] = (lPC - 3 - pLAVA);  /* TK_CALL 鎸囦护鐨勫湴鍧€ */
		call_line_top++;
	}
	/* 淇濆瓨杩斿洖鍦板潃锛堝綋鍓?lPC + 3锛岃烦杩囪烦杞湴鍧€瀛楄妭锛?*/
	lRamWrite(local_sp,(byte)((lPC+3-pLAVA)&0xff));
	lRamWrite(local_sp+1,(byte)(((lPC+3-pLAVA)>>8)&0xff));
	lRamWrite(local_sp+2,(byte)(((lPC+3-pLAVA)>>16)&0xff));
	/* 璇诲彇鐩爣鍦板潃骞惰烦杞?*/
	t=getcode();
	t+=getcode()<<8;
	t+=getcode()<<16;
	lPC=pLAVA+t;
	if (CheckExitKey()) {
		good_exit();
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍑芥暟鍏ュ彛锛堣缃眬閮ㄥ彉閲忓抚锛?
 * 
 * 寤虹珛鏂扮殑鍑芥暟鏍堝抚锛?
 * 1. 淇濆瓨鏃х殑鍩哄潃鎸囬拡
 * 2. 璁剧疆鏂扮殑鍩哄潃鎸囬拡
 * 3. 鍒嗛厤灞€閮ㄥ彉閲忕┖闂?
 * 4. 灏嗗弬鏁颁粠姹傚€兼爤澶嶅埗鍒板眬閮ㄥ彉閲忓尯
 */
void add_bp()
{
	long t;
	byte t2;
	int i;
	
	/* 淇濆瓨骞惰缃熀鍧€鎸囬拡 */
	t=local_bp;
	local_bp=local_sp;
	lRamWrite(local_bp+3,(byte)(t&0xff));
	lRamWrite(local_bp+4,(byte)((t>>8)&0xff));
	if (RamBits>16) lRamWrite(local_bp+5,(byte)((t>>16)&0xff));
	
	/* 鍒嗛厤灞€閮ㄥ彉閲忕┖闂?*/
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	local_sp=local_bp+(t&0xffffff);
	
	/* 澶嶅埗鍙傛暟鍒板眬閮ㄥ彉閲忓尯 */
	t=getcode()*4;  /* 鍙傛暟涓暟 * 4 瀛楄妭 */
	if (t) {
		eval_top-=(word)t;
		t2=eval_top;
		i=0;
		/* 鏍规嵁鍦板潃浣嶅鍐冲畾鍙傛暟瀛樺偍浣嶇疆 */
		if (RamBits==32) {
			while (t) {
				lRamWrite(local_bp+8+i++,lRam[eval_stack+t2++]);
				t--;
			}
		} else if (RamBits>16) {
			while (t) {
				lRamWrite(local_bp+6+i++,lRam[eval_stack+t2++]);
				t--;
			}
		} else {
			while (t) {
				lRamWrite(local_bp+5+i++,lRam[eval_stack+t2++]);
				t--;
			}
		}
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍑芥暟杩斿洖
 * 
 * 鎭㈠璋冪敤鑰呯殑鏍堝抚锛?
 * 1. 鎭㈠鏍堟寚閽?
 * 2. 浠庢爤涓鍙栬繑鍥炲湴鍧€骞惰烦杞?
 * 3. 鎭㈠鍩哄潃鎸囬拡
 * 4. 鏇存柊褰撳墠鍑芥暟 ID
 */
void sub_bp()
{
	long t;
	local_sp=local_bp;
	
	/* 璇诲彇杩斿洖鍦板潃 */
	t=lRamRead(local_bp);
	t+=lRamRead(local_bp+1)<<8;
	t+=lRamRead(local_bp+2)<<16;
	lPC=pLAVA+t;
	
	/* 鎭㈠鍩哄潃鎸囬拡 */
	t=lRamRead(local_bp+3);
	t+=lRamRead(local_bp+4)<<8;
	if (RamBits>16) t+=lRamRead(local_bp+5)<<16;
	local_bp=t&0xffffff;
	
	/* 鎭㈠鍑芥暟 ID 鍜岃鍙?*/
	if (func_top) {
		func_top--;
		cur_funcid = func_stack[func_top];
		d_line = line_stack[func_top];
	}
	if (call_line_top > 0) {
		call_line_top--;
	}
}

/* ========== 鍏朵粬瀛楄妭鐮佹寚浠ゅ鐞嗗嚱鏁?========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細棰勮鏁版嵁鍧?
 * 
 * 浠庡瓧鑺傜爜璇诲彇鏁版嵁骞跺啓鍏ユ寚瀹氬唴瀛樹綅缃€?
 * 鐢ㄤ簬鍒濆鍖栧叏灞€鍙橀噺鎴栧父閲忔暟鎹€?
 */
void c_preset()
{
	int addr,len;
	addr=getcode();
	addr+=getcode()<<8;
	if (RamBits>16) addr+=getcode()<<16;
	len=getcode();
	len+=getcode()<<8;
	while (len) {
		lRamWrite(addr++,getcode());
		len--;
	}
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璁剧疆鍔犲瘑瀵嗛挜
 * 
 * 浠庡瓧鑺傜爜璇诲彇瀵嗛挜鍊硷紝鐢ㄤ簬瑙ｅ瘑鍚庣画鐨勫瓧绗︿覆甯搁噺銆?
 */
void c_secret()
{
	secret=getcode();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鍔犺浇鍏ㄩ儴锛堝崰浣嶏級
 * 
 * 棰勭暀鎸囦护锛屽綋鍓嶆湭瀹炵幇鍏蜂綋鍔熻兘銆?
 */
void c_loadall()
{
	;
}

/* ========== 蹇€熺畻鏈繍绠楀嚱鏁帮紙绔嬪嵆鏁版搷浣滐級 ========== */

/**
 * @brief 浠庡瓧鑺傜爜璇诲彇 16 浣嶆湁绗﹀彿绔嬪嵆鏁?
 */
void getint()
{
	a3=getcode();
	a3+=getcode()<<8;
	if (a3&0x8000) a3|=0xffff0000;  /* 绗﹀彿鎵╁睍 */
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷姞娉曪紙涓庣珛鍗虫暟鐩稿姞锛?
 */

void cal_qadd()
{
	get_val();
	getint();
	a1+=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷噺娉曪紙涓庣珛鍗虫暟鐩稿噺锛?
 */
void cal_qsub()
{
	get_val();
	getint();
	a1-=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熶箻娉曪紙涓庣珛鍗虫暟鐩镐箻锛?
 */
void cal_qmul()
{
	get_val();
	getint();
	a1*=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熼櫎娉曪紙闄や互绔嬪嵆鏁帮級
 */
void cal_qdiv()
{
	get_val();
	getint();
	if (a3==0) div0_err();
	else a1/=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷彇妯★紙瀵圭珛鍗虫暟鍙栨ā锛?
 */
void cal_qmod()
{
	get_val();
	getint();
	if (a3==0) div0_err();
	else a1%=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷乏绉伙紙绉荤珛鍗虫暟浣嶏級
 */
void cal_qlshift()
{
	get_val();
	getint();
	a1<<=a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷彸绉伙紙绉荤珛鍗虫暟浣嶏級
 */
void cal_qrshift()
{
	get_val();
	getint();
	a1=(uint32_t)a1>>a3;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熺浉绛夋瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qequ()
{
	get_val();
	getint();
	if (a1==a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熶笉绛夋瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qneq()
{
	get_val();
	getint();
	if (a1!=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷ぇ浜庢瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qgreat()
{
	get_val();
	getint();
	if (a1>a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷皬浜庢瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qless()
{
	get_val();
	getint();
	if (a1<a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷ぇ浜庣瓑浜庢瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qge()
{
	get_val();
	getint();
	if (a1>=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細蹇€熷皬浜庣瓑浜庢瘮杈冿紙涓庣珛鍗虫暟姣旇緝锛?
 */
void cal_qle()
{
	get_val();
	getint();
	if (a1<=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/* ========== 绫诲瀷杞崲鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟杞诞鐐规暟
 */
void c_icf()
{
	get_val();
	a1=f2i((float)a1);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁拌浆鏁存暟
 */
void c_fci()
{
	get_val();
	a1=(int32_t)(i2f(a1));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細闀挎暣鏁拌浆瀛楃锛堟埅鏂級
 */
void c_lcc()
{
	get_val();
	a1&=0xff;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細闀挎暣鏁拌浆鏁存暟锛堝甫绗﹀彿鎵╁睍锛?
 */
void c_lci()
{
	get_val();
	a1&=0xffff;
	if (a1&0x8000) a1|=0xffff0000;
	put_val();
}

/* ========== 娴偣杩愮畻鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板姞娉?(float + float)
 */
void cal_addff()
{
	get_vals();
	a1=f2i(i2f(a1)+i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板姞鏁存暟 (float + int)
 */
void cal_addf()
{
	get_vals();
	a1=f2i(i2f(a1)+a3);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟鍔犳诞鐐规暟 (int + float)
 */
void cal_add0f()
{
	get_vals();
	a1=f2i(a1+i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板噺娉?(float - float)
 */
void cal_subff()
{
	get_vals();
	a1=f2i(i2f(a1)-i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板噺鏁存暟 (float - int)
 */
void cal_subf()
{
	get_vals();
	a1=f2i(i2f(a1)-a3);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟鍑忔诞鐐规暟 (int - float)
 */
void cal_sub0f()
{
	get_vals();
	a1=f2i(a1-i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁颁箻娉?(float * float)
 */
void cal_mulff()
{
	get_vals();
	a1=f2i(i2f(a1)*i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁颁箻鏁存暟 (float * int)
 */
void cal_mulf()
{
	get_vals();
	a1=f2i(i2f(a1)*a3);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟涔樻诞鐐规暟 (int * float)
 */
void cal_mul0f()
{
	get_vals();
	a1=f2i(a1*i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁伴櫎娉?(float / float)
 */
void cal_divff()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(i2f(a1)/i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁伴櫎鏁存暟 (float / int)
 */
void cal_divf()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(i2f(a1)/a3);
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細鏁存暟闄ゆ诞鐐规暟 (int / float)
 */
void cal_div0f()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(a1/i2f(a3));
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板彇璐?(-float)
 */
void push_sub0f()
{
	get_val();
	a1=f2i(0-i2f(a1));
	put_val();
}

/* ========== 娴偣姣旇緝鍑芥暟 ========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板皬浜庢瘮杈?
 */
void cal_lessf()
{
	get_vals();
	if (i2f(a1)<i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板ぇ浜庢瘮杈?
 */
void cal_greatf()
{
	get_vals();
	if (i2f(a1)>i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁扮浉绛夋瘮杈?
 */
void cal_equf()
{
	get_vals();
	if (i2f(a1)==i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁颁笉绛夋瘮杈?
 */
void cal_neqf()
{
	get_vals();
	if (i2f(a1)!=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板皬浜庣瓑浜庢瘮杈?
 */
void cal_lef()
{
	get_vals();
	if (i2f(a1)<=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板ぇ浜庣瓑浜庢瘮杈?
 */
void cal_gef()
{
	get_vals();
	if (i2f(a1)>=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細娴偣鏁板彇缁濆鍊?
 */
void c_f0()
{
	get_val();
	a1&=0x7fffffff;  /* 娓呴櫎绗﹀彿浣?*/
	put_val();
}

/* ========== 璋冭瘯鍜屾帶鍒跺嚱鏁?========== */

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璺宠繃鎸囧畾瀛楄妭鏁?
 */
void c_pass()
{
	getcode();
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細绌烘搷浣?
 */
void c_void()
{
	;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璁剧疆褰撳墠琛屽彿锛堣皟璇曠敤锛?
 */
void c_debug()
{
	int line;
	line=getcode();
	line+=getcode()<<8;
	line+=getcode()<<16;
	d_line=line;
}

/**
 * @brief 瀛楄妭鐮佸鐞嗭細璁剧疆褰撳墠鍑芥暟 ID锛堣皟璇曠敤锛?
 */
void c_funcid()
{
	int line;
	line=getcode();
	line+=getcode()<<8;
	line+=getcode()<<16;
	/* 鍏堟洿鏂?cur_funcid锛屽啀淇濆瓨鍒?func_stack */
	cur_funcid = line;
	func_stack[func_top] = cur_funcid;
	/* 浣跨敤 call_line_stack 涓繚瀛樼殑璋冪敤浣嶇疆琛屽彿 */
	if (call_line_top > 0) {
		line_stack[func_top] = call_line_stack[call_line_top - 1];
	} else {
		line_stack[func_top] = d_line;
	}
	func_top++;
}

/* ========== 瀛楄妭鐮佹寚浠ゅ垎鍙戣〃 ========== */

/**
 * @brief 鍩虹瀛楄妭鐮佹寚浠ゅ垎鍙戣〃锛堟寚浠ょ爜 0x00-0x7F锛?
 * 
 * 姣忎釜鍏冪礌瀵瑰簲涓€涓瓧鑺傜爜澶勭悊鍑芥暟鎸囬拡銆?
 * 鎸囦护鐮佷綔涓虹储寮曪紝鐩存帴璋冪敤瀵瑰簲鐨勫鐞嗗嚱鏁般€?
 */

CODES codes[]={
	sn_err,      /* 0x00: 绌烘搷浣?閿欒 */
	push_char,   /* 0x01: 鍘嬪叆瀛楃甯搁噺 */
	push_int,    /* 0x02: 鍘嬪叆鏁存暟甯搁噺 */
	push_long,   /* 0x03: 鍘嬪叆闀挎暣鏁板父閲?*/
	push_vchar,  /* 0x04: 鍘嬪叆鍏ㄥ眬瀛楃鍙橀噺 */
	push_vint,   /* 0x05: 鍘嬪叆鍏ㄥ眬鏁存暟鍙橀噺 */
	push_vlong,  /* 0x06: 鍘嬪叆鍏ㄥ眬闀挎暣鏁板彉閲?*/
	push_gchar,  /* 0x07: 鍘嬪叆鍏ㄥ眬鏁扮粍瀛楃鍏冪礌 */
	push_gint,   /* 0x08: 鍘嬪叆鍏ㄥ眬鏁扮粍鏁存暟鍏冪礌 */
	push_glong,  /* 0x09: 鍘嬪叆鍏ㄥ眬鏁扮粍闀挎暣鏁板厓绱?*/
	push_achar,  /* 0x0A: 鍘嬪叆鍏ㄥ眬瀛楃鏁扮粍鍦板潃 */
	push_aint,   /* 0x0B: 鍘嬪叆鍏ㄥ眬鏁存暟鏁扮粍鍦板潃 */
	push_along,  /* 0x0C: 鍘嬪叆鍏ㄥ眬闀挎暣鏁版暟缁勫湴鍧€ */
	push_string, /* 0x0D: 鍘嬪叆瀛楃涓插父閲?*/
	push_lvchar, /* 0x0E: 鍘嬪叆灞€閮ㄥ瓧绗﹀彉閲?*/
	push_lvint,  /* 0x0F: 鍘嬪叆灞€閮ㄦ暣鏁板彉閲?*/
	push_lvlong, /* 0x10: 鍘嬪叆灞€閮ㄩ暱鏁存暟鍙橀噺 */
	push_lgchar, /* 0x11: 鍘嬪叆灞€閮ㄦ暟缁勫瓧绗﹀厓绱?*/
	push_lgint,  /* 0x12: 鍘嬪叆灞€閮ㄦ暟缁勬暣鏁板厓绱?*/
	push_lglong, /* 0x13: 鍘嬪叆灞€閮ㄦ暟缁勯暱鏁存暟鍏冪礌 */
	push_lachar, /* 0x14: 鍘嬪叆灞€閮ㄥ瓧绗︽暟缁勫湴鍧€ */
	push_laint,  /* 0x15: 鍘嬪叆灞€閮ㄦ暣鏁版暟缁勫湴鍧€ */
	push_lalong, /* 0x16: 鍘嬪叆灞€閮ㄩ暱鏁存暟鏁扮粍鍦板潃 */
	push_along,  /* 0x17: 鍘嬪叆鍏ㄥ眬鏁扮粍鍦板潃锛堝埆鍚嶏級 */
	push_lalong, /* 0x18: 鍘嬪叆灞€閮ㄦ暟缁勫湴鍧€锛堝埆鍚嶏級 */
	push_llong,  /* 0x19: 鍘嬪叆灞€閮ㄥ彉閲忓湴鍧€ */
	push_text,   /* 0x1A: _TEXT 瀹忥紙涓嶆敮鎸侊級 */
	push_graph,  /* 0x1B: _GRAPH 瀹忥紙涓嶆敮鎸侊級 */
	push_sub0,   /* 0x1C: 涓€鍏冭礋鍙?*/
	cal_inc,     /* 0x1D: 鍓嶇疆鑷 */
	cal_dec,     /* 0x1E: 鍓嶇疆鑷噺 */
	cal_INC,     /* 0x1F: 鍚庣疆鑷 */
	cal_DEC,     /* 0x20: 鍚庣疆鑷噺 */
	cal_add,     /* 0x21: 鍔犳硶 */
	cal_sub,     /* 0x22: 鍑忔硶 */
	cal_and,     /* 0x23: 浣嶄笌 */
	cal_or,      /* 0x24: 浣嶆垨 */
	push_not,    /* 0x25: 浣嶅彇鍙?*/
	cal_xor,     /* 0x26: 浣嶅紓鎴?*/
	cal_land,    /* 0x27: 閫昏緫涓?*/
	cal_lor,     /* 0x28: 閫昏緫鎴?*/
	cal_lnot,    /* 0x29: 閫昏緫闈?*/
	cal_mul,     /* 0x2A: 涔樻硶 */
	cal_div,     /* 0x2B: 闄ゆ硶 */
	cal_mod,     /* 0x2C: 鍙栨ā */
	cal_lshift,  /* 0x2D: 宸︾Щ */
	cal_rshift,  /* 0x2E: 鍙崇Щ */
	cal_equ,     /* 0x2F: 鐩哥瓑姣旇緝 */
	cal_neq,     /* 0x30: 涓嶇瓑姣旇緝 */
	cal_le,      /* 0x31: 灏忎簬绛変簬姣旇緝 */
	cal_ge,      /* 0x32: 澶т簬绛変簬姣旇緝 */
	cal_great,   /* 0x33: 澶т簬姣旇緝 */
	cal_less,    /* 0x34: 灏忎簬姣旇緝 */
	c_let,       /* 0x35: 璧嬪€?*/
	c_ptr,       /* 0x36: 瀛楃鎸囬拡瑙ｅ紩鐢?*/
	c_cptr,      /* 0x37: 杞崲涓哄瓧绗︽寚閽?*/
	pop_val,     /* 0x38: 寮瑰嚭鍊煎埌缁撴灉鍙橀噺 */
	c_jmpe,      /* 0x39: 鏉′欢璺宠浆锛堢浉绛夋椂锛?*/
	c_jmpn,      /* 0x3A: 鏉′欢璺宠浆锛堜笉绛夋椂锛?*/
	c_jmp,       /* 0x3B: 鏃犳潯浠惰烦杞?*/
	set_sp,      /* 0x3C: 璁剧疆鏍堟寚閽?*/
	c_call,      /* 0x3D: 鍑芥暟璋冪敤 */
	add_bp,      /* 0x3E: 鍑芥暟鍏ュ彛 */
	sub_bp,      /* 0x3F: 鍑芥暟杩斿洖 */
	good_exit,   /* 0x40: 姝ｅ父閫€鍑?*/
	c_preset,    /* 0x41: 棰勮鏁版嵁 */
	push_gbuf,   /* 0x42: _GBUF 瀹忥紙涓嶆敮鎸侊級 */
	c_secret,    /* 0x43: 璁剧疆鍔犲瘑瀵嗛挜 */
	c_loadall,   /* 0x44: 鍔犺浇鍏ㄩ儴锛堝崰浣嶏級 */
	cal_qadd,    /* 0x45: 蹇€熷姞娉?*/
	cal_qsub,    /* 0x46: 蹇€熷噺娉?*/
	cal_qmul,    /* 0x47: 蹇€熶箻娉?*/
	cal_qdiv,    /* 0x48: 蹇€熼櫎娉?*/
	cal_qmod,    /* 0x49: 蹇€熷彇妯?*/
	cal_qlshift, /* 0x4A: 蹇€熷乏绉?*/
	cal_qrshift, /* 0x4B: 蹇€熷彸绉?*/
	cal_qequ,    /* 0x4C: 蹇€熺浉绛夋瘮杈?*/
	cal_qneq,    /* 0x4D: 蹇€熶笉绛夋瘮杈?*/
	cal_qgreat,  /* 0x4E: 蹇€熷ぇ浜庢瘮杈?*/
	cal_qless,   /* 0x4F: 蹇€熷皬浜庢瘮杈?*/
	cal_qge,     /* 0x50: 蹇€熷ぇ浜庣瓑浜庢瘮杈?*/
	cal_qle,     /* 0x51: 蹇€熷皬浜庣瓑浜庢瘮杈?*/
	c_iptr,      /* 0x52: 鏁存暟鎸囬拡瑙ｅ紩鐢?*/
	c_lptr,      /* 0x53: 闀挎暣鏁版寚閽堣В寮曠敤 */
	c_icf,       /* 0x54: 鏁存暟杞诞鐐规暟 */
	c_fci,       /* 0x55: 娴偣鏁拌浆鏁存暟 */
	cal_addff,   /* 0x56: 娴偣鏁板姞娉?*/
	cal_addf,    /* 0x57: 娴偣鏁板姞鏁存暟 */
	cal_add0f,   /* 0x58: 鏁存暟鍔犳诞鐐规暟 */
	cal_subff,   /* 0x59: 娴偣鏁板噺娉?*/
	cal_subf,    /* 0x5A: 娴偣鏁板噺鏁存暟 */
	cal_sub0f,   /* 0x5B: 鏁存暟鍑忔诞鐐规暟 */
	cal_mulff,   /* 0x5C: 娴偣鏁颁箻娉?*/
	cal_mulf,    /* 0x5D: 娴偣鏁颁箻鏁存暟 */
	cal_mul0f,   /* 0x5E: 鏁存暟涔樻诞鐐规暟 */
	cal_divff,   /* 0x5F: 娴偣鏁伴櫎娉?*/
	cal_divf,    /* 0x60: 娴偣鏁伴櫎鏁存暟 */
	cal_div0f,   /* 0x61: 鏁存暟闄ゆ诞鐐规暟 */
	push_sub0f,  /* 0x62: 娴偣鏁板彇璐?*/
	cal_lessf,   /* 0x63: 娴偣鏁板皬浜庢瘮杈?*/
	cal_greatf,  /* 0x64: 娴偣鏁板ぇ浜庢瘮杈?*/
	cal_equf,    /* 0x65: 娴偣鏁扮浉绛夋瘮杈?*/
	cal_neqf,    /* 0x66: 娴偣鏁颁笉绛夋瘮杈?*/
	cal_lef,     /* 0x67: 娴偣鏁板皬浜庣瓑浜庢瘮杈?*/
	cal_gef,     /* 0x68: 娴偣鏁板ぇ浜庣瓑浜庢瘮杈?*/
	c_f0,        /* 0x69: 娴偣鏁板彇缁濆鍊?*/
	c_ciptr,     /* 0x6A: 杞崲涓烘暣鏁版寚閽?*/
	c_clptr,     /* 0x6B: 杞崲涓洪暱鏁存暟鎸囬拡 */
	c_lcc,       /* 0x6C: 闀挎暣鏁拌浆瀛楃 */
	c_lci,       /* 0x6D: 闀挎暣鏁拌浆鏁存暟 */
	c_letx,      /* 0x6E: 鎵╁睍璧嬪€?*/
	push_ax,     /* 0x6F: 鍘嬪叆鏁扮粍鍏冪礌鍦板潃 */
	cal_idx,     /* 0x70: 甯﹁嚜澧?鑷噺鐨勬暟缁勭储寮?*/
	c_pass,      /* 0x71: 璺宠繃瀛楄妭 */
	c_void,      /* 0x72: 绌烘搷浣?*/
	c_debug,     /* 0x73: 璁剧疆璋冭瘯琛屽彿 */
	c_funcid     /* 0x74: 璁剧疆鍑芥暟 ID */
};

/* ========== 鍥惧舰缁樺埗鍩虹鍑芥暟 ========== */

/**
 * @brief 璁＄畻鍍忕礌鍦ㄦ樉瀛樹腑鐨勭嚎鎬у湴鍧€
 * 
 * 鏍规嵁褰撳墠鍧愭爣 (xx, yy) 鍜岀粯鍥炬ā寮忚绠楁樉瀛樺湴鍧€銆?
 * 濡傛灉鍚敤缂撳啿妯″紡锛屽湴鍧€浼氬姞涓婃粴鍔ㄧ紦鍐插尯鍋忕Щ銆?
 */
void ByteAddr()
{
	m1l=yy*LCD_WIDTH+xx;
	if (!no_buf) m1l+=SCROLL_CON;
}

/**
 * @brief 鍦ㄥ綋鍓嶅潗鏍囩粯鍒跺崟涓儚绱?
 * 
 * 鏍规嵁 lcmd 鎸囧畾鐨勭粯鍥炬ā寮忚缃儚绱狅細
 * - 0: 鐢ㄨ儗鏅壊缁樺埗
 * - 1: 鐢ㄥ墠鏅壊缁樺埗
 * - 2: XOR锛堝紓鎴栵級妯″紡
 * 
 * 鏍规嵁 graph_mode 鏀寔涓嶅悓鐨勯鑹叉繁搴︼細
 * - 1: 鍗曡壊妯″紡锛?鎴?锛?
 * - 4: 16鑹叉ā寮忥紙0-15锛?
 * - 8: 256鑹叉ā寮忥紙0-255锛?
 */
void put_dot()
{
	if (xx>=ScreenWidth) return;  /* 鍦≒C绔厑璁告搷浣滄渶宸﹀垪 */
	if (yy>=ScreenHeight) return;
	ByteAddr();
	if (graph_mode==1) {
		/* 鍗曡壊妯″紡 */
		switch (lcmd) {
		case 0:
			BmpData[m1l]=0;
			break;
		case 1:
			BmpData[m1l]=1;
			break;
		case 2:
			BmpData[m1l]^=1;
			break;
		}
	} else if (graph_mode==4) {
		/* 16鑹叉ā寮?*/
		switch (lcmd) {
		case 0:
			BmpData[m1l]=(byte)bgcolor;
			break;
		case 1:
			BmpData[m1l]=(byte)fgcolor;
			break;
		case 2:
			BmpData[m1l]^=15;
			break;
		}
	} else {
		/* 256鑹叉ā寮?*/
		switch (lcmd) {
		case 0:
			BmpData[m1l]=(byte)bgcolor;
			break;
		case 1:
			BmpData[m1l]=(byte)fgcolor;
			break;
		case 2:
			BmpData[m1l]^=255;
			break;
		}
	}
}

/**
 * @brief 鑾峰彇褰撳墠鍧愭爣鐨勫儚绱犲€?
 * 
 * @return word 鍍忕礌鍊?
 */
word get_dot()
{
	ByteAddr();
	return BmpData[m1l];
}

/**
 * @brief 鍐欏叆鍥惧舰鍧楋紙256鑹叉ā寮忥紝鍓嶆櫙鑹茬粯鍒讹級
 * 
 * 灏嗘暟鎹潡鐩存帴鍐欏叆鏄惧瓨锛屾敮鎸侀暅鍍忕炕杞€?
 * 鐢ㄤ簬蹇€熺粯鍒朵笉閫忔槑鍥惧舰鍧椼€?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param width 鍥惧儚瀹藉害
 * @param height 鍥惧儚楂樺害
 * @param data 鍥惧儚鏁版嵁鎸囬拡
 */
static void write81(word x,word y,word width,word height,byte *data)
{
	int i;
	register int j;
	byte t;
	word widths;
	int x_bak;
	byte *td;
	register byte *disp;
	int temp;

	x_bak=x;
	widths=width;	
	/* 澶勭悊闀滃儚缈昏浆 */
	if (negative) {
		td=ram_base+MY_LOCAL_RAM;
		memcpy(td,data,widths*height);
		for (i=0;i<height;i++)

		for (j=0;j<widths/2;j++) {
			t=td[i*widths+j];
			td[i*widths+j]=td[i*widths+widths-1-j];
			td[i*widths+widths-1-j]=t;
		}
	} else
		td=data;
		
	/* 杈圭晫瑁佸壀 */
	if (y>=ScreenHeight) {
		temp=0x10000-y;
		if (height<=temp) return;  /* 鍏ㄥ湪鐢婚潰澶?*/
		height-=temp;
		td+=temp*widths;
		y=0;
	}
	if (y+height>ScreenHeight) height=ScreenHeight-y;
	if (x_bak>=ScreenWidth) {
		temp=0x10000-x_bak;
		if (width<=temp) return;
		width-=temp;
		td+=temp;
		x_bak=0;
	}
	if (x_bak+width>ScreenWidth) width=ScreenWidth-x_bak;

	/* 鍐欏叆鏄惧瓨 */
	xx=x_bak;yy=y;
	ByteAddr();
	disp=BmpData+m1l;
	j=height;
	while (j--) {
		memcpy(disp,td,width);
		td+=widths;
		disp+=LCD_WIDTH;
	}
}

/**
 * @brief 鍐欏叆鍥惧舰鍧楋紙256鑹叉ā寮忥紝閫忔槑鑹茬粯鍒讹級
 * 
 * 灏嗘暟鎹潡鍐欏叆鏄惧瓨锛岃烦杩囬浂鍊煎儚绱狅紙閫忔槑鏁堟灉锛夈€?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param width 鍥惧儚瀹藉害
 * @param height 鍥惧儚楂樺害
 * @param data 鍥惧儚鏁版嵁鎸囬拡
 */
static void write86(word x,word y,word width,word height,byte *data)
{
	int i;
	register int j;
	byte t;
	word widths;
	int x_bak;
	byte *td;
	register byte *disp,*tt;
	int temp;

	x_bak=x;
	widths=width;	
	/* 澶勭悊闀滃儚缈昏浆 */
	if (negative) {
		td=ram_base+MY_LOCAL_RAM;
		memcpy(td,data,widths*height);
		for (i=0;i<height;i++)
			for (j=0;j<widths/2;j++) {
				t=td[i*widths+j];
				td[i*widths+j]=td[i*widths+widths-1-j];
				td[i*widths+widths-1-j]=t;
			}
	} else
		td=data;
		
	/* 杈圭晫瑁佸壀 */
	if (y>=ScreenHeight) {
		temp=0x10000-y;
		if (height<=temp) return;
		height-=temp;
		td+=temp*widths;
		y=0;
	}
	if (y+height>ScreenHeight) height=ScreenHeight-y;
	if (x_bak>=ScreenWidth) {
		temp=0x10000-x_bak;
		if (width<=temp) return;
		width-=temp;
		td+=temp;
		x_bak=0;
	}
	if (x_bak+width>ScreenWidth) width=ScreenWidth-x_bak;

	/* 鍐欏叆鏄惧瓨锛堣烦杩囬€忔槑鍍忕礌锛?*/
	xx=x_bak;yy=y;
	ByteAddr();
	disp=BmpData+m1l;
	j=height;
	while (j--) {
		i=width;
		tt=td;
		while (i--) {
			t=*tt++;
			if (t) *disp++=t;  /* 闈為€忔槑鍍忕礌鎵嶅啓鍏?*/
			else disp++;
		}
		td+=widths;
		disp+=LCD_WIDTH-width;
	}
}

/**
 * @brief 鍐欏叆鍥惧舰鍧楋紙256鑹叉ā寮忥紝閫氱敤缁樺埗锛?
 * 
 * 鏀寔澶氱缁樺浘妯″紡鐨勫浘褰㈠潡鍐欏叆鍑芥暟銆?
 * 缁樺浘妯″紡 (lcmd):
 * - 0-2: 鍩烘湰缁樺埗妯″紡
 * - 3: OR 妯″紡
 * - 4: AND 妯″紡
 * - 5: XOR 妯″紡
 * - 6: 閫忔槑鑹叉ā寮?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param width 鍥惧儚瀹藉害
 * @param height 鍥惧儚楂樺害
 * @param data 鍥惧儚鏁版嵁鎸囬拡
 */
static void write8(word x,word y,word width,word height,byte *data)
{
	int i;
	register int j;
	byte t;
	word widths;
	int x_bak;
	byte *td;
	register byte *disp,*tt;
	int temp;

	x_bak=x;
	widths=width;	
	if (negative) {
		td=ram_base+MY_LOCAL_RAM;
		memcpy(td,data,widths*height);
		for (i=0;i<height;i++)
			for (j=0;j<widths/2;j++) {
				t=td[i*widths+j];
				td[i*widths+j]=td[i*widths+widths-1-j];
				td[i*widths+widths-1-j]=t;
			}
	} else
		td=data;
		
	if (y>=ScreenHeight) {
		temp=0x10000-y;
		if (height<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
		height-=temp;
		td+=temp*widths;
		y=0;
	}
	if (y+height>ScreenHeight) height=ScreenHeight-y; //鍓幓鍑哄簳灞忛儴鍒?
	if (x_bak>=ScreenWidth) {
		temp=0x10000-x_bak;
		if (width<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
		width-=temp;
		td+=temp;
		x_bak=0;
	}
	if (x_bak+width>ScreenWidth) width=ScreenWidth-x_bak;

	for (i=0;i<height;i++,y++) {
		j=width;
		xx=x_bak;yy=y;
		ByteAddr();
		disp=BmpData+m1l;
		tt=td;
		if ((lcmd&8) || (lcmd&7)==2) {
			switch (lcmd&7) {
			case 3:
				while (j--) {
					*disp|=(*tt++)^0xff;
					disp++;
				}
				break;
			case 4:
				while (j--) {
					*disp&=(*tt++)^0xff;
					disp++;
				}
				break;
			case 5:
				while (j--) {
					*disp^=(*tt++)^0xff;
					disp++;
				}
				break;													
			default:
				while (j--) {
					*disp++=(*tt++)^0xff;
				}
				break;
			}
		} else {
			switch (lcmd&7) {
			case 3:
				while (j--) {
					*disp|=*tt++;
					disp++;
				}
				break;
			case 4:
				while (j--) {
					*disp&=*tt++;
					disp++;
				}
				break;
			case 5:
				while (j--) {
					*disp^=*tt++;
					disp++;
				}
				break;
			case 6:
				while (j--) {
					t=*tt++;
					if (t) *disp++=t;
					else disp++;
				}
				break;
			default:
				/*while (j--) {
					*disp++=*tt++;
				}*/
				memcpy(disp,tt,j);
			}
		}
		td+=widths;
	}
}

/**
 * @brief 閫氱敤鍥惧舰鍧楀啓鍏ュ嚱鏁?
 * 
 * 鏍规嵁褰撳墠鍥惧舰妯″紡锛堝崟鑹层€?6鑹层€?56鑹诧級閫夋嫨鍚堥€傜殑鍐欏叆鏂瑰紡锛?
 * 鏀寔澶氱缁樺浘妯″紡鍜岃竟鐣岃鍓€?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param width 鍥惧儚瀹藉害
 * @param height 鍥惧儚楂樺害
 * @param data 鍥惧儚鏁版嵁鎸囬拡
 */
void write_comm(word x,word y,word width,word height,byte *data)
{
	int i;
	register int j;
	byte t;
	word widths;
	int x_bak;
	const static byte msktbl[]={128,64,32,16,8,4,2,1}; 
	byte *td;
	register byte *disp,*tt;
	int temp;

	if (graph_mode==8) {
		if (lcmd==1) {
			write81(x,y,width,height,data);
		} else if (lcmd==6) {
			write86(x,y,width,height,data);
		} else {
			write8(x,y,width,height,data);
		}
		return;
	}
	x_bak=x;
	if (graph_mode==1) {
		widths=(width+7)>>3;
		if ((width&7)==0 && negative) {
			td=ram_base+MY_LOCAL_RAM;
			memcpy(td,data,widths*height);
			for (i=0;i<height;i++)
				for (j=0;j<widths/2;j++) {
					t=td[i*widths+j];
					td[i*widths+j]=td[i*widths+widths-1-j];
					td[i*widths+widths-1-j]=t;
				}
			for (i=0;i<widths*height;i++)
				td[i]=negative_tbl[td[i]];
		} else
			td=data;

		if (y>=ScreenHeight) {
			temp=0x10000-y;
			if (height<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
			height-=temp;
			td+=temp*widths;
			y=0;
		}
		if (y+height>ScreenHeight) height=ScreenHeight-y; //鍓幓鍑哄簳灞忛儴鍒?
		if (x_bak>=ScreenWidth) {
			temp=0x10000-x_bak;
			if (width<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
			width-=temp;
			td+=temp>>3;
			if (temp&7) {
				width+=temp&7;
				x_bak=0-(temp&7);
				if (width>ScreenWidth-x_bak) width=ScreenWidth-x_bak;
			} else {
				x_bak=0;
				if (width>ScreenWidth) width=ScreenWidth;
			}
		} else {
			if (x_bak+width>ScreenWidth) width=ScreenWidth-x_bak;
		}

		for (i=0;i<height;i++,y++) {
			if (x_bak<0) {
				j=-x_bak;
				x=0;
			} else {
				j=0;
				x=x_bak;
			}
			xx=x;yy=y;
			ByteAddr();
			disp=BmpData+m1l;
			tt=td;
			t=*tt++;
			if ((lcmd&8) || (lcmd&7)==2) {
				switch (lcmd&7) {
				case 3:
					while (j<width) {		
						if (!(t&msktbl[j&7])) *disp=1;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				case 4:
					while (j<width) {		
						if (t&msktbl[j&7]) *disp=0;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				case 5:
					while (j<width) {		
						if (!(t&msktbl[j&7])) *disp^=1;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				default:
					while (j<width) {		
						if (t&msktbl[j&7]) *disp=0;
						else *disp=1;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				}
			} else {
				switch (lcmd&7) {
					case 3:
					while (j<width) {		
						if (t&msktbl[j&7]) *disp=1;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				case 4:
					while (j<width) {		
						if (!(t&msktbl[j&7])) *disp=0;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				case 5:
					while (j<width) {		
						if (t&msktbl[j&7]) *disp^=1;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				default:
					while (j<width) {		
						if (t&msktbl[j&7]) *disp=1;
						else *disp=0;
						disp++;
						if ((j&7)==7) t=*tt++;
						j++;	
					}
					break;
				}
			}
			td+=widths;
		}
	} else if (graph_mode==4) {
		widths=(width+1)>>1;	
		if ((width&1)==0 && negative) {
			td=ram_base+MY_LOCAL_RAM;
			memcpy(td,data,widths*height);
			for (i=0;i<height;i++)
				for (j=0;j<widths/2;j++) {
					t=td[i*widths+j];
					td[i*widths+j]=td[i*widths+widths-1-j];
					td[i*widths+widths-1-j]=t;
				}
			for (i=0;i<widths*height;i++) {
				t=td[i];
				td[i]=(t<<4)|(t>>4);
			}
		} else
			td=data;
			
		if (y>=ScreenHeight) {
			temp=0x10000-y;
			if (height<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
			height-=temp;
			td+=temp*widths;
			y=0;
		}
		if (y+height>ScreenHeight) height=ScreenHeight-y; //鍓幓鍑哄簳灞忛儴鍒?
		if (x_bak>=ScreenWidth) {
			temp=0x10000-x_bak;
			if (width<=temp) return; //鍏ㄥ湪鐢婚潰澶栵紝涓嶉渶瑕佺敾
			width-=temp;
			td+=temp>>1;
			if (temp&1) {
				width++;
				x_bak=-1;
				if (width>ScreenWidth+1) width=ScreenWidth+1;
			} else {
				x_bak=0;
				if (width>ScreenWidth) width=ScreenWidth;
			}
		} else {
			if (x_bak+width>ScreenWidth) width=ScreenWidth-x_bak;
		}

		for (i=0;i<height;i++,y++) {
			if (x_bak==-1) {
				j=1;
				x=0;
			} else {
				j=0;
				x=x_bak;
			}
			xx=x;yy=y;
			ByteAddr();
			disp=BmpData+m1l;
			tt=td;
			t=*tt++;
			if ((lcmd&8) || (lcmd&7)==2) {
				switch (lcmd&7) {
				case 3:
					while (j<width) {		
						if (j&1) {
							*disp|=(t&0xf)^0xf;
							t=*tt++;
						} else *disp|=(t>>4)^0xf;
						disp++;
						j++;
					}
					break;
				case 4:
					while (j<width) {		
						if (j&1) {
							*disp&=(t&0xf)^0xf;
							t=*tt++;
						} else *disp&=(t>>4)^0xf;
						disp++;
						j++;
					}
					break;
				case 5:
					while (j<width) {		
						if (j&1) {
							*disp^=(t&0xf)^0xf;
							t=*tt++;
						} else *disp^=(t>>4)^0xf;
						disp++;
						j++;
					}
					break;													
				default:
					while (j<width) {		
						if (j&1) {
							*disp++=(t&0xf)^0xf;
							t=*tt++;
						} else *disp++=(t>>4)^0xf;
						j++;
					}
					break;
				}
			} else {
				switch (lcmd&7) {
				case 3:
					while (j<width) {		
						if (j&1) {
							*disp|=t&0xf;
							t=*tt++;
						} else *disp|=t>>4;
						disp++;
						j++;	
					}
					break;
				case 4:
					while (j<width) {		
						if (j&1) {
							*disp&=t&0xf;
							t=*tt++;
						} else *disp&=t>>4;
						disp++;
						j++;	
					}
					break;
				case 5:
					while (j<width) {		
						if (j&1) {
							*disp^=t&0xf;
							t=*tt++;
						} else *disp^=t>>4;
						disp++;
						j++;	
					}
					break;				
				default:
					while (j<width) {		
						if (j&1) {
							*disp++=t&0xf;
							t=*tt++;
						} else *disp++=t>>4;
						j++;
					}
				}
			}
			td+=widths;
		}
	}
}

/**
 * @brief 娓叉煋 6x12 ASCII 瀛楃
 * 
 * 灏?ASCII 瀛楃娓叉煋鍒版寚瀹氫綅缃紝鏍规嵁褰撳墠鍥惧舰妯″紡
 * 杞崲浣嶅浘鏁版嵁涓虹浉搴旈鑹叉繁搴︺€?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param c ASCII 瀛楃鐮侊紙0-127锛?
 */
void font_6x12(word x,word y,byte c)
{
	byte glyph[12];
	byte t,t2;
	int i;

	if (!lrt_get_font_bitmap_ex(NULL, c, FONT_SMALL, glyph, sizeof(glyph))) {
		memset(glyph, 0, sizeof(glyph));
	}

	if (graph_mode==1) {
		memcpy(patbuf, glyph, 12);
	} else if (graph_mode==4) {
		for (i=0;i<12;i++) {
			t=glyph[i];
			if (t&0x80) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x40) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*3]=t2;
			if (t&0x20) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x10) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*3+1]=t2;
			if (t&8) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&4) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*3+2]=t2;
		}
	} else {
		for (i=0;i<12;i++) {
			t=glyph[i];
			if (t&0x80) patbuf[i*6]=(byte)fgcolor;
			else patbuf[i*6]=(byte)bgcolor;
			if (t&0x40) patbuf[i*6+1]=(byte)fgcolor;
			else patbuf[i*6+1]=(byte)bgcolor;
			if (t&0x20) patbuf[i*6+2]=(byte)fgcolor;
			else patbuf[i*6+2]=(byte)bgcolor;
			if (t&0x10) patbuf[i*6+3]=(byte)fgcolor;
			else patbuf[i*6+3]=(byte)bgcolor;
			if (t&0x8) patbuf[i*6+4]=(byte)fgcolor;
			else patbuf[i*6+4]=(byte)bgcolor;
			if (t&0x4) patbuf[i*6+5]=(byte)fgcolor;
			else patbuf[i*6+5]=(byte)bgcolor;
		}
	}
	write_comm(x,y,6,12,patbuf);
}

/**
 * @brief 娓叉煋 8x16 ASCII 瀛楃
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param c ASCII 瀛楃鐮侊紙0-127锛?
 */
void font_8x16(word x,word y,byte c)
{
	byte glyph[16];
	byte t,t2;
	int i;

	if (!lrt_get_font_bitmap(NULL, c, glyph, sizeof(glyph))) {
		memset(glyph, 0, sizeof(glyph));
	}

	if (graph_mode==1) {
		memcpy(patbuf, glyph, 16);
	} else if (graph_mode==4) {
		for (i=0;i<16;i++) {
			t=glyph[i];
			if (t&0x80) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x40) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4]=t2;
			if (t&0x20) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x10) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+1]=t2;
			if (t&8) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&4) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+2]=t2;
			if (t&2) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&1) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+3]=t2;
		}
	} else {
		for (i=0;i<16;i++) {
			t=glyph[i];
			if (t&0x80) patbuf[i*8]=(byte)fgcolor;
			else patbuf[i*8]=(byte)bgcolor;
			if (t&0x40) patbuf[i*8+1]=(byte)fgcolor;
			else patbuf[i*8+1]=(byte)bgcolor;
			if (t&0x20) patbuf[i*8+2]=(byte)fgcolor;
			else patbuf[i*8+2]=(byte)bgcolor;
			if (t&0x10) patbuf[i*8+3]=(byte)fgcolor;
			else patbuf[i*8+3]=(byte)bgcolor;
			if (t&0x8) patbuf[i*8+4]=(byte)fgcolor;
			else patbuf[i*8+4]=(byte)bgcolor;
			if (t&0x4) patbuf[i*8+5]=(byte)fgcolor;
			else patbuf[i*8+5]=(byte)bgcolor;
			if (t&0x2) patbuf[i*8+6]=(byte)fgcolor;
			else patbuf[i*8+6]=(byte)bgcolor;
			if (t&0x1) patbuf[i*8+7]=(byte)fgcolor;
			else patbuf[i*8+7]=(byte)bgcolor;
		}
	}
	write_comm(x,y,8,16,patbuf);
}

/**
 * @brief 娓叉煋 12x12 GB2312 姹夊瓧
 * 
 * 鏍规嵁 GB2312 缂栫爜浠庡瓧搴撲腑璇诲彇鐐归樀鏁版嵁骞舵覆鏌撱€?
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param c1 GB2312 绗竴瀛楄妭锛堝尯鍙凤級
 * @param c2 GB2312 绗簩瀛楄妭锛堜綅鍙凤級
 */
void font_12x12(word x,word y,byte c1,byte c2)
{
	byte glyph[24];
	int ch;
	byte t,t2;
	int i,j;

	ch = (c1 << 8) | c2;
	if (!lrt_get_font_bitmap_ex(NULL, ch, FONT_SMALL, glyph, sizeof(glyph))) {
		memset(glyph, 0, sizeof(glyph));
	}

	if (graph_mode==1) memcpy(patbuf,glyph,24);
	else if (graph_mode==4) {
		for (i=0,j=0;i<24;i++) {
			t=glyph[i];
			if (t&0x80) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x40) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[j++]=t2;
			if (t&0x20) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x10) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[j++]=t2;
			if (i&1) continue;
			if (t&8) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&4) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[j++]=t2;
			if (t&2) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&1) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[j++]=t2;
		}
	} else {
		for (i=0,j=0;i<24;i++) {
			t=glyph[i];
			if (t&0x80) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x40) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x20) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x10) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (i&1) continue;
			if (t&0x8) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x4) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x2) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
			if (t&0x1) patbuf[j++]=(byte)fgcolor;
			else patbuf[j++]=(byte)bgcolor;
		}
	}
	write_comm(x,y,12,12,patbuf);
}

/**
 * @brief 娓叉煋 16x16 GB2312 姹夊瓧
 * 
 * @param x 鐩爣 X 鍧愭爣
 * @param y 鐩爣 Y 鍧愭爣
 * @param c1 GB2312 绗竴瀛楄妭锛堝尯鍙凤級
 * @param c2 GB2312 绗簩瀛楄妭锛堜綅鍙凤級
 */
void font_16x16(word x,word y,byte c1,byte c2)
{
	byte glyph[32];
	int ch;
	byte t,t2;
	int i;

	ch = (c1 << 8) | c2;
	if (!lrt_get_font_bitmap(NULL, ch, glyph, sizeof(glyph))) {
		memset(glyph, 0, sizeof(glyph));
	}

	if (graph_mode==1) memcpy(patbuf, glyph, 32);
	else  if (graph_mode==4) {
		for (i=0;i<32;i++) {
			t=glyph[i];
			if (t&0x80) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x40) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4]=t2;
			if (t&0x20) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&0x10) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+1]=t2;
			if (t&8) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&4) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+2]=t2;
			if (t&2) t2=fgcolor<<4;
			else t2=bgcolor<<4;
			if (t&1) t2|=fgcolor;
			else t2|=bgcolor;
			patbuf[i*4+3]=t2;
		}
	} else {
		for (i=0;i<32;i++) {
			t=glyph[i];
			if (t&0x80) patbuf[i*8]=(byte)fgcolor;
			else patbuf[i*8]=(byte)bgcolor;
			if (t&0x40) patbuf[i*8+1]=(byte)fgcolor;
			else patbuf[i*8+1]=(byte)bgcolor;
			if (t&0x20) patbuf[i*8+2]=(byte)fgcolor;
			else patbuf[i*8+2]=(byte)bgcolor;
			if (t&0x10) patbuf[i*8+3]=(byte)fgcolor;
			else patbuf[i*8+3]=(byte)bgcolor;
			if (t&0x8) patbuf[i*8+4]=(byte)fgcolor;
			else patbuf[i*8+4]=(byte)bgcolor;
			if (t&0x4) patbuf[i*8+5]=(byte)fgcolor;
			else patbuf[i*8+5]=(byte)bgcolor;
			if (t&0x2) patbuf[i*8+6]=(byte)fgcolor;
			else patbuf[i*8+6]=(byte)bgcolor;
			if (t&0x1) patbuf[i*8+7]=(byte)fgcolor;
			else patbuf[i*8+7]=(byte)bgcolor;
		}
	}
	write_comm(x,y,16,16,patbuf);
}

/* ========== 鍥惧舰缁樺埗杈呭姪鍑芥暟 ========== */

/**
 * @brief 浠庢眰鍊兼爤鑾峰彇鍥惧舰鍧楀弬鏁?
 * 
 * 寮瑰嚭缁樺浘妯″紡銆佸潗鏍囩瓑鍙傛暟锛岀敤浜?Block/Rectangle 绛夊浘褰㈡搷浣溿€?
 */
void block_comm()
{
	get_val();
	no_buf=a1&0x40;  /* 鏃犵紦鍐插埛鏂版爣蹇?*/
	lcmd=a1&3;       /* 缁樺浘妯″紡 */
	get_val();
	Y1=(word)a1;     /* 鍙充笅瑙?Y */
	get_val();
	x1=(word)a1;     /* 鍙充笅瑙?X */
	get_val();
	Y0=(word)a1;     /* 宸︿笂瑙?Y */
	get_val();
	x0=(word)a1;     /* 宸︿笂瑙?X */
}

/**
 * @brief 缁樺埗鍨傜洿绾?
 * 
 * 浣跨敤褰撳墠缁樺浘妯″紡浠?(x0, Y0) 鍒?(x0, Y1) 缁樺埗鍨傜洿绾裤€?
 */
void vline()
{
	xx=x0;
	if (Y0<Y1)
		for (yy=Y0;yy<=Y1;yy++) put_dot();
	else
		for (yy=Y1;yy<=Y0;yy++) put_dot();
}

/**
 * @brief 缁樺埗姘村钩绾?
 * 
 * 浣跨敤褰撳墠缁樺浘妯″紡浠?(x0, Y0) 鍒?(x1, Y0) 缁樺埗姘村钩绾裤€?
 * 璋冪敤鍓嶅繀椤荤‘淇濓細Y0<ScreenHeight, x0<ScreenWidth, x1<ScreenWidth, x0<=x1
 */
void hline() 
{
	word width;
	byte *p;
	yy=Y0;
	xx=x0;
	ByteAddr();
	width=x1-x0+1;
	p=BmpData+m1l;
	if (graph_mode==1) {
		switch (lcmd) {
		case 0:
			memset(p,0,width);
			break;
		case 1:
			memset(p,1,width);
			break;
		case 2:
			while (width--) {
				*p^=1;
				p++;
			}
			break;
		}
	} else if (graph_mode==4) {
		switch (lcmd) {
		case 0:
			memset(p,(byte)bgcolor,width);
			break;
		case 1:
			memset(p,(byte)fgcolor,width);
			break;
		case 2:
			while (width--) {
				*p^=15;
				p++;
			}
			break;
		}
	} else {
		switch (lcmd) {
		case 0:
			memset(p,(byte)bgcolor,width);
			break;
		case 1:
			memset(p,(byte)fgcolor,width);
			break;
		case 2:
			while (width--) {
				*p^=255;
				p++;
			}
			break;
		}
	}
}

/**
 * @brief 妫€鏌ュ苟淇鐭╁舰杈圭晫
 * 
 * 纭繚鐭╁舰鍧愭爣鍦ㄥ睆骞曡寖鍥村唴锛屼氦鎹㈠潗鏍囦娇 x0<=x1, Y0<=Y1銆?
 * 
 * @return int 濡傛灉鐭╁舰鍦ㄥ睆骞曞唴杩斿洖 1锛屽惁鍒欒繑鍥?0
 */
int block_check()
{
	word t;
	/* 纭繚 Y0 <= Y1 */
	if (Y0>Y1) {
		t=Y0;
		Y0=Y1;
		Y1=t;
	}
	/* 纭繚 x0 <= x1 */
	if (x0>x1) {
		t=x0;
		x0=x1;
		x1=t;
	}
	/* 杈圭晫妫€鏌?*/
	if (x0>=ScreenWidth) return 0;
	if (x1>=ScreenWidth) x1=ScreenWidth-1;
	if (Y0>=ScreenHeight) return 0;
	if (Y1>=ScreenHeight) Y1=ScreenHeight-1;
	return 1;
}

/**
 * @brief 妫€鏌ユ按骞崇嚎鏄惁鍦ㄥ睆骞曞唴
 * 
 * @return int 濡傛灉姘村钩绾垮湪灞忓箷鍐呰繑鍥?1锛屽惁鍒欒繑鍥?0
 */
int hline_check()
{
	word t;
	if (Y0>=ScreenHeight) return 0;  /* 绾垮湪灞忓箷澶?*/
	/* 纭繚 x0 <= x1 */
	if (x0>x1) {
		t=x0;
		x0=x1;
		x1=t;
	}
	if (x0>=ScreenWidth) return 0;
	if (x1>=ScreenWidth) x1=ScreenWidth-1;
	return 1;
}

/**
 * @brief 缁樺埗濉厖鐭╁舰
 */
void block_draw()
{
	word t;
	if (!block_check()) return;
	t=Y1-Y0+1;
	while (t) {
		hline();
		Y0++;
		t--;
	}
}

/**
 * @brief 缁樺埗鐭╁舰杈规
 */
void square_draw()
{
	word t;
	if (!block_check()) return;
	hline();      /* 涓婅竟 */
	vline();      /* 宸﹁竟 */
	t=x0;
	x0=x1;
	vline();      /* 鍙宠竟 */
	x0=t;
	Y0=Y1;
	hline();      /* 涓嬭竟 */
}

/**
 * @brief 鏂囨湰灞忓箷鍚戜笂婊氬姩涓€琛?
 */
void scr_up()
{
	memcpy(lRam+TextBuffer,lRam+TextBuffer+curr_CPR,curr_CPR*(curr_RPS-1));
	memset(lRam+TextBuffer+curr_CPR*(curr_RPS-1),0x20,curr_CPR);
	scr_off=curr_CPR*(curr_RPS-1);
	scr_x=0;
	scr_y=curr_RPS-1;
}

/* ========== 鎺у埗鍙拌緭鍑虹浉鍏冲彉閲忓拰鍑芥暟 ========== */

/** @brief verbose 妯″紡杈撳嚭缂撳啿鍖猴紙鐢ㄤ簬 GBK 杞?UTF-8锛?*/
static char verbose_buf[256];

/** @brief verbose 缂撳啿鍖哄綋鍓嶉暱搴?*/
static int verbose_buf_len = 0;

static void flush_verbose_buf(void)
{
	if (verbose_buf_len <= 0) {
		return;
	}

	verbose_buf[verbose_buf_len] = '\0';
#ifndef _WIN32
	{
		char utf8_buf[512];
		gb_to_utf8(verbose_buf, utf8_buf);
		fputs(utf8_buf, stdout);
	}
#else
	fputs(verbose_buf, stdout);
#endif
	memset(verbose_buf, 0, sizeof(verbose_buf));
	verbose_buf_len = 0;
}

void cout(byte c)
/**
 * @brief 杈撳嚭鍗曚釜瀛楃鍒版帶鍒跺彴
 * 
 * 鍦?verbose 妯″紡涓嬪悓鏃惰緭鍑哄埌鏍囧噯杈撳嚭锛堟敮鎸?GBK 杞?UTF-8锛夈€?
 * 澶勭悊鐗规畩瀛楃锛氭崲琛屻€佸洖杞︺€佸埗琛ㄧ绛夈€?
 * 
 * @param c 瑕佽緭鍑虹殑瀛楃
 */
{
	if (verbose_mode) {
#ifndef _WIN32
		/* Linux/macOS: GBK 缂栫爜澶勭悊
		 * GBK 楂樺瓧鑺? 0x81-0xFE
		 * GBK 浣庡瓧鑺? 0x40-0xFE (鍖呮嫭 0x40-0x7E 鍜?0x80-0xFE)
		 * 褰撶紦瀛樹腑鏈夐珮瀛楄妭鏃讹紝涓嬩竴涓瓧鑺傚繀椤昏瑙嗕负浣庡瓧鑺?
		 */
		if (verbose_buf_len > 0) {
			/* 缂撳瓨涓湁 GBK 楂樺瓧鑺傦紝杩欎釜瀛楄妭鏄綆瀛楄妭 */
			verbose_buf[verbose_buf_len++] = c;
			flush_verbose_buf();
			fflush(stdout);
		} else if (c < 0x80 || c == 0x0a || c == 0x0d) {
			/* ASCII 瀛楃鎴栨帶鍒跺瓧绗?*/
			putchar(c);
			fflush(stdout);
		} else {
			/* GBK 楂樺瓧鑺傦紝缂撳瓨绛夊緟浣庡瓧鑺?*/
			verbose_buf[verbose_buf_len++] = c;
			if (verbose_buf_len >= sizeof(verbose_buf) - 1) {
				flush_verbose_buf();
			}
		}
#else
		/* Windows 鎺у埗鍙扮洿鎺ヨ緭鍑?GBK銆?*/
		flush_verbose_buf();
		putchar(c);
		fflush(stdout);
#endif
	}
	else {
		if (scr_y>=curr_RPS) scr_up();
		if (c==0x0d) return;
		if (c==0x0a) {
			scr_x=0;
			scr_y++;
			if (scr_y>=curr_RPS) scr_up();
			else scr_off=scr_y*curr_CPR;
			return;
		}
		if (c==9) c=0x20;
		lRam[TextBuffer+scr_off++]=c;
		if (++scr_x>=curr_CPR) {
			scr_x=0;
			scr_y++;
		}
	}
}

void update_lcd_small() //Test 娌℃湁鑰冭檻鍙嶆樉
{
	byte c,c2;
	unsigned long mask;
	int i,j,color;
	if (curr_RPS<=8) mask=0x80;
	else if (curr_RPS<=16) mask=0x8000;
	else mask=0x800000;
	no_buf=0x40;
	lcmd=0;
	if (graph_mode==1) color=0;
	else color=bgcolor;
	for (i=0;i<small_up;i++)
		memset(BmpData+i*LCD_WIDTH,color,LCD_WIDTH);
	for (i=ScreenHeight-small_down;i<ScreenHeight;i++)
		memset(BmpData+i*LCD_WIDTH,color,LCD_WIDTH);
	for (i=1;i<curr_RPS;i++)
		memset(BmpData+(i*13+small_up-1)*LCD_WIDTH,color,LCD_WIDTH);
	Y0=0;Y1=ScreenHeight-1;
	for (i=0;i<small_left;i++) {
		x0=i;vline();
		x0=ScreenWidth-1-i;vline();
	}
	lcmd=1;
	for (i=0;i<curr_RPS;i++,mask>>=1) {
		if (mask&line_mode) continue;
		for (j=0;j<curr_CPR;j++) {
			c=lRam[TextBuffer+i*curr_CPR+j];
			if (c<128) font_6x12((word)(j*6+small_left),(word)(i*13+small_up),c);
			else {
				c2=lRam[TextBuffer+i*curr_CPR+j+1];
				font_12x12((word)(j*6+small_left),(word)(i*13+small_up),c,c2);
				j++;
			}
		}
	}
}

void update_lcd_large() //Test 娌℃湁鑰冭檻鍙嶆樉
{
	byte c,c2;
	unsigned long mask;
	int i,j;
	if (curr_RPS<=8) mask=0x80;
	else if (curr_RPS<=16) mask=0x8000;
	else mask=0x800000;
	no_buf=0x40;
	lcmd=1;
	for (i=0;i<curr_RPS;i++,mask>>=1) {
		if (mask&line_mode) continue;
		for (j=0;j<curr_CPR;j++) {
			c=lRam[TextBuffer+i*curr_CPR+j];
			if (c<128) font_8x16((word)(j<<3),(word)(i<<4),c);
			else {
				c2=lRam[TextBuffer+i*curr_CPR+j+1];
				font_16x16((word)(j<<3),(word)(i<<4),c,c2);
				j++;
			}
		}
	}
}

void update_lcd_0()
{
	negative=0;
	if (scr_mode==0) update_lcd_large();
	else update_lcd_small();
	LavaNeedRefresh();
}

void next_arg()
{
	func_x+=4;
	a1=*(int32_t *)(lRam+eval_stack+func_x);
}

void printint(int digit,int flag)
{
	char num[20];
	int i,real_digit;

	next_arg();
	sprintf(num,"%d",a1);
	real_digit=strlen(num);
	if (digit==0 || real_digit>=digit) {
		for (i=0;;i++) {
			if (num[i]) cout(num[i]);
			else break;
		}
	} else {
		if (flag==0x80) {
			for (i=0;;i++) {
				if (num[i]) cout(num[i]);
				else break;
			}
			for (i=0;i<digit-real_digit;i++) {
				cout(' ');
			}
		} else if (flag==0x40) {
			for (i=0;i<digit-real_digit;i++) {
				cout('0');
			}
			for (i=0;;i++) {
				if (num[i]) cout(num[i]);
				else break;
			}
		} else {
			for (i=0;i<digit-real_digit;i++) {
				cout(' ');
			}
			for (i=0;;i++) {
				if (num[i]) cout(num[i]);
				else break;
			}
		}
	}
}

void printfloat()
{
	char num[20];
	int i,flag;
	next_arg();
	if (((a1>>23)&0xff)==0xff) {
		strcpy(num,"error");
	} else
		sprintf(num,"%g",i2f(a1));
	flag=0;
	for (i=0;;i++) {
		if (num[i]=='e' && i) flag=1;
		if (flag) flag++;
		if (flag==4) continue; //杞崲x.xxxxxe+0yy涓簒.xxxxxe+yy
		if (num[i]) cout(num[i]);
		else break;
	}
}

void PutPixelx(int x,int y)
{
	if (x<0 || y<0 || x>=ScreenWidth || y>=ScreenHeight) return;
	xx=x;yy=y;
	put_dot();
}

int circle_buf[320];

void put_dot4(int x0,int y0,int x,int y,int mode)
{
	if (mode) {
		if (y0-y>=0 && y0-y<ScreenHeight)
			if (x>=circle_buf[y0-y]) circle_buf[y0-y]=x;
		if (y0+y>=0 && y0+y<ScreenHeight)
			if (x>=circle_buf[y0+y]) circle_buf[y0+y]=x;	
	} else {
		if (x==0) {
			PutPixelx(x0,y0+y);
			PutPixelx(x0,y0-y);
		} else if (y==0) {
			PutPixelx(x0+x,y0);
			PutPixelx(x0-x,y0);
		} else {
			PutPixelx(x0+x,y0+y);
			PutPixelx(x0-x,y0+y);
			PutPixelx(x0+x,y0-y);
			PutPixelx(x0-x,y0-y);
		}
	}
}

void Ellipsex(short x0,short y0,word r1,word r2,int mode)
{
	int i,j,fxy,fx,fy,incx,incy,temp_x,temp_y;
	word delta_x,delta_y,distant_a,distant_b,circle_r,dot_start;

	if (mode) for (i=0;i<ScreenHeight;i++) circle_buf[i]=-1;
	distant_a=r1;
	distant_b=r2;
	dot_start=0;
	if (distant_a==0 && distant_a==0) {
		PutPixelx(x0,y0);
		return;
	}
	circle_r=(distant_a>distant_b)?distant_a:distant_b;
	incx=-1;
	incy=1;
	fy=1;
	fx=1-2*circle_r;
	fxy=0;
	delta_x=0;
	delta_y=0;
	temp_x=distant_a;
	temp_y=0;
	put_dot4(x0,y0,temp_x,temp_y,mode);
	do {
	if (fxy>=0) {
		delta_x+=distant_a;
		if (delta_x>=circle_r) {
			temp_x+=incx;
			delta_x-=circle_r;
			if (temp_x+1!=distant_a)
				put_dot4(x0,y0,temp_x,temp_y,mode);
		}
		fxy-=abs(fx);
		fx+=2;
		if (fx<0 || fx>=3) continue;
		incy=-incy;
		fy=-fy+2;
		fxy=-fxy;
	} else {
		delta_y+=distant_b;
		if (delta_y>=circle_r) {
			delta_y-=circle_r;
			temp_y+=incy;
			if ((temp_y==1 || temp_y==2) && dot_start==0) {
				put_dot4(x0,y0,distant_a,temp_y,mode);
			} else {
				dot_start=1;
				put_dot4(x0,y0,temp_x,temp_y,mode);
			}
		}
		fxy=fxy+abs(fy);
		fy+=2;
		if (fy<0 || fy>2) continue;
		incx=-incx;
		fx=-fx+2;
		fxy=-fxy;
	}
	} while (temp_x);
	if (mode) {
		for (i=0;i<ScreenHeight;i++) {
			if (circle_buf[i]>=0) {
				for (j=0;j<circle_buf[i]*2+1;j++) PutPixelx(x0-circle_buf[i]+j,i);
			}
		}
	}
}

/**
 * @brief 绯荤粺璋冪敤锛氳緭鍑哄崟涓瓧绗?
 */
void c_putchar()
{
	get_val();
	cout((byte)a1);
	update_lcd_0();
}

/**
 * @brief 瑙ｆ瀽 printf/sprintf 鏍煎紡瀛楃涓?
 * 
 * 瑙ｆ瀽鏍煎紡璇存槑绗︿腑鐨勫搴﹀拰瀵归綈鏍囧織銆?
 * 鏀寔鐨勬牸寮忥細
 * - %nd: 鍙冲榻愶紝n 浣嶅搴?
 * - %-nd: 宸﹀榻愶紝n 浣嶅搴?
 * - %0nd: 鍓嶅闆跺～鍏咃紝n 浣嶅搴?
 * 
 * @param s 鏍煎紡瀛楃涓插綋鍓嶄綅缃?
 * @param digit 杩斿洖瀹藉害鍊?
 * @param flag 杩斿洖瀵归綈鏍囧織锛?x80=宸﹀榻愶紝0x40=鍓嶅闆讹級
 * @return a32 鎸囧悜鏍煎紡瀛楃鐨勬柊浣嶇疆
 */
a32 fenxi_fmt(a32 s,int *digit,int *flag)
{
	byte c;
	int have_0,have_fu,total_wei;

	have_0=0;
	have_fu=0;
	total_wei=0;
	for (;;) {
		c=lRamRead(s++);
		if (c=='0') have_0=1;       /* 鍓嶅闆舵爣蹇?*/
		else if (c=='-') have_fu=1; /* 宸﹀榻愭爣蹇?*/
		else if (c>'0' && c<='9') {
			total_wei=c-'0';
			for (;;) {
				c=lRamRead(s++);
				if (c>='0' && c<='9') {
					total_wei=total_wei*10+c-'0';
				} else {
					s--;
					break;
				}
			}
		} else {
			s--;
			break;
		}
	}
	*digit=total_wei;
	if (total_wei) {
		if (have_fu) *flag=0x80;  /* 宸﹀榻?*/
		else if (have_0) *flag=0x40;  /* 鍓嶅闆?*/
	} else *flag=0;
	return s;
}

/**
 * @brief 绯荤粺璋冪敤锛氭牸寮忓寲杈撳嚭 (printf)
 * 
 * 鏀寔鏍煎紡锛?
 * - %d: 鏁存暟
 * - %f: 娴偣鏁?
 * - %c: 瀛楃
 * - %s: 瀛楃涓?
 * - %%: 鐧惧垎鍙?
 */
void c_printf()
{
	a32 fmt_str,str2;
	byte c;
	int digit,flag=0;
	
	get_val();
	eval_top-=(byte)(a1<<2);
	func_x=eval_top;
	if (RamBits>16) fmt_str=*(int32_t *)(lRam+eval_stack+eval_top)&0xffffff;
	else fmt_str=*(word *)(lRam+eval_stack+eval_top);
	for (;;) {
		c=lRamRead(fmt_str++);
		if (c==0) break;
		if (c=='%') {
			fmt_str=fenxi_fmt(fmt_str,&digit,&flag);
			c=lRamRead(fmt_str++);
			if (c==0) break;
			if (c=='d') printint(digit,flag);
			else if (c=='f') printfloat();
			else if (c=='%') cout(c);
			else if (c=='c') {
				next_arg();
				cout((byte)a1);
			} else if (c=='s') {
				next_arg();
				if (RamBits>16) str2=a1&0xffffff;
				else str2=(word)a1;
				for (;;) {
					c=lRamRead(str2++);
					if (c==0) break;
					if (c<128) cout(c);
					else {
						if (scr_x+1>=curr_CPR) cout(0x20);
						cout(c);
						c=lRamRead(str2++);
						if (c==0) break;
						cout(c);
					}
				}
			} else cout(c);
		} else if (c<128) {cout(c);
		} else {
			if (scr_x+1>=curr_CPR) cout(0x20);
			cout(c);
			c=lRamRead(fmt_str++);
			if (c==0) break;
			cout(c);
		}
	}
	if(verbose_mode) {
		return;
	}
	else {
		update_lcd_0();
	}
}

void c_strcpy()
{
	a32 t1,t2;
	int i;
	get_val2();
	get_val();
	if (RamBits>16) {
		t1=a1&0xffffff;
		t2=a3&0xffffff;
	} else {
		t1=(word)a1;
		t2=(word)a3;
	}
	for (i=0;;i++) if (lRamRead(t2+i)==0) break;
	i++;
	lmemcpy(t1,t2,i,2,1);
}

void c_strlen()
{
	a32 t;
	get_val();
	if (RamBits>16) t=a1&0xffffff;
	else t=(word)a1;
	for (a1=0;;a1++) if (lRamRead(t+a1)==0) break;
	put_val();
}

void setscreen(int mode)
{
	if (mode) {
		scr_mode=1;
		curr_CPR=((ScreenWidth-2)/6)&0xfe;
		curr_RPS=(ScreenHeight-1)/13;
		small_left=(ScreenWidth-curr_CPR*6)/2;
		small_up=(ScreenHeight-(curr_RPS*13-1))/2;
		small_down=ScreenHeight-(curr_RPS*13-1)-small_up;
	} else {
		scr_mode=0;
		curr_CPR=ScreenWidth/8;
		curr_RPS=ScreenHeight/16;
	}
	scr_x=0;scr_y=0;scr_off=0;
	memset(lRam+TextBuffer,0,curr_CPR*curr_RPS);
}

void c_setscreen()
{
	get_val();
	setscreen(a1&0xff);
}

void c_updatelcd()
{
	get_val();
	line_mode=a1;
	update_lcd_0();
	line_mode=0;
}

void c_writeblock()
{
	a32 data;
	word x,y,width,height;
	get_val();
	if (RamBits>16) data=a1&0xffffff;
	else data=(word)a1;
	get_val();
	no_buf=a1&0x40;
	negative=a1&0x20;
	lcmd=a1&0xf;
	get_val();
	height=(word)a1;
	get_val();
	width=(word)a1;
	get_val();
	y=(word)a1;
	get_val();
	x=(word)a1;
	write_comm(x,y,width,height,lRam+data);
	if (no_buf) LavaNeedRefresh();
}

void scroll_to_lcd()
{
	memcpy(BmpData,BmpData+SCROLL_CON,LCD_WIDTH*LCD_HEIGHT);
	LavaNeedRefresh();
}

void c_textout()
{
	byte t,c;
	word font_x,font_y;
	a32 addr;
	get_val();
	no_buf=a1&0x40;
	negative=a1&0x20;
	lcmd=a1&0xf;
	t=(byte)a1;
	get_val();
	if (RamBits>16) addr=a1&0xffffff;
	else addr=(word)a1;
	get_val();
	font_y=(word)a1;
	get_val();
	font_x=(word)a1;
	if ((t&0x80)==0) {
		for (;;) {
			if (font_x>=ScreenWidth) break;
			c=lRamRead(addr++);
			if (c==0) break;
			if (c<128) {
				font_6x12(font_x,font_y,c);
				font_x+=6;
			} else {
				t=lRamRead(addr++);
				font_12x12(font_x,font_y,c,t);
				font_x+=12;
			}
		}
	} else {
		for (;;) {
			if (font_x>=ScreenWidth) break;
			c=lRamRead(addr++);
			if (c==0) break;
			if (c<128) {
				font_8x16(font_x,font_y,c);
				font_x+=8;
			} else {
				t=lRamRead(addr++);
				font_16x16(font_x,font_y,c,t);
				font_x+=16;
			}
		}
	}
	if (no_buf) LavaNeedRefresh();
}

void c_block()
{
	block_comm();
	block_draw();
	if (no_buf) LavaNeedRefresh();
}

void c_rectangle()
{
	block_comm();
	square_draw();
	if (no_buf) LavaNeedRefresh();
}

void c_clearscreen()
{
	int i;

	if (graph_mode==1) {
		for (i=0;i<ScreenHeight;i++) {
			memset(BmpData+SCROLL_CON+i*LCD_WIDTH,0,ScreenWidth);
		}
	} else {
		for (i=0;i<ScreenHeight;i++) {
			memset(BmpData+SCROLL_CON+i*LCD_WIDTH,bgcolor,ScreenWidth);
		}
	}
}

void c_abs()
{
	get_val();
	if (a1<0) a1=0-a1;
	put_val();
}

void c_rand()
{
	a1=seed*0x15a4e35+1;
	seed=a1;
	a1=(a1>>16)&0x7fff;
	put_val();
}

void c_srand()
{
	get_val();
	seed=a1;
}

void c_locate()
{
	byte t;
	get_val();
	t=(byte)a1;
	if (t>=curr_CPR) t=curr_CPR-1;
	scr_x=t;
	get_val();
	t=(byte)a1;
	if (t>=curr_RPS) t=curr_RPS-1;
	scr_y=t;
	scr_off=scr_y*curr_CPR+scr_x;
}

void c_point()
{
	get_val();
	no_buf=(a1&0x40)^0x40;
	lcmd=a1&3;
	get_val();
	yy=(word)a1;
	get_val();
	xx=(word)a1;
	put_dot();
	if (no_buf) LavaNeedRefresh();
}

void c_getpoint()
{
	get_val();
	yy=(word)a1;
	get_val();
	xx=(word)a1;
	no_buf=0x40;
	a1=get_dot();
	put_val();
}

void c_line()
{
	word delta_x,delta_y,distance,tt,xerr,yerr;
	word t;
	int incy;
	block_comm();
	no_buf^=0x40;
	if (x0==x1) {
		vline();
		if (no_buf) LavaNeedRefresh();
		return;
	}
	if (Y0==Y1) {
		if (hline_check()) {
			hline();
			if (no_buf) LavaNeedRefresh();
		}
		return;
	}
	if (x1<x0) {
		t=x0;
		x0=x1;
		x1=t;
		t=Y0;
		Y0=Y1;
		Y1=t;
	}
	delta_x=x1-x0;
	delta_y=abs(Y1-Y0);
	if (Y1>Y0) incy=1;
	else incy=-1;
	distance=(delta_x>delta_y)?delta_x:delta_y;
	tt=0;
	xerr=0;
	yerr=0;
	xx=x0;
	yy=Y0;
	for (;;) {
		put_dot();
		xerr+=delta_x;
		yerr+=delta_y;
		if (xerr>=distance) {
			xerr-=distance;
			xx++;
		}
		if (yerr>=distance) {
			yerr-=distance;
			yy+=incy;
		}
		tt++;
		if (distance<tt) break;
	}
	if (no_buf) LavaNeedRefresh();
}

void c_box()
{
	byte t;
	get_val();
	lcmd=a1&3;
	no_buf=0x40;
	get_val();
	t=(byte)a1;
	get_val();
	Y1=(word)a1;
	get_val();
	x1=(word)a1;
	get_val();
	Y0=(word)a1;
	get_val();
	x0=(word)a1;
	if (t) block_draw();
	else square_draw();
	if (no_buf) LavaNeedRefresh();
}

void c_circle()
{
	word mode,r,x,y;
	get_val();
	no_buf=(a1&0x40)^0x40;
	lcmd=a1&3;
	get_val();
	mode=(word)a1;
	get_val();
	r=(word)a1;
	get_val();
	y=(word)a1;
	get_val();
	x=(word)a1;
	Ellipsex(x,y,r,r,mode);
	if (no_buf) LavaNeedRefresh();
}

void c_ellipse()
{
	word mode,ra,rb,x,y;
	get_val();
	no_buf=(a1&0x40)^0x40;
	lcmd=a1&3;
	get_val();
	mode=(word)a1;
	get_val();
	rb=(word)a1;
	get_val();
	ra=(word)a1;
	get_val();
	y=(word)a1;
	get_val();
	x=(word)a1;
	Ellipsex(x,y,ra,rb,mode);
	if (no_buf) LavaNeedRefresh();
}

void c_beep()
{
	;
}

void c_isalnum()
{
	get_val();
	a1=isalnum(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isalpha()
{
	get_val();
	a1=isalpha(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_iscntrl()
{
	get_val();
	a1=iscntrl(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isdigit()
{
	get_val();
	a1=isdigit(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isgraph()
{
	get_val();
	a1=isgraph(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_islower()
{
	get_val();
	a1=islower(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isprint()
{
	get_val();
	a1=isprint(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_ispunct()
{
	get_val();
	a1=ispunct(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isspace()
{
	get_val();
	a1=isspace(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isupper()
{
	get_val();
	a1=isupper(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_isxdigit()
{
	get_val();
	a1=isxdigit(a1);
	if (a1) a1=LTRUE;
	put_val();
}

void c_strcat()
{
	a32 t1,t2;
	byte c;
	get_val2();
	get_val();
	if (RamBits>16) {
		t1=a1&0xffffff;
		t2=a3&0xffffff;
	} else {
		t1=(word)a1;
		t2=(word)a3;
	}
	for (;;) {
		if (lRamRead(t1)==0) break;
		t1++;
	}
	for (;;) {
		c=lRamRead(t2++);
		lRamWrite(t1++,c);
		if (c==0) break;
	}
}

void c_strchr()
{
	byte *p;
	a32 t1;
	byte t2;
	get_val2();
	get_val();
	if (RamBits>16) t1=a1&0xffffff;
	else t1=(word)a1;
	t2=(byte)a3;
	p=(byte*)strchr((char*)lRam+t1,t2);
	if (p==NULL) a1=0;
	else a1=p-lRam;
	put_val();
}

void c_strcmp()
{
	a32 t1,t2;
	int t;
	get_val2();
	get_val();
	if (RamBits>16) {
		t1=a1&0xffffff;
		t2=a3&0xffffff;
	} else {
		t1=(word)a1;
		t2=(word)a3;
	}
	t=strcmp((char*)lRam+t1,(char*)lRam+t2);
	if (t==0) a1=0;
	else if (t>0) a1=1;
	else a1=-1;
	put_val();
}

void c_strstr()
{
	byte *p;
	a32 t1,t2;
	get_val2();
	get_val();
	if (RamBits>16) {
		t1=a1&0xffffff;
		t2=a3&0xffffff;
	} else {
		t1=(word)a1;
		t2=(word)a3;
	}
	p=(byte*)strstr((char*)lRam+t1,(char*)lRam+t2);
	if (p==NULL) a1=0;
	else a1=p-lRam;
	put_val();
}

void c_tolower()
{
	byte c;
	get_val();
	c=(byte)a1;
	a1=tolower(c);
	put_val();
}

void c_toupper()
{
	byte c;
	get_val();
	c=(byte)a1;
	a1=toupper(c);
	put_val();
}

void c_memset()
{
	a32 len;
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val2();
	get_val();
	if (RamBits>16) a1&=0xffffff;
	else a1&=0xffff;
	if (len==0) return;
	memset(lRam+a1,(word)a3,len);
}

void c_memcpy()
{
	a32 len;
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val2();
	get_val();
	if (RamBits>16) {
		a1&=0xffffff;
		a3&=0xffffff;
	} else {
		a1&=0xffff;
		a3&=0xffff;
	}
	if (len==0) return;
	lmemcpy(a1,a3,len,6,7);
}

void c_sprintf()
{
	a32 str1,fmt_str,str2;
	byte c;
	char num[20];
	int i,digit,flag=0,real_digit;

	get_val();
	eval_top-=(byte)(a1<<2);
	func_x=eval_top;
	if (RamBits>16) str1=*(int32_t *)(lRam+eval_stack+eval_top)&0xffffff;
	else str1=*(word *)(lRam+eval_stack+eval_top);
	next_arg();
	if (RamBits>16) fmt_str=a1&0xffffff;
	else fmt_str=(word)a1;
	for (;;) {
		c=lRamRead(fmt_str++);
		if (c==0) break;
		if (c=='%') {
			fmt_str=fenxi_fmt(fmt_str,&digit,&flag);
			c=lRamRead(fmt_str++);
			if (c==0) break;
			if (c=='d') {
				next_arg();
				sprintf(num,"%d",a1);
				real_digit=strlen(num);
				if (digit==0 || real_digit>=digit) {
					for (i=0;;i++) {
						if (num[i]) lRamWrite(str1++,num[i]);
						else break;
					}
				} else {
					if (flag==0x80) {
						for (i=0;;i++) {
							if (num[i]) lRamWrite(str1++,num[i]);
							else break;
						}
						for (i=0;i<digit-real_digit;i++) {
							lRamWrite(str1++,' ');
						}
					} else if (flag==0x40) {
						for (i=0;i<digit-real_digit;i++) {
							lRamWrite(str1++,'0');
						}
						for (i=0;;i++) {
							if (num[i]) lRamWrite(str1++,num[i]);
							else break;
						}
					} else {
						for (i=0;i<digit-real_digit;i++) {
							lRamWrite(str1++,' ');
						}
						for (i=0;;i++) {
							if (num[i]) lRamWrite(str1++,num[i]);
							else break;
						}
					}
				}
			} else if (c=='f') {
				int flag;
				next_arg();
				if (((a1>>23)&0xff)==0xff) {
					strcpy(num,"error");
				} else
					sprintf(num,"%g",i2f(a1));
				flag=0;
				for (i=0;;i++) {
					if (num[i]=='e' && i) flag=1;
					if (flag) flag++;
					if (flag==4) continue; //杞崲x.xxxxxe+0yy涓簒.xxxxxe+yy
					if (num[i]) lRamWrite(str1++,num[i]);
					else break;
				}
			} else if (c=='%') lRamWrite(str1++,c);
			else if (c=='c') {
				next_arg();
				lRamWrite(str1++,(byte)a1);
			} else if (c=='s') {
				next_arg();
				if (RamBits>16) str2=a1&0xffffff;
				else str2=(word)a1;
				for (;;) {
					c=lRamRead(str2++);
					if (c==0) break;
					lRamWrite(str1++,c);
				}
			} else lRamWrite(str1++,c);
		} else {
			lRamWrite(str1++,c);
		}
	}
	lRamWrite(str1,0);
}

void c_memmove()
{
	a32 len;
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val2();
	get_val();
	if (RamBits>16) {
		a1&=0xffffff;
		a3&=0xffffff;
	} else {
		a1&=0xffff;
		a3&=0xffff;
	}
	if (len==0) return;
	memmove(lRam+a1,lRam+a3,len);
}

void c_crc16()
{
	a32 t1,t2;
	byte c1,c2,x;
	get_val2();
	get_val();
	if (RamBits>16) {
		t1=a1&0xffffff;
		t2=a3&0xffffff;
	} else {
		t1=(word)a1;
		t2=(word)a3;
	}
	c1=0;c2=0;
	while (t2--) {
		x=c2^lRamRead(t1++);
		c2=crc2[x]^c1;
		c1=crc1[x];
	}
	a1=c1+(c2<<8);
	put_val();
}

void c_jiami()
{
	a32 str1,str2,len;
	int i;
	byte c;
	get_val();
	if (RamBits>16) str2=a1&0xffffff;
	else str2=(word)a1;
	get_val2();
	get_val();
	if (RamBits>16) str1=a1&0xffffff;
	else str1=(word)a1;
	if (RamBits>16) len=a3&0xffffff;
	else len=(word)a3;
	i=0;
	while (len--) {
		c=lRamRead(str2+i++);
		if (c==0) {
			c=lRamRead(str2);
			i=1;
		}
		lRam[str1]^=c;
		str1++;
	}
}

void c_xdraw()
{
	byte t;
	byte tb[320];
	int i,j;
	get_val();
	t=(byte)a1;
	if (graph_mode==1) {
		if (t==0) {
			j=0;
			for (i=0;i<ScreenHeight;i++) {
				memcpy(BmpData+SCROLL_CON+j,BmpData+SCROLL_CON+j+1,ScreenWidth-1);
				BmpData[SCROLL_CON+j+ScreenWidth-1]=0;
				j+=LCD_WIDTH;
			}
		} else if (t==1) {
			j=0;
			for (i=0;i<ScreenHeight;i++) {
				memmove(BmpData+SCROLL_CON+j+1,BmpData+SCROLL_CON+j,ScreenWidth-1);
				BmpData[SCROLL_CON+j]=0;
				j+=LCD_WIDTH;
			}
		} else if (t==2) {
			memcpy(BmpData+SCROLL_CON,BmpData+SCROLL_CON+LCD_WIDTH,LCD_WIDTH*(ScreenHeight-1));
			memset(BmpData+SCROLL_CON+LCD_WIDTH*(ScreenHeight-1),0,LCD_WIDTH);
		} else if (t==3) {
			memmove(BmpData+SCROLL_CON+LCD_WIDTH,BmpData+SCROLL_CON,LCD_WIDTH*(ScreenHeight-1));
			memset(BmpData+SCROLL_CON,0,LCD_WIDTH);
		} else if (t==4) {
			for (i=0;i<ScreenHeight;i++)
				for (j=0;j<ScreenWidth/2;j++) {
					t=BmpData[SCROLL_CON+i*LCD_WIDTH+j];
					BmpData[SCROLL_CON+i*LCD_WIDTH+j]=BmpData[SCROLL_CON+i*LCD_WIDTH+ScreenWidth-1-j];
					BmpData[SCROLL_CON+i*LCD_WIDTH+ScreenWidth-1-j]=t;
				}
		} else if (t==5) {
			for (i=0;i<ScreenHeight/2;i++) {
				memcpy(tb,BmpData+SCROLL_CON+i*LCD_WIDTH,ScreenWidth);
				memcpy(BmpData+SCROLL_CON+i*LCD_WIDTH,BmpData+SCROLL_CON+(ScreenHeight-1-i)*LCD_WIDTH,ScreenWidth);
				memcpy(BmpData+SCROLL_CON+(ScreenHeight-1-i)*LCD_WIDTH,tb,ScreenWidth);
			}
		} else if (t==6) {
			memcpy(BmpData+SCROLL_CON,BmpData,LCD_WIDTH*LCD_HEIGHT);
		}
	} else {
		if (t==0) {
			j=0;
			for (i=0;i<ScreenHeight;i++) {
				memcpy(BmpData+SCROLL_CON+j,BmpData+SCROLL_CON+j+1,ScreenWidth-1);
				BmpData[SCROLL_CON+j+ScreenWidth-1]=(byte)bgcolor;
				j+=LCD_WIDTH;
			}
		} else if (t==1) {
			j=0;
			for (i=0;i<ScreenHeight;i++) {
				memmove(BmpData+SCROLL_CON+j+1,BmpData+SCROLL_CON+j,ScreenWidth-1);
				BmpData[SCROLL_CON+j]=(byte)bgcolor;
				j+=LCD_WIDTH;
			}
		} else if (t==2) {
			memcpy(BmpData+SCROLL_CON,BmpData+SCROLL_CON+LCD_WIDTH,LCD_WIDTH*(ScreenHeight-1));
			memset(BmpData+SCROLL_CON+LCD_WIDTH*(ScreenHeight-1),bgcolor,LCD_WIDTH);
		} else if (t==3) {
			memmove(BmpData+SCROLL_CON+LCD_WIDTH,BmpData+SCROLL_CON,LCD_WIDTH*(ScreenHeight-1));
			memset(BmpData+SCROLL_CON,bgcolor,LCD_WIDTH);
		} else if (t==4) {
			for (i=0;i<ScreenHeight;i++)
				for (j=0;j<ScreenWidth/2;j++) {
					t=BmpData[SCROLL_CON+i*LCD_WIDTH+j];
					BmpData[SCROLL_CON+i*LCD_WIDTH+j]=BmpData[SCROLL_CON+i*LCD_WIDTH+ScreenWidth-1-j];
					BmpData[SCROLL_CON+i*LCD_WIDTH+ScreenWidth-1-j]=t;
				}
		} else if (t==5) {
			for (i=0;i<ScreenHeight/2;i++) {
				memcpy(tb,BmpData+SCROLL_CON+i*LCD_WIDTH,ScreenWidth);
				memcpy(BmpData+SCROLL_CON+i*LCD_WIDTH,BmpData+SCROLL_CON+(ScreenHeight-1-i)*LCD_WIDTH,ScreenWidth);
				memcpy(BmpData+SCROLL_CON+(ScreenHeight-1-i)*LCD_WIDTH,tb,ScreenWidth);
			}
		} else if (t==6) {
			memcpy(BmpData+SCROLL_CON,BmpData,LCD_WIDTH*LCD_HEIGHT);
		}
	}
}

void c_getblock()
{
	word width,height;
	int i,j,temp;
	byte t;

	get_val2();
	get_val();
	no_buf=a1&0x40;
	get_val();
	height=(word)a1;
	get_val();
	if (graph_mode==1)
		width=(word)a1>>3;
	else if (graph_mode==4)
		width=(word)(a1&0xfff8)>>1; //浣垮搴︽槸8鐨勬暣鏁板€?
	else
		width=(word)a1;
	get_val();
	yy=(word)a1;
	if (yy >= ScreenHeight) {
		temp = 0x10000 - yy;
		if (height <= temp) return; //鍏ㄥ湪鐢婚潰澶?
		height -= temp;
		a3 += temp * width;
		yy = 0;
	}
	get_val();
	if (graph_mode==8) xx=(word)a1;
	else xx=(word)(a1&0xfff8); //浣縳x鏄?鐨勬暣鏁板€?
	if (xx >= LCD_WIDTH) return;
	if (width==0 || height==0) return; //瀹归敊
	ByteAddr();
	if (RamBits>16) a3&=0xffffff;
	else a3&=0xffff;
	if (graph_mode==1) {
		for (i=0;i<height;i++) {
			for (j=0;j<width;j++) {
				t=0;
				if (BmpData[m1l++]) t|=0x80;
				if (BmpData[m1l++]) t|=0x40;
				if (BmpData[m1l++]) t|=0x20;
				if (BmpData[m1l++]) t|=0x10;
				if (BmpData[m1l++]) t|=0x8;
				if (BmpData[m1l++]) t|=0x4;
				if (BmpData[m1l++]) t|=0x2;
				if (BmpData[m1l++]) t|=0x1;
				lRamWrite(a3++,t);
			}
			m1l+=LCD_WIDTH-width*8;
			if (RamBits>16) a3&=0xffffff;
			else a3&=0xffff;
		}
	} else if (graph_mode==4) {
		for (i=0;i<height;i++) {
			for (j=0;j<width;j++) {
				t=(BmpData[m1l++]&0xf)<<4;
				t|=BmpData[m1l++]&0xf;
				lRamWrite(a3++,t);
			}
			m1l+=LCD_WIDTH-width*2;
			if (RamBits>16) a3&=0xffffff;
			else a3&=0xffff;
		}
	} else {
		for (i=0;i<height;i++) {
			for (j=0;j<width;j++) {
				lRamWrite(a3++,BmpData[m1l++]);
			}
			m1l+=LCD_WIDTH-width;
			if (RamBits>16) a3&=0xffffff;
			else a3&=0xffff;
		}
	}
}

void c_sin()
{
	get_val();
	a1=(a1&0xffff)%360;
	if (a1<90) a1=sin90[a1];
	else if (a1<180) a1=sin90[180-a1];
	else if (a1<270) a1=0-sin90[a1-180];
	else a1=0-sin90[360-a1];
	put_val();
}

void c_cos()
{
	get_val();
	a1=(a1&0xffff)%360;
	if (a1>=270) a1-=270;
	else a1+=90;
	if (a1<90) a1=sin90[a1];
	else if (a1<180) a1=sin90[180-a1];
	else if (a1<270) a1=0-sin90[a1-180];
	else a1=0-sin90[360-a1];
	put_val();
}

void c_fill()
{
	get_val();
	get_val();
	get_val();
}

void c_setgraphmode()
{
	int i,t;
	t=graph_mode;
	get_val();
	a1&=0xff;
	if (a1==1 || a1==4 || a1==8) {
		if (graph_mode!=(word)a1) {
			if (NEED_REFRESH_ANY) {
				//鎹㈣皟鑹叉澘蹇呴』鍒峰睆锛屽惁鍒欐棫鏁版嵁+鏂拌皟鑹叉澘浼氶棯灞?
				HardwareRefresh();
			}
			if (a1==4) {bgcolor=0;fgcolor=15;}
			else if (a1==8) {bgcolor=0;fgcolor=255;}
			if ((word)a1==1) {
				for (i=0;i<ScreenHeight;i++) {
					memset(BmpData+i*LCD_WIDTH,0,ScreenWidth);
				}
			} else {
				for (i=0;i<ScreenHeight;i++) {
					memset(BmpData+i*LCD_WIDTH,bgcolor,ScreenWidth);
				}
			}
			graph_mode=(word)a1;
			SetPalette();
		}
		a1=t;
	} else if (a1==0) a1=t;
	else a1=0;
	put_val();
}

void c_setbgcolor()
{
	get_val();
	if (graph_mode==8) bgcolor=a1&0xff;
	else bgcolor=a1&0xf;
}

void c_setfgcolor()
{
	get_val();
	if (graph_mode==8) fgcolor=a1&0xff;
	else fgcolor=a1&0xf;
}

void c_fade()
{
	int i;
	byte t,fa;
	byte *src,*obj;

	get_val();
	if (graph_mode==1) return;
	fa=(a1&0xf)^0xf;
	src=(byte *)BmpData+SCROLL_CON;
	obj=(byte *)BmpData;
	i=LCD_WIDTH*ScreenHeight;
	while (i) {
		t=*src++;
		*obj++=(t<fa)?fa:t;
		i--;
	}
	LavaNeedRefresh();
}

void c_math()
{
	float t;

	get_val();
	switch (a1) {
	case 0: //GetVertion
		a1=0x100;
		break;
	case 7: //sin
		get_val();
		memcpy(&t,&a1,4);
		t=(float)sin(t);
		memcpy(&a1,&t,4);
		break;
	case 8: //cos
		get_val();
		memcpy(&t,&a1,4);
		t=(float)cos(t);
		memcpy(&a1,&t,4);
		break;
	case 9: //tan
		get_val();
		memcpy(&t,&a1,4);
		t=(float)tan(t);
		memcpy(&a1,&t,4);
		break;
	case 10: //asin
		get_val();
		memcpy(&t,&a1,4);
		t=(float)asin(t);
		memcpy(&a1,&t,4);
		break;
	case 11: //acos
		get_val();
		memcpy(&t,&a1,4);
		t=(float)acos(t);
		memcpy(&a1,&t,4);
		break;
	case 12: //atan
		get_val();
		memcpy(&t,&a1,4);
		t=(float)atan(t);
		memcpy(&a1,&t,4);
		break;
	case 13: //sqrt
		get_val();
		memcpy(&t,&a1,4);
		t=(float)sqrt(t);
		memcpy(&a1,&t,4);
		break;
	case 14: //exp
		get_val();
		memcpy(&t,&a1,4);
		t=(float)exp(t);
		memcpy(&a1,&t,4);
		break;
	case 15: //log
		get_val();
		memcpy(&t,&a1,4);
		t=(float)log(t);
		memcpy(&a1,&t,4);
		break;
	case 19: //abs
		get_val();
		memcpy(&t,&a1,4);
		if (t<0) t=-t;
		memcpy(&a1,&t,4);
		break;
	default:
		a1=0;
	}
	put_val();
}

//////////////////////////////

/**
 * @brief 绯荤粺璋冪敤锛氱瓑寰呭苟鑾峰彇鎸夐敭
 * 
 * 闃诲绛夊緟鐢ㄦ埛鎸変笅鎸夐敭锛岃繑鍥炴寜閿爜銆?
 * 鍦ㄧ瓑寰呰繃绋嬩腑浼氬畾鏈熷埛鏂板睆骞曘€?
 */
void c_getchar()
{
	if (NEED_REFRESH_SYN_DELAY) {
		HardwareRefresh();
	}
	while (lav_key<128) {
		/* 绛夐敭鏃舵寜涓嬩簡鍍忕礌闂撮殭鍒囨崲閿篃搴旇閲嶆柊鍒峰睆 */
		if (NEED_REFRESH_SYN_DELAY) {
			HardwareRefresh();
		}
		Sleep_os(1);
	}
	a1=lav_key&0x7f;
	lav_key&=0x7f;
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤锛氶潪闃诲妫€娴嬫寜閿?
 * 
 * 妫€娴嬫槸鍚︽湁鎸夐敭鎸変笅锛屼笉闃诲銆?
 * 杩斿洖 0 琛ㄧず鏃犳寜閿紝鍚﹀垯杩斿洖鎸夐敭鐮併€?
 */
void c_inkey()
{
	if (lav_key<128) a1=0;
	else {
		a1=lav_key&0x7f;
		lav_key&=0x7f;
	}
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤锛氭娴嬬壒瀹氭寜閿姸鎬?
 * 
 * @param a1 鎸夐敭鐮侊紙<128 妫€娴嬬壒瀹氶敭锛?=128 妫€娴嬩换鎰忛敭锛?
 * @return a1 LTRUE 琛ㄧず鎸夐敭鎸変笅锛孡FALSE 琛ㄧず鏈寜涓?
 */
void c_checkkey()
{
	byte k;
	int i;
	get_val();
	k=(byte)a1;
	a1=LFALSE;
	if (k<128) {
		/* 妫€娴嬬壒瀹氭寜閿?*/
		k=c_keyid(k);
		if (k && (cur_keyb[k])) a1=LTRUE;
	} else {
		/* 妫€娴嬩换鎰忔寜閿?*/
		for (i=0;i<sizeof(cur_keyb);i++) {
			if (cur_keyb[i]) {
				k=c_keyval((byte)i);
				if (k) {
					a1=k;
					break;
				}
			}
		}
	}
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤锛氶噴鏀炬寜閿?
 * 
 * 娓呴櫎鐗瑰畾鎸夐敭鎴栨墍鏈夋寜閿殑鎸変笅鐘舵€併€?
 * 
 * @param a1 鎸夐敭鐮侊紙<128 閲婃斁鐗瑰畾閿紝>=128 閲婃斁鎵€鏈夐敭锛?
 */
void c_releasekey()
{
	byte k,t;
	int i;
	get_val();
	k=(byte)a1;
	t=k;
	if (k<128) {
		/* 閲婃斁鐗瑰畾鎸夐敭 */
		k=c_keyid(k);
		if (k) {
			cur_keyb[k]=0;
			if ((t|0x80)==lav_key) lav_key=t;
		}
	} else {
		/* 閲婃斁鎵€鏈夋寜閿?*/
		lav_key=0;
		for (i=0;i<sizeof(cur_keyb);i++) cur_keyb[i]=0;
	}
}

/**
 * @brief 绯荤粺璋冪敤锛氳幏鍙栧崟璇?
 */
void c_getword()
{
	get_val();
	c_getchar();
}

/**
 * @brief 绯荤粺璋冪敤锛氬欢鏃?
 * 
 * @param a1 寤舵椂鏃堕棿锛堝崟浣嶏細姣锛?
 */
void c_delay()
{
	byte t;

	get_val();
	delay=(a1&0x7fff)*256/1000;
	t=GetMillisecond_os();
	if (NEED_REFRESH_SYN_DELAY) {
		HardwareRefresh();
	}
	while (delay>0 && !force_exit_lav) {
		byte sub=GetMillisecond_os()-t;
		if (sub) {
			t = t + sub;
			delay -= sub;
		}
	}
}

/**
 * @brief 绯荤粺璋冪敤锛氳幏鍙栨绉掓暟
 */
void c_getms()
{
	if (NEED_REFRESH_SYN_DELAY) {
		HardwareRefresh();
	}
	a1=GetMillisecond_os();
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤锛氳幏鍙栫郴缁熸椂闂?
 * 
 * 灏嗗綋鍓嶆椂闂村啓鍏ユ寚瀹氬唴瀛樺湴鍧€銆?
 * 鏃堕棿鏍煎紡锛氬勾(2瀛楄妭)銆佹湀銆佹棩銆佹椂銆佸垎銆佺銆佹槦鏈?
 */
void c_gettime()
{
	if (NEED_REFRESH_SYN_DELAY) {
		HardwareRefresh();
	}
	get_val();
	if (RamBits>16) a1&=0xffffff;
	else a1&=0xffff;
	GetLocalTime_os();
	lRam[a1]=s_year;
	lRam[a1+1]=s_year>>8;
	lRam[a1+2]=s_month;
	lRam[a1+3]=s_day;
	lRam[a1+4]=s_hour;
	lRam[a1+5]=s_min;
	lRam[a1+6]=s_sec;
	lRam[a1+7]=s_week;
}

/**
 * @brief 绯荤粺璋冪敤锛氳缃郴缁熸椂闂?
 * 
 * 浠庢寚瀹氬唴瀛樺湴鍧€璇诲彇鏃堕棿骞惰缃郴缁熸椂閽熴€?
 */
void c_settime()
{
	get_val();
	if (RamBits>16) a1&=0xffffff;
	else a1&=0xffff;
	s_year=lRam[a1]+(lRam[a1+1]<<8);
	s_month=lRam[a1+2];
	s_day=lRam[a1+3];
	s_hour=lRam[a1+4];
	s_min=lRam[a1+5];
	s_sec=lRam[a1+6];
	s_week=lRam[a1+7];
	SetLocalTime_os();
}

/**
 * @brief 绯荤粺璋冪敤锛氭墽琛屽閮ㄧ▼搴?(exec)
 * 
 * 鍔犺浇骞舵墽琛屽彟涓€涓?.lav 绋嬪簭銆?
 * 褰撳墠绋嬪簭涓婁笅鏂囪淇濆瓨鍒颁换鍔℃爤锛屽瓙绋嬪簭閫€鍑哄悗鎭㈠鎵ц銆?
 */
void c_exec()
{
	byte *lav;
	char *p;
	long set;

	get_val();
	set=a1;
	get_val2();
	get_exe_name();
	a1=-1;
	if (!FileName[0] || (task_lev==0 && RamBits==16)) { //16浣嶅皬RAM鏃犳硶鍔犺浇鎵цlav绋嬪簭
		put_val();
		return;
	}
	if (task_lev && (task[task_lev].attrib&0x80)) {
		put_val();
		return;
	}
	//iprintf("exec %s\n",FileName);
	lav=TaskOpen(FileName);
	if (!lav) {
		put_val();
		return;
	}
	task[task_lev+1].attrib=set;
	task[task_lev].local_bp=local_bp;
	task[task_lev].local_sp=local_sp;
	task[task_lev].eval_top=eval_top;
	task[task_lev].string_ptr=string_ptr;
	task[task_lev].lRam=lRam;
	task[task_lev].lPC=lPC;
	//task[task_lev].curr_file=curr_file;
	//task[task_lev].first_file=first_file;
	//task[task_lev].list_set=list_set;
	task[task_lev].RamBits=RamBits;
	task[task_lev].graph_mode=graph_mode;
	task[task_lev].bgcolor=bgcolor;
	task[task_lev].fgcolor=fgcolor;
	Save_Palette();
	SaveKeyCode();
	task[task_lev].ScreenWidth=ScreenWidth;
	task[task_lev].ScreenHeight=ScreenHeight;
	task[task_lev].secret=secret;
	strcpy(task[task_lev].CD,CD);
	strcpy(task[task_lev].Root,RootPath);
	//strcpy(lRam+local_sp+CMDLINE,lRam+a3);
	strcpy((char*)lRam+local_sp+CMDLINE,VirtualFullName);
	strcat((char*)lRam+local_sp+CMDLINE," ");
	strcat((char*)lRam+local_sp+CMDLINE,(char*)lRam+a3);
	task[task_lev].pLAVA=pLAVA;

	wait_no_key();
	task_lev++;
	lRam+=local_sp;
	pLAVA=lav;
	SetLavRoot(FileName);
	p=strrchr(FileName,'/');
	if (p) {
		strcpy(p+1,"Config.ini");
	}
	SetKeyCode(FileName);
	lavReset();
	lavReset();
}

void c_getcmdline()
{
	get_val();
	if (RamBits>16) a1&=0xffffff;
	else a1&=0xffff;
	strcpy((char*)lRam+a1,(char*)lRam+CMDLINE);
}

void FlmDecode()
{
	a32 src,obj,end_src;
	int len,type,i;
	byte t,t2;

	get_vals();
	if (RamBits>16) src=a1&0xffffff;
	else src=(word)a1;
	if (RamBits>16) obj=a3&0xffffff;
	else obj=(word)a3;
	len=lRamRead2(src)&0xffff;
	type=(len>>13)&7;
	len&=0x1fff;
	end_src=src+len;
	src+=2;
	if (type==0) lmemcpy(obj,src,len-2,6,7);
	else if (type==1) {
		for (;;) {
			if (src>=end_src) break;
			len=lRamRead(src++);
			if (len<64) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++) lRamWrite(obj++,0);
			} else if (len<128) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++) lRamWrite(obj++,0xff);
			} else if (len<192) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++)
					lRamWrite(obj++,lRamRead(src++));
			} else {
				len&=0x3f;
				if (!len) len=64;
				t=lRamRead(src++);
				for (i=0;i<len;i++)
					lRamWrite(obj++,t);
			}
		}
	} else if (type==2) {
		for (;;) {
			if (src>=end_src) break;
			len=lRamRead(src++);
			if (len<64) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++) obj++;
			} else if (len<128) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++) {
					t2=lRamRead(obj)+0xff;
					lRamWrite(obj++,t2);
				}
			} else if (len<192) {
				len&=0x3f;
				if (!len) len=64;
				for (i=0;i<len;i++) {
					t2=lRamRead(obj)+lRamRead(src++);
					lRamWrite(obj++,t2);
				}
			} else {
				len&=0x3f;
				if (!len) len=64;
				t=lRamRead(src++);
				for (i=0;i<len;i++) {
					t2=t+lRamRead(obj);
					lRamWrite(obj++,t2);
				}
			}
		}
	}
}

void PY2GB()
{
	a32 src,obj;

	get_vals();
	if (RamBits>16) src=a1&0xffffff;
	else src=(word)a1;
	if (RamBits>16) obj=a3&0xffffff;
	else obj=(word)a3;
	get_val();
	a1=GetGBCodeByPY(a1,lRam+src,lRam+obj);
}

/**
 * @brief 绯荤粺璋冪敤锛氶€氱敤绯荤粺鎺ュ彛
 * 
 * 鎻愪緵澶氱绯荤粺鍔熻兘鐨勭粺涓€鍏ュ彛锛?
 * - 0: GetPID - 鑾峰彇杩涚▼ ID
 * - 1: SetBrightness - 璁剧疆浜害
 * - 2: GetBrightness - 鑾峰彇浜害
 * - 3-11: 涓插彛閫氫俊鐩稿叧
 * - 12: RamRead - 璇诲彇 RAM
 * - 13-14: 纾佺洏鎿嶄綔
 * - 15: FlmDecode - FLM 瑙ｇ爜
 * - 20: PY2GB - 鎷奸煶杞眽瀛?
 * - 29: FindFileEx - 鎵╁睍鏂囦欢鏌ユ壘
 * - 30: GetFileNumEx - 鎵╁睍鏂囦欢璁℃暟
 * - 31: GetTickCount - 鑾峰彇鏃堕挓婊寸瓟
 * - 32: PeekMessage - 鑾峰彇瑙︽懜娑堟伅
 * - 33: GetFileAttributes - 鑾峰彇鏂囦欢灞炴€?
 * - 34: GetNanoSeconds - 鑾峰彇绾崇鏃堕棿
 */
void c_system()
{
	get_val();
	switch (a1) {
	case 0: /* GetPID */
		a1=0;
		break;
	case 1: /* SetBrightness */
		get_val();
		break;
	case 2: /* GetBrightness */
		a1=0;
		break;
	case 3: /* ComOpen */
	case 4: /* ComClose */
	case 5: /* ComWaitReady */
		break;
	case 6: /* ComSetTimer */
		get_val();
		break;
	case 7: /* ComGetc */
		break;
	case 8: /* ComPutc */
		get_val();
		break;
	case 9: /* ComRead */
	case 10: /* ComWrite */
	case 11: /* ComXor */
		get_vals();
		break;
	case 12: /* RamRead */
		get_val();
		get_vals();
		break;
	case 13: /* DiskReclaim */
	case 14: /* DiskCheck */
		break;
	case 15: /* FlmDecode - 瑙ｇ爜 FLM 鍘嬬缉鏍煎紡 */
		FlmDecode();
		break;
	case 20: /* PY2GB - 鎷奸煶杞眽瀛?*/
		PY2GB();
		break;
	case 29: /* FindFileEx */
		sys_findfile_ex();
		break;
	case 30:
		sys_getfilenum_ex();
		break;
	case 31: /* GetTickCount */
		if (NEED_REFRESH_SYN_DELAY) {
			HardwareRefresh();
		}
		a1=GetTickCount_os();
		break;
	case 32: /* PeekMessage - 鑾峰彇瑙︽懜娑堟伅 */
		get_vals();
		if (RamBits>16) a1&=0xffffff;
		else a1&=0xffff;
		if (RamBits>16 && lRam[a1]==1) {
			GetTouch((struct TOUCH*)(lRam+a1));
			a1=-1;
		} else {
			a1=0;
		}
		break;
	case 33: /* GetFileAttributes */
		sys_GetFileAttributes();
		break;
	case 34: /* GetNanoSeconds */
		if (NEED_REFRESH_SYN_DELAY) {
			HardwareRefresh();
		}
		a1=GetNanoSeconds_os();
		break;
	default:
		a1=0;
	}
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤锛氳缃皟鑹叉澘
 * 
 * 璁剧疆鎸囧畾鑼冨洿鐨勮皟鑹叉澘棰滆壊銆?
 * 
 * @param addr 棰滆壊鏁版嵁鍦板潃锛堟瘡涓鑹?3 瀛楄妭锛歊, G, B锛?
 * @param a1 璧峰璋冭壊鏉跨储寮?
 * @param a3 棰滆壊鏁伴噺
 */
void c_setpalette()
{
	a32 addr;

	get_val();
	if (RamBits>16) addr=a1&0xffffff;
	else addr=a1&0xffff;
	get_vals();
	a1&=0xff;       /* 璧峰绱㈠紩 */
	a3&=0x7fff;     /* 棰滆壊鏁伴噺 */
	if (a1+a3>256) a3=256-a1;
	lav_setpalette((byte)a1,a3,lRam+addr);
	a1=a3;
	put_val();
}

/**
 * @brief 绯荤粺璋冪敤瀛楄妭鐮佹寚浠ゅ垎鍙戣〃锛堟寚浠ょ爜 0x80-0xFF锛?
 * 
 * 褰撳瓧鑺傜爜鏈€楂樹綅涓?1 鏃讹紝浣跨敤姝よ〃鍒嗗彂绯荤粺璋冪敤銆?
 */
CODES codes2[]={
	c_putchar,     /* 0x80: 杈撳嚭瀛楃 */
	c_getchar,     /* 0x81: 鑾峰彇瀛楃 */
	c_printf,      /* 0x82: 鏍煎紡鍖栬緭鍑?*/
	c_strcpy,      /* 0x83: 瀛楃涓插鍒?*/
	c_strlen,      /* 0x84: 瀛楃涓查暱搴?*/
	c_setscreen,   /* 0x85: 璁剧疆灞忓箷妯″紡 */
	c_updatelcd,   /* 0x86: 鏇存柊 LCD 鏄剧ず */
	c_delay,       /* 0x87: 寤舵椂 */
	c_writeblock,  /* 0x88: 鍐欏叆鍥惧舰鍧?*/
	scroll_to_lcd, /* 0x89: 婊氬姩鍒?LCD */
	c_textout,     /* 0x8A: 鏂囨湰杈撳嚭 */
	c_block,       /* 0x8B: 濉厖鐭╁舰 */
	c_rectangle,   /* 0x8C: 鐭╁舰杈规 */
	c_exit,        /* 0x8D: 閫€鍑虹▼搴?*/
	c_clearscreen, /* 0x8E: 娓呭睆 */
	c_abs,         /* 0x8F: 缁濆鍊?*/
	c_rand,        /* 0x90: 闅忔満鏁?*/
	c_srand,       /* 0x91: 璁剧疆闅忔満绉嶅瓙 */
	c_locate,      /* 0x92: 瀹氫綅鍏夋爣 */
	c_inkey,       /* 0x93: 妫€娴嬫寜閿?*/
	c_point,       /* 0x94: 鐢荤偣 */
	c_getpoint,    /* 0x95: 鍙栫偣 */
	c_line,        /* 0x96: 鐢荤嚎 */
	c_box,         /* 0x97: 鐢荤煩褰?*/
	c_circle,      /* 0x98: 鐢诲渾 */
	c_ellipse,     /* 0x99: 鐢绘き鍦?*/
	c_beep,        /* 0x9A: 铚傞福锛堝崰浣嶏級 */
	c_isalnum,     /* 0x9B: 瀛楃鍒嗙被 */
	c_isalpha,     /* 0x9C: 瀛楁瘝鍒ゆ柇 */
	c_iscntrl,     /* 0x9D: 鎺у埗瀛楃鍒ゆ柇 */
	c_isdigit,     /* 0x9E: 鏁板瓧鍒ゆ柇 */
	c_isgraph,     /* 0x9F: 鍥惧舰瀛楃鍒ゆ柇 */
	c_islower,     /* 0xA0: 灏忓啓瀛楁瘝鍒ゆ柇 */
	c_isprint,     /* 0xA1: 鍙墦鍗板瓧绗﹀垽鏂?*/
	c_ispunct,     /* 0xA2: 鏍囩偣绗﹀彿鍒ゆ柇 */
	c_isspace,     /* 0xA3: 绌虹櫧瀛楃鍒ゆ柇 */
	c_isupper,     /* 0xA4: 澶у啓瀛楁瘝鍒ゆ柇 */
	c_isxdigit,    /* 0xA5: 鍗佸叚杩涘埗鏁板瓧鍒ゆ柇 */
	c_strcat,      /* 0xA6: 瀛楃涓茶繛鎺?*/
	c_strchr,      /* 0xA7: 鏌ユ壘瀛楃 */
	c_strcmp,      /* 0xA8: 瀛楃涓叉瘮杈?*/
	c_strstr,      /* 0xA9: 鏌ユ壘瀛愪覆 */
	c_tolower,     /* 0xAA: 杞皬鍐?*/
	c_toupper,     /* 0xAB: 杞ぇ鍐?*/
	c_memset,      /* 0xAC: 鍐呭瓨濉厖 */
	c_memcpy,      /* 0xAD: 鍐呭瓨澶嶅埗 */
	c_fopen,       /* 0xAE: 鎵撳紑鏂囦欢 */
	c_fclose,      /* 0xAF: 鍏抽棴鏂囦欢 */
	c_fread,       /* 0xB0: 璇绘枃浠?*/
	c_fwrite,      /* 0xB1: 鍐欐枃浠?*/
	c_fseek,       /* 0xB2: 鏂囦欢瀹氫綅 */
	c_ftell,       /* 0xB3: 鑾峰彇鏂囦欢浣嶇疆 */
	c_feof,        /* 0xB4: 鏂囦欢缁撴潫鍒ゆ柇 */
	c_rewind,      /* 0xB5: 鏂囦欢鍥炵粫 */
	c_getc,        /* 0xB6: 璇诲瓧绗?*/
	c_putc,        /* 0xB7: 鍐欏瓧绗?*/
	c_sprintf,     /* 0xB8: 鏍煎紡鍖栧瓧绗︿覆 */
	c_makedir,     /* 0xB9: 鍒涘缓鐩綍 */
	c_deletefile,  /* 0xBA: 鍒犻櫎鏂囦欢 */
	c_getms,       /* 0xBB: 鑾峰彇姣 */
	c_checkkey,    /* 0xBC: 妫€娴嬫寜閿姸鎬?*/
	c_memmove,     /* 0xBD: 鍐呭瓨绉诲姩 */
	c_crc16,       /* 0xBE: CRC16 鏍￠獙 */
	c_jiami,       /* 0xBF: 鍔犲瘑 */
	c_chdir,       /* 0xC0: 鏀瑰彉鐩綍 */
	c_filelist,    /* 0xC1: 鏂囦欢鍒楄〃 */
	c_gettime,     /* 0xC2: 鑾峰彇鏃堕棿 */
	c_settime,     /* 0xC3: 璁剧疆鏃堕棿 */
	c_getword,     /* 0xC4: 鑾峰彇鍗曡瘝 */
	c_xdraw,       /* 0xC5: 鐗规畩缁樺浘 */
	c_releasekey,  /* 0xC6: 閲婃斁鎸夐敭 */
	c_getblock,    /* 0xC7: 鑾峰彇鍥惧舰鍧?*/
	c_sin,         /* 0xC8: 姝ｅ鸡鍑芥暟 */
	c_cos,         /* 0xC9: 浣欏鸡鍑芥暟 */
	c_fill,        /* 0xCA: 濉厖锛堝崰浣嶏級 */
	c_setgraphmode,/* 0xCB: 璁剧疆鍥惧舰妯″紡 */
	c_setbgcolor,  /* 0xCC: 璁剧疆鑳屾櫙鑹?*/
	c_setfgcolor,  /* 0xCD: 璁剧疆鍓嶆櫙鑹?*/
	c_setlist,     /* 0xCE: 璁剧疆鍒楄〃 */
	c_fade,        /* 0xCF: 娣″叆娣″嚭 */
	c_exec,        /* 0xD0: 鎵ц绋嬪簭 */
	c_findfile,    /* 0xD1: 鏌ユ壘鏂囦欢 */
	c_getfilenum,  /* 0xD2: 鑾峰彇鏂囦欢鏁?*/
	c_system,      /* 0xD3: 绯荤粺璋冪敤 */
	c_math,        /* 0xD4: 鏁板鍑芥暟 */
	c_setpalette,  /* 0xD5: 璁剧疆璋冭壊鏉?*/
	c_getcmdline   /* 0xD6: 鑾峰彇鍛戒护琛?*/
};

/**
 * @brief LavaX 铏氭嫙鏈轰富寰幆
 * 
 * 杩欐槸铏氭嫙鏈虹殑鏍稿績鎵ц鍑芥暟锛?
 * 1. 鍒濆鍖?Shell 绋嬪簭
 * 2. 璁剧疆鍛戒护琛屽弬鏁?
 * 3. 杩涘叆瀛楄妭鐮佹墽琛屽惊鐜?
 * 
 * 瀛楄妭鐮佹墽琛屾祦绋嬶細
 * - 璇诲彇涓€涓瓧鑺備綔涓烘寚浠ょ爜
 * - 濡傛灉鎸囦护鐮?< 0x80锛屼娇鐢?codes[] 鍒嗗彂琛?
 * - 濡傛灉鎸囦护鐮?>= 0x80锛屼娇鐢?codes2[] 鍒嗗彂琛?
 * - 璋冪敤瀵瑰簲鐨勫鐞嗗嚱鏁版墽琛屾寚浠?
 * - 寰幆鐩村埌 force_exit_lav 琚缃?
 */
void main_loop()
{
	int t;
	CODES code;

	/* 鍒濆鍖栧苟鍔犺浇 Shell 绋嬪簭 */
	pLAVA=(byte*)shell_init();
	
	/* 妫€鏌ユ槸鍚︽垚鍔熷姞杞?LavaX 绋嬪簭 */
	if (!pLAVA) {
		mylog("Error: Failed to load LavaX program, exiting.\n");
		return;
	}

	/* 鍒濆鍖栫▼搴忚矾寰勫拰鍛戒护琛屽弬鏁?*/
	strcpy(VirtualFullName, lavFilePath);
	
	/* CMDLINE 鍙娇鐢ㄦ枃浠跺悕锛屼笉浣跨敤瀹屾暣璺緞 */
	{
		char *p, *cmdline_start;
		p = strrchr(lavFilePath, '/');
		if (p) {
			cmdline_start = p + 1;
		} else {
			cmdline_start = lavFilePath;
		}
		strcpy((char*)lRam+CMDLINE, cmdline_start);
	}
	if (lavProgArgs[0] != '\0') {
		/* 鍙傛暟涔熷彧浣跨敤鏈€鍚庝竴閮ㄥ垎锛堝幓鎺夎矾寰勫墠缂€锛?*/
		char *arg_start;
		arg_start = strrchr(lavProgArgs, '/');
		if (arg_start) {
			arg_start = arg_start + 1;
		} else {
			arg_start = lavProgArgs;
		}
		strcat((char*)lRam+CMDLINE, " ");
		strcat((char*)lRam+CMDLINE, arg_start);
	}
	mylog("[DEBUG] CMDLINE: %s\n", (char*)lRam+CMDLINE);

	/* 閲嶇疆铏氭嫙鏈虹姸鎬?*/
	lavReset();
	
	/* 瀛楄妭鐮佹墽琛屼富寰幆 */
	for (;;) {
		/* 妫€鏌ラ€€鍑烘爣蹇?*/
		if (force_exit_lav) return;
		
		/* 鑾峰彇鎸囦护鐮?*/
		t=getcode();
		/* 鏍规嵁鏈€楂樹綅閫夋嫨鍒嗗彂琛?*/
		if (t&0x80) {
			/* 绯荤粺璋冪敤鎸囦护 (0x80-0xFF) */
			code=codes2[t&0x7f];
			(*code)();
		} else {
			/* 鍩虹鎸囦护 (0x00-0x7F) */
			code=codes[t];
			(*code)();
		}
	}
}


