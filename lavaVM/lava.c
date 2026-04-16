/**
 * @file lava.c
 * @brief LavaX 虚拟机字节码解释器核心
 * 
 * 本文件是 LavaX 虚拟机的核心组件，负责解释执行编译器生成的字节码。
 * 主要功能包括：
 * - 字节码获取与分发执行
 * - 运算栈管理（入栈、出栈、算术运算）
 * - 程序流程控制（跳转、函数调用、返回）
 * - 内存访问（全局变量、局部变量、数组、指针）
 * - 系统调用处理（图形、文件、输入输出等）
 * - 任务切换与多程序支持
 * 
 * 字节码指令集：
 * - 指令码 0x00-0x7F: 基础指令（入栈、运算、跳转等），通过 codes[] 数组分发
 * - 指令码 0x80-0xFF: 系统调用指令，通过 codes2[] 数组分发
 * 
 * 数据类型支持：
 * - char: 8位无符号整数
 * - int: 16位有符号整数
 * - long: 32位有符号整数
 * - float: 32位 IEEE 浮点数
 * - addr: 32位内存地址
 * 
 * 内存模型：
 * - 支持两种地址宽度：16位和24位（由编译时的 RamBits 决定）
 * - 虚拟 RAM 通过 lRam 指针访问，支持非对齐访问
 * 
 * @author LavaX Team
 * @date 2024
 */
#include "../common/platform.h"   /* 跨平台支持，Windows下UTF-8转GBK */
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "myctype.h"
#include <stdio.h>
#include <stdlib.h>
#include "define.h"
#include "../common/ldb.h"             /* 调试符号加载模块 */

/**
 * @brief 禁用 RAM 对齐访问优化
 * 
 * 设为 1 时使用逐字节读取/写入，确保在非对齐地址上也能正确工作
 */
#define NO_RAM_ALIGN 1

/**
 * @brief 字节码处理函数指针类型
 * 
 * 每个字节码指令对应一个无参数无返回值的处理函数
 */
typedef void (*CODES)();

/** @brief 逻辑真值 (32位全1) */
#define LTRUE 0xffffffff

/** @brief 逻辑假值 (32位全0) */
#define LFALSE 0

/** @brief 命令行参数存储地址偏移 */
#define CMDLINE	0x700

/* ========== 外部变量声明 ========== */

/** @brief 强制退出标志，设为1时虚拟机退出主循环 */
extern int force_exit_lav;

/** @brief 单程序模式标志，设为1时程序退出后直接结束虚拟机 */
extern int single_program_mode;

/** @brief 详细模式标志，设为1时所有调试信息输出到控制台 */
extern int verbose_mode;

/** @brief GBK 转 UTF-8 函数声明（用于控制台输出中文） */
extern int gb_to_utf8(char* gb, char* utf8);

/* ========== 全局变量定义 ========== */

/** @brief 文本缓冲区地址（用于控制台文本显示） */
a32 TextBuffer;

/** @brief 字符串栈起始地址 */
a32 string_stack;

/** @brief 求值栈起始地址（存放临时计算结果） */
a32 eval_stack;

/** @brief 通用模式缓冲区（用于字体渲染、图形块操作等） */
byte patbuf[0x400];

/** @brief RAM 基地址指针（用于某些需要绝对地址的操作） */
byte *ram_base;

/** @brief LavaX 字节码程序起始地址指针 */
byte *pLAVA;

/**
 * @brief 正弦函数查表 (sin90[angle] = sin(angle) * 1024)
 * 
 * 存储角度 0-90 度的正弦值乘以 1024 后的整数结果。
 * 用于快速计算整数角度的正弦值，避免浮点运算。
 * 使用方法：sin(θ) ≈ sin90[θ % 360] / 1024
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
 * @brief CRC16 查表 1 (低字节处理)
 * 
 * 用于计算数据的 CRC16 校验码，配合 crc2 表使用。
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
 * @brief CRC16 查表 2 (高字节处理)
 * 
 * 用于计算数据的 CRC16 校验码，配合 crc1 表使用。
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

/* ========== 虚拟机状态变量 ========== */

/** @brief 当前执行的 LavaX 字节码指令指针 */
byte *lPC;

/** @brief 视频内存指针（显示缓冲区） */
byte *VRam;

/** @brief 任务栈（保存被挂起任务的上下文） */
struct TASK task[/*16*/8];

/** @brief 当前任务级别（0=Shell，1+=被 exec 调用的子程序） */
int task_lev;

/** @brief LavaX 虚拟 RAM 指针 */
byte *lRam;

/** @brief 求值栈栈顶指针（相对于 eval_stack 的偏移） */
byte eval_top;

/** @brief 字节码加密密钥（用于解密加密的字符串常量） */
byte secret;

/** @brief 通用寄存器/临时变量：用于存放从求值栈取出的第一个值 */
int32_t a1;

/** @brief 通用寄存器/临时变量：用于存放从求值栈取出的第二个值 */
int32_t a3;

/** @brief 条件跳转结果缓存（非0=真，0=假） */
int32_t result;

/** @brief 随机数种子 */
long seed;

/** @brief 字符串指针当前位置（用于字符串常量存储） */
a32 string_ptr;

/** @brief 局部变量基址指针（函数帧基址） */
a32 local_bp;

/** @brief 局部栈指针（函数调用栈顶） */
a32 local_sp;

/** @brief 地址位宽（16=64KB地址空间，24=16MB地址空间，32=4GB地址空间） */
int RamBits;

/** @brief RAM 使用跟踪：起始地址 */
a32 ramuses;

/** @brief RAM 使用跟踪：结束地址 */
a32 ramusee;

/** @brief RAM 使用跟踪：ARM 标志 */
a32 ramarm;

/** @brief 定时器值（毫秒） */
unsigned long timed;

/** @brief 当前函数 ID（用于调试） */
int cur_funcid=0;

/** @brief 函数调用栈（记录函数调用历史） */
int func_stack[1024];

/** @brief 行号调用栈 */
long line_stack[1024];

/** @brief 调用位置行号栈 */
long call_line_stack[1024];

/** @brief 调用位置 PC 地址栈 */
uint32_t call_addr_stack[1024];

/** @brief 调用位置行号栈顶 */
int call_line_top;

/** @brief 函数调用栈顶指针 */
int func_top;

/** @brief 当前源码行号（用于调试） */
long d_line;

/** @brief 等待按键标志 */
byte wait_key;

/** @brief 延迟时间（毫秒） */
long delay;

/** @brief 是否支持触摸笔输入 */
int have_pen;

/** @brief 是否支持键盘输入 */
int have_keypad;

/** @brief 触摸笔 X 坐标 */
int pen_x;

/** @brief 触摸笔 Y 坐标 */
int pen_y;

/* ========== 图形状态变量 ========== */

/** @brief 无缓冲刷新标志（1=立即刷新到屏幕） */
byte no_buf;

/** @brief 绘图命令模式（0=背景色，1=前景色，2=XOR） */
byte lcmd;

/** @brief 反显标志（用于字体镜像翻转） */
byte negative;

/** @brief 当前绘图 X 坐标 */
word xx;

/** @brief 当前绘图 Y 坐标 */
word yy;

/** @brief 绘图矩形左上角 X 坐标 */
word x0;

/** @brief 绘图矩形左上角 Y 坐标 */
word Y0;

/** @brief 绘图矩形右下角 X 坐标 */
word x1;

/** @brief 绘图矩形右下角 Y 坐标 */
word Y1;

/** @brief 当前像素在显存中的线性地址 */
a32 m1l;

/** @brief 当前图形模式（1=单色，4=16色，8=256色） */
word graph_mode;

/** @brief 当前背景色 */
word bgcolor;

/** @brief 当前前景色 */
word fgcolor;

/* Framebuffer */
// int ScreenWidth = 240;
// int ScreenHeight = 160;

// /* The framebuffer is statically allocated to max size LCD_WIDTH * LCD_HEIGHT * 2 bytes */
// static u32 ScreenBuffer[LCD_WIDTH * LCD_HEIGHT * 2 / 4];
// byte *BmpData = (byte *)ScreenBuffer;


/** @brief 文本模式光标 X 坐标 */
byte scr_x;

/** @brief 文本模式光标 Y 坐标 */
byte scr_y;

/** @brief 文本屏幕模式（0=大字体，1=小字体） */
byte scr_mode;

/** @brief 当前文本屏幕行数 */
byte curr_RPS;

/** @brief 当前文本屏幕列数 */
byte curr_CPR;

/** @brief 文本缓冲区偏移量 */
word scr_off;

/** @brief 小字体模式上边距 */
byte small_up;

/** @brief 小字体模式下边距 */
byte small_down;

/** @brief 小字体模式左边距 */
byte small_left;

/** @brief 文本行显示控制位掩码（某位为1则不显示该行） */
unsigned long line_mode;

/** @brief printf/sprintf 函数参数索引 */
byte func_x;

/** @brief 字节位反转查表（用于镜像翻转字体） */
byte negative_tbl[256];

/* ========== 文件操作状态变量 ========== */

/** @brief 文件打开状态（每位表示一个文件是否打开） */
byte fhave[3];

/** @brief 文件打开模式（读/写/追加等） */
byte fmode[3];

/** @brief 文件大小 */
a32 fsize[3];

/** @brief 文件当前位置偏移 */
a32 foffset[3];

/** @brief 当前文件编号 */
int curr_fnum;

/** @brief 虚拟文件完整路径名 */
char VirtualFullName[I_MAX_PATH];

/** @brief 外部变量：.lav 文件路径（来自 main.c） */
extern char lavFilePath[];

/** @brief 外部变量：程序参数（来自 main.c） */
extern char lavProgArgs[];

/* ========== 外部函数声明 ========== */

/** @brief 请求屏幕刷新（设置刷新标志） */
extern void LavaNeedRefresh();

/** @brief 根据拼音获取汉字 GB 码 */
extern unsigned long GetGBCodeByPY( unsigned int pos, byte *InputBuffer, byte *OutBuffer );

/** @brief 清除所有按键状态 */
extern void clearAllKey();

/* ========== 前向函数声明 ========== */

void setscreen(int mode);
void get_val();
void put_val();

/* ========== 类型转换函数 ========== */

/**
 * @brief 将整数的位模式解释为浮点数
 * 
 * 使用联合体实现类型双关，避免严格别名规则问题。
 * 
 * @param i 要转换的整数（32位）
 * @return float 具有相同位模式的浮点数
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
 * @brief 将浮点数的位模式解释为整数
 * 
 * 使用联合体实现类型双关，避免严格别名规则问题。
 * 
 * @param f 要转换的浮点数
 * @return int 具有相同位模式的整数（32位）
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
 * @brief 生成字节位反转查表
 * 
 * 初始化 negative_tbl[] 数组，使 negative_tbl[i] 的值为 i 的位序反转。
 * 例如：negative_tbl[0x80] = 0x01
 * 
 * 用于实现字体/图形的水平镜像翻转效果。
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
 * @brief 设置系统 RAM 区域地址
 * 
 * 初始化文本缓冲区、字符串栈、求值栈的起始地址。
 * 这些地址在程序执行期间保持不变。
 */
