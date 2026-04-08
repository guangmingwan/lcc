/*
 * debug.c - 调试符号生成模块
 *
 * 生成 .ldb 调试符号文件，供虚拟机 (lavaVM/lavaInterpreter) 加载后
 * 在运行时错误时打印 backtrace 信息。
 *
 * .ldb 文件格式:
 *   [头部]
 *     4 bytes  魔数 "LDB\0"
 *     4 bytes  文件表条目数 (file_count)
 *     file_count * 260 bytes  文件名表 (每个条目 260 字节，含 '\0' 结尾)
 *   [行号表]
 *     4 bytes  行号条目数 (line_count)
 *     line_count * 12 bytes  行号记录:
 *       4 bytes  代码地址 (int)
 *       4 bytes  源文件索引 (int)
 *       4 bytes  行号 (int)
 *   [函数表]
 *     4 bytes  函数条目数 (func_count)
 *     func_count * (4+32+4+4+260+4+4) bytes  函数记录:
 *       4 bytes  函数 ID (int)
 *       32 bytes  函数名 (char[])
 *       4 bytes  起始地址 (int)
 *       4 bytes  结束地址 (int)
 *       260 bytes  源文件名 (char[])
 *       4 bytes  定义行号 (int)
 *       4 bytes  保留 (int, 0)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "debug.h"
#include "../common/platform.h"

/* --- 常量 --- */

#define LDB_MAGIC       "LDB\0"
#define LDB_MAX_FILES   256
#define LDB_MAX_LINES   65536
#define LDB_MAX_FUNCS   4096
#define LDB_FILENAME_LEN 260

/* --- 内部数据结构 --- */

typedef struct {
    int code_addr;
    int file_index;
    int line;
} LdbLineEntry;

typedef struct {
    int func_id;
    char name[32];
    int start_addr;
    int end_addr;
    char file[LDB_FILENAME_LEN];
    int line;
    int reserved;
} LdbFuncEntry;

/* --- 模块内部状态 --- */

static char ldb_files[LDB_MAX_FILES][LDB_FILENAME_LEN];
static int ldb_file_count = 0;
static int ldb_current_file = -1;

static LdbLineEntry ldb_lines[LDB_MAX_LINES];
static int ldb_line_count = 0;

static LdbFuncEntry ldb_funcs[LDB_MAX_FUNCS];
static int ldb_func_count = 0;

/* --- 内部辅助函数 --- */

static int find_or_add_file(const char *filename)
{
    int i;

    for (i = 0; i < ldb_file_count; i++) {
        if (strcmp(ldb_files[i], filename) == 0)
            return i;
    }
    if (ldb_file_count >= LDB_MAX_FILES) {
        fprintf(stderr, "警告: 调试符号文件表已满\n");
        return 0;
    }
    strncpy(ldb_files[ldb_file_count], filename, LDB_FILENAME_LEN - 1);
    ldb_files[ldb_file_count][LDB_FILENAME_LEN - 1] = '\0';
    return ldb_file_count++;
}

/* --- 公共接口 --- */

void dbg_init(void)
{
    ldb_file_count = 0;
    ldb_current_file = -1;
    ldb_line_count = 0;
    ldb_func_count = 0;
}

void dbg_set_current_file(const char *filename)
{
    ldb_current_file = find_or_add_file(filename);
}

void dbg_add_line(int code_addr, int line)
{
    if (ldb_line_count >= LDB_MAX_LINES) {
        fprintf(stderr, "警告: 调试符号行号表已满\n");
        return;
    }
    ldb_lines[ldb_line_count].code_addr = code_addr;
    ldb_lines[ldb_line_count].file_index = ldb_current_file;
    ldb_lines[ldb_line_count].line = line;
    ldb_line_count++;
}

void dbg_add_func(int func_id, const char *name, int addr,
                  const char *file, int line)
{
    if (ldb_func_count >= LDB_MAX_FUNCS) {
        fprintf(stderr, "警告: 调试符号函数表已满\n");
        return;
    }
    ldb_funcs[ldb_func_count].func_id = func_id;
    strncpy(ldb_funcs[ldb_func_count].name, name, 31);
    ldb_funcs[ldb_func_count].name[31] = '\0';
    ldb_funcs[ldb_func_count].start_addr = addr;
    ldb_funcs[ldb_func_count].end_addr = 0;
    strncpy(ldb_funcs[ldb_func_count].file, file, LDB_FILENAME_LEN - 1);
    ldb_funcs[ldb_func_count].file[LDB_FILENAME_LEN - 1] = '\0';
    ldb_funcs[ldb_func_count].line = line;
    ldb_funcs[ldb_func_count].reserved = 0;
    ldb_func_count++;
}

void dbg_update_func_end(int func_id, int end_addr)
{
    int i;

    for (i = ldb_func_count - 1; i >= 0; i--) {
        if (ldb_funcs[i].func_id == func_id && ldb_funcs[i].end_addr == 0) {
            ldb_funcs[i].end_addr = end_addr;
            return;
        }
    }
}

void dbg_write_ldb(const char *objname)
{
    char ldb_path[MAX_PATH];
    FILE *fp;
    int i;
    int val32;

    /* 构造 .ldb 文件名: 将 .lav 后缀替换为 .ldb */
    strncpy(ldb_path, objname, sizeof(ldb_path) - 1);
    ldb_path[sizeof(ldb_path) - 1] = '\0';
    {
        char *dot = strrchr(ldb_path, '.');
        if (dot)
            strcpy(dot, ".ldb");
        else
            strcat(ldb_path, ".ldb");
    }

    fp = fopen(ldb_path, "wb");
    if (!fp) {
        fprintf(stderr, "警告: 无法创建调试符号文件 %s\n", ldb_path);
        return;
    }

    /* 写入魔数 */
    fwrite("LDB", 1, 4, fp);

    /* 写入文件表 */
    val32 = ldb_file_count;
    fwrite(&val32, 4, 1, fp);
    for (i = 0; i < ldb_file_count; i++) {
        fwrite(ldb_files[i], 1, LDB_FILENAME_LEN, fp);
    }

    /* 写入行号表 */
    val32 = ldb_line_count;
    fwrite(&val32, 4, 1, fp);
    for (i = 0; i < ldb_line_count; i++) {
        fwrite(&ldb_lines[i].code_addr, 4, 1, fp);
        fwrite(&ldb_lines[i].file_index, 4, 1, fp);
        fwrite(&ldb_lines[i].line, 4, 1, fp);
    }

    /* 写入函数表 */
    val32 = ldb_func_count;
    fwrite(&val32, 4, 1, fp);
    for (i = 0; i < ldb_func_count; i++) {
        fwrite(&ldb_funcs[i].func_id, 4, 1, fp);
        fwrite(ldb_funcs[i].name, 1, 32, fp);
        fwrite(&ldb_funcs[i].start_addr, 4, 1, fp);
        fwrite(&ldb_funcs[i].end_addr, 4, 1, fp);
        fwrite(ldb_funcs[i].file, 1, LDB_FILENAME_LEN, fp);
        fwrite(&ldb_funcs[i].line, 4, 1, fp);
        fwrite(&ldb_funcs[i].reserved, 4, 1, fp);
    }

    fclose(fp);
    printf("已生成调试符号: %s\n", ldb_path);
}
