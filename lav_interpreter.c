/*
 * lav_interpreter.c - LavaX 字节码解释器
 * 
 * 用法：./lav_interpreter test.lav
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <ctype.h>
#include <math.h>

/* 字节码定义 (与 comm.h 完全一致) */
enum { CONCHAR=1,CONINT,CONLONG,VCHAR,VINT,VLONG,GCHAR,GINT,GLONG,
		ACHAR,AINT,ALONG,CONSTRING,LVCHAR,LVINT,LVLONG,
		LGCHAR,LGINT,LGLONG,LACHAR,LAINT,LALONG,
		OFFSET,LOFFSET,LLONG,TK_TEXT,TK_GRAPH,
		TK_sub,TK_inc,TK_dec,TK_INC,TK_DEC,TK_ADD,TK_SUB,
		TK_and,TK_or,TK_not,TK_xor,TK_AND,TK_OR,TK_NOT,
		TK_MUL,TK_DIV,TK_MOD,TK_LSHIFT,TK_RSHIFT,
		TK_EQL,TK_NEQ,TK_LEQ,TK_GEQ,TK_GT,TK_LS,
		TK_LET,TK_PTR,TK_CPTR,TK_pop,TK_JMPE,TK_JMPN,TK_JMP,
		TK_SETSP,TK_CALL,TK_ADDBP,TK_SUBBP,TK_EXIT,TK_PRESET,
		TK_GBUF,TK_SECRET,TK_LOADALL,TK_QADD,TK_QSUB,TK_QMUL,TK_QDIV,
		TK_QMOD,TK_QLSHIFT,TK_QRSHIFT,TK_QEQU,TK_QNEQ,TK_QGREAT,
		TK_QLESS,TK_QGE,TK_QLE,TK_IPTR,TK_LPTR,
		TK_IcF,TK_FcI,TK_ADDff,TK_ADDf,TK_ADD0f,TK_SUBff,TK_SUBf,TK_SUB0f,
		TK_MULff,TK_MULf,TK_MUL0f,TK_DIVff,TK_DIVf,TK_DIV0f,TK_subf,
		TK_LSf,TK_GTf,TK_EQLf,TK_NEQf,TK_LEQf,TK_GEQf,TK_f0,
		TK_CIPTR,TK_CLPTR,TK_LcC,TK_LcI,TK_LETX,TK_AX,TK_IDX,
		TK_PASS,TK_VOID,
		TK_DEBUG,TK_FUNCID,
		/* 系统调用 (>=128) */
		TK_PUTCHAR=128,TK_GETCHAR,TK_PRINTF,TK_STRCPY,TK_STRLEN,
		TK_SETSCREEN,TK_UPDATELCD,TK_DELAY,TK_WRITEBLOCK,
		TK_REFRESH,TK_TEXTOUT,TK_BLOCK,TK_RECTANGLE,TK_EXIT0,
		TK_CLEARSCREEN,TK_ABS,TK_RAND,TK_SRAND,TK_LOCATE,TK_INKEY,
		TK_POINT,TK_GETPOINT,TK_LINE,TK_BOX,TK_CIRCLE,TK_ELLIPSE,
		TK_BEEP,TK_ISALNUM,TK_ISALPHA,TK_ISCNTRL,TK_ISDIGIT,
		TK_ISGRAPH,TK_ISLOWER,TK_ISPRINT,TK_ISPUNCT,TK_ISSPACE,TK_ISUPPER,
		TK_ISXDIGIT,TK_STRCAT,TK_STRCHR,TK_STRCMP,TK_STRSTR,
		TK_TOLOWER,TK_TOUPPER,TK_MEMSET,TK_MEMCPY,TK_FOPEN,TK_FCLOSE,
		TK_FREAD,TK_FWRITE,TK_FSEEK,TK_FTELL,TK_FEOF,TK_REWIND,
		TK_GETC,TK_PUTC,TK_SPRINTF,TK_MAKEDIR,TK_DELETEFILE,TK_GETMS,
		TK_CHECKKEY,TK_MEMMOVE,TK_CRC16,TK_JIAMI,TK_CHDIR,TK_FILELIST,
		TK_GETTIME,TK_SETTIME,TK_GETWORD,TK_XDRAW,TK_RELEASEKEY,
		TK_GETBLOCK,TK_SIN,TK_COS,TK_FILL,TK_SETGRAPH,TK_SETBG,
		TK_SETFG,TK_SETLIST,TK_FADE,TK_EXEC,TK_FINDFILE,TK_GETFILENUM,
		TK_SYSTEM,TK_MATH,TK_SETPALETTE,TK_GETCMDLINE,TK_OEM
};

/* 变量类型定义 */
#define TYPE_CHAR   1
#define TYPE_INT    2
#define TYPE_LONG   4
#define TYPE_FLOAT  8

/* RamBits 全局变量 */
int RamBits = 16;  /* 默认 16 位 */

/* 调试选项 */
int debug_mode = 0;      /* -d 调试模式 */
int step_mode = 0;       /* -s 单步模式 */
int break_count = 0;     /* 断点数量 */
int breakpoints[64];     /* 断点地址列表 */

/* 保存最后弹出的值（用于 TK_JMPE/TK_JMPN） */
static int32_t last_popped_value = 0;

/* 解释器状态 */
typedef struct {
    uint8_t *code;          /* 代码段 */
    size_t code_size;
    int32_t *stack;         /* 运行时栈 */
    size_t stack_size;
    int32_t sp;             /* 栈指针 */
    int32_t bp;             /* 基址指针 */
    int32_t ip;             /* 指令指针 */
    uint8_t *data;          /* 数据段 (全局变量) */
    size_t data_size;
    uint8_t *local_vars;    /* 局部变量 (字节寻址) */
    size_t local_vars_size;
    int exit_code;          /* 程序退出码 */
    int running;            /* 运行状态 */
} Interpreter;

/* 变量信息结构 (与编译器中的 struct svar 对应) */
typedef struct {
    int32_t type;
    int32_t bytes;
    int32_t addr;
    int32_t func_id;
    int32_t param[10];
    int32_t attrib[10];
    char name[32];
    int32_t type0;
} VarInfo;

/* 函数原型 */
int interpreter_init(Interpreter *interp, const char *filename);
void interpreter_cleanup(Interpreter *interp);
int interpreter_run(Interpreter *interp);
int32_t stack_pop(Interpreter *interp);
void stack_push(Interpreter *interp, int32_t value);
int32_t execute_syscall(Interpreter *interp, int32_t func_id);

/* 从栈弹出值 */
int32_t stack_pop(Interpreter *interp) {
    if (interp->sp <= 0) {
        fprintf(stderr, "错误：栈下溢!\n");
        interp->running = 0;
        return 0;
    }
    return interp->stack[--interp->sp];
}

/* 压入值到栈 */
void stack_push(Interpreter *interp, int32_t value) {
    if (interp->sp >= (int32_t)interp->stack_size) {
        fprintf(stderr, "错误：栈溢出!\n");
        interp->running = 0;
        return;
    }
    /* 检测写入 BP 以下的位置（栈帧破坏） */
    if (interp->bp > 0 && interp->sp < interp->bp - 1 && debug_mode) {
        fprintf(stderr, "警告：stack_push 写入 BP 以下位置! SP=%d, BP=%d, 写入位置=%d, 值=%d (0x%04X)\n",
                interp->sp, interp->bp, interp->sp, value, value);
    }
    interp->stack[interp->sp++] = value;
}

/* 从数据段读取值 */
int32_t data_read(Interpreter *interp, int32_t addr, int32_t type) {
    if (addr < 0 || addr >= (int32_t)interp->data_size) {
        fprintf(stderr, "警告：data_read 越界访问 addr=%d (size=%zu)\n", addr, interp->data_size);
        return 0;
    }
    switch (type & 0xFF) {
        case TYPE_CHAR:
            return (int8_t)interp->data[addr];
        case TYPE_INT:
            return *(int16_t*)(interp->data + addr);
        case TYPE_LONG:
            return *(int32_t*)(interp->data + addr);
        default:
            return *(int32_t*)(interp->data + addr);
    }
}

