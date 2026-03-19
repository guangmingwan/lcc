/**
 * @file base.h
 * @brief LavaX 虚拟机基础类型和核心定义
 * 
 * 本文件定义了 LavaX 虚拟机的基础数据类型、像素格式配置、按键映射、
 * 任务结构体以及全局变量声明。这是虚拟机运行的核心基础设施。
 * 
 * 主要内容包括：
 * - 基础类型定义（byte, word, u32 等）
 * - 像素大小和调色板配置
 * - LCD 屏幕尺寸常量
 * - 按键码定义
 * - 触摸和任务结构体
 * - 全局变量和函数声明
 */

/* 基础类型定义 */
typedef unsigned char byte;     /* 8位无符号字节类型 */
typedef unsigned short word;    /* 16位无符号短整型 */
typedef unsigned int a32;       /* 32位地址类型（用于内存地址） */
typedef unsigned int u32;       /* 32位无符号整型 */

#include "comm_set.h"

/**
 * @brief 像素大小配置
 * 
 * PIXEL_SIZE 决定了每个像素占用的字节数：
 * - 1: 8位调色板模式（256色）
 * - 2: 16位真彩色模式（RGB565）
 * - 4: 32位真彩色模式（RGBA8888）
 * 
 * 根据测试，16位真彩色模式比调色板模式渲染更快
 */
#define PIXEL_SIZE      2   /* 像素字节数：1=调色板模式, 2=16位真彩色, 4=32位真彩色 */

#if PIXEL_SIZE == 1
/**
 * @brief 调色板索引转换宏（8位模式）
 * @param n 调色板索引值
 * @return 直接返回索引值
 */
#define PAL(n)          (n)

/** @brief 像素数据类型（8位模式） */
#define PIXEL_TYPE      byte

#elif   PIXEL_SIZE == 2
/**
 * @brief 调色板索引转换宏（16位模式）
 * @param n 调色板索引值
 * @return 从调色板表查找到的16位颜色值
 */
#define PAL(n)          pal[n]

/** @brief 像素数据类型（16位模式） */
#define PIXEL_TYPE      word

#else
/**
 * @brief 调色板索引转换宏（32位模式）
 * @param n 调色板索引值
 * @return 从调色板表查找到的32位颜色值
 */
#define PAL(n)          pal[n]

/** @brief 像素数据类型（32位模式） */
#define PIXEL_TYPE      u32
#endif

/**
 * @brief 调试打印宏
 * 
 * 在双屏模式下使用 printf 输出调试信息到控制台
 */
//#ifdef USE_TWO_LCD
#define dprintf printf
//#else
//#define dprintf G16DPrintf
//#endif

/**
 * @defgroup VirtualKeyCodes 虚拟按键码
 * @{
 */

/** @brief 虚拟按键起始码 */
#define VKEY_START	64

/** @} */ /* VirtualKeyCodes */

/**
 * @defgroup LCDDimensions LCD 屏幕尺寸
 * @{
 */

/** @brief LCD 屏幕宽度（像素） */
#define LCD_WIDTH	320

/** @brief LCD 屏幕高度（像素） */
#define LCD_HEIGHT	240

/** @brief 屏幕滚动区域大小（总像素数） */
#define	SCROLL_CON	(LCD_WIDTH*LCD_HEIGHT)

/** @} */ /* LCDDimensions */

/**
 * @brief LavaX 程序数据区大小
 * 
 * 分配给 LavaX 程序的数据内存大小，默认为 1MB
 */
#define MY_DATA_SIZE    0x100000 /* 1MB */

/**
 * @brief 最大路径长度
 */
#define I_MAX_PATH 256

/**
 * @defgroup RefreshModes 屏幕刷新模式
 * @{
 */

/** @brief 异步刷新模式（不等待刷新完成） */
#define REFRESH_MODE_ASYN 0

/** @brief 同步立即刷新模式（立即完成刷新） */
#define REFRESH_MODE_SYN_IMM 1

/** @brief 同步延迟刷新模式（延迟刷新，合并多次更新） */
#define REFRESH_MODE_SYN_DELAY 2

/** @} */ /* RefreshModes */

/**
 * @defgroup RefreshCheckMacros 刷新检测宏
 * @{
 */

/** @brief 检查是否需要任何类型的刷新 */
#define NEED_REFRESH_ANY (need_refresh)

/** @brief 检查是否需要异步刷新 */
#define NEED_REFRESH_ASYN (need_refresh && refresh_mode == REFRESH_MODE_ASYN)

