/**
 * @file hardware.c
 * @brief LavaX 虚拟机硬件抽象层
 *
 * 本文件实现了 LavaX 虚拟机的硬件抽象层，提供以下功能：
 * 1. 按键输入处理 - 支持键盘按键到 LavaX 按键码的映射
 * 2. 游戏手柄支持 - 处理游戏手柄/控制器的输入
 * 3. 时间管理 - 获取和设置系统时间、计时器功能
 * 4. 触摸输入 - 触摸屏输入接口（预留）
 *
 * 按键映射支持配置文件自定义，可以将键盘按键映射到 LavaX 虚拟按键。
 */

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <SDL2/SDL.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif
#include "base.h"

/*============================================================================
 * 全局变量定义
 *============================================================================*/

/** @brief 当前按键值（volatile 确保多线程可见性） */
volatile byte lav_key;

/** @brief 当前键盘状态数组 */
byte cur_keyb[128];

/** @brief 上一帧键盘状态数组（用于检测按键按下事件） */
byte old_keyb[128];

/** @brief 默认按键码映射表
 *
 * 索引对应 LavaX 虚拟按键ID，值为对应的键盘扫描码：
 * - 0: 无按键
 * - 1: UP     -> 0x14
 * - 2: DOWN   -> 0x15
 * - 3: LEFT   -> 0x17
 * - 4: RIGHT  -> 0x16
 * - 5: A      -> 0x0d (回车)
 * - 6: B      -> 0x1b (ESC)
 * - 7: SELECT -> 0x1c (F1)
 * - 8: START  -> 0x1d (F2)
 * - 9: L1     -> 0x13 (PageUp)
 * - 10: R1    -> 0x0e (PageDown)
 * - 11: X     -> 0x1f (F4)
 * - 12: Y     -> 0x19 (Help/菜单键)
 */
const byte default_key_code[]={0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19};

/** @brief 当前使用的按键码映射表（可被配置文件修改） */
static byte key_code[]={

	0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19,

	/* 扩展按键映射 */
	0,0,0,0,0,0,28,29,30,31,
	'q','w','e','r','t','y','u','i','o','p',
	'a','s','d','f','g','h','j','k','l',13,
	'z','x','c','v','b','n','m',19,20,14,
	25,26,18,27,'0','.',' ',23,21,22};

/** @brief 按键位掩码数组
 *
 * 用于将按键状态转换为位图格式，每个元素对应一个按键的位掩码
 */
const word kb[]={0,64,128,32,16,1,2,4,8,512,256,1024,2048};

/** @brief LavaX 虚拟按键名称数组
 *
 * 用于配置文件解析和显示，索引与虚拟按键ID对应
 */
static char* key_name[]={
	"","UP","DOWN","LEFT","RIGHT","A","B","SELECT","START","L1","R1","X","Y"
};

/** @brief LavaX 按键码映射结构体
 *
 * 用于将按键名称字符串转换为对应的扫描码
 */
struct s_lava_key_code
{
	char *name;   /**< 按键名称 */
	byte code;    /**< 对应的扫描码 */
};

/** @brief LavaX 按键码映射表
 *
 * 支持在配置文件中使用的按键名称
 */
static struct s_lava_key_code lava_key_code[]={
	{"F1",0x1c},{"F2",0x1d},{"F3",0x1e},{"F4",0x1f},
	{"HELP",0x19},{"SHIFT",0x1a},{"CAPS",0x12},{"ESC",0x1b},{"ENTER",0x0d},
	{"UP",0x14},{"DOWN",0x15},{"LEFT",0x17},{"RIGHT",0x16},{"PAGEUP",0x13},{"PAGEDOWN",0x0e},
	{"SPACE",0x20},{"POINT",0x2e}
};

/** @brief 时间全局变量（年） */
int s_year;
/** @brief 时间全局变量（月） */
int s_month;
/** @brief 时间全局变量（日） */
int s_day;
/** @brief 时间全局变量（时） */
int s_hour;
/** @brief 时间全局变量（分） */
int s_min;
/** @brief 时间全局变量（秒） */
int s_sec;
/** @brief 时间全局变量（星期，0=周日） */
int s_week;

/*============================================================================
 * 触摸输入函数
 *============================================================================*/

/**
 * @brief 获取触摸输入状态
 *
 * 获取当前触摸屏的输入状态。当前实现为存根函数，
 * 返回无触摸状态（pushed=0）。
 *
 * @param touch 触摸状态结构体指针，用于返回触摸信息
 *              - pushed: 是否按下（1=按下，0=未按下）
 *              - x, y: 触摸坐标
 *              - rawX, rawY: 原始触摸坐标
 */
void GetTouch(struct TOUCH *touch)
{
	touch->pushed=0;
	touch->x=0;
	touch->y=0;
	touch->rawX=touch->x;
	touch->rawY=touch->y;
}

/*============================================================================
 * 按键配置函数
 *============================================================================*/

/**
 * @brief 保存当前按键配置到任务上下文
 *
 * 将当前的按键映射表保存到当前任务的上下文中，
 * 用于任务切换时保存和恢复按键配置。
 */
