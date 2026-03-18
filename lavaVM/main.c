#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "base.h"
#include "type.h"
#include <string.h>
#include <SDL2/SDL.h>

#ifdef _WIN32
#undef main
#include <windows.h>
#include <direct.h>
#define getcwd _getcwd
#else
#include <unistd.h>
#endif

#ifdef _WIN32
#define NO_SCALE_TEXTURE ((ScreenWidth <= 240 && ScreenHeight < 240))
#else
#define NO_SCALE_TEXTURE ((ScreenWidth <= 160 && ScreenHeight <= 160))
#endif
#define IS_XBOX_CONTROLLER (controllerType == SDL_CONTROLLER_TYPE_XBOX360 || controllerType == SDL_CONTROLLER_TYPE_XBOXONE)

extern byte *ram_base;
extern byte use_grid;
extern int ScreenWidth,ScreenHeight;

extern unsigned char lav_font[];
extern void main_loop();
extern FILE* fopen_gb(char* filename, char* mode);
extern int utf8_to_gb(char* utf8, char* gb);
extern void DmaRefresh(SDL_Surface* gScreenSurface);
extern void gui_init(SDL_Renderer *sdlRenderer, int width, int height);
extern void gui_render(SDL_Renderer *sdlRenderer);
extern int gui_finger(SDL_Event* e);
void Adjust_Window(int width,int height,int force);

byte *lav_fonts;
static unsigned int vk = 0xffff;

//local_ram和lavax_ram必须4字节对齐，否则在arm上可能跑崩溃
static u32 local_ram[LCD_WIDTH*LCD_HEIGHT/4];
static u32 lavax_ram[MY_DATA_SIZE/4]; //1MB

SDL_Surface* gScreenSurface = NULL;
SDL_Surface* gScreenSurfaceFull = NULL;
SDL_Surface* gCurrSurface = NULL;
static SDL_Window* sdlWindow;
static SDL_Renderer* sdlRenderer;
static SDL_GameController* gGameController = NULL;
static int windowWidth, windowHeight;
static volatile int can_refresh = 1;
static SDL_GameControllerType controllerType;
/*static volatile*/ int need_refresh = 1;
int refresh_mode = REFRESH_MODE_ASYN;
//int refresh_mode = REFRESH_MODE_SYN_DELAY;
int force_exit_lav = 0;
int single_program_mode = 0;  // 单程序模式：命令行指定.lav文件时退出lvm2
int io_debug = 0;
static int show_keymap = 0;
static int need_rotate_270 = 0;
static int is_fullscreen = 1;  // 默认全屏模式

#ifdef _WIN32
static int sys_width=320;
static int sys_height=240;
#endif

char ExePath[260];

static int fps_st = 0, show_fps = 0;
static int fps_need_frames_curr, fps_frames_curr;

// 单元测试模式相关全局变量
static int unit_test_mode = 0;        // 是否为单元测试模式
static char unit_test_dir[260] = "";  // 测试目录
char unit_test_func[256] = ""; // 测试函数名
static unsigned int unit_test_start_tick = 0; // 测试开始时间（毫秒）
static int fps_need_frames, fps_frames;