/** @brief 检查是否需要同步延迟刷新 */
#define NEED_REFRESH_SYN_DELAY (need_refresh && refresh_mode == REFRESH_MODE_SYN_DELAY)

/** @} */ /* RefreshCheckMacros */

/**
 * @defgroup NDSKeyCodes NDS 按键码定义
 * 
 * 这些按键码与 Nintendo DS 掌上游戏机的按键映射兼容，
 * 用于支持跨平台的按键处理。
 * @{
 */

/** @brief 方向键-上 */
#define NDS_UP		64

/** @brief 方向键-下 */
#define NDS_DOWN	128

/** @brief 方向键-左 */
#define NDS_LEFT	32

/** @brief 方向键-右 */
#define NDS_RIGHT	16

/** @brief A 按钮（主确认键） */
#define NDS_A		1

/** @brief B 按钮（主取消键） */
#define NDS_B		2

/** @brief Select 按钮（选择键） */
#define NDS_SELECT	4

/** @brief Start 按钮（开始键） */
#define NDS_START	8

/** @brief L1 左肩按钮 */
#define NDS_L1		512

/** @brief R1 右肩按钮 */
#define NDS_R1		256

/** @brief X 按钮 */
#define NDS_X		1024

/** @brief Y 按钮 */
#define NDS_Y		2048

/** @} */ /* NDSKeyCodes */

/**
 * @struct TOUCH
 * @brief 触摸屏输入数据结构
 * 
 * 用于存储触摸屏的输入状态，包括原始坐标和转换后的坐标
 */
struct TOUCH
{
	byte cmd;       /* 触摸命令类型 */
	byte pushed;    /* 触摸状态：0=未按下，非0=已按下 */
	word rawX;      /* 原始 X 坐标（硬件坐标） */
	word rawY;      /* 原始 Y 坐标（硬件坐标） */
	word x;         /* 转换后的 X 坐标（屏幕坐标） */
	word y;         /* 转换后的 Y 坐标（屏幕坐标） */
};

/**
 * @struct TASK
 * @brief 任务控制块结构
 * 
 * 每个 LavaX 程序运行在一个独立的任务上下文中，
 * 此结构保存了任务的所有状态信息，包括：
 * - 文件系统路径
 * - 图形状态（调色板、颜色）
 * - 虚拟机执行状态（PC、SP、BP）
 */
struct TASK
{
	int		attrib;             /* 任务属性标志 */
	char	CD[I_MAX_PATH];     /* 当前工作目录 (Current Directory) */
	char	Root[I_MAX_PATH];   /* 根目录路径 */
	int		first_file;         /* 文件列表中的第一个文件索引 */
	int		curr_file;          /* 当前选中的文件索引 */
	int		list_set;           /* 文件列表设置标志 */
	int		RamBits;            /* 内存位宽配置 */
	word	graph_mode;         /* 图形模式 */
	word	bgcolor;            /* 背景色 */
	word	fgcolor;            /* 前景色 */
	byte	palette[256*3];     /* 256色调色板（RGB格式，共768字节） */
	byte	key_code[16];       /* 按键映射表 */
	int		ScreenWidth;        /* 屏幕宽度 */
	int		ScreenHeight;       /* 屏幕高度 */
	byte	secret;             /* 保密模式标志 */
	byte	*pLAVA;              /* LavaX 字节码起始地址 */
	byte	*lRam;               /* 任务本地内存起始地址 */
	byte	*lPC;                /* 程序计数器（Program Counter） */
	a32		local_sp;           /* 本地栈指针（Stack Pointer） */
	a32		local_bp;           /* 本地基址指针（Base Pointer） */
	byte	eval_top;           /* 表达式栈顶指针 */
	a32		string_ptr;         /* 字符串区指针 */
};

/* ==================== 全局变量声明 ==================== */

extern struct TASK task[];     /* 任务栈数组 */
extern int task_lev;           /* 当前任务层级 */

extern int need_refresh, refresh_mode;  /* 刷新标志和模式 */

extern byte *BmpData;          /* 位图数据缓冲区 */
extern byte *lRam;             /* 主内存指针 */
extern byte *VRam;             /* 显存指针 */
extern byte *pLAVA;            /* LavaX 字节码指针 */
extern char FileName[I_MAX_PATH];  /* 当前文件名 */