void SaveKeyCode()
{
	memcpy(task[task_lev].key_code,key_code,sizeof(default_key_code));
}

/**
 * @brief 从任务上下文加载按键配置
 *
 * 从当前任务的上下文中恢复按键映射表，
 * 用于任务切换时恢复之前的按键配置。
 */
void LoadKeyCode()
{
	memcpy(key_code,task[task_lev].key_code,sizeof(default_key_code));
}

/**
 * @brief 设置按键配置
 *
 * 初始化按键配置并读取配置文件。首先将按键映射表重置为默认值，
 * 然后从指定的配置文件中读取自定义映射。
 *
 * @param cfg 配置文件路径
 */
void SetKeyCode(char *cfg)
{
	memcpy(key_code,default_key_code,sizeof(default_key_code));
	ReadConfig(cfg);
}

/**
 * @brief 配置单个按键映射
 *
 * 解析配置项，将指定的虚拟按键映射到实际的键盘按键。
 * 配置格式支持：
 * - 预定义按键名称（如 F1, UP, ENTER 等）
 * - 单个字符（A-Z, 0-9）
 * - 数字扫描码（十进制或八进制格式）
 *
 * @param name 虚拟按键名称（如 "UP", "A", "B" 等）
 * @param val 实际按键值（可以是名称、字符或数字）
 * @return 1 表示配置成功，0 表示配置失败
 *
 * @example
 * ConfigKey("UP", "w")      // 将 UP 映射到 W 键
 * ConfigKey("A", "ENTER")   // 将 A 映射到回车键
 * ConfigKey("B", "0x1b")    // 将 B 映射到 ESC 键（八进制）
 */
int ConfigKey(char *name,char *val)
{
	int i,id;
	byte code;

	/* 查找虚拟按键名称对应的ID */
	id=0;
	for (i=0;i<sizeof(key_name)/sizeof(key_name[0]);i++) {
		if (!strcmp(name,key_name[i])) {
			id=i;
			break;
		}
	}
	if (!id) {
		return 0;  /* 未找到对应的虚拟按键名称 */
	}

	/* 尝试从预定义按键码表中查找 */
	code=0;
	for (i=0;i<sizeof(lava_key_code)/sizeof(lava_key_code[0]);i++) {
		if (!strcmp(val,lava_key_code[i].name)) {
			code=lava_key_code[i].code;
			break;
		}
	}

	/* 如果不是预定义名称，尝试解析为字符或数字 */
	if (!code) {
		if (strlen(val)==1) {
			/* 单个字符：大写字母转小写，数字直接使用 */
			if (val[0]>='A' && val[0]<='Z') {
				code=val[0]+0x20;
			} else if (val[0]>='0' && val[0]<='9') {
				code=val[0];
			}
		} else if (strlen(val)>=2) {
			/* 数字字符串：以0开头视为八进制，否则为十进制 */
			if (val[0]=='0') {
				code=atoi(val+1);
			} else {
				code=atoi(val);
			}
		}
	}

	/* 验证并设置按键码 */
	if (code && code<128) {
		key_code[id]=code;
		dprintf("SET KEY %s=0x%x\n",name,code);
		return 1;
	}
	return 0;
}

/*============================================================================
 * 按键查询函数
 *============================================================================*/

/**
 * @brief 根据扫描码查找虚拟按键ID
 *
 * 将实际的键盘扫描码转换为 LavaX 虚拟按键ID。
 * 用于处理键盘输入时确定对应的虚拟按键。
 *
 * @param k 键盘扫描码
 * @return 虚拟按键ID（1-12），未找到返回0
 */
int c_keyid(byte k)
{
	int i;
	for (i=1;i<sizeof(key_code);i++) {
		if (k==key_code[i]) {
			return i;
		}
	}
	return 0;
}

/**
 * @brief 根据虚拟按键ID获取扫描码
 *
 * 将 LavaX 虚拟按键ID转换为实际的键盘扫描码。
 *
 * @param k 虚拟按键ID
 * @return 对应的键盘扫描码
 */
byte c_keyval(byte k)
{
	return key_code[k];
}

/*============================================================================
 * 键盘状态函数
 *============================================================================*/

/**
 * @brief 获取虚拟键状态
 *
 * 获取扩展按键（非默认按键）的状态。
 * 当前实现将扩展区域清零。
 *
 * @param k 键盘状态数组指针
 */
static void GetVKeyState(byte *k)
{
	memset(k+sizeof(default_key_code),0,sizeof(key_code)-sizeof(default_key_code));
}

/**
 * @brief 获取键盘状态
 *
 * 根据按键位图更新键盘状态数组。
 * 按位检测每个按键是否被按下。
 *
 * @param k 键盘状态数组指针（输出）
 * @param key 按键位图（每位代表一个按键状态）
 */
static void getKeyboardState(byte *k,word key)
{
	word i;

	for (i=1;i<sizeof(kb)/sizeof(kb[0]);i++) {
		if (key & kb[i]) k[i]=0;  /* 位为1表示按键释放 */
		else k[i]=1;              /* 位为0表示按键按下 */
	}
	GetVKeyState(k);
}