static byte mesCHAR[][8] = {
	{0x38,0x4c,0xc6,0xc6,0xc6,0x64,0x38,0x00}, //0
	{0x18,0x38,0x18,0x18,0x18,0x18,0x7e,0x00}, //1
	{0x7c,0xc6,0x0e,0x3c,0x78,0xe0,0xfe,0x00}, //2
	{0x7e,0x0c,0x18,0x3c,0x06,0xc6,0x7c,0x00}, //3
	{0x1c,0x3c,0x6c,0xcc,0xfe,0x0c,0x0c,0x00}, //4
	{0xfc,0xc0,0xfc,0x06,0x06,0xc6,0x7c,0x00}, //5
	{0x3c,0x60,0xc0,0xfc,0xc6,0xc6,0x7c,0x00}, //6
	{0xfe,0xc6,0x0c,0x18,0x30,0x30,0x30,0x00}, //7
	{0x7c,0xc6,0xc6,0x7c,0xc6,0xc6,0x7c,0x00}, //8
	{0x7c,0xc6,0xc6,0x7e,0x06,0x0c,0x78,0x00}, //9
	{0x00,0x30,0x30,0x00,0x30,0x30,0x00,0}, //:
	{0x00,0x00,0x00,0x00,0x30,0x30,0x00,0}, //.
	{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0}, //
	{0x00,0x00,0x00,0xff,0x00,0x00,0x00,0}, //-
	{0x02,0x04,0x08,0x10,0x20,0x40,0x80,0}, // /
	{0x0c,0x0c,0x18,0x10,0x00,0x60,0x60,0}, //!
	{0x3c,0x42,0x99,0xa1,0xa1,0x99,0x42,0x3c},
	{0x38,0x6c,0xc6,0xc6,0xfe,0xc6,0xc6,0x00}, //A
	{0xfc,0xc6,0xc6,0xfc,0xc6,0xc6,0xfc,0x00}, //B
	{0x3c,0x66,0xc0,0xc0,0xc0,0x66,0x3c,0x00}, //C
	{0xf8,0xcc,0xc6,0xc6,0xc6,0xcc,0xf8,0x00}, //D
	{0xfe,0xc0,0xc0,0xfc,0xc0,0xc0,0xfe,0x00}, //E
	{0xfe,0xc0,0xc0,0xfc,0xc0,0xc0,0xc0,0x00}, //F
	{0x3e,0x60,0xc0,0xce,0xc6,0x66,0x3e,0x00}, //G
	{0xc6,0xc6,0xc6,0xfe,0xc6,0xc6,0xc6,0x00}, //H
	{0x7e,0x18,0x18,0x18,0x18,0x18,0x7e,0x00}, //I
	{0x1e,0x06,0x06,0x06,0xc6,0xc6,0x7c,0x00}, //J
	{0xc6,0xcc,0xd8,0xf0,0xf8,0xdc,0xce,0x00}, //K
	{0x60,0x60,0x60,0x60,0x60,0x60,0x7e,0x00}, //L
	{0xc6,0xee,0xfe,0xfe,0xd6,0xc6,0xc6,0x00}, //M
	{0xc6,0xe6,0xf6,0xfe,0xde,0xce,0xc6,0x00}, //N
	{0x7c,0xc6,0xc6,0xc6,0xc6,0xc6,0x7c,0x00}, //O
	{0xfc,0xc6,0xc6,0xc6,0xfc,0xc0,0xc0,0x00}, //P
	{0x7c,0xc6,0xc6,0xc6,0xde,0xcc,0x7a,0x00}, //Q
	{0xfc,0xc6,0xc6,0xce,0xf8,0xdc,0xce,0x00}, //R
	{0x78,0xcc,0xc0,0x7c,0x06,0xc6,0x7c,0x00}, //S
	{0x7e,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, //T
	{0xc6,0xc6,0xc6,0xc6,0xc6,0xc6,0x7c,0x00}, //U
	{0xc6,0xc6,0xc6,0xee,0x7c,0x38,0x10,0x00}, //V
	{0xc6,0xc6,0xd6,0xfe,0xfe,0xee,0xc6,0x00}, //W
	{0xc6,0xee,0x7c,0x38,0x7c,0xee,0xc6,0x00}, //X
	{0x66,0x66,0x66,0x3c,0x18,0x18,0x18,0x00}, //Y
	{0xfe,0x0e,0x1c,0x38,0x70,0xe0,0xfe,0x00}, //Z
	{0x18,0x18,0x18,0xff,0xff,0x18,0x18,0x18}, //+
        {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xff} // _
        };

static void mesDrawChar(byte* g, int pad, int c, int color, int bkcolor)
{
	int i, j, mask;
	int transparent = (bkcolor == -1);

	// Convert lowercase to uppercase
	if (c >= 'a' && c <= 'z') {
		c = c - 'a' + 'A';
	}
	switch (c) {
	case '.':c = 0x3b;break;
	case ' ':c = 0x3c;break;
	case '-':c = 0x3d;break;
	case '_':c = 0x5c;break;  // 0x5c = 92, 92-'0'=44，索引 44 是下划线
case '!':c = 0x3f;break;
	case '/':c = 0x3e;break;
	case '+':c = 0x5b;break;  // 0x5b = 91, 91-'0'=43，索引 43 是 + 号
	}
	c -= '0';
	for (i = 0;i < 8;i++) {
		mask = 0x80;
		for (j = 0;j < 8;j++) {
			if (mesCHAR[c][i] & mask)
				*(PIXEL_TYPE*)g = color;
			else if (!transparent)
				*(PIXEL_TYPE*)g = bkcolor;
			g+=PIXEL_SIZE;
			mask >>= 1;
		}
		g += pad - 8 * PIXEL_SIZE;
	}
}

static void mesDrawString(byte* g, int pad, char* s, int color, int bkcolor)
{
	while (*s) {
		mesDrawChar(g, pad, *s, color, bkcolor);
		g += 8 * PIXEL_SIZE;
		s++;
	}
}

static void draw_keymap_sdl()
{
	byte* g;
	int x, y, i, j;
	// Centered panel: wider for better readability
	int box_w = 235, box_h = 140;
	int box_x = (LCD_WIDTH - box_w) / 2;
	int box_y = (LCD_HEIGHT - box_h) / 2;
	// Four columns: key1, action1, key2, action2
	char* keymap[][4] = {
		{"Arrows", "D-Pad", "Tab/PgUp", "L1"},
		{"L/Space", "A", "BS/PgDn", "R1"},
		{"K/LCtrl", "B", "L1+SEL", "FPS"},
		{"P/LShift", "X", "R1+SEL", "Grid"},
		{"O/LAlt", "Y", "Select", "Menu"},
		{"5/RCtrl", "SEL", "6/Enter", "Start"},
		{"SEL+START", "Exit", "Alt+Ent", "Full"},
		{NULL, NULL, NULL, NULL}
	};
	
	// Draw semi-transparent background with alpha blending (50% transparency)
	for (y = box_y; y < box_y + box_h; y++) {
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + box_x * PIXEL_SIZE;
		for (x = 0; x < box_w; x++) {
#if PIXEL_SIZE == 1
			*g = 0;
#elif PIXEL_SIZE == 2
			// Alpha blend: 50% dark gray overlay on existing pixels
			// RGB565: extract R,G,B, blend, recombine
			{
				PIXEL_TYPE dst = *(PIXEL_TYPE*)g;
				PIXEL_TYPE src = 0x1082; // Dark blue-gray (R=8, G=16, B=4)
				int r = (((src >> 11) & 0x1F) + ((dst >> 11) & 0x1F)) / 2;
				int g2 = (((src >> 5) & 0x3F) + ((dst >> 5) & 0x3F)) / 2;
				int b = ((src & 0x1F) + (dst & 0x1F)) / 2;
				*(PIXEL_TYPE*)g = (r << 11) | (g2 << 5) | b;
			}
#else
			// 32-bit: simple 50% blend with dark overlay
			*(PIXEL_TYPE*)g = ((*(PIXEL_TYPE*)g & 0xFEFEFEFE) >> 1) | 0x20202020;
#endif
			g += PIXEL_SIZE;
		}
	}
	
	// Border
	for (x = 0; x < box_w; x++) {
		g = (byte*)gCurrSurface->pixels + box_y * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
		g = (byte*)gCurrSurface->pixels + (box_y + box_h - 1) * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
	}
	for (y = 0; y < box_h; y++) {
		g = (byte*)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch + box_x * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
		g = (byte*)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch + (box_x + box_w - 1) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
	}
	
	// Title (transparent background: -1)
	g = (byte*)gCurrSurface->pixels + (box_y + 8) * gCurrSurface->pitch + (box_x + (box_w - 88) / 2) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "Key Mapping", 0xffff, -1);
	
	// Separator line
	for (j = 2; j < box_w - 2; j++) {
		g = (byte*)gCurrSurface->pixels + (box_y + 18) * gCurrSurface->pitch + (box_x + j) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
		*(PIXEL_TYPE*)g = 0x7e0;
#else
		*(PIXEL_TYPE*)g = 0xffff;
#endif
	}
	
	// Center vertical separator (extend to footer separator line)
	for (j = 19; j < box_h - 27; j++) {
		g = (byte*)gCurrSurface->pixels + (box_y + j) * gCurrSurface->pitch + (box_x + box_w / 2) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
		*(PIXEL_TYPE*)g = 0x7e0;
#else
		*(PIXEL_TYPE*)g = 0xffff;
#endif
	}
	
	// Key mappings - four columns (two groups), transparent background
	y = box_y + 23;
	for (i = 0; keymap[i][0]; i++) {
		// Column 1: key
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + (box_x + 6) * PIXEL_SIZE;
		mesDrawString(g, gCurrSurface->pitch, keymap[i][0], 0xffe0, -1);
		// Column 2: action
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + (box_x + 72) * PIXEL_SIZE;
		mesDrawString(g, gCurrSurface->pitch, keymap[i][1], 0xffff, -1);
		// Column 3: key
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + (box_x + box_w / 2 + 6) * PIXEL_SIZE;
		mesDrawString(g, gCurrSurface->pitch, keymap[i][2], 0xffe0, -1);
		// Column 4: action
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + (box_x + box_w / 2 + 72) * PIXEL_SIZE;
		mesDrawString(g, gCurrSurface->pitch, keymap[i][3], 0xffff, -1);
		y += 12;
	}

	// Footer separator line (above F1 hint)
	for (j = 2; j < box_w - 2; j++) {
		g = (byte*)gCurrSurface->pixels + (box_y + box_h - 28) * gCurrSurface->pitch + (box_x + j) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
		*(PIXEL_TYPE*)g = 0x7e0;
#else
		*(PIXEL_TYPE*)g = 0xffff;
#endif
	}

	// Footer: F1 hint
	g = (byte*)gCurrSurface->pixels + (box_y + box_h - 20) * gCurrSurface->pitch + (box_x + (box_w - 64) / 2) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "F1 to hide", 0x7fff, -1);

	// Version info
	g = (byte*)gCurrSurface->pixels + (box_y + box_h - 8) * gCurrSurface->pitch + (box_x + (box_w - 104) / 2) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "lvm2 v0.1 LeeSoft", 0x7bef, -1);
}

