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

/* 字节码定义 (从 code.h/comm.h 复制) */
enum {
    /* 常量加载和变量指令 (0x01-0x10) */
    CONCHAR=1, CONINT, CONLONG,         /* 1, 2, 3 */
    VCHAR, VINT, VLONG,                 /* 4, 5, 6 - 变量存储 */
    GCHAR, GINT, GLONG,                 /* 7, 8, 9 - 全局变量加载 */
    ACHAR, AINT, ALONG,                 /* 10, 11, 12 - 地址加载 */
    CONSTRING,                          /* 13 - 字符串常量 */
    LVCHAR, LVINT, LVLONG,              /* 14, 15, 16 - 局部变量加载 */
    LGCHAR, LGINT, LGLONG,              /* 17, 18, 19 - 局部变量地址 */
    LACHAR, LAINT, LALONG,              /* 20, 21, 22 */
    OFFSET, LOFFSET, LLONG,             /* 23, 24, 25 */
    TK_TEXT, TK_GRAPH,                  /* 26, 27 - 临时使用 */
    TK_sub=28, TK_inc, TK_dec,          /* 28, 29, 30 */
    TK_INC, TK_DEC,                     /* 31, 32 */
    
    /* 算术/逻辑运算 (0x21-0x38) */
    TK_ADD=33, TK_SUB=34,               /* 33, 34 */
    TK_and=35, TK_or, TK_not, TK_xor,   /* 35, 36, 37, 38 */
    TK_AND, TK_OR, TK_NOT,              /* 39, 40, 41 */
    TK_MUL=42, TK_DIV, TK_MOD,          /* 42, 43, 44 */
    TK_LSHIFT, TK_RSHIFT,               /* 45, 46 */
    TK_EQL=47, TK_NEQ, TK_LEQ, TK_GEQ, TK_GT, TK_LS,  /* 47, 48, 49, 50, 51, 52 */
    TK_LET=53, TK_PTR, TK_CPTR,         /* 53, 54, 55 */
    
    /* 控制流指令 (0x38-0x40) */
    TK_pop=56,                          /* 56 */
    TK_JMPE=57, TK_JMPN, TK_JMP,        /* 57, 58, 59 */
    TK_SETSP=60, TK_CALL,               /* 60, 61 */
    TK_ADDBP, TK_SUBBP, TK_EXIT,        /* 62, 63, 64 */
    TK_PRESET, TK_GBUF, TK_SECRET, TK_LOADALL,  /* 65, 66, 67, 68 */
    
    /* 快速运算指令 (0x45-0x53) - 与 comm.h 保持一致 */
    TK_QADD=69, TK_QSUB, TK_QMUL, TK_QDIV,  /* 69, 70, 71, 72 */
    TK_QMOD, TK_QLSHIFT, TK_QRSHIFT,    /* 73, 74, 75 */
    TK_QEQU, TK_QNEQ, TK_QGREAT,        /* 76, 77, 78 */
    TK_QLESS, TK_QGE, TK_QLE,           /* 79, 80, 81 */
    TK_IPTR=82, TK_LPTR,                /* 82, 83 */
    
    /* 类型转换和浮点运算 (与 comm.h 一致) */
    TK_IcF=84, TK_FcI,                  /* 84, 85 */
    TK_ADDff, TK_ADDf, TK_ADD0f, TK_SUBff, TK_SUBf, TK_SUB0f,  /* 86-91 */
    TK_MULff, TK_MULf, TK_MUL0f, TK_DIVff, TK_DIVf, TK_DIV0f, TK_subf,  /* 92-98 */
    TK_LSf, TK_GTf, TK_EQLf, TK_NEQf, TK_LEQf, TK_GEQf, TK_f0,  /* 99-105 */
    TK_CIPTR, TK_CLPTR, TK_LcC, TK_LcI, /* 106, 107, 108, 109 */
    
    /* 特殊指令 */
    TK_LETX=110, TK_AX, TK_IDX,         /* 110, 111, 112 */
    TK_PASS, TK_VOID,                   /* 113, 114 */
    TK_DEBUG, TK_FUNCID,                /* 115, 116 */

    /* 系统函数 (0x80-0xFF) */
    TK_PUTCHAR=128, TK_GETCHAR, TK_PRINTF, TK_STRCPY, TK_STRLEN,
    TK_SETSCREEN, TK_UPDATELCD, TK_DELAY, TK_WRITEBLOCK,
    TK_REFRESH, TK_TEXTOUT, TK_BLOCK, TK_RECTANGLE, TK_EXIT0,
    TK_CLEARSCREEN, TK_ABS, TK_RAND, TK_SRAND, TK_LOCATE, TK_INKEY,
    TK_GETMS, TK_MEMSET, TK_MEMCPY, TK_MEMMOVE, TK_SPRINTF
};

