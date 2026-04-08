/**
 * @file ldb.c
 * @brief 调试符号加载与 GDB 风格 backtrace 打印
 *
 * 加载编译器生成的 .ldb 调试符号文件，提供函数名/源文件/行号查找，
 * 以及 GDB 风格的 backtrace 打印功能。
 *
 * .ldb 文件格式 (与 lavaCC/debug.c 中定义一致):
 *   [头部]
 *     4 bytes  魔数 "LDB\0"
 *     4 bytes  文件表条目数 (file_count)
 *     file_count * 260 bytes  文件名表
 *   [行号表]
 *     4 bytes  行号条目数 (line_count)
 *     line_count * 12 bytes  行号记录
 *   [函数表]
 *     4 bytes  函数条目数 (func_count)
 *     func_count * 312 bytes  函数记录
 */

#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ldb.h"

/* --- 模块内部状态 --- */

static char ldb_files[LDB_MAX_FILES][LDB_FILENAME_LEN];
static int ldb_file_count = 0;

static LdbLineEntry *ldb_lines = NULL;
static int ldb_line_count = 0;

static LdbFuncEntry *ldb_funcs = NULL;
static int ldb_func_count = 0;

/* 是否成功加载了 .ldb 文件 */
static int ldb_loaded = 0;

/* --- 内部辅助函数 --- */

/**
 * @brief 在行号表中根据代码地址查找最近的行号条目
 *
 * 行号表按 code_addr 升序排列，查找地址 <= pc 的最大条目。
 */