static void draw_fps()
{
	char buf[20];
	byte* g;

	sprintf(buf, "%02d/%02d", fps_frames, fps_need_frames);
	g = (byte*)gCurrSurface->pixels + (gCurrSurface->w - strlen(buf) * 8) * PIXEL_SIZE;
	if (ScreenWidth == 160 && ScreenHeight == 80) {
		g += gCurrSurface->pitch * 40;
	}
	else if (ScreenWidth == 240 && ScreenHeight == 160) {
		g += gCurrSurface->pitch * 40 - 40 * PIXEL_SIZE;
	}
#if PIXEL_SIZE == 1
	mesDrawString(g, gCurrSurface->pitch, buf, 240, 254);
#elif PIXEL_SIZE == 2
	mesDrawString(g, gCurrSurface->pitch, buf, 0x7e0, 0);
#else
	mesDrawString(g, gCurrSurface->pitch, buf, 0xffffffff, 0);
#endif
}

// 绘制单元测试信息面板
static void draw_unit_test_info()
{
	if (!unit_test_mode) return;

	byte* g;
	char buf[256];
	char time_buf[16];
	int box_w = 280, box_h = 80;
	// 使用 gCurrSurface 的实际尺寸来计算居中位置
	int surf_w = gCurrSurface ? gCurrSurface->w : LCD_WIDTH;
	int surf_h = gCurrSurface ? gCurrSurface->h : LCD_HEIGHT;
	int box_x = (surf_w - box_w) / 2;
	int box_y = (surf_h - box_h) / 2;
	int x, y;

	// 计算流逝时间
	unsigned int elapsed_ms = SDL_GetTicks() - unit_test_start_tick;
	unsigned int total_sec = elapsed_ms / 1000;
	unsigned int hh = total_sec / 3600;
	unsigned int mm = (total_sec % 3600) / 60;
	unsigned int ss = total_sec % 60;
	sprintf(time_buf, "%02u:%02u:%02u", hh, mm, ss);

	// 绘制半透明背景
	for (y = box_y; y < box_y + box_h; y++) {
		g = (byte*)gCurrSurface->pixels + y * gCurrSurface->pitch + box_x * PIXEL_SIZE;
		for (x = 0; x < box_w; x++) {
#if PIXEL_SIZE == 2
			{
				PIXEL_TYPE dst = *(PIXEL_TYPE*)g;
				PIXEL_TYPE src = 0x1082; // 深蓝色
				int r = (((src >> 11) & 0x1F) + ((dst >> 11) & 0x1F)) / 2;
				int g2 = (((src >> 5) & 0x3F) + ((dst >> 5) & 0x3F)) / 2;
				int b = ((src & 0x1F) + (dst & 0x1F)) / 2;
				*(PIXEL_TYPE*)g = (r << 11) | (g2 << 5) | b;
			}
#elif PIXEL_SIZE == 1
			*g = 0;
#else
			*(PIXEL_TYPE*)g = ((*(PIXEL_TYPE*)g & 0xFEFEFEFE) >> 1) | 0x20202020;
#endif
			g += PIXEL_SIZE;
		}
	}

	// 边框
	for (x = 0; x < box_w; x++) {
		g = (byte*)gCurrSurface->pixels + box_y * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
		g = (byte*)gCurrSurface->pixels + (box_y + box_h - 1) * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
	}
	for (y = 0; y < box_h; y++) {
		g = (byte*)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch + box_x * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
		g = (byte*)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch + (box_x + box_w - 1) * PIXEL_SIZE;
		*(PIXEL_TYPE*)g = 0xffff;
	}

	// 标题 "Unit Test"
	g = (byte*)gCurrSurface->pixels + (box_y + 8) * gCurrSurface->pitch + (box_x + (box_w - 72) / 2) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "Unit Test", 0xffff, -1);

	// 分隔线
	for (x = 2; x < box_w - 2; x++) {
		g = (byte*)gCurrSurface->pixels + (box_y + 18) * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
		*(PIXEL_TYPE*)g = 0x7e0;
#else
		*(PIXEL_TYPE*)g = 0xffff;
#endif
	}

	// 测试函数名
	g = (byte*)gCurrSurface->pixels + (box_y + 26) * gCurrSurface->pitch + (box_x + 10) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "Func:", 0xffe0, -1);
	g = (byte*)gCurrSurface->pixels + (box_y + 26) * gCurrSurface->pitch + (box_x + 50) * PIXEL_SIZE;
	snprintf(buf, sizeof(buf), "%s", unit_test_func);
	buf[30] = '\0'; // 限制长度
	mesDrawString(g, gCurrSurface->pitch, buf, 0xffff, -1);

	// 流逝时间
	g = (byte*)gCurrSurface->pixels + (box_y + 42) * gCurrSurface->pitch + (box_x + 10) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "Time:", 0xffe0, -1);
	g = (byte*)gCurrSurface->pixels + (box_y + 42) * gCurrSurface->pitch + (box_x + 50) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, time_buf, 0x7fff, -1);

	// 测试目录（如果空间允许）
	g = (byte*)gCurrSurface->pixels + (box_y + 58) * gCurrSurface->pitch + (box_x + 10) * PIXEL_SIZE;
	mesDrawString(g, gCurrSurface->pitch, "Dir:", 0xffe0, -1);
	g = (byte*)gCurrSurface->pixels + (box_y + 58) * gCurrSurface->pitch + (box_x + 40) * PIXEL_SIZE;
	snprintf(buf, sizeof(buf), "%s", unit_test_dir);
	buf[28] = '\0'; // 限制长度
	mesDrawString(g, gCurrSurface->pitch, buf, 0x7bef, -1);
}

#ifdef _WIN32

void SetSysWidth(int w)
{
	if (w > 0) {
		sys_width = w;
	}
}

void SetSysHeight(int h)
{
	if (h > 0) {
		sys_height = h;
	}
}

#endif