void set_sys_ram()
{
	TextBuffer=		0x1400; // 文本缓冲区，用于控制台文本显示
	string_stack=	0x1c00; // 字符串常量存储区
	eval_stack=		0x1b00; // 求值栈，存放临时计算结果
}

/**
 * @brief 调整虚拟屏幕窗口大小
 * 
 * 当屏幕尺寸变化时，更新全局变量并通知窗口系统调整。
 * 
 * @param width 新的屏幕宽度（像素）
 * @param height 新的屏幕高度（像素）
 * @param force 是否强制更新（即使尺寸相同也更新）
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
 * @brief 重置 LavaX 虚拟机状态
 * 
 * 初始化虚拟机的各种状态，包括：
 * - 程序计数器指向入口点
 * - RAM 地址位宽
 * - 图形模式和调色板
 * - 屏幕尺寸
 * - 输入设备配置
 * - 随机数种子
 * 
 * 每次加载新程序时都会调用此函数。
 */
void lavReset()
{
	word t1,t2,bak_gmode;

	/* 设置程序计数器：跳过 .lav 文件头（16字节） */
	lPC=pLAVA+16;
	
	/* 从 .lav 文件头读取地址位宽配置 */
	if (*(pLAVA+8)&0x10) RamBits=32;      /* 32位地址空间 */
	else if (*(pLAVA+8)&0x80) RamBits=24; /* 24位地址空间 */
	else RamBits=16;                       /* 16位地址空间（默认） */
	
	/* 初始化求值栈和调试状态 */
	eval_top=0;
	d_line=-1;
	
	/* 初始化 RAM 使用跟踪 */
	ramuses=0xf00000;
	ramusee=0x0;
	ramarm=1;
	
	/* 清空变量区并设置系统 RAM 地址 */
	if (RamBits>16) {
		memset(lRam+0x2000,0,(VRam+MY_DATA_SIZE)-(lRam+0x2000));
		set_sys_ram();
		string_ptr=string_stack;
	} else {
		memset(&lRam[0x2000],0,0xe000); /* 清变量区 */
		set_sys_ram();
		string_ptr=string_stack;
	}
	
	/* 初始化图形状态 */
	bgcolor=0;
	bak_gmode=graph_mode;
	
	/* 从 .lav 文件头读取图形模式配置 */
	switch (*(pLAVA+8)&0x60) {
	case 0x40:
		graph_mode=4;  /* 16色模式 */
		fgcolor=15;
		break;
	case 0x60:
		graph_mode=8;  /* 256色模式 */
		fgcolor=255;
		break;
	default:
		graph_mode=1;  /* 单色模式（默认） */
		fgcolor=15;
	}
	
	/* 从 .lav 文件头读取输入设备配置 */
	switch (*(pLAVA+8)&1) {
	case 1:
		have_pen=1;     /* 支持触摸笔 */
		have_keypad=0;
		break;
	default:
		have_pen=0;
		have_keypad=1;  /* 支持键盘（默认） */
	}
	
	/* 设置调色板 */
	SetPalette();
	if (bak_gmode != graph_mode || pLAVA[10] < 240 / 16) {
		ClearNdsScreen();
	}
	
	/* 初始化输入状态 */
	secret=0;
	memset((void*)cur_keyb,0,sizeof(cur_keyb));
	clearAllKey();
	lav_key=0;
	delay=0;
	wait_key=0;
	
	/* 从 .lav 文件头读取屏幕尺寸（单位：16像素） */
	t1=*(pLAVA+9)<<4;   /* 宽度 */
	if (t1==0) t1=160;
	if (t1<32) t1=32;
	if (t1>LCD_WIDTH) t1=LCD_WIDTH;
	t2=*(pLAVA+10)<<4;  /* 高度 */
	if (t2==0) t2=80;
	if (t2<32) t2=32;
	if (t2>LCD_HEIGHT) t2=LCD_HEIGHT;
	Adjust_Window(t1,t2,bak_gmode!=graph_mode);
	
	/* 初始化文本屏幕 */
	line_mode=0;
	setscreen(0);
	
	/* 使用当前时间初始化随机数种子 */
	seed+=GetMillisecond_os();
	seed|=1;  /* 确保种子为奇数 */
	
	/* 生成位反转查表 */
	make_negative();
	
	/* 加载调试符号文件 (.ldb) */
	ldb_load(lavFilePath);
}

/**
 * @brief 等待所有按键释放
 * 
 * 循环检测键盘状态，直到所有按键都释放为止。
 * 用于在程序切换或退出时确保没有按键被误触发。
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
 * @brief 系统调用：退出当前程序
 * 
 * 处理字节码指令 TK_EXIT，实现程序退出功能。
 * 如果是子任务（被 exec 调用），则返回父任务继续执行。
 * 如果是主任务，则重置虚拟机或直接退出（单程序模式）。
 * 
 * 退出码从求值栈获取，返回给父任务。
 */
void c_exit()
{
	int ret_val;
	int force;

	/* 如果需要刷新且有任务切换，先刷新屏幕 */
	if (NEED_REFRESH_ANY && task_lev) {
		/* 任务切换可能会改变调色板，所以应该把旧的图像数据刷屏 */
		HardwareRefresh();
	}
	
	/* 获取退出码 */
	get_val();
	ret_val=a1;
	wait_no_key();
	
	/* 如果是子任务，恢复父任务上下文 */
	if (task_lev) {
		c_closeall(); /* 关闭当前任务所有打开的文件 */
		free(pLAVA);
		task_lev--;
		
		/* 恢复父任务的执行状态 */
		lPC=task[task_lev].lPC;
		lRam=task[task_lev].lRam;
		eval_top=task[task_lev].eval_top;
		local_sp=task[task_lev].local_sp;
		local_bp=task[task_lev].local_bp;
		string_ptr=task[task_lev].string_ptr;
		RamBits=task[task_lev].RamBits;
		
		/* 恢复图形状态 */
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
		
		/* 将退出码压入求值栈返回给父任务 */
		a1=ret_val;
		put_val();
		return;
	}
	
	/* 单程序模式：直接退出 */
	if (single_program_mode) {
		force_exit_lav = 1;
		return;
	}
	
	/* Shell 模式：重置虚拟机，等待下一个程序 */
	lavReset();
}

/**
 * @brief 正常退出（返回码 0）
 * 
 * 以退出码 0 调用 c_exit()，表示程序正常结束。
 */
void good_exit()
{
	a1=0;
	put_val();
	c_exit();
}

/**
 * @brief 异常退出（返回码 -1）
 * 
 * 以退出码 -1 调用 c_exit()，表示程序异常终止。
 */
void bad_exit()
{
	a1=-1;
	put_val();
	c_exit();
}

/**
 * @brief 除零错误处理
 * 
 * 当执行除法或取模运算时遇到除数为零的情况，
 * 清除 RAM 使用标志（确保无法通过认证）并异常退出。
 */
void div0_err()
{
	eprintf("错误：除零!\n");
	ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
	ramuses=0; /* 确保无法通过认证 */
	bad_exit();
}

/**
 * @brief 空操作错误处理
 * 
 * 用于处理无效的字节码指令，当前为空实现。
 */
void sn_err()
{
	;
}

/* ========== RAM 访问函数 ========== */

/**
 * @brief 从虚拟 RAM 读取单字节
 * 
 * @param addr 虚拟内存地址
 * @return byte 读取的字节值
 */