/* 向数据段写入值 */
void data_write(Interpreter *interp, int32_t addr, int32_t value, int32_t type) {
    if (addr < 0 || addr >= (int32_t)interp->data_size) {
        fprintf(stderr, "警告：data_write 越界访问 addr=%d (size=%zu)\n", addr, interp->data_size);
        return;
    }
    switch (type & 0xFF) {
        case TYPE_CHAR:
            interp->data[addr] = (uint8_t)value;
            break;
        case TYPE_INT:
            *(int16_t*)(interp->data + addr) = (int16_t)value;
            break;
        case TYPE_LONG:
            *(int32_t*)(interp->data + addr) = value;
            break;
        default:
            *(int32_t*)(interp->data + addr) = value;
    }
}

/* 执行系统调用 */
int32_t execute_syscall(Interpreter *interp, int32_t func_id) {
    int32_t args[10];
    int32_t result = 0;
    int i;
    
    /* 根据函数 ID 获取参数个数 */
    /* 注意：-1 表示变参函数（如 printf） */
    int param_count = 0;
    switch (func_id) {
        case TK_PUTCHAR: param_count = 1; break;
        case TK_GETCHAR: param_count = 0; break;
        case TK_PRINTF: param_count = -1; break;  /* 变参函数 */
        case TK_STRCPY: param_count = 2; break;
        case TK_STRLEN: param_count = 1; break;
        case TK_STRCAT: param_count = 2; break;
        case TK_STRCHR: param_count = 2; break;
        case TK_STRCMP: param_count = 2; break;
        case TK_STRSTR: param_count = 2; break;
        case TK_ABS: param_count = 1; break;
        case TK_RAND: param_count = 0; break;
        case TK_SRAND: param_count = 1; break;
        case TK_DELAY: param_count = 1; break;
        case TK_GETMS: param_count = 0; break;
        case TK_EXIT0: param_count = 1; break;
        case TK_MEMSET: param_count = 3; break;
        case TK_MEMCPY: param_count = 3; break;
        case TK_MEMMOVE: param_count = 3; break;
        case TK_SPRINTF: param_count = -1; break;  /* 变参函数 */
        case TK_TOLOWER: param_count = 1; break;
        case TK_TOUPPER: param_count = 1; break;
        case TK_ISALNUM:
        case TK_ISALPHA:
        case TK_ISCNTRL:
        case TK_ISDIGIT:
        case TK_ISGRAPH:
        case TK_ISLOWER:
        case TK_ISPRINT:
        case TK_ISPUNCT:
        case TK_ISSPACE:
        case TK_ISUPPER:
        case TK_ISXDIGIT:
            param_count = 1; break;
        case TK_LOCATE: param_count = 2; break;
        case TK_BEEP: param_count = 2; break;
        case TK_SIN:
        case TK_COS:
            param_count = 1; break;
        case TK_SETSCREEN: param_count = 3; break;  /* width, height, color */
        case TK_FILELIST: param_count = 3; break;   /* path, buffer, size */
        case TK_FINDFILE: param_count = 2; break;   /* pattern, buffer */
        case TK_TEXTOUT: param_count = 4; break;    /* x, y, str, mode */
        case TK_BOX: param_count = 6; break;        /* x1, y1, x2, y2, mode, color */
        case TK_LINE: param_count = 4; break;       /* x1, y1, x2, y2 */
        case TK_POINT: param_count = 3; break;      /* x, y, color */
        case TK_CIRCLE: param_count = 4; break;     /* x, y, r, color */
        case TK_FILL: param_count = 4; break;       /* x1, y1, x2, y2, color */
        case TK_CLEARSCREEN: param_count = 0; break;
        case TK_CHECKKEY: param_count = 1; break;   /* mode */
        default:
            fprintf(stderr, "警告：未实现的系统调用 %d\n", func_id);
            return 0;
    }
    
    /* 对于非变参函数，从栈中获取参数 */
    if (param_count > 0) {
        for (i = param_count - 1; i >= 0; i--) {
            args[i] = stack_pop(interp);
        }
    }
    
    /* 执行系统调用 */
    switch (func_id) {
        case TK_PUTCHAR:
            putchar(args[0]);
            fflush(stdout);
            result = args[0];
            break;
        case TK_GETCHAR:
            result = getchar();
            break;
        case TK_PRINTF:
            {
                int param_count = stack_pop(interp);
                int extra_params = param_count - 1;
                int32_t params[10];
                int32_t fmt_addr;
                const char *fmt;
                int param_idx = 0;
                
                /* 参数从栈弹出是反序的，需要反转 */
                for (int i = 0; i < extra_params && i < 10; i++) {
                    params[extra_params - 1 - i] = stack_pop(interp);
                }
                
                fmt_addr = stack_pop(interp);
                fmt = (const char*)(interp->code + fmt_addr);
                
                while (*fmt) {
                    if (*fmt == '%') {
                        fmt++;
                        switch (*fmt) {
                            case 'd':
                                if (param_idx < extra_params) {
                                    printf("%d", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'x':
                                if (param_idx < extra_params) {
                                    printf("%x", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'X':
                                if (param_idx < extra_params) {
                                    printf("%X", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'c':
                                if (param_idx < extra_params) {
                                    putchar(params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 's':
                                if (param_idx < extra_params) {
                                    int32_t str_addr = params[param_idx++];
                                    const char *str;
                                    /* 判断地址来源 */
                                    if (str_addr > 0x10 && str_addr < (int32_t)interp->code_size) {
                                        /* 代码段地址 */
                                        str = (const char*)(interp->code + str_addr);
                                    } else if (str_addr < (int)interp->local_vars_size) {
                                        /* 局部变量区域 */
                                        str = (const char*)(interp->local_vars + str_addr);
                                    } else {
                                        str = "";
                                    }
                                    fputs(str, stdout);
                                }
                                fmt++;
                                break;
                            case '%':
                                putchar('%');
                                fmt++;
                                break;
                            case 'l':
                                fmt++;
                                if (*fmt == 'd') {
                                    if (param_idx < extra_params) {
                                        printf("%ld", (long)params[param_idx++]);
                                    }
                                    fmt++;
                                } else if (*fmt == 'x') {
                                    if (param_idx < extra_params) {
                                        printf("%lx", (long)params[param_idx++]);
                                    }
                                    fmt++;
                                } else {
                                    putchar('l');
                                }
                                break;
                            default:
                                putchar('%');
                                break;
                        }
                    } else {
                        putchar(*fmt);
                        fmt++;
                    }
                }
                fflush(stdout);
                result = 0;
            }
            break;
        case TK_ABS:
            result = args[0] < 0 ? -args[0] : args[0];
            break;
        case TK_RAND:
            result = rand() & 0x7FFF;
            break;
        case TK_SRAND:
            srand(args[0]);
            result = 0;
            break;
        case TK_DELAY:
            /* 简化：使用 usleep 或 busy wait */
            {
                clock_t start = clock();
                clock_t target = start + args[0] * CLOCKS_PER_SEC / 1000;
                while (clock() < target);
            }
            result = 0;
            break;
        case TK_GETMS:
            result = (int)(clock() * 1000 / CLOCKS_PER_SEC);
            break;
        case TK_EXIT0:
            interp->exit_code = args[0];
            interp->running = 0;
            result = 0;
            break;
        case TK_MEMSET:
            /* memset(dest, value, count) */
            {
                int32_t dest = args[0];
                int val = args[1] & 0xFF;
                int count = args[2];
                if (dest < 0x2000) {
                    /* 局部变量区域 */
                    for (i = 0; i < count && dest + i < (int32_t)interp->local_vars_size; i++) {
                        interp->local_vars[dest + i] = val;
                    }
                } else {
                    /* 全局变量区域 */
                    for (i = 0; i < count && dest + i < (int32_t)interp->data_size; i++) {
                        interp->data[dest + i] = val;
                    }
                }
                result = dest;
            }
            break;
        case TK_MEMCPY:
            /* memcpy(dest, src, count) */
            {
                int32_t dest = args[0];
                int32_t src = args[1];
                int count = args[2];
                uint8_t *src_ptr, *dest_ptr;
                
                if (src < 0x2000) src_ptr = interp->local_vars + src;
                else src_ptr = interp->data + src;
                
                if (dest < 0x2000) dest_ptr = interp->local_vars + dest;
                else dest_ptr = interp->data + dest;
                
                memmove(dest_ptr, src_ptr, count);
                result = dest;
            }
            break;
        case TK_MEMMOVE:
            /* memmove(dest, src, count) */
            {
                int32_t dest = args[0];
                int32_t src = args[1];
                int count = args[2];
                uint8_t *src_ptr, *dest_ptr;
                
                if (src < 0x2000) src_ptr = interp->local_vars + src;
                else src_ptr = interp->data + src;
                
                if (dest < 0x2000) dest_ptr = interp->local_vars + dest;
                else dest_ptr = interp->data + dest;
                
                memmove(dest_ptr, src_ptr, count);
                result = dest;
            }
            break;
        case TK_STRCPY:
            /* strcpy(dest, src) */
            {
                int32_t dest = args[0];
                int32_t src = args[1];
                const char *src_str;
                char *dest_str;
                
                /* 判断源字符串地址 */
                if (src > 0x10 && src < (int32_t)interp->code_size) {
                    src_str = (const char*)(interp->code + src);
                } else if (src < (int)interp->local_vars_size) {
                    src_str = (const char*)(interp->local_vars + src);
                } else {
                    src_str = "";
                }
                
                /* 目标地址总是在局部变量区域 */
                if (dest < (int)interp->local_vars_size) {
                    dest_str = (char*)(interp->local_vars + dest);
                } else {
                    dest_str = (char*)(interp->data + dest);
                }
                
                strcpy(dest_str, src_str);
                result = dest;
            }
            break;
        case TK_STRLEN:
            /* strlen(s) */
            {
                int32_t str_addr = args[0];
                const char *str;
                
                /* 判断地址来源：
                 * 代码段地址：通常在 0x10 到 code_size 范围内
                 * 局部变量地址：由 LVINT/LVCHAR 加载的偏移值（通常较小）
                 */
                if (str_addr > 0x10 && str_addr < (int32_t)interp->code_size && 
                    interp->code[str_addr] != 0) {
                    /* 代码段地址 */
                    str = (const char*)(interp->code + str_addr);
                } else if (str_addr < (int)interp->local_vars_size) {
                    /* 局部变量区域 */
                    str = (const char*)(interp->local_vars + str_addr);
                } else {
                    str = "";
                }
                
                result = strlen(str);
            }
            break;
        case TK_STRCAT:
            /* strcat(dest, src) */
            {
                int32_t dest = args[0];
                int32_t src = args[1];
                const char *src_str;
                char *dest_str;
                
                if (src < 0x2000) src_str = (const char*)(interp->local_vars + src);
                else src_str = (const char*)(interp->code + src);
                
                if (dest < 0x2000) dest_str = (char*)(interp->local_vars + dest);
                else dest_str = (char*)(interp->data + dest);
                
                strcat(dest_str, src_str);
                result = dest;
            }
            break;
        case TK_STRCHR:
            /* strchr(s, c) */
            {
                int32_t str_addr = args[0];
                int ch = args[1] & 0xFF;
                const char *str;
                char *found;
                
                if (str_addr < 0x2000) str = (const char*)(interp->local_vars + str_addr);
                else str = (const char*)(interp->code + str_addr);
                
                found = strchr(str, ch);
                result = found ? (found - str) + str_addr : 0;
            }
            break;
        case TK_STRCMP:
            /* strcmp(s1, s2) */
            {
                int32_t s1_addr = args[0];
                int32_t s2_addr = args[1];
                const char *s1, *s2;
                
                if (s1_addr < 0x2000) s1 = (const char*)(interp->local_vars + s1_addr);
                else s1 = (const char*)(interp->code + s1_addr);
                
                if (s2_addr < 0x2000) s2 = (const char*)(interp->local_vars + s2_addr);
                else s2 = (const char*)(interp->code + s2_addr);
                
                result = strcmp(s1, s2);
            }
            break;
        case TK_STRSTR:
            /* strstr(haystack, needle) */
            {
                int32_t h_addr = args[0];
                int32_t n_addr = args[1];
                const char *haystack, *needle;
                char *found;
                
                if (h_addr < 0x2000) haystack = (const char*)(interp->local_vars + h_addr);
                else haystack = (const char*)(interp->code + h_addr);
                
                if (n_addr < 0x2000) needle = (const char*)(interp->local_vars + n_addr);
                else needle = (const char*)(interp->code + n_addr);
                
                found = strstr(haystack, needle);
                result = found ? (found - haystack) + h_addr : 0;
            }
            break;
        case TK_TOLOWER:
            result = tolower(args[0] & 0xFF);
            break;
        case TK_TOUPPER:
            result = toupper(args[0] & 0xFF);
            break;
        case TK_ISALNUM:
            result = isalnum(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISALPHA:
            result = isalpha(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISCNTRL:
            result = iscntrl(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISDIGIT:
            result = isdigit(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISGRAPH:
            result = isgraph(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISLOWER:
            result = islower(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISPRINT:
            result = isprint(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISPUNCT:
            result = ispunct(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISSPACE:
            result = isspace(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISUPPER:
            result = isupper(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISXDIGIT:
            result = isxdigit(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_LOCATE:
            /* locate(x, y) - 设置光标位置，简化实现 */
            result = 0;
            break;
        case TK_BEEP:
            /* beep(freq, duration) - 简化实现 */
            result = 0;
            break;
        case TK_SIN:
            /* sin(x) - 简化实现，返回整数值 */
            result = (int32_t)(sin(args[0] * 3.14159265 / 180.0) * 1000);
            break;
        case TK_COS:
            /* cos(x) - 简化实现，返回整数值 */
            result = (int32_t)(cos(args[0] * 3.14159265 / 180.0) * 1000);
            break;
        case TK_SETSCREEN:
            /* SetScreen(width, height, color) - 简化实现 */
            result = 0;
            break;
        case TK_FILELIST:
            /* FileList(path, buffer, size) - 简化实现 */
            result = 0;  /* 返回文件数量 */
            break;
        case TK_FINDFILE:
            /* FindFile(pattern, buffer) - 简化实现 */
            result = 0;  /* 返回是否找到 */
            break;
        case TK_SPRINTF:
            /* sprintf - 变参函数 */
            {
                int param_count = stack_pop(interp);
                int extra_params = param_count - 1;
                int32_t params[10];
                int32_t dest_addr, fmt_addr;
                const char *fmt;
                char *dest_str;
                int param_idx = 0;
                char outbuf[1024];
                int outpos = 0;
                
                for (int i = 0; i < extra_params && i < 10; i++) {
                    params[i] = stack_pop(interp);
                }
                
                fmt_addr = stack_pop(interp);
                dest_addr = stack_pop(interp);
                
                fmt = (const char*)(interp->code + fmt_addr);
                if (dest_addr < 0x2000) dest_str = (char*)(interp->local_vars + dest_addr);
                else dest_str = (char*)(interp->data + dest_addr);
                
                while (*fmt && outpos < (int)sizeof(outbuf) - 1) {
                    if (*fmt == '%') {
                        fmt++;
                        switch (*fmt) {
                            case 'd':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%d", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'x':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%x", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'X':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%X", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'c':
                                if (param_idx < extra_params) {
                                    outbuf[outpos++] = (char)params[param_idx++];
                                }
                                fmt++;
                                break;
                            case 's':
                                if (param_idx < extra_params) {
                                    int32_t str_addr = params[param_idx++];
                                    const char *str;
                                    if (str_addr < 0x2000) str = (const char*)(interp->local_vars + str_addr);
                                    else str = (const char*)(interp->code + str_addr);
                                    while (*str && outpos < (int)sizeof(outbuf) - 1) {
                                        outbuf[outpos++] = *str++;
                                    }
                                }
                                fmt++;
                                break;
                            case '%':
                                outbuf[outpos++] = '%';
                                fmt++;
                                break;
                            default:
                                outbuf[outpos++] = '%';
                                break;
                        }
                    } else {
                        outbuf[outpos++] = *fmt++;
                    }
                }
                outbuf[outpos] = '\0';
                strcpy(dest_str, outbuf);
                result = outpos;
            }
            break;
        case TK_TEXTOUT:
            /* TextOut(x, y, str, mode) - 在指定位置输出文本 */
            {
                int32_t str_addr = args[2];
                const char *str;
                if (str_addr > 0x10 && str_addr < (int32_t)interp->code_size) {
                    str = (const char*)(interp->code + str_addr);
                } else if (str_addr < (int)interp->local_vars_size) {
                    str = (const char*)(interp->local_vars + str_addr);
                } else if (str_addr >= 0x2000 && str_addr < (int32_t)(0x2000 + interp->data_size)) {
                    str = (const char*)(interp->data + str_addr - 0x2000);
                } else {
                    str = "";
                }
                /* 在终端环境下，忽略坐标，直接输出 */
                printf("%s", str);
                fflush(stdout);
                result = 0;
            }
            break;
        case TK_BOX:
            /* Box(x1, y1, x2, y2, mode, color) - 画矩形 */
            /* 在终端环境下，忽略或打印调试信息 */
            result = 0;
            break;
        case TK_LINE:
            /* Line(x1, y1, x2, y2) - 画线 */
            result = 0;
            break;
        case TK_POINT:
            /* Point(x, y, color) - 画点 */
            result = 0;
            break;
        case TK_CIRCLE:
            /* Circle(x, y, r, color) - 画圆 */
            result = 0;
            break;
        case TK_FILL:
            /* Fill(x1, y1, x2, y2, color) - 填充区域 */
            result = 0;
            break;
        case TK_CLEARSCREEN:
            /* ClearScreen() - 清屏 */
            printf("\033[2J\033[H");  /* ANSI 清屏 */
            fflush(stdout);
            result = 0;
            break;
        case TK_CHECKKEY:
            /* CheckKey(mode) - 检测按键 */
            /* 在终端模式下返回 0 表示无按键 */
            result = 0;
            break;
        default:
            fprintf(stderr, "未实现的系统调用：%d\n", func_id);
    }
    
    return result;
}

/* 执行单条指令 */
int execute_instruction(Interpreter *interp) {
    uint8_t *code = interp->code;
    int32_t ip = interp->ip;
    uint8_t opcode;
    int32_t operand;
    int32_t a, b, result;

    if (ip >= (int32_t)interp->code_size) {
        fprintf(stderr, "错误：指令指针超出范围!\n");
        interp->running = 0;
        return -1;
    }

    opcode = code[ip++];
    
    /* 读取操作数 (根据 RamBits 决定 2 或 3 字节) */
    #define READ_OPERAND() do { \
        operand = code[ip] | (code[ip+1] << 8); \
        ip += 2; \
        if (RamBits > 16) { \
            operand |= (code[ip] << 16); \
            ip += 1; \
        } \
    } while(0)
    
    /* 读取 2 字节操作数 (用于快速运算指令) */
    #define READ_OPERAND2() do { \
        operand = code[ip] | (code[ip+1] << 8); \
        ip += 2; \
    } while(0)
    
    /* 读取 4 字节操作数 */
    #define READ_OPERAND32() do { \
        operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16) | (code[ip+3] << 24); \
        ip += 4; \
    } while(0)
    
    switch (opcode) {
        /* 常量加载 */
        case CONCHAR:
            operand = code[ip++];
            stack_push(interp, (int8_t)operand);
            break;
        case CONINT:
            operand = code[ip] | (code[ip+1] << 8);
            ip += 2;
            stack_push(interp, (int16_t)operand);
            break;
        case CONLONG:
            READ_OPERAND32();
            /* 检查是否有存储编码 (高位标志) */
            /* 编译器生成的顺序：CONLONG(编码) -> CONCHAR(值) -> TK_LET */
            /* 所以这里只是将编码值压栈，由 TK_LET 来执行实际存储 */
            /* 0x820000 = LVINT 存储，0x810000 = LVCHAR 存储，0x840000 = LVLONG 存储 */
            /* 0x20000 = VINT 存储，0x10000 = VCHAR 存储，0x40000 = VLONG 存储 */
            stack_push(interp, operand);
            break;

        /* 变量存储指令 - 从栈顶弹出值存储到全局变量 */
        case VCHAR:
            READ_OPERAND();
            data_write(interp, operand, stack_pop(interp), TYPE_CHAR);
            break;
        case VINT:
            READ_OPERAND();
            data_write(interp, operand, stack_pop(interp), TYPE_INT);
            break;
        case VLONG:
            READ_OPERAND();
            data_write(interp, operand, stack_pop(interp), TYPE_LONG);
            break;

        /* 字符串常量加载 - 字符串嵌入在代码流中 */
        case CONSTRING:
            /* 字符串直接跟在操作码后面，以 null 结尾 */
            /* 将字符串地址压栈 (指向代码段中的字符串) */
            stack_push(interp, ip);
            /* 跳过字符串 (找到 null 终止符) */
            while (code[ip] != 0) ip++;
            ip++;  /* 跳过 null 终止符 */
            break;

        /* 全局变量加载 */
        case GCHAR:
            READ_OPERAND();
            stack_push(interp, data_read(interp, operand, TYPE_CHAR));
            break;
        case GINT:
            READ_OPERAND();
            stack_push(interp, data_read(interp, operand, TYPE_INT));
            break;
        case GLONG:
            READ_OPERAND();
            stack_push(interp, data_read(interp, operand, TYPE_LONG));
            break;

        /* 全局变量地址加载 */
        case ACHAR:
            READ_OPERAND();
            stack_push(interp, operand);
            break;
        case AINT:
            READ_OPERAND();
            stack_push(interp, operand);
            break;
        case ALONG:
            READ_OPERAND();
            stack_push(interp, operand);
            break;
            
        /* 局部变量加载 (相对于 BP) - 使用字节偏移 */
        case LVCHAR:
            READ_OPERAND();
            if (operand >= (int32_t)interp->local_vars_size) {
                fprintf(stderr, "错误：LVCHAR 越界访问 offset=%d, size=%zu\n", operand, interp->local_vars_size);
                interp->running = 0;
                break;
            }
            stack_push(interp, (int8_t)interp->local_vars[operand]);
            break;
        case LVINT:
            READ_OPERAND();
            if (operand + 1 >= (int32_t)interp->local_vars_size) {
                fprintf(stderr, "错误：LVINT 越界访问 offset=%d, size=%zu\n", operand, interp->local_vars_size);
                interp->running = 0;
                break;
            }
            stack_push(interp, (int16_t)(interp->local_vars[operand] | (interp->local_vars[operand+1] << 8)));
            break;
        case LVLONG:
            READ_OPERAND();
            if (operand + 3 >= (int32_t)interp->local_vars_size) {
                fprintf(stderr, "错误：LVLONG 越界访问 offset=%d, size=%zu\n", operand, interp->local_vars_size);
                interp->running = 0;
                break;
            }
            stack_push(interp, interp->local_vars[operand] | 
                                 (interp->local_vars[operand+1] << 8) |
                                 (interp->local_vars[operand+2] << 16) |
                                 (interp->local_vars[operand+3] << 24));
            break;

        /* 局部变量地址加载 (用于指针操作) */
        case LGCHAR:
        case LGINT:
        case LGLONG:
            READ_OPERAND();
            /* 压入局部变量的地址（偏移） */
            stack_push(interp, operand);
            break;

        /* 地址加载指令 */
        case LACHAR:
        case LAINT:
        case LALONG:
            READ_OPERAND();
            stack_push(interp, operand);
            break;

        /* 偏移量计算指令 (用于指针运算) */
        case OFFSET:
            READ_OPERAND();
            /* 将偏移量加到栈顶地址 */
            a = stack_pop(interp);
            stack_push(interp, a + operand);
            break;
        case LOFFSET:
            READ_OPERAND();
            /* 将偏移量加到栈顶地址，结果作为 long 地址 */
            a = stack_pop(interp);
            stack_push(interp, a + operand);
            break;
        case LLONG:
            /* LLONG 用于加载地址偏移，用于指针操作
             * 操作数就是偏移值，直接压栈
             */
            READ_OPERAND();
            stack_push(interp, operand);
            break;

        /* 自增自减指令 */
        case TK_INC:
            /* 栈顶值加 1 */
            a = stack_pop(interp);
            /* 检查是否是存储编码 (高位有类型标志) */
            if ((a & 0xFF000000) != 0 || (a & 0x00FF0000) != 0) {
                /* 是存储编码，递增对应的变量 */
                int var_type = (a >> 16) & 0xFF;
                int var_offset = a & 0xFFFF;
                int is_local = var_type & 0x80;
                int current_val;
                
                if (is_local) {
                    /* 读取局部变量当前值 */
                    switch (var_type) {
                        case 0x81:  /* LVCHAR */
                            current_val = (int8_t)interp->local_vars[var_offset];
                            current_val++;
                            interp->local_vars[var_offset] = (int8_t)current_val;
                            break;
                        case 0x82:  /* LVINT */
                            current_val = (int16_t)(interp->local_vars[var_offset] | (interp->local_vars[var_offset+1] << 8));
                            current_val++;
                            interp->local_vars[var_offset] = current_val & 0xFF;
                            interp->local_vars[var_offset+1] = (current_val >> 8) & 0xFF;
                            break;
                        case 0x84:  /* LVLONG */
                        default:
                            current_val = interp->local_vars[var_offset] | 
                                          (interp->local_vars[var_offset+1] << 8) |
                                          (interp->local_vars[var_offset+2] << 16) |
                                          (interp->local_vars[var_offset+3] << 24);
                            current_val++;
                            interp->local_vars[var_offset] = current_val & 0xFF;
                            interp->local_vars[var_offset+1] = (current_val >> 8) & 0xFF;
                            interp->local_vars[var_offset+2] = (current_val >> 16) & 0xFF;
                            interp->local_vars[var_offset+3] = (current_val >> 24) & 0xFF;
                            break;
                    }
                    stack_push(interp, current_val - 1);  /* 后置递增返回旧值 */
                } else {
                    /* 全局变量递增 */
                    current_val = data_read(interp, var_offset, TYPE_INT);
                    current_val++;
                    data_write(interp, var_offset, current_val, TYPE_INT);
                    stack_push(interp, current_val - 1);  /* 后置递增返回旧值 */
                }
            } else {
                /* 普通值递增 */
                stack_push(interp, a + 1);
            }
            break;
        case TK_DEC:
            /* 栈顶值减 1 */
            a = stack_pop(interp);
            /* 检查是否是存储编码 */
            if ((a & 0xFF000000) != 0 || (a & 0x00FF0000) != 0) {
                int var_type = (a >> 16) & 0xFF;
                int var_offset = a & 0xFFFF;
                int is_local = var_type & 0x80;
                int current_val;
                
                if (is_local) {
                    switch (var_type) {
                        case 0x81:
                            current_val = (int8_t)interp->local_vars[var_offset];
                            current_val--;
                            interp->local_vars[var_offset] = (int8_t)current_val;
                            break;
                        case 0x82:
                            current_val = (int16_t)(interp->local_vars[var_offset] | (interp->local_vars[var_offset+1] << 8));
                            current_val--;
                            interp->local_vars[var_offset] = current_val & 0xFF;
                            interp->local_vars[var_offset+1] = (current_val >> 8) & 0xFF;
                            break;
                        default:
                            current_val = interp->local_vars[var_offset] | 
                                          (interp->local_vars[var_offset+1] << 8) |
                                          (interp->local_vars[var_offset+2] << 16) |
                                          (interp->local_vars[var_offset+3] << 24);
                            current_val--;
                            interp->local_vars[var_offset] = current_val & 0xFF;
                            interp->local_vars[var_offset+1] = (current_val >> 8) & 0xFF;
                            interp->local_vars[var_offset+2] = (current_val >> 16) & 0xFF;
                            interp->local_vars[var_offset+3] = (current_val >> 24) & 0xFF;
                            break;
                    }
                    stack_push(interp, current_val + 1);
                } else {
                    current_val = data_read(interp, var_offset, TYPE_INT);
                    current_val--;
                    data_write(interp, var_offset, current_val, TYPE_INT);
                    stack_push(interp, current_val + 1);
                }
            } else {
                stack_push(interp, a - 1);
            }
            break;

        /* 算术运算 */
        case TK_ADD:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a + b);
            break;
        case TK_SUB:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a - b);
            break;
        case TK_MUL:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a * b);
            break;
        case TK_DIV:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                fprintf(stderr, "错误：除零!\n");
                interp->running = 0;
                return -1;
            }
            stack_push(interp, a / b);
            break;
        case TK_MOD:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                fprintf(stderr, "错误：模零!\n");
                interp->running = 0;
                return -1;
            }
            stack_push(interp, a % b);
            break;
        case TK_LSHIFT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, b < 0 ? 0 : (b == 0 ? a : a << b));
            break;
        case TK_RSHIFT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, b < 0 ? 0 : (b == 0 ? a : (uint32_t)a >> b));
            break;
            
        /* 位运算 */
        case TK_and:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a & b);
            break;
        case TK_or:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a | b);
            break;
        case TK_xor:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a ^ b);
            break;
        case TK_not:
            a = stack_pop(interp);
            stack_push(interp, ~a);
            break;
        case TK_sub:
            /* 一元负号 */
            a = stack_pop(interp);
            stack_push(interp, -a);
            break;
            
        /* 逻辑运算 */
        case TK_AND:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, (a && b) ? -1 : 0);
            break;
        case TK_OR:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, (a || b) ? -1 : 0);
            break;
        case TK_NOT:
            a = stack_pop(interp);
            stack_push(interp, a ? 0 : -1);
            break;
            
        /* 比较运算 */
        case TK_EQL:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a == b ? -1 : 0);
            break;
        case TK_NEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a != b ? -1 : 0);
            break;
        case TK_GT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a > b ? -1 : 0);
            break;
        case TK_LS:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a < b ? -1 : 0);
            break;
        case TK_GEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a >= b ? -1 : 0);
            break;
        case TK_LEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a <= b ? -1 : 0);
            break;
            
        /* 控制流 */
        case TK_JMP:
            /* TK_JMP 后是 3 字节地址 (总是) */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            ip = operand;
            break;

        /* TK_LET: 变量赋值指令 (RamBits=16) */
        /* 栈格式：[存储编码] [要存储的值] */
        /* 存储编码格式: 0x00tt0000 | offset */
        /*   - 高 8 位: 类型标志 (0x81=LVCHAR, 0x82=LVINT, 0x84=LVLONG) */
        /*   - 低 16 位: 偏移量 */
        case TK_LET:
            a = stack_pop(interp);  /* 要存储的值 */
            b = stack_pop(interp);  /* 存储编码 */
            
            {
                int var_type = (b >> 16) & 0xFF;
                int var_offset = b & 0xFFFF;
                int is_local = var_type & 0x80;
                
                if (is_local) {
                    /* 局部变量存储 */
                    if (var_offset >= 0 && var_offset < (int)interp->local_vars_size) {
                        switch (var_type) {
                            case 0x81:  /* LVCHAR */
                                interp->local_vars[var_offset] = (int8_t)a;
                                break;
                            case 0x82:  /* LVINT */
                                interp->local_vars[var_offset] = a & 0xFF;
                                interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                                break;
                            case 0x84:  /* LVLONG */
                            case 0x80:  /* LVLONG (另一种编码) */
                                interp->local_vars[var_offset] = a & 0xFF;
                                interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                                interp->local_vars[var_offset+2] = (a >> 16) & 0xFF;
                                interp->local_vars[var_offset+3] = (a >> 24) & 0xFF;
                                break;
                            default:
                                /* 默认按 int 存储 */
                                interp->local_vars[var_offset] = a & 0xFF;
                                interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                                break;
                        }
                    }
                } else {
                    /* 全局变量存储 */
                    switch (var_type) {
                        case 0x01:  /* VCHAR */
                            data_write(interp, var_offset, a, TYPE_CHAR);
                            break;
                        case 0x02:  /* VINT */
                            data_write(interp, var_offset, a, TYPE_INT);
                            break;
                        case 0x04:  /* VLONG */
                        case 0x00:  /* VLONG (另一种编码) */
                            data_write(interp, var_offset, a, TYPE_LONG);
                            break;
                        default:
                            data_write(interp, var_offset, a, TYPE_INT);
                            break;
                    }
                }
            }
            stack_push(interp, a);
            break;

        /* TK_LETX: 扩展变量赋值 (RamBits>16) */
        case TK_LETX:
            operand = code[ip];
            ip += 1;
            a = stack_pop(interp);
            switch (operand) {
                case 0x01:  /* VCHAR */
                case 0x81:  /* LVCHAR */
                    break;  /* char 存储 */
                case 0x02:  /* VINT */
                case 0x82:  /* LVINT */
                    break;  /* int 存储 */
                case 0x00:  /* VLONG */
                case 0x80:  /* LVLONG */
                    break;  /* long 存储 */
            }
            break;
            
        case TK_JMPE:
            /* TK_JMPE 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 使用 last_popped_value（编译器在 JMPE 前生成 pop） */
            a = last_popped_value;
            if (a == 0) {
                ip = operand;
            }
            break;
        case TK_JMPN:
            /* TK_JMPN 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 使用 last_popped_value（编译器在 JMPN 前生成 pop） */
            a = last_popped_value;
            if (a != 0) {
                ip = operand;
            }
            break;
        case TK_CALL:
            /* TK_CALL 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 判断是系统调用还是函数调用：
             * - 如果地址在代码段范围内（>= 0x10 且 < code_size），是函数调用
             * - 否则是系统调用
             * 注意：TK_PUTCHAR=128，但代码地址也可以大于 128
             */
            if (operand >= 0x10 && operand < (int32_t)interp->code_size) {
                /* 函数调用：保存返回地址和 BP */
                int32_t old_sp = interp->sp;
                if (debug_mode) {
                    fprintf(stderr, "  [TK_CALL] 调用前: SP=%d, BP=%d\n", old_sp, interp->bp);
                }
                stack_push(interp, ip);
                stack_push(interp, interp->bp);
                interp->bp = interp->sp;
                if (debug_mode) {
                    fprintf(stderr, "  [TK_CALL] 从 0x%04X 调用 0x%04X, 返回地址=0x%04X 保存到 stack[%d]\n",
                            ip - 4, operand, ip, old_sp);
                    fprintf(stderr, "  [TK_CALL] 旧BP=%d 保存到 stack[%d], 新BP=%d, 新SP=%d\n",
                            interp->stack[interp->bp - 1], old_sp + 1, interp->bp, interp->sp);
                }
                ip = operand;
            } else {
                /* 系统调用 */
                result = execute_syscall(interp, operand);
                stack_push(interp, result);
            }
            break;
        case TK_EXIT:
            /* 函数返回或程序退出 */
            /* 检查是否是函数返回（栈上有返回地址）*/
            if (interp->bp > 0 && interp->sp > interp->bp) {
                /* 检查栈上的返回地址是否有效 */
                int32_t return_addr = interp->stack[interp->bp - 2];
                
                /* 如果返回地址无效（小于代码段起始地址），直接退出 */
                if (return_addr < 0x10 || return_addr >= (int32_t)interp->code_size) {
                    interp->running = 0;
                    break;
                }
                
                /* 恢复 BP 和返回地址 */
                interp->sp = interp->bp;
                interp->bp = stack_pop(interp);
                ip = stack_pop(interp);
            } else {
                interp->running = 0;
            }
            break;
        case TK_ADDBP:
            /* TK_ADDBP 格式：操作码 + 地址(2/3字节) + many(1字节)
             * addr: 局部变量区大小（字节）- 存储在 local_vars 中
             * many: 参数数量 - 1
             * 
             * 注意：局部变量存储在 local_vars 数组中，不是栈上。
             * 这里只预留临时栈空间，用于函数执行过程中的临时值。
             * 
             * 栈帧结构：
             * [高地址] SP -> 空闲空间
             *           临时栈空间（预留）
             *           BP -> 保存的旧 BP 在 BP-1
             *                 返回地址在 BP-2
             * [低地址]
             */
            if (RamBits > 16) {
                operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                ip += 3;
            } else {
                operand = code[ip] | (code[ip+1] << 8);
                ip += 2;
            }
            /* 跳过 many 参数 (1 字节) */
            ip++;
            
            /* 预留临时栈空间
             * operand 是局部变量的字节大小，但局部变量在 local_vars 中
             * 我们需要预留足够的空间来：
             * 1. 保护返回地址和 BP（在 BP-2 和 BP-1）
             * 2. 允许函数执行时的临时栈操作
             * 
             * 最小预留：BP 需要保护返回地址和 BP（2 个位置），
             * 加上函数执行可能需要的临时空间。
             */
            {
                /* 预留足够的空间：至少 operand/4 + 8（保护区域 + 临时空间）*/
                int space_needed = (operand + 3) / 4 + 8;  /* 局部变量空间 + 临时空间 */
                if (space_needed < 16) space_needed = 16;  /* 最小 16 个元素 */
                if (debug_mode) {
                    fprintf(stderr, "  [TK_ADDBP] operand=%d, space_needed=%d, SP: %d -> %d\n",
                            operand, space_needed, interp->sp, interp->sp + space_needed);
                }
                interp->sp += space_needed;
            }
            break;
        case TK_SUBBP:
            /* TK_SUBBP 用于函数返回：恢复栈并返回
             * 编译器生成的是单字节操作码，没有操作数
             * 
             * 栈结构（TK_CALL 后，TK_ADDBP 前）：
             *   stack[BP-2] = 返回地址
             *   stack[BP-1] = 保存的旧 BP
             *   BP -> 指向下一个空闲位置（等于 SP）
             * 
             * TK_ADDBP 分配局部变量空间后：
             *   stack[BP-2] = 返回地址（仍然不变）
             *   stack[BP-1] = 保存的旧 BP（仍然不变）
             *   BP -> 固定不变
             *   SP -> BP + 局部变量空间
             */
            if (interp->bp > 0) {
                int32_t saved_bp, saved_ip;
                int32_t old_bp = interp->bp;
                
                /* 直接读取栈上的值，避免 SP 变化影响 */
                saved_bp = interp->stack[old_bp - 1];  /* 保存的旧 BP */
                saved_ip = interp->stack[old_bp - 2];  /* 返回地址 */
                
                if (debug_mode) {
                    fprintf(stderr, "  [TK_SUBBP] 从 BP=%d 返回: 新IP=0x%04X, 新BP=%d, SP=%d->%d\n",
                            old_bp, saved_ip, saved_bp, interp->sp, old_bp - 2);
                }
                
                /* 恢复 SP 到调用前状态 */
                interp->sp = old_bp - 2;
                interp->bp = saved_bp;
                ip = saved_ip;
            } else {
                /* 如果没有栈帧，直接退出 */
                interp->running = 0;
            }
            break;
        case TK_SETSP:
            /* TK_SETSP 后是 2 字节地址 (RamBits=16) 或 3 字节 (RamBits>16) */
            if (RamBits > 16) {
                operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                ip += 3;
            } else {
                operand = code[ip] | (code[ip+1] << 8);
                ip += 2;
            }
            interp->sp = operand;  /* 设置栈指针为操作数值 */
            interp->bp = operand;  /* 同时设置 bp */
            break;
        case TK_pop:
            a = stack_pop(interp);
            last_popped_value = a;  /* 保存弹出的值供 TK_JMPE/TK_JMPN 使用 */
            break;
            
        /* 类型转换 */
        case TK_IcF:
            a = stack_pop(interp);
            /* float 支持暂缺 */
            stack_push(interp, a);
            break;
        case TK_FcI:
            a = stack_pop(interp);
            stack_push(interp, a);
            break;
        case TK_LcC:
            /* long 转 char */
            a = stack_pop(interp);
            stack_push(interp, (int8_t)a);
            break;
        case TK_LcI:
            /* long 转 int */
            a = stack_pop(interp);
            stack_push(interp, (int16_t)a);
            break;
            
        /* 特殊操作码 */
        case TK_PASS:
            /* TK_PASS 有一个 1 字节操作数（用于参数对齐） */
            ip++;  /* 跳过操作数 */
            break;
        case TK_VOID:
            /* 无操作 */
            break;
        case TK_DEBUG:
            /* 调试断点 - 可以在这里添加调试输出 */
            fprintf(stderr, "DEBUG: ip=0x%X, sp=%d, bp=%d\n", ip, interp->sp, interp->bp);
            break;
        case TK_FUNCID:
            /* 函数 ID - 读取操作数并忽略或存储 */
            READ_OPERAND();
            break;
        case TK_PRESET: {
            /* TK_PRESET: 内存初始化指令
             * 格式: TK_PRESET + address(2/3字节) + length(2字节) + data(length字节)
             * 用于直接初始化全局变量区域
             */
            int preset_addr, preset_len;
            if (RamBits > 16) {
                preset_addr = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                ip += 3;
            } else {
                preset_addr = code[ip] | (code[ip+1] << 8);
                ip += 2;
            }
            preset_len = code[ip] | (code[ip+1] << 8);
            ip += 2;
            /* 将数据复制到数据段 */
            for (int i = 0; i < preset_len && preset_addr + i < (int32_t)interp->data_size; i++) {
                interp->data[preset_addr + i] = code[ip + i];
            }
            ip += preset_len;
            break;
        }
        case TK_GBUF:
        case TK_SECRET:
        case TK_LOADALL:
            /* 特殊平台指令 - 简化处理 */
            break;
            
        /* 指针操作 */
        case TK_PTR:
            /* 指针解引用 - 从栈顶地址读取 char */
            a = stack_pop(interp);
            if (a < 0x2000) {
                stack_push(interp, (int8_t)interp->local_vars[a]);
            } else {
                stack_push(interp, data_read(interp, a, TYPE_CHAR));
            }
            break;
        case TK_CPTR:
            /* 常量指针 - 从栈顶地址读取 char */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (a < 0x2000) {
                stack_push(interp, (int8_t)interp->local_vars[a]);
            } else {
                stack_push(interp, data_read(interp, a, TYPE_CHAR));
            }
            break;
        case TK_IPTR:
            /* int 指针 - 从栈顶地址读取 int */
            a = stack_pop(interp);
            if (a < 0x2000) {
                stack_push(interp, (int16_t)(interp->local_vars[a] | (interp->local_vars[a+1] << 8)));
            } else {
                stack_push(interp, data_read(interp, a, TYPE_INT));
            }
            break;
        case TK_LPTR:
            /* long 指针 - 从栈顶地址读取 long */
            a = stack_pop(interp);
            if (a < 0x2000) {
                stack_push(interp, interp->local_vars[a] | 
                                     (interp->local_vars[a+1] << 8) |
                                     (interp->local_vars[a+2] << 16) |
                                     (interp->local_vars[a+3] << 24));
            } else {
                stack_push(interp, data_read(interp, a, TYPE_LONG));
            }
            break;
        case TK_CIPTR:
            /* 常量 int 指针 - 从栈顶地址加偏移读取 int */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (a < 0x2000) {
                stack_push(interp, (int16_t)(interp->local_vars[a] | (interp->local_vars[a+1] << 8)));
            } else {
                stack_push(interp, data_read(interp, a, TYPE_INT));
            }
            break;
        case TK_CLPTR:
            /* 常量 long 指针 - 从栈顶地址加偏移读取 long */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (a < 0x2000) {
                stack_push(interp, interp->local_vars[a] | 
                                     (interp->local_vars[a+1] << 8) |
                                     (interp->local_vars[a+2] << 16) |
                                     (interp->local_vars[a+3] << 24));
            } else {
                stack_push(interp, data_read(interp, a, TYPE_LONG));
            }
            break;
            
        /* 数组操作 */
        case TK_AX:
            /* 数组索引 - 栈顶是索引，弹出后乘以元素大小加到基址 */
            READ_OPERAND();
            b = stack_pop(interp);  /* 索引 */
            a = stack_pop(interp);  /* 基址 */
            stack_push(interp, a + b * operand);
            break;
        case TK_IDX:
            /* 索引计算 - 栈顶是索引，操作数是元素大小 */
            READ_OPERAND();
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a + b * operand);
            break;
            
        /* 浮点运算 (简化处理，暂时作为整数处理) */
        case TK_ADDff:
        case TK_ADDf:
        case TK_ADD0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a + b);
            break;
        case TK_SUBff:
        case TK_SUBf:
        case TK_SUB0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a - b);
            break;
        case TK_MULff:
        case TK_MULf:
        case TK_MUL0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a * b);
            break;
        case TK_DIVff:
        case TK_DIVf:
        case TK_DIV0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                fprintf(stderr, "错误：浮点除零!\n");
                stack_push(interp, 0);
            } else {
                stack_push(interp, a / b);
            }
            break;
        case TK_subf:
            a = stack_pop(interp);
            stack_push(interp, -a);
            break;
        case TK_LSf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a < b ? -1 : 0);
            break;
        case TK_GTf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a > b ? -1 : 0);
            break;
        case TK_EQLf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a == b ? -1 : 0);
            break;
        case TK_NEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a != b ? -1 : 0);
            break;
        case TK_LEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a <= b ? -1 : 0);
            break;
        case TK_GEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a >= b ? -1 : 0);
            break;
        case TK_f0:
            /* float 转 0 */
            stack_pop(interp);
            stack_push(interp, 0);
            break;

        /* 快速运算指令 (操作码 69-81) - 操作数总是 2 字节 */
        case TK_QADD:  /* 69 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a + (int16_t)operand);
            break;
        case TK_QSUB:  /* 70 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a - (int16_t)operand);
            break;
        case TK_QMUL:  /* 71 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a * (int16_t)operand);
            break;
        case TK_QDIV:  /* 72 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a / (int16_t)operand);
            break;
        case TK_QMOD:  /* 73 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a % (int16_t)operand);
            break;
        case TK_QLSHIFT:  /* 74 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a << (int16_t)operand);
            break;
        case TK_QRSHIFT:  /* 75 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, (int32_t)a >> (int16_t)operand);
            break;
        case TK_QEQU:  /* 76 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a == (int16_t)operand ? 1 : 0);
            break;
        case TK_QNEQ:  /* 77 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a != (int16_t)operand ? 1 : 0);
            break;
        case TK_QGREAT:  /* 78 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a > (int16_t)operand ? 1 : 0);
            break;
        case TK_QLESS:  /* 79 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a < (int16_t)operand ? 1 : 0);
            break;
        case TK_QGE:  /* 80 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a >= (int16_t)operand ? 1 : 0);
            break;
        case TK_QLE:  /* 81 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a <= (int16_t)operand ? 1 : 0);
            break;

        /* 系统调用 (操作码 >= TK_PUTCHAR=128) */
        default:
            if (opcode >= TK_PUTCHAR) {
                /* 直接执行系统调用 */
                result = execute_syscall(interp, opcode);
                stack_push(interp, result);  /* 将返回值压栈 */
            } else if (opcode == 0x00) {
                /* 0x00 可能是编译器生成的填充字节，作为 NOP 处理 */
            } else {
                fprintf(stderr, "警告：未知操作码 0x%02X (%d) 在地址 %d\n", opcode, opcode, ip - 1);
            }
            break;
    }
    
    #undef READ_OPERAND
    
    interp->ip = ip;
    return 0;
}