#ifndef _WIN32
#include <dirent.h>
#include <linux/limits.h>

// 查找目录中第一个.lav文件
static int findFirstLavFile(char* out, const char* dirPath)
{
	DIR* d;
	struct dirent* ent;
	struct stat st;
	char path[PATH_MAX];
	int found = 0;

	d = opendir(dirPath);
	if (!d) return 0;

	while ((ent = readdir(d)) != NULL) {
		// 跳过隐藏文件和当前/上级目录
		if (ent->d_name[0] == '.') continue;

		// 检查是否是.lav文件
		char* ext = strrchr(ent->d_name, '.');
		if (ext && strcmp(ext, ".lav") == 0) {
			snprintf(path, sizeof(path), "%s/%s", dirPath, ent->d_name);
			// 确保是普通文件
			if (stat(path, &st) == 0 && (st.st_mode & S_IFREG)) {
				strcpy(out, path);
				found = 1;
				break;
			}
		}
	}

	closedir(d);
	return found;
}

static int findDir(char* out,char* path,char* dir,int lev,int max_lev)
{
	struct stat st;
	char buf[PATH_MAX];
	DIR* d;
	struct dirent *ent;

	sprintf(buf,"%s/%s",path,dir);
	if (!stat(buf, &st) && (st.st_mode & S_IFDIR)) {
		strcpy(out, path);
		return 1;
	}
	if (lev<max_lev) {
		d=opendir(path);
		if (d) {	
			for (;;) {
				ent=readdir(d);
				if (!ent) {
					break;
				}
				if (ent->d_name[0]=='.') {
					continue;
				}
				sprintf(buf,"%s/%s",path,ent->d_name);
				if (!stat(buf, &st) && (st.st_mode & S_IFDIR) && findDir(out,buf,dir,lev+1,max_lev)) {
					closedir(d);
					return 1;
				}
			}
			closedir(d);
		}
	}
	return 0;
}
#else
#define PATH_MAX 260
static int findFirstLavFile(char* out, const char* dirPath)
{
	// Windows版本暂不支持目录参数
	return 0;
}
#endif