/* 系统时间变量 */
extern int s_year;             /* 年 */
extern int s_month;            /* 月 */
extern int s_day;              /* 日 */
extern int s_hour;             /* 时 */
extern int s_min;              /* 分 */
extern int s_sec;              /* 秒 */
extern int s_week;             /* 星期 */

/* ==================== 函数声明 ==================== */

/**
 * @brief 设置视频模式
 * @param w 屏幕宽度
 * @param h 屏幕高度
 * @param zoom 缩放倍数
 */
extern void lavaSetVideoMode(int w, int h, int zoom);

/**
 * @brief 打开一个 LavaX 任务
 * @param fname LavaX 字节码文件路径
 * @return 指向字节码的指针，失败返回 NULL
 */
extern byte *TaskOpen(char *fname);

/**
 * @brief 初始化 Shell 环境
 * @return Shell 字节码指针
 */
extern byte *shell_init();

/**
 * @brief 获取触摸输入
 * @param touch 触摸数据输出结构
 */
extern void GetTouch(struct TOUCH *touch);

/**
 * @brief 保存按键映射配置
 */
extern void SaveKeyCode();

/**
 * @brief 加载按键映射配置
 */
extern void LoadKeyCode();

/**
 * @brief 设置按键映射配置
 * @param cfg 配置字符串
 */
extern void SetKeyCode(char *cfg);

/**
 * @brief 配置按键映射
 * @param name 按键名称
 * @param val 按键值
 * @return 成功返回非零值
 */
extern int ConfigKey(char *name, char *val);

/**
 * @brief 读取配置文件
 * @param fname 配置文件路径
 */
extern void ReadConfig(char *fname);

/**
 * @brief 设置缩放倍数
 * @param v 缩放值
 */
extern void SetZoom(byte v);

/**
 * @brief 设置 LavaX 根目录
 * @param lav 根目录路径
 */
extern void SetLavRoot(char *lav);

/**
 * @brief 系统休眠
 * @param ms 休眠毫秒数
 */
extern void Sleep_os(int ms);

/**
 * @brief 获取本地系统时间
 */
extern void GetLocalTime_os();

/**
 * @brief 设置本地系统时间
 */
extern void SetLocalTime_os();

/**
 * @brief 获取当前毫秒数
 * @return 当前毫秒时间戳
 */
extern int GetMillisecond_os();

/**
 * @brief 获取系统滴答计数
 * @return 滴答计数值
 */
extern long GetTickCount_os();

/**
 * @brief 获取纳秒级时间戳
 * @return 纳秒时间戳
 */
extern long GetNanoSeconds_os();

/**
 * @brief 初始化文件系统
 */
extern void filesys_init();

/**
 * @brief 将按键 ID 转换为字符
 * @param k 按键 ID
 * @return 对应的字符
 */
extern int c_keyid(byte k);

/**
 * @brief 将字符转换为按键值
 * @param k 字符
 * @return 对应的按键值
 */
extern byte c_keyval(byte k);

/**
 * @brief 检查退出按键组合
 * @return 如果按下退出组合键返回非零值
 */
extern int CheckExitKey();

/**
 * @brief 初始化 256 色调色板
 */
extern void Color256Init();

/**
 * @brief 清空屏幕
 */
extern void ClearNdsScreen();

/**
 * @brief 硬件刷新屏幕
 */
extern void HardwareRefresh();

/**
 * @brief 设置窗口属性
 */
extern void SetWindow();

/**
 * @brief 设置调色板
 */
extern void SetPalette();

/**
 * @brief 计算调色板颜色
 */
extern void calcPalette();

/**
 * @brief 设置 LavaX 调色板
 * @param from 起始索引
 * @param num 颜色数量
 * @param addr 颜色数据地址
 */
extern void lav_setpalette(byte from, int num, byte *addr);

/**
 * @brief 保存调色板
 */
extern void Save_Palette();

/**
 * @brief 加载调色板
 */
extern void Load_Palette();

/**
 * @brief 设置 SDL 调色板
 */
extern void SetSDLPalette();

/**
 * @brief 设置游戏手柄按键映射
 * @param vk 虚拟按键码
 */
extern void SetGamePad(int vk);

/**
 * @brief 日志输出函数
 * @param format 格式化字符串
 * @param ... 可变参数
 */
extern void mylog(const char* format, ...);

/** @brief I/O 调试开关 */
extern int io_debug;

/**
 * @brief 设置根目录
 * @param dir 目录路径
 * @return 成功返回非零值
 */
extern int SetRoot(char *dir);