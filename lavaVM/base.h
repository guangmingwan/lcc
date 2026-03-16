typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned int a32;
typedef unsigned int u32;

#include "comm_set.h"

#define PIXEL_SIZE      2   //1或2都可以试试, 看谁快(从生命游戏间隙模式看，16位真彩色模式比调色板模式渲染快)

#if PIXEL_SIZE == 1
#define PAL(n)          (n)
#define PIXEL_TYPE      byte
#elif   PIXEL_SIZE == 2
#define PAL(n)          pal[n]
#define PIXEL_TYPE      word
#else
#define PAL(n)          pal[n]
#define PIXEL_TYPE      u32
#endif

//#ifdef USE_TWO_LCD
#define dprintf printf
//#else
//#define dprintf G16DPrintf
//#endif

#define VKEY_START	64

#define LCD_WIDTH	320
#define LCD_HEIGHT	240
#define	SCROLL_CON	(LCD_WIDTH*LCD_HEIGHT)

#define MY_DATA_SIZE    0x100000 //1MB

#define I_MAX_PATH 256

#define REFRESH_MODE_ASYN 0
#define REFRESH_MODE_SYN_IMM 1
#define REFRESH_MODE_SYN_DELAY 2

#define NEED_REFRESH_ANY (need_refresh)
#define NEED_REFRESH_ASYN (need_refresh && refresh_mode == REFRESH_MODE_ASYN)
#define NEED_REFRESH_SYN_DELAY (need_refresh && refresh_mode == REFRESH_MODE_SYN_DELAY)

#define NDS_UP		64
#define NDS_DOWN	128
#define NDS_LEFT	32
#define NDS_RIGHT	16
#define NDS_A		1
#define NDS_B		2
#define NDS_SELECT	4
#define NDS_START	8
#define NDS_L1		512
#define NDS_R1		256
#define NDS_X		1024
#define NDS_Y		2048

struct TOUCH
{
	byte cmd,pushed;
	word rawX;
	word rawY;
	word x;
	word y;
};

struct TASK
{
	int		attrib;
	char	CD[I_MAX_PATH];
	char	Root[I_MAX_PATH];
	int		first_file;
	int		curr_file;
	int		list_set;
	int		RamBits;
	word	graph_mode;
	word	bgcolor;
	word	fgcolor;
	byte	palette[256*3];
	byte	key_code[16];
	int		ScreenWidth;
	int		ScreenHeight;
	byte	secret;
	byte	*pLAVA;
	byte	*lRam;
	byte	*lPC;
	a32		local_sp;
	a32		local_bp;
	byte	eval_top;
	a32		string_ptr;
};

extern struct TASK task[]; //任务栈
extern int task_lev; //任务级

extern int need_refresh,refresh_mode;

extern byte *BmpData;
extern byte *lRam;
extern byte *VRam;
extern byte *pLAVA;
extern char FileName[I_MAX_PATH];

extern int s_year,s_month,s_day,s_hour,s_min,s_sec,s_week;

extern void lavaSetVideoMode(int w,int h,int zoom);
extern byte *TaskOpen(char *fname);
extern byte *shell_init();
extern void GetTouch(struct TOUCH *touch);
extern void SaveKeyCode();
extern void LoadKeyCode();
extern void SetKeyCode(char *cfg);
extern int ConfigKey(char *name,char *val);
extern void ReadConfig(char *fname);
extern void SetZoom(byte v);
extern void SetLavRoot(char *lav);
extern void Sleep_os(int ms);
extern void GetLocalTime_os();
extern void SetLocalTime_os();
extern int GetMillisecond_os();
extern long GetTickCount_os();
extern long GetNanoSeconds_os();
extern void filesys_init();
extern int c_keyid(byte k);
extern byte c_keyval(byte k);
extern int CheckExitKey();
extern void Color256Init();
extern void ClearNdsScreen();
extern void HardwareRefresh();
extern void SetWindow();
extern void SetPalette();
extern void calcPalette();
extern void lav_setpalette(byte from,int num,byte *addr);
extern void Save_Palette();
extern void Load_Palette();
extern void SetSDLPalette();
extern void SetGamePad(int vk);
extern void mylog(const char* format, ...);
extern int io_debug;
extern int SetRoot(char *dir);