static const LdbLineEntry *binary_search_line(int pc)
{
    int lo = 0, hi = ldb_line_count - 1;
    const LdbLineEntry *best = NULL;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (ldb_lines[mid].code_addr <= pc) {
            best = &ldb_lines[mid];
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return best;
}

/* --- 公共接口 --- */

int ldb_load(const char *lav_path)
{
    char ldb_path[1024];
    FILE *fp;
    int32_t val32;
    int i;
    char magic[4];

    /* 构造 .ldb 文件路径 */
    strncpy(ldb_path, lav_path, sizeof(ldb_path) - 5);
    ldb_path[sizeof(ldb_path) - 5] = '\0';
    {
        char *dot = strrchr(ldb_path, '.');
        if (dot)
            strcpy(dot, ".ldb");
        else
            strcat(ldb_path, ".ldb");
    }

    fp = fopen(ldb_path, "rb");
    if (!fp) {
        /* .ldb 文件不存在是正常的（未用 -g 编译），静默返回 */
        ldb_loaded = 0;
        return -1;
    }

    /* 读取并验证魔数 */
    if (fread(magic, 1, 4, fp) != 4 || memcmp(magic, "LDB", 4) != 0) {
        eprintf("警告: 调试符号文件 %s 格式无效\n", ldb_path);
        fclose(fp);
        ldb_loaded = 0;
        return -1;
    }

    /* 读取文件名表 */
    if (fread(&val32, 4, 1, fp) != 1) goto read_err;
    ldb_file_count = val32;
    if (ldb_file_count > LDB_MAX_FILES) {
        eprintf("警告: 调试符号文件表条目数 %d 超过上限 %d\n", ldb_file_count, LDB_MAX_FILES);
        ldb_file_count = LDB_MAX_FILES;
    }
    for (i = 0; i < ldb_file_count; i++) {
        if (fread(ldb_files[i], 1, LDB_FILENAME_LEN, fp) != LDB_FILENAME_LEN) goto read_err;
    }

    /* 读取行号表 */
    if (fread(&val32, 4, 1, fp) != 1) goto read_err;
    ldb_line_count = val32;
    if (ldb_line_count > LDB_MAX_LINES) {
        eprintf("警告: 调试符号行号表条目数 %d 超过上限 %d\n", ldb_line_count, LDB_MAX_LINES);
        ldb_line_count = LDB_MAX_LINES;
    }
    ldb_lines = (LdbLineEntry *)malloc(ldb_line_count * sizeof(LdbLineEntry));
    if (!ldb_lines) goto read_err;
    for (i = 0; i < ldb_line_count; i++) {
        if (fread(&ldb_lines[i].code_addr, 4, 1, fp) != 1) goto read_err;
        if (fread(&ldb_lines[i].file_index, 4, 1, fp) != 1) goto read_err;
        if (fread(&ldb_lines[i].line, 4, 1, fp) != 1) goto read_err;
    }

    /* 读取函数表 */
    if (fread(&val32, 4, 1, fp) != 1) goto read_err;
    ldb_func_count = val32;
    if (ldb_func_count > LDB_MAX_FUNCS) {
        eprintf("警告: 调试符号函数表条目数 %d 超过上限 %d\n", ldb_func_count, LDB_MAX_FUNCS);
        ldb_func_count = LDB_MAX_FUNCS;
    }
    ldb_funcs = (LdbFuncEntry *)malloc(ldb_func_count * sizeof(LdbFuncEntry));
    if (!ldb_funcs) goto read_err;
    for (i = 0; i < ldb_func_count; i++) {
        if (fread(&ldb_funcs[i].func_id, 4, 1, fp) != 1) goto read_err;
        if (fread(ldb_funcs[i].name, 1, LDB_FUNC_NAME_LEN, fp) != LDB_FUNC_NAME_LEN) goto read_err;
        if (fread(&ldb_funcs[i].start_addr, 4, 1, fp) != 1) goto read_err;
        if (fread(&ldb_funcs[i].end_addr, 4, 1, fp) != 1) goto read_err;
        if (fread(ldb_funcs[i].file, 1, LDB_FILENAME_LEN, fp) != LDB_FILENAME_LEN) goto read_err;
        if (fread(&ldb_funcs[i].line, 4, 1, fp) != 1) goto read_err;
        if (fread(&ldb_funcs[i].reserved, 4, 1, fp) != 1) goto read_err;
    }

    fclose(fp);
    ldb_loaded = 1;
    return 0;

read_err:
    eprintf("警告: 读取调试符号文件 %s 时出错\n", ldb_path);
    fclose(fp);
    if (ldb_lines) { free(ldb_lines); ldb_lines = NULL; }
    if (ldb_funcs) { free(ldb_funcs); ldb_funcs = NULL; }
    ldb_line_count = 0;
    ldb_func_count = 0;
    ldb_loaded = 0;
    return -1;
}

const LdbFuncEntry *ldb_find_func(int func_id)
{
    int i;
    if (!ldb_loaded) return NULL;
    for (i = 0; i < ldb_func_count; i++) {
        if (ldb_funcs[i].func_id == func_id)
            return &ldb_funcs[i];
    }
    return NULL;
}

const LdbLineEntry *ldb_find_line(int pc)
{
    if (!ldb_loaded || ldb_line_count == 0) return NULL;
    return binary_search_line(pc);
}

const char *ldb_get_filename(int index)
{
    if (index < 0 || index >= ldb_file_count)
        return "???";
    return ldb_files[index];
}

void ldb_print_backtrace_ex(
    int func_stack[],
    long line_stack[],
    uint32_t call_addr_stack[],
    int func_top,
    uint32_t current_pc,
    long current_line)
{
    int i, frame;
    int cur_fid;
    const LdbFuncEntry *func;
    const LdbLineEntry *lentry;
    const char *srcfile;
    int line;

    if (func_top <= 0) {
        eprintf("\nBacktrace: (no call stack)\n");
        return;
    }

    /* func_stack[func_top-1] 是 c_funcid() 压入的当前函数 ID */
    cur_fid = func_stack[func_top - 1];

    eprintf("\nBacktrace:\n");

    /* #0: 当前正在执行的函数（栈顶） */
    func = ldb_find_func(cur_fid);
    if (func) {
        lentry = ldb_find_line(current_pc);
        if (lentry) {
            srcfile = ldb_get_filename(lentry->file_index);
            line = lentry->line;
        } else {
            srcfile = func->file;
            line = func->line;
        }
        eprintf("#0  0x%08X in %s at %s:%d\n",
                current_pc, func->name, srcfile, line);
    } else {
        eprintf("#0  0x%08X in func#%d at line %ld\n",
                current_pc, cur_fid, current_line);
    }

    /* #1 ~ #N: 调用栈中的各层（从栈顶向栈底遍历）
     *
     * func_stack[i] 和 call_addr_stack 的对齐关系：
     *   - func_stack[0] 是最外层函数（如 main），没有对应的 c_call
     *   - func_stack[1] 被 call_addr_stack[0] 处的 TK_CALL 调用
     *   - func_stack[i] 被 call_addr_stack[i-1] 处的 TK_CALL 调用
     * 即 call_addr_stack[i-1] 对应 func_stack[i]
     *
     * 对于 func_stack[i] (i < func_top-1)，它在自己的代码中调用了
     * func_stack[i+1]，调用点就是 call_addr_stack[i]。
     * 所以对于 backtrace 帧，应该用 call_addr_stack[i] 查找行号，
     * 这样就能定位到该函数内部发出调用的具体行。
     */
    frame = 1;
    for (i = func_top - 2; i >= 0; i--) {
        int fid = func_stack[i];
        /* call_addr_stack[i] 是 func_stack[i] 调用 func_stack[i+1] 时的
         * TK_CALL 指令地址，用此地址查找行号可定位到该函数内部
         * 发出调用的具体源码行 */
        uint32_t call_addr = (call_addr_stack && i < func_top - 1) ? call_addr_stack[i] : 0;

        func = ldb_find_func(fid);
        if (func) {
            if (call_addr > 0) {
                lentry = ldb_find_line(call_addr);
            } else {
                lentry = NULL;
            }
            if (lentry) {
                srcfile = ldb_get_filename(lentry->file_index);
                line = lentry->line;
            } else {
                srcfile = func->file;
                line = func->line;
            }
            eprintf("#%d  0x%08X in %s at %s:%d\n",
                    frame, call_addr, func->name, srcfile, line);
        } else {
            eprintf("#%d  0x%08X in func#%d at line %ld\n",
                    frame, call_addr, fid, line_stack[i]);
        }
        frame++;
    }
}

void ldb_print_backtrace(
    int func_stack[],
    long line_stack[],
    int func_top,
    uint32_t current_pc,
    long current_line)
{
    /* 简化版：传 NULL 的 call_addr_stack，地址字段显示为 0 */
    ldb_print_backtrace_ex(func_stack, line_stack, NULL,
                           func_top, current_pc, current_line);
}