/**
 * @brief 更新游戏手柄状态
 *
 * 处理游戏手柄/控制器的输入，更新按键状态。
 * 检测按键按下事件并设置 lav_key 变量。
 *
 * 按键值格式：
 * - 高位（0x80）表示新按键按下事件
 * - 低7位为实际的扫描码
 *
 * @param vk 按键位图（来自 SDL 或其他输入系统）
 */
void SetGamePad(int vk)
{
	int i;

	/* 保存上一帧的键盘状态 */
	memcpy(old_keyb, cur_keyb, sizeof(cur_keyb));

	/* 获取当前键盘状态 */
	getKeyboardState(cur_keyb, vk);

	/* 检测新按键按下事件 */
	if (lav_key < 128) {
		for (i = 1; i < sizeof(key_code); i++) {
			if (cur_keyb[i]) {
				if (!old_keyb[i]) {
					/* 按键刚按下，设置按键值（高位1表示按下事件） */
					lav_key = key_code[i] | 0x80;
					break;
				}
			}
		}
	}
}

/*============================================================================
 * 时间管理函数
 *============================================================================*/

/**
 * @brief 获取系统本地时间
 *
 * 从操作系统获取当前本地时间，并更新全局时间变量。
 * 获取的值包括：年、月、日、时、分、秒、星期。
 */
void GetLocalTime_os()
{
	struct tm* ptm;
	time_t now = time(NULL);
	ptm = localtime(&now);
	s_year = ptm->tm_year + 1900;  /* tm_year 是从1900开始的年数 */
	s_month = ptm->tm_mon + 1;     /* tm_mon 是0-11 */
	s_day = ptm->tm_mday;
	s_hour = ptm->tm_hour;
	s_min = ptm->tm_min;
	s_sec = ptm->tm_sec;
	s_week = ptm->tm_wday;         /* 0=周日, 1-6=周一到周六 */
}

/**
 * @brief 设置系统本地时间
 *
 * 将全局时间变量中的值设置为系统时间。
 * Windows 使用 SetLocalTime API，Linux 使用 clock_settime。
 *
 * @note Linux 下需要 root 权限才能设置系统时间
 */
void SetLocalTime_os()
{
#ifdef _WIN32
	SYSTEMTIME stime;
	stime.wYear = s_year;
	stime.wMonth = s_month;
	stime.wDay = s_day;
	stime.wHour = s_hour;
	stime.wMinute = s_min;
	stime.wSecond = s_sec;
	stime.wDayOfWeek = 0;
	SetLocalTime(&stime);
#else
	struct tm stm;
	struct timespec ts;
	stm.tm_year = s_year - 1900;
	stm.tm_mon = s_month - 1;
	stm.tm_mday = s_day;
	stm.tm_hour = s_hour;
	stm.tm_min = s_min;
	stm.tm_sec = s_sec;
	stm.tm_isdst = 0;
	ts.tv_sec = mktime(&stm);
	ts.tv_nsec = 0;
	clock_settime(CLOCK_REALTIME, &ts);
#endif
}

/**
 * @brief 获取毫秒时间值
 *
 * 获取当前时间的毫秒部分，转换为 0-255 的范围。
 * 用于 LavaX 程序中获取精确的时间值。
 *
 * @return 毫秒值（0-255），将1000ms映射到256个单位
 */
int GetMillisecond_os()
{
#ifdef _WIN32
	SYSTEMTIME stime;
	int ms;
	GetLocalTime(&stime);
	ms = stime.wMilliseconds * 256 / 1000;
	if (ms >= 256) ms = 255;
	return ms;
#else
	struct timeval stime;
	int ms;
	gettimeofday(&stime, NULL);
	/* 将微秒转换为 0-255 范围 */
	ms = stime.tv_usec * 32 / 125000;
	return ms & 0xff;
#endif
}

/**
 * @brief 获取系统计数器值
 *
 * 获取系统启动以来的计数器值（以256ms为单位）。
 * 使用 SDL_GetTicks() 获取毫秒数并转换。
 *
 * @return 计数器值（每256ms增加1）
 */
long GetTickCount_os()
{
	return (long)(SDL_GetTicks() * 0.256);
}

/**
 * @brief 延时函数
 *
 * 使当前线程休眠指定的毫秒数。
 * 使用 SDL_Delay 实现跨平台延时。
 *
 * @param ms 延时毫秒数
 */
void Sleep_os(int ms)
{
	SDL_Delay(ms);
}

/**
 * @brief 获取纳秒级时间戳
 *
 * 获取高精度时间戳，用于精确计时。
 * Windows 使用 QueryPerformanceCounter，
 * Linux 使用 clock_gettime 获取单调时间。
 *
 * @return 时间戳（单位为100纳秒）
 */
long GetNanoSeconds_os()
{
#ifdef _WIN32
	__int64 Count = 0;
	QueryPerformanceCounter((LARGE_INTEGER*)&Count);
	return (long)Count;
#else
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC,&ts);
	/* 转换为100纳秒单位 */
	return (long)((long long)ts.tv_sec*10000000+ts.tv_nsec/100);
#endif
}