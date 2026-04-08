/**
 * @file ldb.h
 * @brief 调试符号加载与 backtrace 打印模块
 *
 * 加载编译器生成的 .ldb 调试符号文件，提供函数名/源文件/行号查找，
 * 以及 GDB 风格的 backtrace 打印功能。
 */

#ifndef LDB_H
#define LDB_H

#include <stdint.h>

/* --- 常量 --- */

#define LDB_MAX_FILES   256
#define LDB_MAX_LINES   65536
#define LDB_MAX_FUNCS   4096
#define LDB_FILENAME_LEN 260
#define LDB_FUNC_NAME_LEN 32

/* --- 数据结构 --- */

typedef struct {
    int code_addr;
    int file_index;
    int line;
} LdbLineEntry;

typedef struct {
    int func_id;
    char name[LDB_FUNC_NAME_LEN];
    int start_addr;
    int end_addr;
    char file[LDB_FILENAME_LEN];
    int line;
    int reserved;
} LdbFuncEntry;

/* --- 公共接口 --- */

/**
 * @brief 加载 .ldb 调试符号文件
 *
 * 根据 .lav 文件路径查找同名的 .ldb 文件并加载调试符号。
 * 如果 .ldb 文件不存在，则不加载（后续 backtrace 只显示地址信息）。
 *
 * @param lav_path .lav 文件路径
 * @return 0 成功，-1 失败（文件不存在或格式错误）
 */
int ldb_load(const char *lav_path);

/**
 * @brief 根据 func_id 查找函数信息
 *
 * @param func_id 函数 ID
 * @return 指向函数条目的指针，未找到返回 NULL
 */
const LdbFuncEntry *ldb_find_func(int func_id);

/**
 * @brief 根据代码地址查找最近的行号信息
 *
 * 在行号表中二分查找，返回地址 <= pc 的最大条目。
 *
 * @param pc 代码地址（相对于字节码起始的偏移）
 * @return 指向行号条目的指针，未找到返回 NULL
 */
const LdbLineEntry *ldb_find_line(int pc);

/**
 * @brief 获取文件名表中指定索引的文件名
 *
 * @param index 文件索引
 * @return 文件名字符串，索引无效返回 "???"
 */
const char *ldb_get_filename(int index);

/**
 * @brief 打印 GDB 风格的 backtrace（增强版）
 *
 * 输出格式示例：
 *   #0  0x00000014 in divide at test.c:5
 *   #1  0x00000085 in main at test.c:10
 *
 * 如果没有加载 .ldb 调试符号，则只显示函数 ID 和地址：
 *   #0  0x00000014 in func#1 at line 5
 *   #1  0x00000085 in func#0 at line 10
 *
 * @param func_stack     函数调用栈（每层保存 func_id）
 * @param line_stack     行号调用栈（每层保存调用时的源码行号）
 * @param call_addr_stack 调用地址栈（每层保存 TK_CALL 指令的 PC 地址）
 * @param func_top       当前函数调用栈顶（栈深度）
 * @param current_pc     当前 PC 地址（字节码偏移）
 * @param current_line   当前行号
 */
void ldb_print_backtrace_ex(
    int func_stack[],
    long line_stack[],
    uint32_t call_addr_stack[],
    int func_top,
    uint32_t current_pc,
    long current_line
);

/**
 * @brief 打印 GDB 风格的 backtrace（简化版，无 call_addr_stack）
 *
 * 不传 call_addr_stack，栈帧地址显示为 0。
 * 兼容 lvm1 (lavaInterpreter) 的调用方式。
 */
void ldb_print_backtrace(
    int func_stack[],
    long line_stack[],
    int func_top,
    uint32_t current_pc,
    long current_line
);

#endif /* LDB_H */