/* 初始化解释器 */
int interpreter_init(Interpreter *interp, const char *filename) {
    FILE *fp;
    size_t bytes_read;
    uint8_t header[16];
    uint32_t var_count;
    uint32_t code_start;
    
    memset(interp, 0, sizeof(Interpreter));
    
    fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "错误：无法打开文件 '%s'\n", filename);
        return -1;
    }
    
    /* 读取文件头 */
    bytes_read = fread(header, 1, 16, fp);
    if (bytes_read < 16) {
        fprintf(stderr, "错误：文件头不完整\n");
        fclose(fp);
        return -1;
    }
    
    /* 验证魔数 "LAV\0x12" */
    if (header[0] != 'L' || header[1] != 'A' || header[2] != 'V' || header[3] != 0x12) {
        fprintf(stderr, "错误：无效的 LAV 文件格式 (魔数不匹配)\n");
        fclose(fp);
        return -1;
    }
    
    /* 从文件头偏移 8 读取 RamBits 设置 (bit7=1 表示 32 位) */
    if (header[8] & 0x80) {
        RamBits = 32;
    } else {
        RamBits = 16;
    }

    /* 获取文件大小 */
    fseek(fp, 0, SEEK_END);
    interp->code_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    /* 分配代码段内存 */
    interp->code = (uint8_t*)malloc(interp->code_size);
    if (!interp->code) {
        fprintf(stderr, "错误：内存分配失败\n");
        fclose(fp);
        return -1;
    }

    /* 读取整个文件到代码段 */
    fread(interp->code, 1, interp->code_size, fp);
    fclose(fp);

    /* 对于大内存模式 (RamBits>16)，全局数据在代码之前
     * 需要找到第一个 TK_SETSP 指令来确定代码起始位置
     */
    uint32_t code_start_addr;
    uint32_t main_addr;
    
    if (RamBits > 16) {
        /* 在大内存模式下，查找 TK_SETSP 指令 */
        code_start_addr = 0x10;  /* 从文件头后开始查找 */
        while (code_start_addr < interp->code_size) {
            if (interp->code[code_start_addr] == TK_SETSP) {
                break;  /* 找到代码起始位置 */
            }
            code_start_addr++;
        }
        
        if (code_start_addr >= interp->code_size) {
            fprintf(stderr, "错误：找不到 TK_SETSP 指令\n");
            free(interp->code);
            return -1;
        }
        
        /* TK_JMP 在 TK_SETSP + 1 + 3 之后 */
        uint32_t jmp_pos = code_start_addr + 4;  /* TK_SETSP(1) + addr(3) */
        if (jmp_pos + 4 <= interp->code_size && interp->code[jmp_pos] == TK_JMP) {
            main_addr = interp->code[jmp_pos + 1] | 
                        (interp->code[jmp_pos + 2] << 8) | 
                        (interp->code[jmp_pos + 3] << 16);
        } else {
            main_addr = code_start_addr;
        }
    } else {
        /* 小内存模式，代码从 0x10 开始 */
        code_start_addr = 0x10;
        uint32_t setsp_addr_len = 2;
        uint32_t jmp_pos = 0x10 + 1 + setsp_addr_len;  /* TK_JMP 的位置 */
        
        if (interp->code_size >= jmp_pos + 4) {
            main_addr = interp->code[jmp_pos + 1] | 
                        (interp->code[jmp_pos + 2] << 8) | 
                        (interp->code[jmp_pos + 3] << 16);
        } else {
            main_addr = 0x10;
        }
    }
    
    /* 解析文件头后的元数据 */
    /* 格式：header(16) + [变量段] + [结构段] */
    /* 变量和结构信息在代码段末尾的 16 字节中指定 */
    
    /* 读取变量数量 (在代码段开始后的偏移 0x16 处) */
    code_start = 0x16;  /* 调试信息偏移 */
    if (code_start + 8 < interp->code_size) {
        var_count = *(uint32_t*)(interp->code + code_start);
        
        /* 计算数据段大小 */
        /* RamBits=32 模式需要更大的数据段 */
        interp->data_size = (RamBits > 16) ? 0x200000 : 0x10000;  /* 2MB 或 64KB */
        interp->data = (uint8_t*)calloc(1, interp->data_size);
        if (!interp->data) {
            fprintf(stderr, "错误：数据段内存分配失败\n");
            free(interp->code);
            return -1;
        }
        
        /* 复制变量初始值到数据段 */
        if (var_count > 0) {
            size_t var_offset = code_start + 8;
            size_t var_size = sizeof(VarInfo);
            VarInfo *vars;
            size_t i;
            
            if (var_offset + var_count * var_size <= interp->code_size) {
                vars = (VarInfo*)(interp->code + var_offset);
                for (i = 0; i < var_count; i++) {
                    if (vars[i].addr < (int32_t)interp->data_size) {
                        /* 初始化全局变量 */
                        *(int32_t*)(interp->data + vars[i].addr) = 0;
                    }
                }
            }
        }
    }
    
    /* 分配栈空间 (64KB) */
    interp->stack_size = 0x10000;
    interp->stack = (int32_t*)calloc(1, interp->stack_size * sizeof(int32_t));
    if (!interp->stack) {
        fprintf(stderr, "错误：栈内存分配失败\n");
        free(interp->code);
        free(interp->data);
        return -1;
    }
    
    /* 分配局部变量空间 (字节寻址) */
    interp->local_vars_size = 0x4000;  /* 16KB，支持更大的结构体数组 */
    interp->local_vars = (uint8_t*)calloc(1, interp->local_vars_size);
    if (!interp->local_vars) {
        fprintf(stderr, "错误：局部变量内存分配失败\n");
        free(interp->code);
        free(interp->data);
        free(interp->stack);
        return -1;
    }
    
    /* 初始化寄存器 */
    interp->ip = code_start_addr;  /* 从代码段的第一条指令开始执行 (TK_SETSP) */
    interp->sp = 0;
    interp->bp = 0;
    interp->exit_code = 0;
    interp->running = 1;
    
    /* 初始化随机数种子 */
    srand((unsigned int)time(NULL));
    
    printf("LAV 解释器：已加载 '%s'\n", filename);
    printf("  代码大小：%zu 字节\n", interp->code_size);
    printf("  代码起始：0x%04X\n", code_start_addr);
    printf("  入口地址：0x%04X\n", main_addr);
    printf("  RamBits: %d\n", RamBits);
    
    return 0;
}