void GetExePath()
{
#ifdef _WIN32
	char* p, * p2 = NULL;

	GetModuleFileName(GetModuleHandle(NULL), ExePath, 260);
	p = ExePath;
	while (*p) {
		if (*p == '\\')
			p2 = p;
		p++;
	}
	*(p2 + 1) = 0;
#else
	struct stat st;
	if (!stat("./LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
		strcpy(ExePath, ".");
	}
	else if (!stat("/mnt/SDCARD/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
		strcpy(ExePath, "/mnt/SDCARD");
	}
	else if (!stat("/media/sdcard/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
		strcpy(ExePath, "/media/sdcard");
	}
	else if (!stat("/mnt/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
		strcpy(ExePath, "/mnt");
	}	
	else if (!stat("/storage/emulated/0/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
		strcpy(ExePath, "/storage/emulated/0");
	}
	else if (findDir(ExePath,"/media","LavaXOS",0,2)) {
	}
	else if (findDir(ExePath,"/","LavaXOS",0,4)) {
	}
	else {
		strcpy(ExePath, "/media/QEMU VVFAT");
	}
#endif
}

#ifndef _WIN32
void SetCurrentDirectory(char* dir)
{
	chdir(dir);
}
#endif

int CheckExitKey()
{
	//return (vk & (NDS_L1 | NDS_R1 | NDS_START)) == 0;
	if (force_exit_lav) {
		force_exit_lav = 0;
		return 1;
	}
	return 0;
}

static byte *LavOpen(FILE *fp)
{
	long filelen;
	byte *lav;
	
	fseek(fp,0,SEEK_END);
	filelen=ftell(fp);
	fseek(fp,0,SEEK_SET);
	lav=malloc(filelen+1);
	if (!lav) {
		dprintf("memory not enough(%ld) for load lav!\n",filelen+1);
		fclose(fp);
		return NULL;
	}

	filelen=fread(lav,1,filelen,fp);
	*(lav+filelen)=0;
	fclose(fp);
	return lav;
}

// 直接用UTF-8路径打开文件（用于命令行参数）
byte *TaskOpenUtf8(char *fname)
{
	FILE *fp;
	long SizeRead;
	byte t[32];

	if ((fp=fopen(fname,"rb"))==NULL) {
		mylog("Can not open %s!\n",fname);
		return NULL;
	}
	fseek(fp,0,SEEK_SET);
	SizeRead=fread(t,1,16,fp);
	if (t[0]=='L' && t[1]=='A' && t[2]=='V' &&
		t[3]==18 && SizeRead==16) {
		return LavOpen(fp);
	} else {
		mylog("Not valid LavaX file %s!\n",fname);
		fclose(fp);
		return NULL;
	}
}

byte *TaskOpen(char *fname)
{
	FILE *fp;
	long SizeRead;
	byte t[32];

	if ((fp=fopen_gb(fname,"rb"))==NULL) {
		mylog("Can not open %s!\n",fname);
		return NULL;
	}
	fseek(fp,0,SEEK_SET);
	SizeRead=fread(t,1,16,fp);
	if (t[0]=='L' && t[1]=='A' && t[2]=='V' &&
		t[3]==18 && SizeRead==16) {
		return LavOpen(fp);
	} else {
		mylog("Not valid LavaX file %s!\n",fname);
		fclose(fp);
		return NULL;
	}
}

// 全局变量：保存命令行传入的.lav文件路径
char lavFilePath[260] = "";
char lavProgArgs[256] = "";  // 额外的命令行参数，传递给 LavaX 程序

// 单元测试模式相关全局变量

byte *shell_init()
{
	filesys_init(); //文件系统初始化
	lRam=VRam;
	task_lev=0;

	// If .lav file path specified via command line (UTF-8 encoded), open directly
	if (lavFilePath[0] != '\0') {
		// Set root directory to .lav file's parent directory
		// so game can find LavaData and other subdirectories
		// Note: RootPath must be GBK encoded, so convert UTF-8 to GBK
		char rootPath[260];
		char rootPathGbk[260];
		char *p;
		strcpy(rootPath, lavFilePath);
		p = strrchr(rootPath, '/');
		if (p) {
			*p = '\0';
			if (io_debug) mylog("[IO] Setting root path (UTF-8): %s\n", rootPath);
			// Convert UTF-8 path to GBK for SetRoot
			utf8_to_gb(rootPath, rootPathGbk);
			if (io_debug) mylog("[IO] Setting root path (GBK): %s\n", rootPathGbk);
			SetRoot(rootPathGbk);
		}
		return TaskOpenUtf8(lavFilePath);
	}
	return TaskOpen("LavaXOS/System/ShellX.sys");
}

static void setScaleQuality(int quality)
{
	static int old_quality = -1;
	if (quality != old_quality) {
		old_quality = quality;
		SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, quality ? "1" : "0");
	}
}

static void set_controler()
{
    int n;
	if (gGameController) {
		SDL_GameControllerClose(gGameController);
		gGameController = 0;
		controllerType = 0;
	}
    n = SDL_NumJoysticks();
    if (n < 1) {
        mylog("Warning: No joysticks connected!\n");
    }
    else {
        int i;
        int id = -1;
        for (i = 0; i < n; i++) {
            if (SDL_IsGameController(i)) {
                id = i;
                break;
            }
            else {
                printf("Joystick %d %s is not game controller\n", i, SDL_JoystickNameForIndex(i));
            }
        }
        if (id < 0) {
            printf("Warning: No game controller connected!\n");
        }
        else {
            gGameController = SDL_GameControllerOpen(id);
            if (gGameController == NULL) {
                printf("Warning: Unable to open game controller! SDL Error: %s\n", SDL_GetError());
            }
			else {
				controllerType = SDL_GameControllerGetType(gGameController);
				mylog("gGameController %d\n", controllerType);
			}
        }
    }
}

static void toggleFullscreen()
{
	if (is_fullscreen) {
		// 切换到窗口模式
		SDL_SetWindowFullscreen(sdlWindow, 0);
		SDL_SetWindowSize(sdlWindow, 640, 480);
		is_fullscreen = 0;
	} else {
		// 切换到全屏模式
		SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_FULLSCREEN_DESKTOP);
		is_fullscreen = 1;
	}
	SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
	// 重新创建全屏surface
	if (gScreenSurfaceFull) {
		SDL_FreeSurface(gScreenSurfaceFull);
		gScreenSurfaceFull = NULL;
	}
}

static void initFullScreen(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    gScreenSurfaceFull = SDL_CreateRGBSurface(0, windowWidth, windowHeight, 8 * PIXEL_SIZE, 0, 0, 0, 0);
    gui_init(sdlRenderer,windowWidth, windowHeight);
}

static void initFullScreen2() {
	int w, h;
	w = h = 0;
	SDL_GetWindowSize(sdlWindow, &w, &h);
	if (w > 0 && h > 0) {
		if (w<h) {
			int t=w;
			w=h;
			h=t;
		}
		initFullScreen(w, h);
	}
}

void initSDL()
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) < 0) {
		mylog("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
		exit(1);
	}
    set_controler();
	atexit(SDL_Quit);

#ifdef _WIN32
	{
		// 获取桌面分辨率
		SDL_DisplayMode dm;
		int desktopWidth = 0, desktopHeight = 0;
		if (SDL_GetDesktopDisplayMode(0, &dm) == 0) {
			desktopWidth = dm.w;
			desktopHeight = dm.h;
		}

		// 如果宽>1024或高>600，使用640x480窗口模式
		if (desktopWidth > 1024 || desktopHeight > 600) {
			windowWidth = 640;
			windowHeight = 480;
			sdlWindow = SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight, SDL_WINDOW_OPENGL);
		}
		else {
			// 否则全屏模式
			FreeConsole(); //全屏状态关闭控制台
			windowWidth = 0;
			windowHeight = 0;
			sdlWindow = SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
			SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
			mylog("Window size %d x %d\n", windowWidth, windowHeight);
		}
	}
#else
	// 获取桌面分辨率
	{
		SDL_DisplayMode dm;
		int desktopWidth = 0, desktopHeight = 0;
		if (SDL_GetDesktopDisplayMode(0, &dm) == 0) {
			desktopWidth = dm.w;
			desktopHeight = dm.h;
		}
		mylog("Desktop size %d x %d\n", desktopWidth, desktopHeight);

		// 如果宽>1024或高>600，使用640x480窗口模式
		if (desktopWidth > 1024 || desktopHeight > 600) {
			windowWidth = 640;
			windowHeight = 480;
			sdlWindow = SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight, SDL_WINDOW_OPENGL);
			if (!sdlWindow) {
				mylog("Couldn't create SDL window: %s\n", SDL_GetError());
				mylog("Trying software rendering...\n");
				sdlWindow = SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight, 0);
			}
			if (!sdlWindow) {
				mylog("Fatal: Couldn't create SDL window at all!\n");
				exit(1);
			}
			mylog("Window mode: %d x %d\n", windowWidth, windowHeight);
		}
		else {
			// 否则全屏模式
			windowWidth = 0;
			windowHeight = 0;
			sdlWindow = SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
			SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
			mylog("Fullscreen mode: %d x %d\n", windowWidth, windowHeight);
			if (windowWidth < windowHeight) {
				int t = windowWidth;
				windowWidth = windowHeight;
				windowHeight = t;
				need_rotate_270 = 1;
			}
		}
	}
#endif
	sdlRenderer = SDL_CreateRenderer(sdlWindow, -1, SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
	if (!sdlRenderer) {
		mylog("Couldn't create SDL renderer: %s\n", SDL_GetError());
	}
	
	gScreenSurface = SDL_CreateRGBSurface(0, LCD_WIDTH, LCD_HEIGHT, 8 * PIXEL_SIZE, 0, 0, 0, 0);
	if (gScreenSurface == NULL) {
		mylog("Couldn't set 320x240x8 video mode: %s\n", SDL_GetError());
		exit(1);
	}
#ifdef _WIN32
	gScreenSurfaceFull = SDL_CreateRGBSurface(0, windowWidth, windowHeight, 8 * PIXEL_SIZE, 0, 0, 0, 0);
#endif
	SDL_ShowCursor(0);
	setScaleQuality(0);
}

static void initWorkDir()
{
	GetExePath();
	printf("root = %s\n", ExePath);
	SetCurrentDirectory(ExePath);
}

static void initSystem()
{
	//initWorkDir();
	initSDL();
}

static int runVm(void* p) {
	main_loop();
	return 0;
}

void clearAllKey()
{
	vk = 0xfff;
}

