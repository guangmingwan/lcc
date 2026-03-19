/**
 * @file define.h
 * @brief LavaX 虚拟机文件系统和全局变量定义
 * 
 * 本文件定义了 LavaX 虚拟机的内存布局常量、全局变量声明
 * 以及文件操作相关的函数接口。
 * 
 * 主要内容包括：
 * - 本地内存起始地址定义
 * - 全局变量声明（字体、屏幕、键盘状态）
 * - 文件系统操作函数声明
 */

/* 包含依赖的头文件 */
#include "type.h"   /* 基础类型定义 */
#include "base.h"   /* 基础宏和结构体定义 */
#include "ram.h"    /* 内存布局定义 */

/**
 * @brief 本地内存起始地址
 * 
 * 定义 LavaX 程序的本地内存区域的起始地址偏移量。
 * 保留空间约为 240*160 = 38400 字节，用于屏幕缓冲区。
 */
#define MY_LOCAL_RAM	0x000000

/* ==================== 全局变量声明 ==================== */

/**
 * @brief 字体数据指针
 * 
 * 指向加载的字体数据，包含 ASCII 字符和 GB2312 汉字字库
 */
extern byte *lav_fonts;

/**
 * @brief 屏幕宽度（像素）
 * 
 * 可变的屏幕宽度，可根据程序设置调整
 */
extern int ScreenWidth;

/**
 * @brief 屏幕高度（像素）
 * 
 * 可变的屏幕高度，可根据程序设置调整
 */
extern int ScreenHeight;

/**
 * @brief 当前按键状态
 * 
 * 存储当前帧按下的按键码，使用 volatile 修饰
 * 以确保多线程访问时的可见性
 */
extern volatile byte lav_key;

/**
 * @brief 当前键盘状态数组
 * 
 * 128 字节的键盘状态数组，每个元素对应一个按键的状态。
 * 使用 volatile 修饰以确保多线程访问时的可见性。
 */
extern volatile byte cur_keyb[128];

/**
 * @brief 当前工作目录
 * 
 * 存储 LavaX 程序的当前工作目录路径
 */
extern char CD[I_MAX_PATH];

/**
 * @brief 根目录路径
 * 
 * 存储 LavaX 虚拟机的根目录路径，用于定位系统资源
 */
extern char RootPath[I_MAX_PATH];

/* ==================== 文件操作函数声明 ==================== */

/**
 * @brief 获取可执行文件名
 * 
 * 获取当前运行的虚拟机可执行文件的完整路径名
 */
extern void get_exe_name();

/**
 * @brief 打开文件
 * 
 * 对应 LavaX 的 fopen 函数，打开指定文件
 */
extern void c_fopen();

/**
 * @brief 关闭文件
 * 
 * 对应 LavaX 的 fclose 函数，关闭当前打开的文件
 */
extern void c_fclose();

/**
 * @brief 关闭所有文件
 * 
 * 关闭 LavaX 程序打开的所有文件句柄
 */
extern void c_closeall();

/**
 * @brief 读取文件
 * 
 * 对应 LavaX 的 fread 函数，从文件读取数据
 */
extern void c_fread();

/**
 * @brief 写入文件
 * 
 * 对应 LavaX 的 fwrite 函数，向文件写入数据
 */
extern void c_fwrite();

/**
 * @brief 设置文件位置
 * 
 * 对应 LavaX 的 fseek 函数，设置文件读写位置
 */
extern void c_fseek();

/**
 * @brief 获取文件位置
 * 
 * 对应 LavaX 的 ftell 函数，获取当前文件读写位置
 */
extern void c_ftell();

/**
 * @brief 检查文件结束
 * 
 * 对应 LavaX 的 feof 函数，检查是否到达文件末尾
 */
extern void c_feof();

/**
 * @brief 重置文件位置
 * 
 * 对应 LavaX 的 rewind 函数，将文件位置重置到开头
 */
extern void c_rewind();

/**
 * @brief 读取单个字符
 * 
 * 对应 LavaX 的 getc 函数，从文件读取一个字符
 */
extern void c_getc();

/**
 * @brief 写入单个字符
 * 
 * 对应 LavaX 的 putc 函数，向文件写入一个字符
 */
extern void c_putc();

/**
 * @brief 创建目录
 * 
 * 对应 LavaX 的 makedir 函数，创建指定目录
 */
extern void c_makedir();

/**
 * @brief 删除文件
 * 
 * 对应 LavaX 的 deletefile 函数，删除指定文件
 */
extern void c_deletefile();

/**
 * @brief 改变目录
 * 
 * 对应 LavaX 的 chdir 函数，切换当前工作目录
 */
extern void c_chdir();

/**
 * @brief 获取文件列表
 * 
 * 对应 LavaX 的 filelist 函数，获取当前目录下的文件列表
 */
extern void c_filelist();

/**
 * @brief 查找文件
 * 
 * 对应 LavaX 的 findfile 函数，查找指定名称的文件
 */
extern void c_findfile();

/**
 * @brief 获取文件数量
 * 
 * 对应 LavaX 的 getfilenum 函数，获取当前目录下的文件数量
 */
extern void c_getfilenum();

/**
 * @brief 设置文件列表
 * 
 * 设置文件列表的过滤条件和排序方式
 */
extern void c_setlist();

/**
 * @brief 扩展查找文件
 * 
 * 提供更详细的文件查找功能，支持通配符匹配
 */
extern void sys_findfile_ex();

/**
 * @brief 扩展获取文件数量
 * 
 * 获取符合特定条件的文件数量
 */
extern void sys_getfilenum_ex();

/**
 * @brief 获取文件属性
 * 
 * 获取文件的详细属性信息，如大小、时间等
 */
extern void sys_GetFileAttributes();