/* 清理解释器 */
void interpreter_cleanup(Interpreter *interp) {
    if (interp->code) free(interp->code);
    if (interp->data) free(interp->data);
    if (interp->stack) free(interp->stack);
    if (interp->local_vars) free(interp->local_vars);
    memset(interp, 0, sizeof(Interpreter));
}

/* 检查是否命中断点 */
int check_breakpoint(int ip) {
    for (int i = 0; i < break_count; i++) {
        if (breakpoints[i] == ip) {
            return 1;
        }
    }
    return 0;
}

/* 打印调试状态 */
void print_debug_state(Interpreter *interp) {
    printf("\n--- 调试状态 ---\n");
    printf("IP: 0x%04X  SP: %d  BP: %d\n", interp->ip, interp->sp, interp->bp);
    printf("栈顶: ");
    for (int i = interp->sp - 1; i >= 0 && i >= interp->sp - 5; i--) {
        printf("%d ", interp->stack[i]);
    }
    printf("\n");
}

/* 运行解释器 */
int interpreter_run(Interpreter *interp) {
    int max_instructions = 10000000;  /* 防止无限循环 */
    int count = 0;
    
    printf("开始执行...\n");
    
    while (interp->running && count < max_instructions) {
        /* 断点检查 */
        if (break_count > 0 && check_breakpoint(interp->ip)) {
            printf("\n*** 断点命中 at 0x%04X ***\n", interp->ip);
            print_debug_state(interp);
            step_mode = 1;  /* 进入单步模式 */
        }
        
        /* 单步模式 */
        if (step_mode) {
            print_debug_state(interp);
            printf("按 Enter 继续，q 退出，c 继续(关闭单步): ");
            int c = getchar();
            if (c == 'q') {
                printf("用户中断\n");
                break;
            } else if (c == 'c') {
                step_mode = 0;
            }
        }
        
        if (execute_instruction(interp) < 0) {
            break;
        }
        count++;
    }
    
    if (count >= max_instructions) {
        fprintf(stderr, "警告：达到最大指令数限制，程序可能陷入无限循环\n");
    }
    
    printf("执行结束，共执行 %d 条指令\n", count);
    return interp->exit_code;
}