byte lRamRead(a32 addr)
{
	/* 边界检查：确保地址在有效范围内 */
	if (addr >= MY_DATA_SIZE) {
		/* 打印详细的错误日志 */
		eprintf( "\n========== LavaX 虚拟机内存访问越界 ==========\n");
		eprintf( "[错误] lRamRead 越界访问\n");
		eprintf( "  访问地址: 0x%08X (%u)\n", addr, addr);
		eprintf( "  有效范围: 0x00000000 - 0x%08X (%d 字节)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf( "  越界偏移: %d 字节\n", addr - MY_DATA_SIZE);
		eprintf( "\n[上下文信息]\n");
		eprintf( "  程序计数器(PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf( "  当前函数ID: %d\n", cur_funcid);
		eprintf( "  局部变量基址: 0x%08X\n", local_bp);
		eprintf( "  局部栈指针: 0x%08X\n", local_sp);
		eprintf( "  求值栈顶: 0x%02X\n", eval_top);
		eprintf( "  地址位宽: %d\n", RamBits);
		eprintf( "  任务层级: %d\n", task_lev);
		
		/* 打印 GDB 风格 backtrace */
		ldb_print_backtrace_ex(func_stack, line_stack, call_addr_stack, func_top, (uint32_t)(lPC - pLAVA), d_line);
		
		eprintf( "==============================================\n\n");
		
		/* 优雅退出虚拟机 */
		force_exit_lav = 1;
		return 0;
	}
	return lRam[addr];
}

/**
 * @brief 从虚拟 RAM 读取 16 位字（小端序）
 * 
 * 根据 NO_RAM_ALIGN 宏决定是否使用对齐访问。
 * 非对齐访问通过逐字节读取实现，确保在任意地址都能正确工作。
 * 
 * @param addr 虚拟内存地址
 * @return short 读取的 16 位有符号整数
 */
short lRamRead2(a32 addr)
{
	/* 边界检查：确保地址在有效范围内 */
	if (addr + 1 >= MY_DATA_SIZE) {
		eprintf("\n========== LavaX 虚拟机内存访问越界 ==========\n");
		eprintf("[错误] lRamRead2 越界访问\n");
		eprintf("  访问地址: 0x%08X - 0x%08X\n", addr, addr + 1);
		eprintf("  有效范围: 0x00000000 - 0x%08X (%d 字节)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf("  越界偏移: %d 字节\n", addr + 1 >= MY_DATA_SIZE ? (int)(addr + 1 - MY_DATA_SIZE) : 0);
		eprintf("\n[上下文信息]\n");
		eprintf("  程序计数器(PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf("  当前函数ID: %d\n", cur_funcid);
		eprintf("  局部变量基址: 0x%08X\n", local_bp);
		eprintf("  局部栈指针: 0x%08X\n", local_sp);
		eprintf("  求值栈顶: 0x%02X\n", eval_top);
		eprintf("  地址位宽: %d\n", RamBits);
		eprintf("  任务层级: %d\n", task_lev);
		
		/* 打印 GDB 风格 backtrace */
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
 * @brief 从虚拟 RAM 读取 32 位双字（小端序）
 * 
 * 根据 NO_RAM_ALIGN 宏决定是否使用对齐访问。
 * 非对齐访问通过逐字节读取实现，确保在任意地址都能正确工作。
 * 
 * @param addr 虚拟内存地址
 * @return int32_t 读取的 32 位有符号整数
 */
int32_t lRamRead4(a32 addr)
{
	/* 边界检查：确保地址在有效范围内 */
	if (addr + 3 >= MY_DATA_SIZE) {
		eprintf("\n========== LavaX 虚拟机内存访问越界 ==========\n");
		eprintf("[错误] lRamRead4 越界访问\n");
		eprintf("  访问地址: 0x%08X - 0x%08X\n", addr, addr + 3);
		eprintf("  有效范围: 0x00000000 - 0x%08X (%d 字节)\n", MY_DATA_SIZE - 1, MY_DATA_SIZE);
		eprintf("  越界偏移: %d 字节\n", addr + 3 >= MY_DATA_SIZE ? (int)(addr + 3 - MY_DATA_SIZE) : 0);
		eprintf("\n[上下文信息]\n");
		eprintf("  程序计数器(PC): 0x%08lX\n", (long)(lPC - pLAVA));
		eprintf("  当前函数ID: %d\n", cur_funcid);
		eprintf("  局部变量基址: 0x%08X\n", local_bp);
		eprintf("  局部栈指针: 0x%08X\n", local_sp);
		eprintf("  求值栈顶: 0x%02X\n", eval_top);
		eprintf("  地址位宽: %d\n", RamBits);
		eprintf("  任务层级: %d\n", task_lev);
		
		/* 打印 GDB 风格 backtrace */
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
 * @brief 向虚拟 RAM 写入单字节
 * 
 * @param addr 虚拟内存地址
 * @param t 要写入的字节值
 */
void lRamWrite(a32 addr,byte t)
{
	lRam[addr]=t;
}

/**
 * @brief 向虚拟 RAM 写入 16 位字（小端序）
 * 
 * 根据 NO_RAM_ALIGN 宏决定是否使用对齐访问。
 * 
 * @param addr 虚拟内存地址
 * @param t 要写入的 16 位值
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
 * @brief 向虚拟 RAM 写入 32 位双字（小端序）
 * 
 * 根据 NO_RAM_ALIGN 宏决定是否使用对齐访问。
 * 
 * @param addr 虚拟内存地址
 * @param t 要写入的 32 位值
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
 * @brief 虚拟内存块复制
 * 
 * 在虚拟 RAM 空间内复制内存块。
 * 
 * @param src 源地址
 * @param obj 目标地址
 * @param size 复制字节数
 * @param src_du 源地址类型（未使用）
 * @param obj_du 目标地址类型（未使用）
 */
void lmemcpy(a32 src,a32 obj,int size,int src_du,int obj_du)
{
	if (size) {
		memcpy(lRam+src,lRam+obj,size);
	}
}

/* ========== 字节码获取函数 ========== */

/**
 * @brief 获取下一个字节码指令
 * 
 * 从程序计数器 lPC 指向的位置读取一个字节，并推进程序计数器。
 * 
 * @return byte 读取的字节码
 */
byte getcode()
{
	return *(lPC++);
}

/**
 * @brief 从字节码获取虚拟地址（全局变量地址）
 * 
 * 读取 2-3 字节的地址偏移量（取决于地址位宽）。
 * 
 * @return a32 读取的虚拟地址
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
 * @brief 从字节码获取局部变量地址
 * 
 * 读取地址偏移量并加上局部变量基址（local_bp）。
 * 
 * @return a32 计算后的局部变量地址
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
 * @brief 从字节码获取全局数组元素地址
 * 
 * 读取基地址，并从求值栈获取索引值，计算最终地址。
 * 用于处理全局数组元素的访问。
 * 
 * @return a32 数组元素的虚拟地址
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
 * @brief 从字节码获取局部数组元素地址
 * 
 * 读取基地址，加上局部变量基址，并从求值栈获取索引值。
 * 用于处理局部数组元素的访问。
 * 
 * @return a32 数组元素的虚拟地址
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

/* ========== 求值栈操作函数 ========== */

/**
 * @brief 从求值栈弹出一个 32 位值到 a1
 * 
 * 将求值栈顶的 32 位值弹出并存入全局变量 a1。
 */
void get_val()
{
	eval_top-=4;
	a1=*(int32_t *)(lRam+eval_stack+eval_top);
}

/**
 * @brief 从求值栈弹出一个 32 位值到 a3
 * 
 * 将求值栈顶的 32 位值弹出并存入全局变量 a3。
 */
void get_val2()
{
	eval_top-=4;
	a3=*(int32_t *)(lRam+eval_stack+eval_top);
}

/**
 * @brief 从求值栈弹出两个值（先 a3 后 a1）
 * 
 * 按顺序弹出两个 32 位值，用于二元运算。
 */
void get_vals()
{
	get_val2();
	get_val();
}

/**
 * @brief 将 a1 的值压入求值栈
 * 
 * 将全局变量 a1 的 32 位值压入求值栈顶。
 */
void put_val()
{
	*(int32_t *)(lRam+eval_stack+eval_top)=a1;
	eval_top+=4;
}

/**
 * @brief 将字符串地址压入求值栈
 * 
 * 将当前字符串指针 string_ptr 的值压入求值栈，
 * 然后该位置可用于存储新的字符串常量。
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

/* ========== 常量入栈函数 ========== */

/**
 * @brief 字节码处理：压入字符常量
 * 
 * 从字节码读取一个字节，作为 32 位值压入求值栈。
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
	/* 符号扩展：如果高位为负，则高 16 位填充 0xff */
	if (t&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入长整数常量
 * 
 * 从字节码读取四个字节，作为 32 位值压入求值栈。
 */
void push_long()
{
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
	lRam[eval_stack+eval_top++]=getcode();
}

/**
 * @brief 字节码处理：压入全局字符变量值
 * 
 * 从字节码获取全局变量地址，读取字符值并压入求值栈。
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
 * @brief 字节码处理：压入局部字符变量值
 * 
 * 从字节码获取局部变量地址，读取字符值并压入求值栈。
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
 * @brief 字节码处理：压入全局整数变量值
 * 
 * 从字节码获取全局变量地址，读取整数值并压入求值栈（带符号扩展）。
 */
void push_vint()
{
	a32 t;
	byte t2;
	t=get_vaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	/* 符号扩展 */
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入局部整数变量值
 * 
 * 从字节码获取局部变量地址，读取整数值并压入求值栈（带符号扩展）。
 */
void push_lvint()
{
	a32 t;
	byte t2;
	t=get_lvaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	t2=lRamRead(t+1);
	lRam[eval_stack+eval_top++]=t2;
	/* 符号扩展 */
	if (t2&0x80) {
		lRam[eval_stack+eval_top++]=0xff;
		lRam[eval_stack+eval_top++]=0xff;
	} else {
		lRam[eval_stack+eval_top++]=0;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入全局长整数变量值
 * 
 * 从字节码获取全局变量地址，读取 32 位值并压入求值栈。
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
 * @brief 字节码处理：压入局部长整数变量值
 * 
 * 从字节码获取局部变量地址，读取 32 位值并压入求值栈。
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
 * @brief 字节码处理：压入全局数组字符元素值
 * 
 * 从字节码获取全局数组基地址和索引，读取元素值并压入求值栈。
 * 注意：不能将代码合并为一行，因为 get_gaddr() 会改变 eval_top。
 */
void push_gchar()
{
	a32 t;
	/*
	 * 注意：下两句代码不可合并为lRam[eval_stack+eval_top++]=lRamRead(get_gaddr())
	 * 因为get_gaddr()会改变eval_top，而等式左边用到了eval_top
	 * 由于nds编译器的不恰当优化，会使得eval_top最终比预想值多4，从而造成运算栈不平衡
	 * 但是，在gba上编译却是正确的，vc上也正确
	 */
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=lRamRead(t);
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
}

/**
 * @brief 字节码处理：压入局部数组字符元素值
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
 * @brief 字节码处理：压入全局数组整数元素值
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
 * @brief 字节码处理：压入局部数组整数元素值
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
 * @brief 字节码处理：压入全局数组长整数元素值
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
 * @brief 字节码处理：压入局部数组长整数元素值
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

/* ========== 数组地址入栈函数 ========== */

/**
 * @brief 字节码处理：压入全局数组元素地址
 * 
 * 计算数组元素地址并压入求值栈，返回一个指针类型值。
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
 * @brief 字节码处理：压入全局字符数组元素地址（带类型标记）
 * 
 * 压入地址并标记类型为 char 指针（高字节类型标记为 1）。
 */
void push_achar()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=1;  /* 类型标记：char 指针 */
	} else {
		lRam[eval_stack+eval_top++]=1;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入局部字符数组元素地址（带类型标记）
 */
void push_lachar()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=1;  /* 类型标记：char 指针 */
	} else {
		lRam[eval_stack+eval_top++]=1;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入全局整数数组元素地址（带类型标记）
 * 
 * 压入地址并标记类型为 int 指针（高字节类型标记为 2）。
 */
void push_aint()
{
	a32 t;
	t=get_gaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=2;  /* 类型标记：int 指针 */
	} else {
		lRam[eval_stack+eval_top++]=2;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入局部整数数组元素地址（带类型标记）
 */
void push_laint()
{
	a32 t;
	t=get_lgaddr();
	lRam[eval_stack+eval_top++]=(byte)(t&0xff);
	lRam[eval_stack+eval_top++]=(byte)((t>>8)&0xff);
	if (RamBits>16) {
		lRam[eval_stack+eval_top++]=(byte)((t>>16)&0xff);
		lRam[eval_stack+eval_top++]=2;  /* 类型标记：int 指针 */
	} else {
		lRam[eval_stack+eval_top++]=2;
		lRam[eval_stack+eval_top++]=0;
	}
}

/**
 * @brief 字节码处理：压入全局长整数数组元素地址（带类型标记）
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
	lRam[eval_stack+eval_top++]=0;  /* 类型标记：long 指针（值为0） */
}

/**
 * @brief 字节码处理：压入局部长整数数组元素地址（带类型标记）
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
 * @brief 字节码处理：压入字符串常量
 * 
 * 从字节码读取字符串（可能加密），解密后存储到字符串区，
 * 并将其地址压入求值栈。
 */
void push_string()
{
	byte t;
	put_string();
	for (;;) {
		t=getcode()^secret;  /* 与密钥异或解密 */
		lRam[string_ptr++]=t;
		if (t==0) break;
	}
	/* 字符串区循环使用 */
	if (string_ptr>=string_stack+768)
		string_ptr=string_stack;
}

/**
 * @brief 字节码处理：压入局部变量地址（用于引用参数）
 * 
 * 将局部变量地址压入求值栈，用于引用参数传递。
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

/* ========== 未支持的特性处理函数 ========== */

/**
 * @brief 字节码处理：_TEXT 宏（不支持）
 * 
 * 返回 0 并异常退出，表示不支持文本模式相关功能。
 */
void push_text()
{
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	lRam[eval_stack+eval_top++]=0;
	ramuses=0; /* 确保无法通过认证 */
	bad_exit();
}

/**
 * @brief 字节码处理：_GRAPH 宏（不支持）
 * 
 * 返回 0 并异常退出，表示不支持图形查询功能。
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
 * @brief 字节码处理：_GBUF 宏（不支持）
 * 
 * 返回 0 并异常退出，表示不支持图形缓冲区查询功能。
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

/* ========== 算术运算函数 ========== */


/**
 * @brief 自增/自减运算的通用处理
 * 
 * 从求值栈获取指针值，解析地址和类型标记，
 * 根据类型从内存读取值到 a1。
 * 
 * 指针值格式：
 * - 低 16/24 位：内存地址
 * - 高 7 位：类型标记（1=char, 2=int, 4=long）
 * - 最高位：是否为局部变量标志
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
		t=(a3>>24)&0x7f;  /* 提取类型标记 */
		if (a3&0x80000000) a3+=local_bp;  /* 局部变量地址调整 */
		a3&=0xffffff;
		/* 根据类型读取相应大小的值 */
		if (t==1) a1=lRamRead(a3);      /* char: 1 字节 */
		else if (t==2) a1=lRamRead2(a3); /* int: 2 字节 */
		else a1=lRamRead4(a3);           /* long: 4 字节 */
		a3|=t<<24;  /* 保存类型标记 */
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
 * @brief 保存自增/自减后的值到内存
 * 
 * 根据 a3 中的类型标记，将 a1 的值写回内存。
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
	/* 根据类型写入相应大小的值 */
	if (t==1) lRamWrite(a3,(byte)(a1&0xff));
	else if (t==2) lRamWrite2(a3,(short)(a1&0xffff));
	else lRamWrite4(a3,a1);
}

/**
 * @brief 字节码处理：前置自增 (++x)
 * 
 * 先自增再返回新值。
 */
void cal_inc()
{
	inc_dec_com();
	a1++;
	put_val();
	inc_save();
}

/**
 * @brief 字节码处理：前置自减 (--x)
 * 
 * 先自减再返回新值。
 */
void cal_dec()
{
	inc_dec_com();
	a1--;
	put_val();
	inc_save();
}

/**
 * @brief 字节码处理：后置自增 (x++)
 * 
 * 返回原值后再自增。
 */
void cal_INC()
{
	inc_dec_com();
	put_val();  /* 先压入原值 */
	a1++;
	inc_save();
}

/**
 * @brief 字节码处理：后置自减 (x--)
 * 
 * 返回原值后再自减。
 */
void cal_DEC()
{
	inc_dec_com();
	put_val();  /* 先压入原值 */
	a1--;
	inc_save();
}

/**
 * @brief 字节码处理：带自增/自减的数组索引访问
 * 
 * 处理类似 a[i++] 或 a[++i] 的复合操作。
 * 字节码参数编码了索引修改方式（前置/后置、增/减）。
 */
void cal_idx()
{
	byte t,t2;

	get_val2();
	t=getcode();
	if (t&0x80) a3+=local_bp;  /* 局部变量调整 */
	t2=t&0x1f;  /* 类型大小 */
	/* 根据类型读取值 */
	if (t2==1) a1=lRamRead(a3);
	else if (t2==2) a1=lRamRead2(a3);
	else a1=lRamRead4(a3);
	/* 根据修改方式处理 */
	t=(t>>5)&3;
	switch (t) {
	case 0:  /* 后置自增 */
		a1++;
		put_val();
		break;
	case 1:  /* 后置自减 */
		a1--;
		put_val();
		break;
	case 2:  /* 前置自增 */
		put_val();
		a1++;
		break;
	case 3:  /* 前置自减 */
		put_val();
		a1--;
		break;
	}
	/* 写回修改后的值 */
	if (t2==1) lRamWrite(a3,(byte)(a1&0xff));
	else if (t2==2) lRamWrite2(a3,(short)(a1&0xffff));
	else lRamWrite4(a3,a1);
}

/* ========== 二元算术运算函数 ========== */

/**
 * @brief 字节码处理：加法运算 (+)
 */
void cal_add()
{
	get_vals();
	a1+=a3;
	put_val();
}

/**
 * @brief 字节码处理：减法运算 (-)
 */
void cal_sub()
{
	get_vals();
	a1-=a3;
	put_val();
}

/**
 * @brief 字节码处理：位与运算 (&)
 */
void cal_and()
{
	get_vals();
	a1&=a3;
	put_val();
}

/**
 * @brief 字节码处理：位或运算 (|)
 */
void cal_or()
{
	get_vals();
	a1|=a3;
	put_val();
}

/**
 * @brief 字节码处理：位取反运算 (~)
 */
void push_not()
{
	get_val();
	a1=a1^0xffffffff;
	put_val();
}

/**
 * @brief 字节码处理：位异或运算 (^)
 */
void cal_xor()
{
	get_vals();
	a1^=a3;
	put_val();
}

/**
 * @brief 字节码处理：逻辑与运算 (&&)
 */
void cal_land()
{
	get_vals();
	if (a1 && a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：逻辑或运算 (||)
 */
void cal_lor()
{
	get_vals();
	if (a1 || a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：逻辑非运算 (!)
 */
void cal_lnot()
{
	get_val();
	if (a1==0) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：乘法运算 (*)
 */
void cal_mul()
{
	get_vals();
	a1*=a3;
	put_val();
}

/**
 * @brief 字节码处理：除法运算 (/)
 */
void cal_div()
{
	get_vals();
	if (a3==0) div0_err();
	else a1/=a3;
	put_val();
}

/**
 * @brief 字节码处理：取模运算 (%)
 */
void cal_mod()
{
	get_vals();
	if (a3==0) div0_err();
	else a1%=a3;
	put_val();
}

/**
 * @brief 字节码处理：左移运算 (<<)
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
 * @brief 字节码处理：右移运算 (>>)
 * 
 * 使用无符号右移，确保逻辑右移行为。
 */
void cal_rshift()
{
	get_vals();
	if (a3<0) a1=0;
	else if (a3==0) ;
	else a1=(uint32_t)a1>>a3;
	put_val();
}

/* ========== 比较运算函数 ========== */

/**
 * @brief 字节码处理：相等比较 (==)
 */
void cal_equ()
{
	get_vals();
	if (a1==a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：不等比较 (!=)
 */
void cal_neq()
{
	get_vals();
	if (a1!=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：小于等于比较 (<=)
 */
void cal_le()
{
	get_vals();
	if (a1<=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：大于等于比较 (>=)
 */
void cal_ge()
{
	get_vals();
	if (a1>=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：大于比较 (>)
 */
void cal_great()
{
	get_vals();
	if (a1>a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：小于比较 (<)
 */
void cal_less()
{
	get_vals();
	if (a1<a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/* ========== 赋值和指针运算函数 ========== */

/**
 * @brief 字节码处理：赋值运算 (=)
 * 
 * 从求值栈获取目标地址（含类型标记）和源值，执行赋值操作。
 */

void c_let()
{
	long t,t1;
	get_vals();
	if (RamBits>16) {
		if (a1&0x80000000) t1=(a1+local_bp)&0xffffff;  /* 局部变量地址调整 */
		else t1=a1&0xffffff;
		t=(a1>>24)&0x7f;  /* 提取类型标记 */
	} else {
		if (a1&0x800000) t1=(a1+local_bp)&0xffff;
		else t1=a1&0xffff;
		t=(a1>>16)&0x7f;
	}
	/* 根据类型写入相应大小的值 */
	if (t==1) lRamWrite(t1,(byte)(a3&0xff));
	else if (t==2) lRamWrite2(t1,(short)(a3&0xffff));
	else lRamWrite4(t1,a3);
	a1=a3;  /* 赋值表达式返回被赋的值 */
	put_val();
}

/**
 * @brief 字节码处理：扩展赋值运算
 * 
 * 从字节码获取类型信息，执行赋值操作。
 * 与 c_let 类似，但类型信息从字节码中获取而非从指针值中解析。
 */
void c_letx()
{
	byte t;

	get_vals();
	t=getcode();
	if (t&0x80) a1+=local_bp;  /* 局部变量标志 */
	t&=0x7f;  /* 类型大小 */
	if (t==1) lRamWrite(a1,(byte)(a3&0xff));
	else if (t==2) lRamWrite2(a1,(short)(a3&0xffff));
	else lRamWrite4(a1,a3);
	a1=a3;
	put_val();
}

/* ========== 指针解引用函数 ========== */

/**
 * @brief 字节码处理：字符指针解引用 (*p)
 * 
 * 将指针值视为地址，读取一个字节的值。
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
 * @brief 字节码处理：整数指针解引用
 * 
 * 读取两个字节的值并带符号扩展。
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
	if (a1&0x8000) a1|=0xffff0000;  /* 符号扩展 */
	put_val();
}

/**
 * @brief 字节码处理：长整数指针解引用
 * 
 * 读取四个字节的值。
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

/* ========== 指针类型转换函数 ========== */

/**
 * @brief 字节码处理：转换为字符指针
 * 
 * 设置类型标记为 char 指针（值为 1）。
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
 * @brief 字节码处理：转换为整数指针
 * 
 * 设置类型标记为 int 指针（值为 2）。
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
 * @brief 字节码处理：转换为长整数指针
 * 
 * 设置类型标记为 long 指针（值为 4）。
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
 * @brief 从求值栈弹出值到结果变量
 * 
 * 用于条件跳转指令，保存比较结果。
 */
void pop_val()
{
	get_val();
	result=a1;
}

/* ========== 跳转指令处理函数 ========== */

/**
 * @brief 字节码处理：无条件跳转
 * 
 * 从字节码读取 3 字节的目标地址并跳转。
 * 如果跳转到前面（循环回跳），则刷新屏幕。
 */
void c_jmp()
{
	long t;
	t=getcode();
	t+=getcode()<<8;
	t+=getcode()<<16;
	if (NEED_REFRESH_SYN_DELAY && pLAVA+t<lPC) {
		/* 往前跳，一般是在一个循环中完成一次循环，这时候如果有图像未刷屏，则需要执行 */
		HardwareRefresh();
	}
	lPC=pLAVA+t;
	if (CheckExitKey()) {
		good_exit();
	}
}

/**
 * @brief 字节码处理：条件跳转（结果为零时跳转）
 * 
 * 如果 result == 0，则执行跳转；否则跳过跳转地址字节。
 */
void c_jmpe()
{
	if (result==0) {
		c_jmp();
	} else {
		/* 跳过 3 字节的目标地址 */
		getcode();
		getcode();
		getcode();
	}
}

/**
 * @brief 字节码处理：条件跳转（结果非零时跳转）
 * 
 * 如果 result != 0，则执行跳转；否则跳过跳转地址字节。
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

/* ========== 函数调用相关指令处理函数 ========== */

/**
 * @brief 字节码处理：设置栈指针
 * 
 * 从字节码读取栈指针值，用于初始化局部栈。
 */
void set_sp()
{
	local_sp=getcode();
	local_sp+=getcode()<<8;
	if (RamBits>16) local_sp+=getcode()<<16;
}

/**
 * @brief 字节码处理：函数调用
 * 
 * 保存返回地址到栈，然后跳转到目标函数。
 */
void c_call()
{
	long t;
	uint32_t call_addr;
	/* 保存调用位置的行号和 PC 地址 */
	if (call_line_top < 1024) {
		call_line_stack[call_line_top] = d_line;
		call_addr_stack[call_line_top] = (lPC - 3 - pLAVA);  /* TK_CALL 指令的地址 */
		call_line_top++;
	}
	/* 保存返回地址（当前 lPC + 3，跳过跳转地址字节） */
	lRamWrite(local_sp,(byte)((lPC+3-pLAVA)&0xff));
	lRamWrite(local_sp+1,(byte)(((lPC+3-pLAVA)>>8)&0xff));
	lRamWrite(local_sp+2,(byte)(((lPC+3-pLAVA)>>16)&0xff));
	/* 读取目标地址并跳转 */
	t=getcode();
	t+=getcode()<<8;
	t+=getcode()<<16;
	lPC=pLAVA+t;
	if (CheckExitKey()) {
		good_exit();
	}
}

/**
 * @brief 字节码处理：函数入口（设置局部变量帧）
 * 
 * 建立新的函数栈帧：
 * 1. 保存旧的基址指针
 * 2. 设置新的基址指针
 * 3. 分配局部变量空间
 * 4. 将参数从求值栈复制到局部变量区
 */
void add_bp()
{
	long t;
	byte t2;
	int i;
	
	/* 保存并设置基址指针 */
	t=local_bp;
	local_bp=local_sp;
	lRamWrite(local_bp+3,(byte)(t&0xff));
	lRamWrite(local_bp+4,(byte)((t>>8)&0xff));
	if (RamBits>16) lRamWrite(local_bp+5,(byte)((t>>16)&0xff));
	
	/* 分配局部变量空间 */
	t=getcode();
	t+=getcode()<<8;
	if (RamBits>16) t+=getcode()<<16;
	local_sp=local_bp+(t&0xffffff);
	
	/* 复制参数到局部变量区 */
	t=getcode()*4;  /* 参数个数 * 4 字节 */
	if (t) {
		eval_top-=(word)t;
		t2=eval_top;
		i=0;
		/* 根据地址位宽决定参数存储位置 */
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
 * @brief 字节码处理：函数返回
 * 
 * 恢复调用者的栈帧：
 * 1. 恢复栈指针
 * 2. 从栈中读取返回地址并跳转
 * 3. 恢复基址指针
 * 4. 更新当前函数 ID
 */
void sub_bp()
{
	long t;
	local_sp=local_bp;
	
	/* 读取返回地址 */
	t=lRamRead(local_bp);
	t+=lRamRead(local_bp+1)<<8;
	t+=lRamRead(local_bp+2)<<16;
	lPC=pLAVA+t;
	
	/* 恢复基址指针 */
	t=lRamRead(local_bp+3);
	t+=lRamRead(local_bp+4)<<8;
	if (RamBits>16) t+=lRamRead(local_bp+5)<<16;
	local_bp=t&0xffffff;
	
	/* 恢复函数 ID 和行号 */
	if (func_top) {
		func_top--;
		cur_funcid = func_stack[func_top];
		d_line = line_stack[func_top];
	}
	if (call_line_top > 0) {
		call_line_top--;
	}
}

/* ========== 其他字节码指令处理函数 ========== */

/**
 * @brief 字节码处理：预设数据块
 * 
 * 从字节码读取数据并写入指定内存位置。
 * 用于初始化全局变量或常量数据。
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
 * @brief 字节码处理：设置加密密钥
 * 
 * 从字节码读取密钥值，用于解密后续的字符串常量。
 */
void c_secret()
{
	secret=getcode();
}

/**
 * @brief 字节码处理：加载全部（占位）
 * 
 * 预留指令，当前未实现具体功能。
 */
void c_loadall()
{
	;
}

/* ========== 快速算术运算函数（立即数操作） ========== */

/**
 * @brief 从字节码读取 16 位有符号立即数
 */
void getint()
{
	a3=getcode();
	a3+=getcode()<<8;
	if (a3&0x8000) a3|=0xffff0000;  /* 符号扩展 */
}

/**
 * @brief 字节码处理：快速加法（与立即数相加）
 */

void cal_qadd()
{
	get_val();
	getint();
	a1+=a3;
	put_val();
}

/**
 * @brief 字节码处理：快速减法（与立即数相减）
 */
void cal_qsub()
{
	get_val();
	getint();
	a1-=a3;
	put_val();
}

/**
 * @brief 字节码处理：快速乘法（与立即数相乘）
 */
void cal_qmul()
{
	get_val();
	getint();
	a1*=a3;
	put_val();
}

/**
 * @brief 字节码处理：快速除法（除以立即数）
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
 * @brief 字节码处理：快速取模（对立即数取模）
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
 * @brief 字节码处理：快速左移（移立即数位）
 */
void cal_qlshift()
{
	get_val();
	getint();
	a1<<=a3;
	put_val();
}

/**
 * @brief 字节码处理：快速右移（移立即数位）
 */
void cal_qrshift()
{
	get_val();
	getint();
	a1=(uint32_t)a1>>a3;
	put_val();
}

/**
 * @brief 字节码处理：快速相等比较（与立即数比较）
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
 * @brief 字节码处理：快速不等比较（与立即数比较）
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
 * @brief 字节码处理：快速大于比较（与立即数比较）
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
 * @brief 字节码处理：快速小于比较（与立即数比较）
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
 * @brief 字节码处理：快速大于等于比较（与立即数比较）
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
 * @brief 字节码处理：快速小于等于比较（与立即数比较）
 */
void cal_qle()
{
	get_val();
	getint();
	if (a1<=a3) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/* ========== 类型转换函数 ========== */

/**
 * @brief 字节码处理：整数转浮点数
 */
void c_icf()
{
	get_val();
	a1=f2i((float)a1);
	put_val();
}

/**
 * @brief 字节码处理：浮点数转整数
 */
void c_fci()
{
	get_val();
	a1=(int32_t)(i2f(a1));
	put_val();
}

/**
 * @brief 字节码处理：长整数转字符（截断）
 */
void c_lcc()
{
	get_val();
	a1&=0xff;
	put_val();
}

/**
 * @brief 字节码处理：长整数转整数（带符号扩展）
 */
void c_lci()
{
	get_val();
	a1&=0xffff;
	if (a1&0x8000) a1|=0xffff0000;
	put_val();
}

/* ========== 浮点运算函数 ========== */

/**
 * @brief 字节码处理：浮点数加法 (float + float)
 */
void cal_addff()
{
	get_vals();
	a1=f2i(i2f(a1)+i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数加整数 (float + int)
 */
void cal_addf()
{
	get_vals();
	a1=f2i(i2f(a1)+a3);
	put_val();
}

/**
 * @brief 字节码处理：整数加浮点数 (int + float)
 */
void cal_add0f()
{
	get_vals();
	a1=f2i(a1+i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数减法 (float - float)
 */
void cal_subff()
{
	get_vals();
	a1=f2i(i2f(a1)-i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数减整数 (float - int)
 */
void cal_subf()
{
	get_vals();
	a1=f2i(i2f(a1)-a3);
	put_val();
}

/**
 * @brief 字节码处理：整数减浮点数 (int - float)
 */
void cal_sub0f()
{
	get_vals();
	a1=f2i(a1-i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数乘法 (float * float)
 */
void cal_mulff()
{
	get_vals();
	a1=f2i(i2f(a1)*i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数乘整数 (float * int)
 */
void cal_mulf()
{
	get_vals();
	a1=f2i(i2f(a1)*a3);
	put_val();
}

/**
 * @brief 字节码处理：整数乘浮点数 (int * float)
 */
void cal_mul0f()
{
	get_vals();
	a1=f2i(a1*i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数除法 (float / float)
 */
void cal_divff()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(i2f(a1)/i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数除整数 (float / int)
 */
void cal_divf()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(i2f(a1)/a3);
	put_val();
}

/**
 * @brief 字节码处理：整数除浮点数 (int / float)
 */
void cal_div0f()
{
	get_vals();
	if (a3==0) div0_err();
	a1=f2i(a1/i2f(a3));
	put_val();
}

/**
 * @brief 字节码处理：浮点数取负 (-float)
 */
void push_sub0f()
{
	get_val();
	a1=f2i(0-i2f(a1));
	put_val();
}

/* ========== 浮点比较函数 ========== */

/**
 * @brief 字节码处理：浮点数小于比较
 */
void cal_lessf()
{
	get_vals();
	if (i2f(a1)<i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数大于比较
 */
void cal_greatf()
{
	get_vals();
	if (i2f(a1)>i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数相等比较
 */
void cal_equf()
{
	get_vals();
	if (i2f(a1)==i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数不等比较
 */
void cal_neqf()
{
	get_vals();
	if (i2f(a1)!=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数小于等于比较
 */
void cal_lef()
{
	get_vals();
	if (i2f(a1)<=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数大于等于比较
 */
void cal_gef()
{
	get_vals();
	if (i2f(a1)>=i2f(a3)) a1=LTRUE;
	else a1=LFALSE;
	put_val();
}

/**
 * @brief 字节码处理：浮点数取绝对值
 */
void c_f0()
{
	get_val();
	a1&=0x7fffffff;  /* 清除符号位 */
	put_val();
}

/* ========== 调试和控制函数 ========== */

/**
 * @brief 字节码处理：跳过指定字节数
 */
void c_pass()
{
	getcode();
}

/**
 * @brief 字节码处理：空操作
 */
void c_void()
{
	;
}

/**
 * @brief 字节码处理：设置当前行号（调试用）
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
 * @brief 字节码处理：设置当前函数 ID（调试用）
 */
void c_funcid()
{
	int line;
	line=getcode();
	line+=getcode()<<8;
	line+=getcode()<<16;
	/* 先更新 cur_funcid，再保存到 func_stack */
	cur_funcid = line;
	func_stack[func_top] = cur_funcid;
	/* 使用 call_line_stack 中保存的调用位置行号 */
	if (call_line_top > 0) {
		line_stack[func_top] = call_line_stack[call_line_top - 1];
	} else {
		line_stack[func_top] = d_line;
	}
	func_top++;
}

/* ========== 字节码指令分发表 ========== */

/**
 * @brief 基础字节码指令分发表（指令码 0x00-0x7F）
 * 
 * 每个元素对应一个字节码处理函数指针。
 * 指令码作为索引，直接调用对应的处理函数。
 */

CODES codes[]={
	sn_err,      /* 0x00: 空操作/错误 */
	push_char,   /* 0x01: 压入字符常量 */
	push_int,    /* 0x02: 压入整数常量 */
	push_long,   /* 0x03: 压入长整数常量 */
	push_vchar,  /* 0x04: 压入全局字符变量 */
	push_vint,   /* 0x05: 压入全局整数变量 */
	push_vlong,  /* 0x06: 压入全局长整数变量 */
	push_gchar,  /* 0x07: 压入全局数组字符元素 */
	push_gint,   /* 0x08: 压入全局数组整数元素 */
	push_glong,  /* 0x09: 压入全局数组长整数元素 */
	push_achar,  /* 0x0A: 压入全局字符数组地址 */
	push_aint,   /* 0x0B: 压入全局整数数组地址 */
	push_along,  /* 0x0C: 压入全局长整数数组地址 */
	push_string, /* 0x0D: 压入字符串常量 */
	push_lvchar, /* 0x0E: 压入局部字符变量 */
	push_lvint,  /* 0x0F: 压入局部整数变量 */
	push_lvlong, /* 0x10: 压入局部长整数变量 */
	push_lgchar, /* 0x11: 压入局部数组字符元素 */
	push_lgint,  /* 0x12: 压入局部数组整数元素 */
	push_lglong, /* 0x13: 压入局部数组长整数元素 */
	push_lachar, /* 0x14: 压入局部字符数组地址 */
	push_laint,  /* 0x15: 压入局部整数数组地址 */
	push_lalong, /* 0x16: 压入局部长整数数组地址 */
	push_along,  /* 0x17: 压入全局数组地址（别名） */
	push_lalong, /* 0x18: 压入局部数组地址（别名） */
	push_llong,  /* 0x19: 压入局部变量地址 */
	push_text,   /* 0x1A: _TEXT 宏（不支持） */
	push_graph,  /* 0x1B: _GRAPH 宏（不支持） */
	push_sub0,   /* 0x1C: 一元负号 */
	cal_inc,     /* 0x1D: 前置自增 */
	cal_dec,     /* 0x1E: 前置自减 */
	cal_INC,     /* 0x1F: 后置自增 */
	cal_DEC,     /* 0x20: 后置自减 */
	cal_add,     /* 0x21: 加法 */
	cal_sub,     /* 0x22: 减法 */
	cal_and,     /* 0x23: 位与 */
	cal_or,      /* 0x24: 位或 */
	push_not,    /* 0x25: 位取反 */
	cal_xor,     /* 0x26: 位异或 */
	cal_land,    /* 0x27: 逻辑与 */
	cal_lor,     /* 0x28: 逻辑或 */
	cal_lnot,    /* 0x29: 逻辑非 */
	cal_mul,     /* 0x2A: 乘法 */
	cal_div,     /* 0x2B: 除法 */
	cal_mod,     /* 0x2C: 取模 */
	cal_lshift,  /* 0x2D: 左移 */
	cal_rshift,  /* 0x2E: 右移 */
	cal_equ,     /* 0x2F: 相等比较 */
	cal_neq,     /* 0x30: 不等比较 */
	cal_le,      /* 0x31: 小于等于比较 */
	cal_ge,      /* 0x32: 大于等于比较 */
	cal_great,   /* 0x33: 大于比较 */
	cal_less,    /* 0x34: 小于比较 */
	c_let,       /* 0x35: 赋值 */
	c_ptr,       /* 0x36: 字符指针解引用 */
	c_cptr,      /* 0x37: 转换为字符指针 */
	pop_val,     /* 0x38: 弹出值到结果变量 */
	c_jmpe,      /* 0x39: 条件跳转（相等时） */
	c_jmpn,      /* 0x3A: 条件跳转（不等时） */
	c_jmp,       /* 0x3B: 无条件跳转 */
	set_sp,      /* 0x3C: 设置栈指针 */
	c_call,      /* 0x3D: 函数调用 */
	add_bp,      /* 0x3E: 函数入口 */
	sub_bp,      /* 0x3F: 函数返回 */
	good_exit,   /* 0x40: 正常退出 */
	c_preset,    /* 0x41: 预设数据 */
	push_gbuf,   /* 0x42: _GBUF 宏（不支持） */
	c_secret,    /* 0x43: 设置加密密钥 */
	c_loadall,   /* 0x44: 加载全部（占位） */
	cal_qadd,    /* 0x45: 快速加法 */
	cal_qsub,    /* 0x46: 快速减法 */
	cal_qmul,    /* 0x47: 快速乘法 */
	cal_qdiv,    /* 0x48: 快速除法 */
	cal_qmod,    /* 0x49: 快速取模 */
	cal_qlshift, /* 0x4A: 快速左移 */
	cal_qrshift, /* 0x4B: 快速右移 */
	cal_qequ,    /* 0x4C: 快速相等比较 */
	cal_qneq,    /* 0x4D: 快速不等比较 */
	cal_qgreat,  /* 0x4E: 快速大于比较 */
	cal_qless,   /* 0x4F: 快速小于比较 */
	cal_qge,     /* 0x50: 快速大于等于比较 */
	cal_qle,     /* 0x51: 快速小于等于比较 */
	c_iptr,      /* 0x52: 整数指针解引用 */
	c_lptr,      /* 0x53: 长整数指针解引用 */
	c_icf,       /* 0x54: 整数转浮点数 */
	c_fci,       /* 0x55: 浮点数转整数 */
	cal_addff,   /* 0x56: 浮点数加法 */
	cal_addf,    /* 0x57: 浮点数加整数 */
	cal_add0f,   /* 0x58: 整数加浮点数 */
	cal_subff,   /* 0x59: 浮点数减法 */
	cal_subf,    /* 0x5A: 浮点数减整数 */
	cal_sub0f,   /* 0x5B: 整数减浮点数 */
	cal_mulff,   /* 0x5C: 浮点数乘法 */
	cal_mulf,    /* 0x5D: 浮点数乘整数 */
	cal_mul0f,   /* 0x5E: 整数乘浮点数 */
	cal_divff,   /* 0x5F: 浮点数除法 */
	cal_divf,    /* 0x60: 浮点数除整数 */
	cal_div0f,   /* 0x61: 整数除浮点数 */
	push_sub0f,  /* 0x62: 浮点数取负 */
	cal_lessf,   /* 0x63: 浮点数小于比较 */
	cal_greatf,  /* 0x64: 浮点数大于比较 */
	cal_equf,    /* 0x65: 浮点数相等比较 */
	cal_neqf,    /* 0x66: 浮点数不等比较 */
	cal_lef,     /* 0x67: 浮点数小于等于比较 */
	cal_gef,     /* 0x68: 浮点数大于等于比较 */
	c_f0,        /* 0x69: 浮点数取绝对值 */
	c_ciptr,     /* 0x6A: 转换为整数指针 */
	c_clptr,     /* 0x6B: 转换为长整数指针 */
	c_lcc,       /* 0x6C: 长整数转字符 */
	c_lci,       /* 0x6D: 长整数转整数 */
	c_letx,      /* 0x6E: 扩展赋值 */
	push_ax,     /* 0x6F: 压入数组元素地址 */
	cal_idx,     /* 0x70: 带自增/自减的数组索引 */
	c_pass,      /* 0x71: 跳过字节 */
	c_void,      /* 0x72: 空操作 */
	c_debug,     /* 0x73: 设置调试行号 */
	c_funcid     /* 0x74: 设置函数 ID */
};

/* ========== 图形绘制基础函数 ========== */

/**
 * @brief 计算像素在显存中的线性地址
 * 
 * 根据当前坐标 (xx, yy) 和绘图模式计算显存地址。
 * 如果启用缓冲模式，地址会加上滚动缓冲区偏移。
 */
void ByteAddr()
{
	m1l=yy*LCD_WIDTH+xx;
	if (!no_buf) m1l+=SCROLL_CON;
}

/**
 * @brief 在当前坐标绘制单个像素
 * 
 * 根据 lcmd 指定的绘图模式设置像素：
 * - 0: 用背景色绘制
 * - 1: 用前景色绘制
 * - 2: XOR（异或）模式
 * 
 * 根据 graph_mode 支持不同的颜色深度：
 * - 1: 单色模式（0或1）
 * - 4: 16色模式（0-15）
 * - 8: 256色模式（0-255）
 */
void put_dot()
{
	if (xx>=ScreenWidth) return;  /* 在PC端允许操作最左列 */
	if (yy>=ScreenHeight) return;
	ByteAddr();
	if (graph_mode==1) {
		/* 单色模式 */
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
		/* 16色模式 */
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
		/* 256色模式 */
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
 * @brief 获取当前坐标的像素值
 * 
 * @return word 像素值
 */
word get_dot()
{
	ByteAddr();
	return BmpData[m1l];
}

/**
 * @brief 写入图形块（256色模式，前景色绘制）
 * 
 * 将数据块直接写入显存，支持镜像翻转。
 * 用于快速绘制不透明图形块。
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param data 图像数据指针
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
	/* 处理镜像翻转 */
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
		
	/* 边界裁剪 */
	if (y>=ScreenHeight) {
		temp=0x10000-y;
		if (height<=temp) return;  /* 全在画面外 */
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

	/* 写入显存 */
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
 * @brief 写入图形块（256色模式，透明色绘制）
 * 
 * 将数据块写入显存，跳过零值像素（透明效果）。
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param data 图像数据指针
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
	/* 处理镜像翻转 */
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
		
	/* 边界裁剪 */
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

	/* 写入显存（跳过透明像素） */
	xx=x_bak;yy=y;
	ByteAddr();
	disp=BmpData+m1l;
	j=height;
	while (j--) {
		i=width;
		tt=td;
		while (i--) {
			t=*tt++;
			if (t) *disp++=t;  /* 非透明像素才写入 */
			else disp++;
		}
		td+=widths;
		disp+=LCD_WIDTH-width;
	}
}

/**
 * @brief 写入图形块（256色模式，通用绘制）
 * 
 * 支持多种绘图模式的图形块写入函数。
 * 绘图模式 (lcmd):
 * - 0-2: 基本绘制模式
 * - 3: OR 模式
 * - 4: AND 模式
 * - 5: XOR 模式
 * - 6: 透明色模式
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param data 图像数据指针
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
		if (height<=temp) return; //全在画面外，不需要画
		height-=temp;
		td+=temp*widths;
		y=0;
	}
	if (y+height>ScreenHeight) height=ScreenHeight-y; //剪去出底屏部分
	if (x_bak>=ScreenWidth) {
		temp=0x10000-x_bak;
		if (width<=temp) return; //全在画面外，不需要画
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
 * @brief 通用图形块写入函数
 * 
 * 根据当前图形模式（单色、16色、256色）选择合适的写入方式，
 * 支持多种绘图模式和边界裁剪。
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param width 图像宽度
 * @param height 图像高度
 * @param data 图像数据指针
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
			if (height<=temp) return; //全在画面外，不需要画
			height-=temp;
			td+=temp*widths;
			y=0;
		}
		if (y+height>ScreenHeight) height=ScreenHeight-y; //剪去出底屏部分
		if (x_bak>=ScreenWidth) {
			temp=0x10000-x_bak;
			if (width<=temp) return; //全在画面外，不需要画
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
			if (height<=temp) return; //全在画面外，不需要画
			height-=temp;
			td+=temp*widths;
			y=0;
		}
		if (y+height>ScreenHeight) height=ScreenHeight-y; //剪去出底屏部分
		if (x_bak>=ScreenWidth) {
			temp=0x10000-x_bak;
			if (width<=temp) return; //全在画面外，不需要画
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
 * @brief 渲染 6x12 ASCII 字符
 * 
 * 将 ASCII 字符渲染到指定位置，根据当前图形模式
 * 转换位图数据为相应颜色深度。
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param c ASCII 字符码（0-127）
 */
void font_6x12(word x,word y,byte c)
{
	byte *addr;
	byte t,t2;
	int i;
	if (graph_mode==1) {
		/* 单色模式：直接使用位图数据 */
		if (c>=128) memset(patbuf,0,12);
		else memcpy(patbuf,ascii+c*12,12);
	} else if (graph_mode==4) {
		/* 16色模式：将位图转换为 4 位颜色索引 */
		if (c>=128) memset(patbuf,0,36);
		else {
			addr=ascii+c*12;
			for (i=0;i<12;i++) {
				t=*addr++;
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
		}
	} else {
		/* 256色模式：将位图转换为 8 位颜色索引 */
		if (c>=128) memset(patbuf,0,72);
		else {
			addr=ascii+c*12;
			for (i=0;i<12;i++) {
				t=*addr++;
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
	}
	write_comm(x,y,6,12,patbuf);
}

/**
 * @brief 渲染 8x16 ASCII 字符
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param c ASCII 字符码（0-127）
 */
void font_8x16(word x,word y,byte c)
{
	byte *addr;
	byte t,t2;
	int i;
	if (graph_mode==1) {
		if (c>=128) memset(patbuf,0,16);
		else memcpy(patbuf,ascii8+c*16,16);
	} else if (graph_mode==4) {
		if (c>=128) memset(patbuf,0,64);
		else {
			addr=ascii8+c*16;
			for (i=0;i<16;i++) {
				t=*addr++;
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
		}
	} else {
		if (c>=128) memset(patbuf,0,128);
		else {
			addr=ascii8+c*16;
			for (i=0;i<16;i++) {
				t=*addr++;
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
	}
	write_comm(x,y,8,16,patbuf);
}

/**
 * @brief 渲染 12x12 GB2312 汉字
 * 
 * 根据 GB2312 编码从字库中读取点阵数据并渲染。
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param c1 GB2312 第一字节（区号）
 * @param c2 GB2312 第二字节（位号）
 */
void font_12x12(word x,word y,byte c1,byte c2)
{
	byte *addr;
	byte t,t2;
	int i,j;
	/* 计算 GB2312 字库偏移 */
	if (c1<0xb0) addr=gbfont+(((c1-0xa1)*94+(c2-0xa1))*24);
	else addr=gbfont+(((c1-0xa7)*94+(c2-0xa1))*24);
	if (graph_mode==1) memcpy(patbuf,addr,24);
	else if (graph_mode==4) {
		for (i=0,j=0;i<24;i++) {
			t=*addr++;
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
			t=*addr++;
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
 * @brief 渲染 16x16 GB2312 汉字
 * 
 * @param x 目标 X 坐标
 * @param y 目标 Y 坐标
 * @param c1 GB2312 第一字节（区号）
 * @param c2 GB2312 第二字节（位号）
 */
void font_16x16(word x,word y,byte c1,byte c2)
{
	byte *addr;
	byte t,t2;
	int i;
	/* 计算 GB2312 字库偏移 */
	if (c1<0xb0) addr=gbfont16+(((c1-0xa1)*94+(c2-0xa1))*32);
	else addr=gbfont16+(((c1-0xa7)*94+(c2-0xa1))*32);
	if (graph_mode==1) memcpy(patbuf,addr,32);
	else  if (graph_mode==4) {
		for (i=0;i<32;i++) {
			t=*addr++;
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
			t=*addr++;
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

/* ========== 图形绘制辅助函数 ========== */

/**
 * @brief 从求值栈获取图形块参数
 * 
 * 弹出绘图模式、坐标等参数，用于 Block/Rectangle 等图形操作。
 */
void block_comm()
{
	get_val();
	no_buf=a1&0x40;  /* 无缓冲刷新标志 */
	lcmd=a1&3;       /* 绘图模式 */
	get_val();
	Y1=(word)a1;     /* 右下角 Y */
	get_val();
	x1=(word)a1;     /* 右下角 X */
	get_val();
	Y0=(word)a1;     /* 左上角 Y */
	get_val();
	x0=(word)a1;     /* 左上角 X */
}

/**
 * @brief 绘制垂直线
 * 
 * 使用当前绘图模式从 (x0, Y0) 到 (x0, Y1) 绘制垂直线。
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
 * @brief 绘制水平线
 * 
 * 使用当前绘图模式从 (x0, Y0) 到 (x1, Y0) 绘制水平线。
 * 调用前必须确保：Y0<ScreenHeight, x0<ScreenWidth, x1<ScreenWidth, x0<=x1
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
 * @brief 检查并修正矩形边界
 * 
 * 确保矩形坐标在屏幕范围内，交换坐标使 x0<=x1, Y0<=Y1。
 * 
 * @return int 如果矩形在屏幕内返回 1，否则返回 0
 */
int block_check()
{
	word t;
	/* 确保 Y0 <= Y1 */
	if (Y0>Y1) {
		t=Y0;
		Y0=Y1;
		Y1=t;
	}
	/* 确保 x0 <= x1 */
	if (x0>x1) {
		t=x0;
		x0=x1;
		x1=t;
	}
	/* 边界检查 */
	if (x0>=ScreenWidth) return 0;
	if (x1>=ScreenWidth) x1=ScreenWidth-1;
	if (Y0>=ScreenHeight) return 0;
	if (Y1>=ScreenHeight) Y1=ScreenHeight-1;
	return 1;
}

/**
 * @brief 检查水平线是否在屏幕内
 * 
 * @return int 如果水平线在屏幕内返回 1，否则返回 0
 */
int hline_check()
{
	word t;
	if (Y0>=ScreenHeight) return 0;  /* 线在屏幕外 */
	/* 确保 x0 <= x1 */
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
 * @brief 绘制填充矩形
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
 * @brief 绘制矩形边框
 */
void square_draw()
{
	word t;
	if (!block_check()) return;
	hline();      /* 上边 */
	vline();      /* 左边 */
	t=x0;
	x0=x1;
	vline();      /* 右边 */
	x0=t;
	Y0=Y1;
	hline();      /* 下边 */
}

/**
 * @brief 文本屏幕向上滚动一行
 */
void scr_up()
{
	memcpy(lRam+TextBuffer,lRam+TextBuffer+curr_CPR,curr_CPR*(curr_RPS-1));
	memset(lRam+TextBuffer+curr_CPR*(curr_RPS-1),0x20,curr_CPR);
	scr_off=curr_CPR*(curr_RPS-1);
	scr_x=0;
	scr_y=curr_RPS-1;
}

/* ========== 控制台输出相关变量和函数 ========== */

/** @brief verbose 模式输出缓冲区（用于 GBK 转 UTF-8） */
static char verbose_buf[256];

/** @brief verbose 缓冲区当前长度 */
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
 * @brief 输出单个字符到控制台
 * 
 * 在 verbose 模式下同时输出到标准输出（支持 GBK 转 UTF-8）。
 * 处理特殊字符：换行、回车、制表符等。
 * 
 * @param c 要输出的字符
 */
{
	if (verbose_mode) {
#ifndef _WIN32
		/* Linux/macOS: GBK 编码处理
		 * GBK 高字节: 0x81-0xFE
		 * GBK 低字节: 0x40-0xFE (包括 0x40-0x7E 和 0x80-0xFE)
		 * 当缓存中有高字节时，下一个字节必须被视为低字节
		 */
		if (verbose_buf_len > 0) {
			/* 缓存中有 GBK 高字节，这个字节是低字节 */
			verbose_buf[verbose_buf_len++] = c;
			flush_verbose_buf();
			fflush(stdout);
		} else if (c < 0x80 || c == 0x0a || c == 0x0d) {
			/* ASCII 字符或控制字符 */
			putchar(c);
			fflush(stdout);
		} else {
			/* GBK 高字节，缓存等待低字节 */
			verbose_buf[verbose_buf_len++] = c;
			if (verbose_buf_len >= sizeof(verbose_buf) - 1) {
				flush_verbose_buf();
			}
		}
#else
		/* Windows 控制台直接输出 GBK。 */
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

void update_lcd_small() //Test 没有考虑反显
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

void update_lcd_large() //Test 没有考虑反显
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
		if (flag==4) continue; //转换x.xxxxxe+0yy为x.xxxxxe+yy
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
 * @brief 系统调用：输出单个字符
 */
void c_putchar()
{
	get_val();
	cout((byte)a1);
	update_lcd_0();
}

/**
 * @brief 解析 printf/sprintf 格式字符串
 * 
 * 解析格式说明符中的宽度和对齐标志。
 * 支持的格式：
 * - %nd: 右对齐，n 位宽度
 * - %-nd: 左对齐，n 位宽度
 * - %0nd: 前导零填充，n 位宽度
 * 
 * @param s 格式字符串当前位置
 * @param digit 返回宽度值
 * @param flag 返回对齐标志（0x80=左对齐，0x40=前导零）
 * @return a32 指向格式字符的新位置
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
		if (c=='0') have_0=1;       /* 前导零标志 */
		else if (c=='-') have_fu=1; /* 左对齐标志 */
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
		if (have_fu) *flag=0x80;  /* 左对齐 */
		else if (have_0) *flag=0x40;  /* 前导零 */
	} else *flag=0;
	return s;
}

/**
 * @brief 系统调用：格式化输出 (printf)
 * 
 * 支持格式：
 * - %d: 整数
 * - %f: 浮点数
 * - %c: 字符
 * - %s: 字符串
 * - %%: 百分号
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
					if (flag==4) continue; //转换x.xxxxxe+0yy为x.xxxxxe+yy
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
		width=(word)(a1&0xfff8)>>1; //使宽度是8的整数倍
	else
		width=(word)a1;
	get_val();
	yy=(word)a1;
	if (yy >= ScreenHeight) {
		temp = 0x10000 - yy;
		if (height <= temp) return; //全在画面外
		height -= temp;
		a3 += temp * width;
		yy = 0;
	}
	get_val();
	if (graph_mode==8) xx=(word)a1;
	else xx=(word)(a1&0xfff8); //使xx是8的整数倍
	if (xx >= LCD_WIDTH) return;
	if (width==0 || height==0) return; //容错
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
				//换调色板必须刷屏，否则旧数据+新调色板会闪屏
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
 * @brief 系统调用：等待并获取按键
 * 
 * 阻塞等待用户按下按键，返回按键码。
 * 在等待过程中会定期刷新屏幕。
 */
void c_getchar()
{
	if (NEED_REFRESH_SYN_DELAY) {
		HardwareRefresh();
	}
	while (lav_key<128) {
		/* 等键时按下了像素间隙切换键也应该重新刷屏 */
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
 * @brief 系统调用：非阻塞检测按键
 * 
 * 检测是否有按键按下，不阻塞。
 * 返回 0 表示无按键，否则返回按键码。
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
 * @brief 系统调用：检测特定按键状态
 * 
 * @param a1 按键码（<128 检测特定键，>=128 检测任意键）
 * @return a1 LTRUE 表示按键按下，LFALSE 表示未按下
 */
void c_checkkey()
{
	byte k;
	int i;
	get_val();
	k=(byte)a1;
	a1=LFALSE;
	if (k<128) {
		/* 检测特定按键 */
		k=c_keyid(k);
		if (k && (cur_keyb[k])) a1=LTRUE;
	} else {
		/* 检测任意按键 */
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
 * @brief 系统调用：释放按键
 * 
 * 清除特定按键或所有按键的按下状态。
 * 
 * @param a1 按键码（<128 释放特定键，>=128 释放所有键）
 */
void c_releasekey()
{
	byte k,t;
	int i;
	get_val();
	k=(byte)a1;
	t=k;
	if (k<128) {
		/* 释放特定按键 */
		k=c_keyid(k);
		if (k) {
			cur_keyb[k]=0;
			if ((t|0x80)==lav_key) lav_key=t;
		}
	} else {
		/* 释放所有按键 */
		lav_key=0;
		for (i=0;i<sizeof(cur_keyb);i++) cur_keyb[i]=0;
	}
}

/**
 * @brief 系统调用：获取单词
 */
void c_getword()
{
	get_val();
	c_getchar();
}

/**
 * @brief 系统调用：延时
 * 
 * @param a1 延时时间（单位：毫秒）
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
 * @brief 系统调用：获取毫秒数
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
 * @brief 系统调用：获取系统时间
 * 
 * 将当前时间写入指定内存地址。
 * 时间格式：年(2字节)、月、日、时、分、秒、星期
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
 * @brief 系统调用：设置系统时间
 * 
 * 从指定内存地址读取时间并设置系统时钟。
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
 * @brief 系统调用：执行外部程序 (exec)
 * 
 * 加载并执行另一个 .lav 程序。
 * 当前程序上下文被保存到任务栈，子程序退出后恢复执行。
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
	if (!FileName[0] || (task_lev==0 && RamBits==16)) { //16位小RAM无法加载执行lav程序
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
 * @brief 系统调用：通用系统接口
 * 
 * 提供多种系统功能的统一入口：
 * - 0: GetPID - 获取进程 ID
 * - 1: SetBrightness - 设置亮度
 * - 2: GetBrightness - 获取亮度
 * - 3-11: 串口通信相关
 * - 12: RamRead - 读取 RAM
 * - 13-14: 磁盘操作
 * - 15: FlmDecode - FLM 解码
 * - 20: PY2GB - 拼音转汉字
 * - 29: FindFileEx - 扩展文件查找
 * - 30: GetFileNumEx - 扩展文件计数
 * - 31: GetTickCount - 获取时钟滴答
 * - 32: PeekMessage - 获取触摸消息
 * - 33: GetFileAttributes - 获取文件属性
 * - 34: GetNanoSeconds - 获取纳秒时间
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
	case 15: /* FlmDecode - 解码 FLM 压缩格式 */
		FlmDecode();
		break;
	case 20: /* PY2GB - 拼音转汉字 */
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
	case 32: /* PeekMessage - 获取触摸消息 */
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
 * @brief 系统调用：设置调色板
 * 
 * 设置指定范围的调色板颜色。
 * 
 * @param addr 颜色数据地址（每个颜色 3 字节：R, G, B）
 * @param a1 起始调色板索引
 * @param a3 颜色数量
 */
void c_setpalette()
{
	a32 addr;

	get_val();
	if (RamBits>16) addr=a1&0xffffff;
	else addr=a1&0xffff;
	get_vals();
	a1&=0xff;       /* 起始索引 */
	a3&=0x7fff;     /* 颜色数量 */
	if (a1+a3>256) a3=256-a1;
	lav_setpalette((byte)a1,a3,lRam+addr);
	a1=a3;
	put_val();
}

/**
 * @brief 系统调用字节码指令分发表（指令码 0x80-0xFF）
 * 
 * 当字节码最高位为 1 时，使用此表分发系统调用。
 */
CODES codes2[]={
	c_putchar,     /* 0x80: 输出字符 */
	c_getchar,     /* 0x81: 获取字符 */
	c_printf,      /* 0x82: 格式化输出 */
	c_strcpy,      /* 0x83: 字符串复制 */
	c_strlen,      /* 0x84: 字符串长度 */
	c_setscreen,   /* 0x85: 设置屏幕模式 */
	c_updatelcd,   /* 0x86: 更新 LCD 显示 */
	c_delay,       /* 0x87: 延时 */
	c_writeblock,  /* 0x88: 写入图形块 */
	scroll_to_lcd, /* 0x89: 滚动到 LCD */
	c_textout,     /* 0x8A: 文本输出 */
	c_block,       /* 0x8B: 填充矩形 */
	c_rectangle,   /* 0x8C: 矩形边框 */
	c_exit,        /* 0x8D: 退出程序 */
	c_clearscreen, /* 0x8E: 清屏 */
	c_abs,         /* 0x8F: 绝对值 */
	c_rand,        /* 0x90: 随机数 */
	c_srand,       /* 0x91: 设置随机种子 */
	c_locate,      /* 0x92: 定位光标 */
	c_inkey,       /* 0x93: 检测按键 */
	c_point,       /* 0x94: 画点 */
	c_getpoint,    /* 0x95: 取点 */
	c_line,        /* 0x96: 画线 */
	c_box,         /* 0x97: 画矩形 */
	c_circle,      /* 0x98: 画圆 */
	c_ellipse,     /* 0x99: 画椭圆 */
	c_beep,        /* 0x9A: 蜂鸣（占位） */
	c_isalnum,     /* 0x9B: 字符分类 */
	c_isalpha,     /* 0x9C: 字母判断 */
	c_iscntrl,     /* 0x9D: 控制字符判断 */
	c_isdigit,     /* 0x9E: 数字判断 */
	c_isgraph,     /* 0x9F: 图形字符判断 */
	c_islower,     /* 0xA0: 小写字母判断 */
	c_isprint,     /* 0xA1: 可打印字符判断 */
	c_ispunct,     /* 0xA2: 标点符号判断 */
	c_isspace,     /* 0xA3: 空白字符判断 */
	c_isupper,     /* 0xA4: 大写字母判断 */
	c_isxdigit,    /* 0xA5: 十六进制数字判断 */
	c_strcat,      /* 0xA6: 字符串连接 */
	c_strchr,      /* 0xA7: 查找字符 */
	c_strcmp,      /* 0xA8: 字符串比较 */
	c_strstr,      /* 0xA9: 查找子串 */
	c_tolower,     /* 0xAA: 转小写 */
	c_toupper,     /* 0xAB: 转大写 */
	c_memset,      /* 0xAC: 内存填充 */
	c_memcpy,      /* 0xAD: 内存复制 */
	c_fopen,       /* 0xAE: 打开文件 */
	c_fclose,      /* 0xAF: 关闭文件 */
	c_fread,       /* 0xB0: 读文件 */
	c_fwrite,      /* 0xB1: 写文件 */
	c_fseek,       /* 0xB2: 文件定位 */
	c_ftell,       /* 0xB3: 获取文件位置 */
	c_feof,        /* 0xB4: 文件结束判断 */
	c_rewind,      /* 0xB5: 文件回绕 */
	c_getc,        /* 0xB6: 读字符 */
	c_putc,        /* 0xB7: 写字符 */
	c_sprintf,     /* 0xB8: 格式化字符串 */
	c_makedir,     /* 0xB9: 创建目录 */
	c_deletefile,  /* 0xBA: 删除文件 */
	c_getms,       /* 0xBB: 获取毫秒 */
	c_checkkey,    /* 0xBC: 检测按键状态 */
	c_memmove,     /* 0xBD: 内存移动 */
	c_crc16,       /* 0xBE: CRC16 校验 */
	c_jiami,       /* 0xBF: 加密 */
	c_chdir,       /* 0xC0: 改变目录 */
	c_filelist,    /* 0xC1: 文件列表 */
	c_gettime,     /* 0xC2: 获取时间 */
	c_settime,     /* 0xC3: 设置时间 */
	c_getword,     /* 0xC4: 获取单词 */
	c_xdraw,       /* 0xC5: 特殊绘图 */
	c_releasekey,  /* 0xC6: 释放按键 */
	c_getblock,    /* 0xC7: 获取图形块 */
	c_sin,         /* 0xC8: 正弦函数 */
	c_cos,         /* 0xC9: 余弦函数 */
	c_fill,        /* 0xCA: 填充（占位） */
	c_setgraphmode,/* 0xCB: 设置图形模式 */
	c_setbgcolor,  /* 0xCC: 设置背景色 */
	c_setfgcolor,  /* 0xCD: 设置前景色 */
	c_setlist,     /* 0xCE: 设置列表 */
	c_fade,        /* 0xCF: 淡入淡出 */
	c_exec,        /* 0xD0: 执行程序 */
	c_findfile,    /* 0xD1: 查找文件 */
	c_getfilenum,  /* 0xD2: 获取文件数 */
	c_system,      /* 0xD3: 系统调用 */
	c_math,        /* 0xD4: 数学函数 */
	c_setpalette,  /* 0xD5: 设置调色板 */
	c_getcmdline   /* 0xD6: 获取命令行 */
};

/**
 * @brief LavaX 虚拟机主循环
 * 
 * 这是虚拟机的核心执行函数：
 * 1. 初始化 Shell 程序
 * 2. 设置命令行参数
 * 3. 进入字节码执行循环
 * 
 * 字节码执行流程：
 * - 读取一个字节作为指令码
 * - 如果指令码 < 0x80，使用 codes[] 分发表
 * - 如果指令码 >= 0x80，使用 codes2[] 分发表
 * - 调用对应的处理函数执行指令
 * - 循环直到 force_exit_lav 被设置
 */
void main_loop()
{
	int t;
	CODES code;

	/* 初始化并加载 Shell 程序 */
	pLAVA=(byte*)shell_init();
	
	/* 检查是否成功加载 LavaX 程序 */
	if (!pLAVA) {
		mylog("Error: Failed to load LavaX program, exiting.\n");
		return;
	}

	/* 初始化程序路径和命令行参数 */
	strcpy(VirtualFullName, lavFilePath);
	
	/* CMDLINE 只使用文件名，不使用完整路径 */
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
		/* 参数也只使用最后一部分（去掉路径前缀） */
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

	/* 重置虚拟机状态 */
	lavReset();
	
	/* 字节码执行主循环 */
	for (;;) {
		/* 检查退出标志 */
		if (force_exit_lav) return;
		
		/* 获取指令码 */
		t=getcode();
		/* 根据最高位选择分发表 */
		if (t&0x80) {
			/* 系统调用指令 (0x80-0xFF) */
			code=codes2[t&0x7f];
			(*code)();
		} else {
			/* 基础指令 (0x00-0x7F) */
			code=codes[t];
			(*code)();
		}
	}
}