static void checkKey(SDL_Event *e)
{
	switch (e->type) {
	case SDL_KEYDOWN:
		//mylog("key %d\n",e->key.keysym.sym);
		switch (e->key.keysym.sym) {
		case SDLK_UP:
			vk &= ~NDS_UP;
			break;
		case SDLK_DOWN:
			vk &= ~NDS_DOWN;
			break;
		case SDLK_LEFT:
			vk &= ~NDS_LEFT;
			break;
		case SDLK_RIGHT:
			vk &= ~NDS_RIGHT;
			break;
		case SDLK_l:
		case SDLK_SPACE:
			vk &= ~NDS_A;
			break;
		case SDLK_k:
		case SDLK_LCTRL:
			vk &= ~NDS_B;
			break;
		case SDLK_p:
		case SDLK_LSHIFT:
			vk &= ~NDS_X;
			break;
		case SDLK_o:
		case SDLK_LALT:
			vk &= ~NDS_Y;
			break;
		case SDLK_5:
		case SDLK_RCTRL:
			if ((vk & (NDS_L1 | NDS_R1)) == NDS_R1) {
				use_grid ^= 1;
				need_refresh = 1;
				can_refresh = 1;
				HardwareRefresh();
			} else if ((vk & (NDS_L1 | NDS_R1)) == NDS_L1) {
				show_fps ^= 1;
				need_refresh = 1;
				can_refresh = 1;
				HardwareRefresh();
			}
			vk &= ~NDS_SELECT;
			break;
		case SDLK_6:
		case SDLK_RETURN:
			if ((e->key.keysym.mod & KMOD_ALT) && e->key.keysym.sym == SDLK_RETURN) {
				// ALT+ENTER: toggle fullscreen
				toggleFullscreen();
			} else if ((vk & NDS_SELECT) == 0) {
				// SELECT+START: exit
				force_exit_lav = 1;
			}
			vk &= ~NDS_START;
			break;
		case SDLK_PAGEUP:
		case SDLK_TAB:
			vk &= ~NDS_L1;
			break;
		case SDLK_PAGEDOWN:
		case SDLK_BACKSPACE:
			vk &= ~NDS_R1;
			break;
		case SDLK_ESCAPE:
			force_exit_lav = 1;
			vk &= ~(NDS_L1|NDS_R1|NDS_START);
			break;
		case SDLK_F1:
			show_keymap ^= 1;
			need_refresh = 1;
			can_refresh = 1;  // 确保可以刷新
			HardwareRefresh();  // 强制立即刷新
			break;
		default:
			break;
		}
		break;
	case SDL_KEYUP:
		switch (e->key.keysym.sym) {
		case SDLK_UP:
			vk |= NDS_UP;
			break;
		case SDLK_DOWN:
			vk |= NDS_DOWN;
			break;
		case SDLK_LEFT:
			vk |= NDS_LEFT;
			break;
		case SDLK_RIGHT:
			vk |= NDS_RIGHT;
			break;
		case SDLK_l:
		case SDLK_SPACE:
			vk |= NDS_A;
			break;
		case SDLK_k:
		case SDLK_LCTRL:
			vk |= NDS_B;
			break;
		case SDLK_p:
		case SDLK_LSHIFT:
			vk |= NDS_X;
			break;
		case SDLK_o:
		case SDLK_LALT:
			vk |= NDS_Y;
			break;
		case SDLK_5:
		case SDLK_RCTRL:
			vk |= NDS_SELECT;
			break;
		case SDLK_6:
		case SDLK_RETURN:
			vk |= NDS_START;
			break;
		case SDLK_PAGEUP:
		case SDLK_TAB:
			vk |= NDS_L1;
			break;
		case SDLK_PAGEDOWN:
		case SDLK_BACKSPACE:
			vk |= NDS_R1;
			break;
		case SDLK_ESCAPE:
			vk |= (NDS_L1|NDS_R1|NDS_START);
			break;
		default:
			break;
		}
		break;
	case SDL_CONTROLLERBUTTONDOWN:
		//mylog("button %d\n",e->cbutton.button);
		switch (e->cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			vk &= ~NDS_UP;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			vk &= ~NDS_DOWN;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
			vk &= ~NDS_LEFT;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
			vk &= ~NDS_RIGHT;
			break;
		case SDL_CONTROLLER_BUTTON_A:
			if (IS_XBOX_CONTROLLER) vk &= ~NDS_B;
			else vk &= ~NDS_A;
			break;
		case SDL_CONTROLLER_BUTTON_B:
			if (IS_XBOX_CONTROLLER) vk &= ~NDS_A;
			else vk &= ~NDS_B;
			break;
		case SDL_CONTROLLER_BUTTON_X:
			if (IS_XBOX_CONTROLLER) vk &= ~NDS_Y;
			else vk &= ~NDS_X;
			break;
		case SDL_CONTROLLER_BUTTON_Y:
			if (IS_XBOX_CONTROLLER) vk &= ~NDS_X;
			else vk &= ~NDS_Y;
			break;
		case SDL_CONTROLLER_BUTTON_BACK:
			if ((vk & (NDS_L1 | NDS_R1)) == NDS_R1) {
				use_grid ^= 1;
				need_refresh = 1;
				can_refresh = 1;
				HardwareRefresh();
			} else if ((vk & (NDS_L1 | NDS_R1)) == NDS_L1) {
				show_fps ^= 1;
				need_refresh = 1;
				can_refresh = 1;
				HardwareRefresh();
			}
			vk &= ~NDS_SELECT;
			break;
		case SDL_CONTROLLER_BUTTON_START:
			if ((vk & NDS_SELECT) == 0) {
				// SELECT+START: exit
				force_exit_lav = 1;
			}
			vk &= ~NDS_START;
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
			vk &= ~NDS_L1;
			break;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
			vk &= ~NDS_R1;
			break;
		//default:
			//mylog("button: %x\n", e->jbutton.button);
		}
		break;
	case SDL_CONTROLLERBUTTONUP:
		switch (e->cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			vk |= NDS_UP;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			vk |= NDS_DOWN;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
			vk |= NDS_LEFT;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
			vk |= NDS_RIGHT;
			break;
		case SDL_CONTROLLER_BUTTON_A:
			if (IS_XBOX_CONTROLLER) vk |= NDS_B;
			else vk |= NDS_A;
			vk |= NDS_Y;
			break;
		case SDL_CONTROLLER_BUTTON_B:
			if (IS_XBOX_CONTROLLER) vk |= NDS_A;
			else vk |= NDS_B;
			vk |= NDS_B;
			break;
		case SDL_CONTROLLER_BUTTON_X:
			if (IS_XBOX_CONTROLLER) vk |= NDS_Y;
			else vk |= NDS_X;
			vk |= NDS_X;
			break;
		case SDL_CONTROLLER_BUTTON_Y:
			if (IS_XBOX_CONTROLLER) vk |= NDS_X;
			else vk |= NDS_Y;
			vk |= NDS_A;
			break;
		case SDL_CONTROLLER_BUTTON_BACK:
			vk |= NDS_SELECT;
			break;
		case SDL_CONTROLLER_BUTTON_START:
			vk |= NDS_START;
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
			vk |= NDS_L1;
			break;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
			vk |= NDS_R1;
			break;
		}
		break;
	}
}

void check_finger(SDL_Event *e)
{
    int key = gui_finger(e);
    if (key) {
        if (e->type == SDL_FINGERDOWN) {
            switch (key) {
            case NDS_START:
                if ((vk & (NDS_L1 | NDS_R1)) == 0) {
                    force_exit_lav = 1;
                }
                break;
            }
            vk &= ~key;
        } else if (e->type == SDL_FINGERUP) {
            vk |= key;
        }
    }
}

