#ifndef DEBUG_H
#define DEBUG_H

/* 调试符号模块 - 用于生成 .ldb 调试符号文件 */

/* 调试符号表条目（导出供 native.c 生成 .loc 指令） */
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
    char file[260];
    int line;
    int reserved;
} LdbFuncEntry;

/* 导出调试符号表（供 native.c 使用） */
extern char ldb_files[256][260];
extern int ldb_file_count;
extern int ldb_current_file;
extern LdbLineEntry ldb_lines[65536];
extern int ldb_line_count;
extern LdbFuncEntry ldb_funcs[4096];
extern int ldb_func_count;

/* 初始化调试符号模块 */
void dbg_init(void);

/* 设置当前源文件名 */
void dbg_set_current_file(const char *filename);

/* 记录行号信息 (代码地址 -> 源码行号) */
void dbg_add_line(int code_addr, int line);

/* 添加函数定义信息 */
void dbg_add_func(int func_id, const char *name, int addr, const char *file, int line);

/* 更新函数结束地址 */
void dbg_update_func_end(int func_id, int end_addr);

/* 将调试符号写入 .ldb 文件 */
void dbg_write_ldb(const char *objname);

#endif /* DEBUG_H */