/* 变量类型定义 */
#define TYPE_CHAR   1
#define TYPE_INT    2
#define TYPE_LONG   4
#define TYPE_FLOAT  8

/* RamBits 全局变量 */
int RamBits = 16;  /* 默认 16 位 */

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
    interp->stack[interp->sp++] = value;
}

/* 从数据段读取值 */
int32_t data_read(Interpreter *interp, int32_t addr, int32_t type) {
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
        case TK_ABS: param_count = 1; break;
        case TK_RAND: param_count = 0; break;
        case TK_SRAND: param_count = 1; break;
        case TK_DELAY: param_count = 1; break;
        case TK_GETMS: param_count = 0; break;
        case TK_EXIT0: param_count = 1; break;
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
            /* 变参处理：
             * 栈格式（从底到顶）: [格式字符串地址] [参数值1] [参数值2] ... [参数个数]
             * 栈顶是参数个数（由 CONCHAR 压入）
             * 参数个数包含格式字符串本身
             */
            {
                /* 先弹出参数个数 */
                int param_count = stack_pop(interp);
                int extra_params = param_count - 1;  /* 除了格式字符串外的参数 */
                int32_t params[10];
                int32_t fmt_addr;
                const char *fmt;
                int param_idx = 0;
                
                /* 先收集额外参数值（栈顶是最后一个参数） */
                for (int i = 0; i < extra_params && i < 10; i++) {
                    params[i] = stack_pop(interp);
                }
                
                /* 最后弹出格式字符串地址 */
                fmt_addr = stack_pop(interp);
                fmt = (const char*)(interp->code + fmt_addr);
                
                /* 解析格式字符串并输出 */
                while (*fmt) {
                    if (*fmt == '%') {
                        fmt++;
                        switch (*fmt) {
                            case 'd':
                                /* 使用预先收集的参数 */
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
                                    const char *str = (const char*)(interp->code + str_addr);
                                    fputs(str, stdout);
                                }
                                fmt++;
                                break;
                            case '%':
                                putchar('%');
                                fmt++;
                                break;
                            case 'l':
                                /* %ld, %lx 等 */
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
    
    /* 读取操作数 (根据 RamBits 决定 2 或 4 字节) */
    #define READ_OPERAND() do { \
        operand = code[ip] | (code[ip+1] << 8); \
        ip += 2; \
        if (RamBits > 16) { \
            operand |= (code[ip] << 16); \
            ip += 2; \
        } \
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
            fprintf(stderr, "DEBUG GCHAR: addr=%04X, sp=%d\n", operand, interp->sp);
            stack_push(interp, data_read(interp, operand, TYPE_CHAR));
            break;
        case GINT:
            READ_OPERAND();
            /* 如果栈顶有值且操作数为 0，可能是指针解引用 */
            if (interp->sp > 0 && operand == 0) {
                /* 从栈顶获取地址 */
                int32_t addr = stack_pop(interp);
                if (addr < 0x2000) {
                    /* 局部变量地址 - 使用字节偏移读取 int */
                    int16_t val = interp->local_vars[addr] | (interp->local_vars[addr+1] << 8);
                    stack_push(interp, val);
                } else {
                    /* 全局变量地址 */
                    stack_push(interp, data_read(interp, addr, TYPE_INT));
                }
            } else {
                stack_push(interp, data_read(interp, operand, TYPE_INT));
            }
            break;
        case GLONG:
            READ_OPERAND();
            stack_push(interp, data_read(interp, operand, TYPE_LONG));
            break;
            
        /* 局部变量加载 (相对于 BP) - 使用字节偏移 */
        case LVCHAR:
            READ_OPERAND();
            stack_push(interp, (int8_t)interp->local_vars[operand]);
            break;
        case LVINT:
            READ_OPERAND();
            stack_push(interp, (int16_t)(interp->local_vars[operand] | (interp->local_vars[operand+1] << 8)));
            break;
        case LVLONG:
            READ_OPERAND();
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
            stack_push(interp, a + 1);
            break;
        case TK_DEC:
            /* 栈顶值减 1 */
            a = stack_pop(interp);
            stack_push(interp, a - 1);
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
        /* 存储编码格式 (RamBits=16): 0x008xoooo */
        /*   - 高 16 位: 类型标志 (0x81=LVCHAR, 0x82=LVINT, 0x84=LVLONG) */
        /*   - 低 16 位: 偏移量/地址 */
        /* 注意：TK_LET 没有操作数！执行后将被赋值压栈 */
        case TK_LET:
            /* 从栈中取出要存储的值和编码 */
            a = stack_pop(interp);  /* 要存储的值 */
            b = stack_pop(interp);  /* 存储编码 */
            
            /* 根据编码执行存储 */
            {
                int var_type = (b >> 16) & 0xFF;   /* 类型字节 (81, 82, 84, 01, 02, 04) */
                int var_offset = b & 0xFFFF;       /* 偏移量/地址 */
                int is_local = var_type & 0x80;    /* 局部变量标志（类型字节高位为1） */
                
                if (is_local) {
                    /* 局部变量存储 - 使用字节偏移 */
                    switch (var_type) {
                        case 0x81:  /* LVCHAR */
                            interp->local_vars[var_offset] = (int8_t)a;
                            break;
                        case 0x82:  /* LVINT */
                            interp->local_vars[var_offset] = a & 0xFF;
                            interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                            break;
                        case 0x84:  /* LVLONG */
                            interp->local_vars[var_offset] = a & 0xFF;
                            interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                            interp->local_vars[var_offset+2] = (a >> 16) & 0xFF;
                            interp->local_vars[var_offset+3] = (a >> 24) & 0xFF;
                            break;
                        default:
                            /* 未知类型，按 long 存储 */
                            interp->local_vars[var_offset] = a & 0xFF;
                            interp->local_vars[var_offset+1] = (a >> 8) & 0xFF;
                            interp->local_vars[var_offset+2] = (a >> 16) & 0xFF;
                            interp->local_vars[var_offset+3] = (a >> 24) & 0xFF;
                            break;
                    }
                } else if (var_type != 0) {
                    /* 全局变量存储 */
                    switch (var_type) {
                        case 0x01:  /* VCHAR */
                            data_write(interp, var_offset, a, TYPE_CHAR);
                            break;
                        case 0x02:  /* VINT */
                            data_write(interp, var_offset, a, TYPE_INT);
                            break;
                        case 0x04:  /* VLONG */
                            data_write(interp, var_offset, a, TYPE_LONG);
                            break;
                        default:
                            data_write(interp, var_offset, a, TYPE_INT);
                            break;
                    }
                }
            }
            /* 赋值表达式返回被赋的值 */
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
            if (operand >= TK_PUTCHAR) {
                /* 系统调用 */
                result = execute_syscall(interp, operand);
                stack_push(interp, result);
            } else {
                /* 函数调用：保存返回地址和 BP */
                stack_push(interp, ip);  /* 返回地址 */
                stack_push(interp, interp->bp);
                interp->bp = interp->sp;
                ip = operand;
            }
            break;
        case TK_EXIT:
            interp->running = 0;
            break;
        case TK_ADDBP:
            /* TK_ADDBP 后是 3 字节地址
             * 格式：[addr_lo] [addr_hi] [addr_hi2]
             * 编译器总是生成 3 字节地址
             */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;  /* 跳过 3 字节地址 */
            /* 调整 SP 以分配局部变量 */
            interp->sp += operand / 4;
            break;
        case TK_SUBBP:
            /* TK_SUBBP 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;  /* 跳过 3 字节地址 */
            interp->sp -= operand / 4;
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
        case TK_VOID:
            /* 无操作 */
            break;
            
        /* 指针操作 (简化处理) */
        case TK_PTR:
        case TK_CPTR:
        case TK_IPTR:
        case TK_LPTR:
            /* 指针解引用 - 简化版本 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a + operand);
            break;

        /* 快速运算指令 (操作码 69-81) - 操作数 2 字节嵌入在后续字节 */
        case TK_QADD:  /* 69 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a + (int16_t)operand);
            break;
        case TK_QSUB:  /* 70 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a - (int16_t)operand);
            break;
        case TK_QMUL:  /* 71 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a * (int16_t)operand);
            break;
        case TK_QDIV:  /* 72 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a / (int16_t)operand);
            break;
        case TK_QMOD:  /* 73 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a % (int16_t)operand);
            break;
        case TK_QLSHIFT:  /* 74 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a << (int16_t)operand);
            break;
        case TK_QRSHIFT:  /* 75 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, (int32_t)a >> (int16_t)operand);
            break;
        case TK_QEQU:  /* 76 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a == (int16_t)operand ? 1 : 0);
            break;
        case TK_QNEQ:  /* 77 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a != (int16_t)operand ? 1 : 0);
            break;
        case TK_QGREAT:  /* 78 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a > (int16_t)operand ? 1 : 0);
            break;
        case TK_QLESS:  /* 79 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a < (int16_t)operand ? 1 : 0);
            break;
        case TK_QGE:  /* 80 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a >= (int16_t)operand ? 1 : 0);
            break;
        case TK_QLE:  /* 81 */
            a = stack_pop(interp);
            READ_OPERAND();
            stack_push(interp, a <= (int16_t)operand ? 1 : 0);
            break;

        /* 系统调用 (操作码 >= TK_PUTCHAR=128) */
        default:
            if (opcode >= TK_PUTCHAR) {
                /* 直接执行系统调用 - 不压入返回值（编译器不生成清理代码） */
                result = execute_syscall(interp, opcode);
                (void)result;  /* 忽略返回值 */
            } else {
                fprintf(stderr, "警告：未知操作码 0x%02X (%d) 在地址 %d\n", opcode, opcode, ip - 1);
                /* 尝试跳过操作数 */
                if (opcode > 0x80) {
                    ip += 4;  /* 假设是带操作数的指令 */
                }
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

    /* 获取 main 函数入口地址
     * 文件头后 (0x10 开始) 的指令序列：
     *   0x10: TK_SETSP (0x3C)
     *   0x11-0x12(+1): var_addr (RamBits=16 时 2 字节，否则 3 字节)
     *   ?: TK_JMP (0x3B)
     *   ?+1-?+3: main_addr (3 字节)
     */
    uint32_t main_addr;
    uint32_t setsp_addr_len = (RamBits > 16) ? 3 : 2;
    uint32_t jmp_pos = 0x10 + 1 + setsp_addr_len;  /* TK_JMP 的位置 */
    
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

    /* 从代码中提取 main 入口地址 (TK_JMP 后的 3 字节) */
    if (interp->code_size >= jmp_pos + 4) {
        main_addr = interp->code[jmp_pos + 1] | 
                    (interp->code[jmp_pos + 2] << 8) | 
                    (interp->code[jmp_pos + 3] << 16);
    } else {
        main_addr = 0x10;  /* 默认入口 */
    }
    
    /* 解析文件头后的元数据 */
    /* 格式：header(16) + [变量段] + [结构段] */
    /* 变量和结构信息在代码段末尾的 16 字节中指定 */
    
    /* 读取变量数量 (在代码段开始后的偏移 0x16 处) */
    code_start = 0x16;  /* 调试信息偏移 */
    if (code_start + 8 < interp->code_size) {
        var_count = *(uint32_t*)(interp->code + code_start);
        
        /* 计算数据段大小 (简化：固定 64KB) */
        interp->data_size = 0x10000;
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
    interp->local_vars_size = 0x1000;
    interp->local_vars = (uint8_t*)calloc(1, interp->local_vars_size);
    if (!interp->local_vars) {
        fprintf(stderr, "错误：局部变量内存分配失败\n");
        free(interp->code);
        free(interp->data);
        free(interp->stack);
        return -1;
    }
    
    /* 初始化寄存器 */
    interp->ip = 0x10;  /* 从文件头后的第一条指令开始执行 (TK_SETSP) */
    interp->sp = 0;
    interp->bp = 0;
    interp->exit_code = 0;
    interp->running = 1;
    
    /* 初始化随机数种子 */
    srand((unsigned int)time(NULL));
    
    printf("LAV 解释器：已加载 '%s'\n", filename);
    printf("  代码大小：%zu 字节\n", interp->code_size);
    printf("  入口地址：0x%04X\n", interp->ip);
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

/* 运行解释器 */
int interpreter_run(Interpreter *interp) {
    int max_instructions = 10000000;  /* 防止无限循环 */
    int count = 0;
    
    printf("开始执行...\n");
    
    while (interp->running && count < max_instructions) {
        if (execute_instruction(interp) < 0) {
            break;
        }
        count++;
        
        /* 调试：每 10000 条指令打印一次状态 */
        if (count % 10000 == 0) {
            /* 可选：打印调试信息 */
        }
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
    
    if (argc < 2) {
        printf("用法：%s <file.lav>\n", argv[0]);
        printf("\nLavaX 字节码解释器\n");
        return 1;
    }
    
    if (interpreter_init(&interp, argv[1]) < 0) {
        return 1;
    }
    
    result = interpreter_run(&interp);
    
    interpreter_cleanup(&interp);
    
    return result;
}