void HardwareRefresh()
{
	SDL_Rect srcrect, dstrect;
	int sw, sh, ww, wh;

	// 如果 SDL 表面还未创建，跳过刷新
	if (!gScreenSurface) {
		return;
	}

	while (!can_refresh) {
		SDL_Delay(1);
	}
	can_refresh=0;
	need_refresh = 0;

	SetSDLPalette();
	if (NO_SCALE_TEXTURE) {
		if (!gScreenSurfaceFull) {
			initFullScreen2();
		}
		gCurrSurface = gScreenSurfaceFull;
	}
	else {
		gCurrSurface = gScreenSurface;
	}

	// 检查当前表面是否有效
	if (!gCurrSurface) {
		can_refresh = 1;
		return;
	}

	DmaRefresh(gCurrSurface);
	if (show_fps) {
		draw_fps();
	}
	if (show_keymap) {
		draw_keymap_sdl();
	}
	if (unit_test_mode) {
		draw_unit_test_info();
	}
	//SDL_UpdateRect(gScreenSurface, 0, 0, 0, 0);
	//SDL_Flip(gScreenSurface);
	SDL_RenderClear(sdlRenderer);
	SDL_Texture* sdlTexture = SDL_CreateTextureFromSurface(sdlRenderer, gCurrSurface);
	if (NO_SCALE_TEXTURE) {
		sw = gCurrSurface->w;
		sh = gCurrSurface->h;
	}
	else {
		sw = ScreenWidth;
		sh = ScreenHeight;
	}
	srcrect.x = (gCurrSurface->w - sw) >> 1;
	srcrect.y = (gCurrSurface->h - sh) >> 1;
	srcrect.w = sw;
	srcrect.h = sh;
#if 0
	//整数放大
	sx = windowWidth / sw;
	sy = windowHeight / sh;
	if (sx > sy) {
		sx = sy;
	}
	ww = sw * sx;
	wh = sh * sx;
#else
	ww = windowWidth;
	wh = ww * sh / sw;
	if (wh > windowHeight) {
		wh = windowHeight;
		ww = sw * wh / sh;
	}
#endif
	dstrect.x = (windowWidth - ww) >> 1;
	dstrect.y = (windowHeight - wh) >> 1;
	dstrect.w = ww;
	dstrect.h = wh;
	//setScaleQuality(ww % sw);
	if (need_rotate_270) {
		dstrect.x += (windowHeight - windowWidth) >> 1;
		dstrect.y -= (windowHeight - windowWidth) >> 1;
		SDL_RenderCopyEx(sdlRenderer, sdlTexture, &srcrect, &dstrect, 270, NULL, SDL_FLIP_NONE);
	} else {
		SDL_RenderCopy(sdlRenderer, sdlTexture, &srcrect, &dstrect);
	}
	SDL_DestroyTexture(sdlTexture);
	/*if (!gGameController) {
	    //没有手柄就才显示虚拟手柄
        gui_render(sdlRenderer);
	}*/
	SDL_RenderPresent(sdlRenderer);

	++fps_frames_curr;

	can_refresh=1;
}

void LavaNeedRefresh()
{
	need_refresh = 1;
	++fps_need_frames_curr;
}

void sdlLoop()
{
	SDL_Event e;
	int quit = 0;
	int tick;
    unsigned int restore_tick = 0xffffffff;
	
	while (!quit && !force_exit_lav) {
		tick = SDL_GetTicks();
		if (fps_st == 0) {
			fps_st = tick;
		}
		else if (tick - fps_st >= 1000) {
			fps_need_frames = fps_need_frames_curr;
			fps_frames = fps_frames_curr;
			fps_need_frames_curr = fps_frames_curr = 0;
			fps_st = tick;
		}
		while (SDL_PollEvent(&e) != 0) {
			switch (e.type) {
			case SDL_QUIT:
				quit = 1;
				break;
			case SDL_KEYDOWN:
			case SDL_KEYUP:
			case SDL_CONTROLLERBUTTONDOWN:
			case SDL_CONTROLLERBUTTONUP:
				checkKey(&e);
				break;
            case SDL_CONTROLLERDEVICEADDED:
			case SDL_CONTROLLERDEVICEREMOVED:
                set_controler();
                break;
            case SDL_FINGERDOWN:
            case SDL_FINGERUP:
				mylog("touch!\n");
                /*if (gGameController) {
                    //有手柄就不处理虚拟手柄
                    break;
                }
                if (!gScreenSurfaceFull) {
					initFullScreen2();
                }
                check_finger(&e);*/
                break;
            case SDL_WINDOWEVENT:
                //mylog("window event %d %d\n", e.window.event, e.window.windowID);
                restore_tick = tick;
                if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
                    //mylog("window resized %d,%d",e.window.data1,e.window.data2);
                    if (!gScreenSurfaceFull) {
                        if (e.window.data1 >= windowWidth && e.window.data2 >= windowHeight) {
                            windowWidth = e.window.data1;
                            windowHeight = e.window.data2;
							if (windowWidth < windowHeight) {
								int t = windowWidth;
								windowWidth = windowHeight;
								windowHeight = t;
								need_rotate_270 = 1;
							}
                        }
                        //initFullScreen(e.window.data1,e.window.data2);
                    }
                }
                break;
			}
		}
		if ((vk & (NDS_SELECT | NDS_START)) == 0) {
			//SELECT和START同按下，强制退出
			quit = 1;
		}
		SetGamePad(vk);

		if (NEED_REFRESH_ASYN) {
			if (can_refresh){
				HardwareRefresh();
			}
		} else if ((unsigned int)tick > restore_tick) {
            if ((unsigned int)(tick) < restore_tick + 3000) {
                need_refresh = 1;
            } else {
                restore_tick = 0xffffffff;
			}
		}

		// 单元测试模式下，即使没有刷新请求也要定期刷新以更新显示（每秒约 4 次）
		static unsigned int last_unit_test_refresh = 0;
		if (unit_test_mode && can_refresh) {
			unsigned int current_tick = SDL_GetTicks();
			if (current_tick - last_unit_test_refresh >= 250) {
				HardwareRefresh();
				last_unit_test_refresh = current_tick;
			}
		}

		tick = SDL_GetTicks() - tick;
		if (refresh_mode == REFRESH_MODE_ASYN) {
			if (tick >= 0 && tick < 10) {
				SDL_Delay(10 - tick);
			}
		} else {
			if (tick >= 0 && tick < 16) {
				SDL_Delay(16 - tick);
			}
		}
	}
}

void mylog(const char* format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	vsnprintf(buffer, 1024, format, args);
	va_end(args);

#ifdef _WIN32
	printf("%s", buffer);
#else
	printf("%s", buffer);
	//FILE* fp = fopen("log.txt","ab");
	//fprintf(fp,"%s",buffer);
	//fclose(fp);
#endif
}