/* 主函数 */
int main(int argc, char *argv[]) {
    Interpreter interp;
    int result;
    char *filename = NULL;
    
    /* 解析命令行参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--step") == 0) {
            step_mode = 1;
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--debug") == 0) {
            debug_mode = 1;
            step_mode = 1;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            debug_mode = 1;  /* 只启用调试输出，不启用单步 */
        } else if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--break") == 0) {
            if (i + 1 < argc) {
                int addr = (int)strtol(argv[++i], NULL, 0);
                if (break_count < 64) {
                    breakpoints[break_count++] = addr;
                    printf("设置断点: 0x%04X\n", addr);
                }
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("用法：%s [选项] <file.lav>\n", argv[0]);
            printf("\nLavaX 字节码解释器\n\n");
            printf("选项:\n");
            printf("  -s, --step       单步执行模式\n");
            printf("  -d, --debug      调试模式（自动启用单步）\n");
            printf("  -v, --verbose    详细输出模式（只打印调试信息，不单步）\n");
            printf("  -b, --break <addr>  设置断点地址（十六进制或十进制）\n");
            printf("  -h, --help       显示帮助信息\n");
            return 0;
        } else if (argv[i][0] != '-') {
            filename = argv[i];
        }
    }
    
    if (filename == NULL) {
        printf("用法：%s [选项] <file.lav>\n", argv[0]);
        printf("使用 -h 查看帮助\n");
        return 1;
    }
    
    if (interpreter_init(&interp, filename) < 0) {
        return 1;
    }
    
    result = interpreter_run(&interp);
    
    interpreter_cleanup(&interp);
    
    return result;
}