#ifdef _WIN32
static void DpiAwareness() {
#if _WIN32_WINNT <= 0x0601
	typedef int (CALLBACK* LPFNREGISTER)(void*);
#else
	typedef int (CALLBACK* LPFNREGISTER)(DPI_AWARENESS_CONTEXT);
#endif
	HMODULE hModule = GetModuleHandle("user32.dll");
	if (hModule) {
		LPFNREGISTER func = (LPFNREGISTER)GetProcAddress(hModule, "SetProcessDpiAwarenessContext");
		if (func) {
#if _WIN32_WINNT <= 0x0601
			func((void*)-4);
#else
			func(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
#endif
		}
	}
}
#endif

int main(int argc, char* args[])
{
	struct stat st;

#ifdef _WIN32
	DpiAwareness();
#endif
#ifdef __ANDROID_};
    if (!SDL_AndroidRequestPermission("android.permission.WRITE_EXTERNAL_STORAGE")) {
        mylog("No write permission for external storage!");
        return 1;
    }
#endif

	// Parse command line arguments
	int arg_i;
	char unit_test_dir_temp[260] = "";  // 临时保存单元测试目录
	int lav_file_found = 0;  // 是否找到了.lav 文件
	for (arg_i = 1; arg_i < argc; arg_i++) {
		const char* arg = args[arg_i];
		if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
			printf("Usage: %s [-v] [path]\n", args[0]);
			printf("  -v         Enable IO debug output\n");
			printf("  path       Path to a .lav file or a directory containing .lav files.\n");
			printf("             If omitted, the default shell (LavaXOS/System/ShellX.sys) will be loaded.\n");
			printf("\nUnit Test Mode:\n");
			printf("  %s <test_dir> <test_func>  # Run unit test\n", args[0]);
			printf("  %s <file.lav> <test_func>  # Run unit test with .lav file\n", args[0]);
			printf("\nExamples:\n");
			printf("  %s game.lav          # Open specific .lav file\n", args[0]);
			printf("  %s -v game.lav       # Open with IO debug\n", args[0]);
			printf("  %s /path/to/games/   # Open first .lav file in directory\n", args[0]);
			printf("  %s /path/to/test testFunc  # Run unit test\n", args[0]);
			printf("  %s test.lav testFunc  # Run unit test with .lav file\n", args[0]);
			printf("  %s                    # Open default shell\n", args[0]);
			return 0;
		}
		if (strcmp(arg, "-v") == 0) {
			io_debug = 1;
			mylog("IO debug mode enabled\n");
			continue;
		}
		
		// 保存原始参数（用于单元测试函数名）
		const char* original_arg = args[arg_i];
		
		// Convert to absolute path before initWorkDir() changes working directory
		if (arg[0] != '/') {
			char cwd[PATH_MAX];
			if (getcwd(cwd, sizeof(cwd)) != NULL) {
				char absPath[PATH_MAX];
				snprintf(absPath, sizeof(absPath), "%s/%s", cwd, arg);
				arg = absPath;
			}
		}
		if (stat(arg, &st) == 0) {
			if (st.st_mode & S_IFDIR) {
				// Directory: find first .lav file
				if (!findFirstLavFile(lavFilePath, arg)) {
					// 如果目录中没有 .lav 文件，可能是单元测试模式
					strncpy(unit_test_dir_temp, arg, sizeof(unit_test_dir_temp) - 1);
					mylog("No .lav file found in directory, may be unit test dir: %s\n", arg);
				}
			} else if (st.st_mode & S_IFREG) {
				// File: check if it's a .lav file
				const char* ext = strrchr(arg, '.');
				if (ext && strcmp(ext, ".lav") == 0) {
					strcpy(lavFilePath, arg);
					lav_file_found = 1;
					single_program_mode = 1;
				} else {
					mylog("File is not a .lav file: %s\n", arg);
				}
			}
		} else {
			// 参数不是文件路径
			if (lav_file_found && unit_test_func[0] == '\0') {
				// 如果已找到.lav 文件且还没有测试函数名，这个参数就是测试函数名
				unit_test_mode = 1;
				strncpy(unit_test_func, original_arg, sizeof(unit_test_func) - 1);
				// 同时追加到 lavProgArgs
				if (lavProgArgs[0] != '\0') strcat(lavProgArgs, " ");
				strncat(lavProgArgs, original_arg, sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
				unit_test_start_tick = SDL_GetTicks();
				mylog("Unit test mode: func=%s\n", unit_test_func);
			} else if (lavFilePath[0] != '\0') {
				if (lavProgArgs[0] != '\0') strcat(lavProgArgs, " ");
				strncat(lavProgArgs, arg, sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
			} else if (unit_test_dir_temp[0] != '\0') {
				// 如果已有单元测试目录，这个参数就是测试函数名（使用原始参数，不转绝对路径）
				unit_test_mode = 1;
				strncpy(unit_test_dir, unit_test_dir_temp, sizeof(unit_test_dir) - 1);
				strncpy(unit_test_func, original_arg, sizeof(unit_test_func) - 1);
				// 同时追加到 lavProgArgs
				if (lavProgArgs[0] != '\0') strcat(lavProgArgs, " ");
				strncat(lavProgArgs, original_arg, sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
				unit_test_start_tick = SDL_GetTicks();
				mylog("Unit test mode: dir=%s, func=%s\n", unit_test_dir, unit_test_func);
			} else {
				mylog("Path not found: %s\n", arg);
			}
		}
	}

	// 错误处理：检查文件是否存在
	// 如果参数看起来像 .lav 文件但不存在
	if (argc > 1 && lavFilePath[0] == '\0') {
		fprintf(stderr, "Error: No .lav file specified or file not found.\n");
		fprintf(stderr, "Usage: %s <file.lav> [test_func]\n", args[0]);
		exit(1);
	}
	initWorkDir();
#ifdef _WIN32
	ReadConfig("Config.ini");
#endif
	//mylog("Start LavaX!\n");
	lav_fonts=(byte *)lav_font;

	initSystem();
	Color256Init();

	s_year=2022;
	s_month=7;
	s_day=15;
	s_hour=9;
	s_min=0;
	s_sec=0;
	
	ram_base=(byte*)local_ram;
	VRam=(byte*)lavax_ram;

	ReadConfig("LavaXOS/System/Config.ini");

	SDL_CreateThread(runVm, NULL, NULL);
	sdlLoop();
	//初始化时已调用atexit(SDL_Quit)，没必要再调SDL_Quit()，否则可能会造成二次调用SDL_Quit而引起miyoo miniv4异常
    //SDL_Quit();
	//exit(0);

	return 0;
}
