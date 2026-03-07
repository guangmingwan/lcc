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

/* 字节码定义 (从 code.h 复制) */
enum {
    CONCHAR=1, CONINT, CONLONG, VCHAR, VINT, VLONG, GCHAR, GINT, GLONG,
    ACHAR, AINT, ALONG, CONSTRING, LVCHAR, LVINT, LVLONG,
    LGCHAR, LGINT, LGLONG, LACHAR, LAINT, LALONG,
    OFFSET, LOFFSET, LLONG,
    TK_sub=10, TK_inc, TK_dec, TK_INC, TK_DEC,
    TK_ADD=33, TK_SUB=34,
    TK_and=35, TK_or, TK_not, TK_xor, TK_AND, TK_OR, TK_NOT,
    TK_MUL=42, TK_DIV, TK_MOD, TK_LSHIFT, TK_RSHIFT,
    TK_EQL=47, TK_NEQ, TK_LEQ, TK_GEQ, TK_GT, TK_LS,
    TK_LET=53, TK_PTR, TK_CPTR, TK_pop, TK_JMPE, TK_JMPN, TK_JMP,
    TK_SETSP=60, TK_CALL, TK_ADDBP, TK_SUBBP, TK_EXIT, TK_PRESET,
    TK_GBUF=66, TK_SECRET, TK_LOADALL,
    TK_QADD=192, TK_QSUB, TK_QMUL, TK_QDIV,
    TK_QMOD, TK_QLSHIFT, TK_QRSHIFT, TK_QEQU, TK_QNEQ, TK_QGREAT,
    TK_QLESS, TK_QGE, TK_QLE, TK_IPTR, TK_LPTR,
    TK_IcF, TK_FcI,
    TK_PASS=240, TK_VOID, TK_DEBUG, TK_FUNCID,
    TK_LETX, TK_AX, TK_IDX,
    
    /* 系统函数 */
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

/* TK_QADD 等额外操作码定义 */
#ifndef TK_QADD
#define TK_QADD 192
#define TK_QSUB 193
#endif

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
    int32_t *local_vars;    /* 局部变量 */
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
    
    /* 根据函数 ID 获取参数个数 (简化版本) */
    int param_count = 0;
    switch (func_id) {
        case TK_PUTCHAR: param_count = 1; break;
        case TK_GETCHAR: param_count = 0; break;
        case TK_PRINTF: param_count = 1; break;  /* 简化：只支持%d */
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
    
    /* 从栈中获取参数 (逆序) */
    for (i = param_count - 1; i >= 0; i--) {
        args[i] = stack_pop(interp);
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
            /* 简化版本：只支持 %d, %x, %c, %s */
            {
                const char *fmt = (const char*)(interp->data + args[0]);
                int arg_index = 1;
                while (*fmt) {
                    if (*fmt == '%') {
                        fmt++;
                        switch (*fmt) {
                            case 'd':
                                printf("%d", args[arg_index++]);
                                break;
                            case 'x':
                            case 'X':
                                printf("%x", args[arg_index++]);
                                break;
                            case 'c':
                                putchar(args[arg_index++]);
                                break;
                            case 's':
                                printf("%s", (char*)(interp->data + args[arg_index++]));
                                break;
                            case '%':
                                putchar('%');
                                break;
                        }
                        fmt++;
                    } else {
                        putchar(*fmt++);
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
            stack_push(interp, operand);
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
            
        /* 局部变量加载 (相对于 BP) */
        case LVCHAR:
            READ_OPERAND();
            stack_push(interp, interp->local_vars[operand / 4]);
            break;
        case LVINT:
        case LVLONG:
            READ_OPERAND();
            stack_push(interp, interp->local_vars[operand / 4]);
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
        case TK_JMPE:
            /* TK_JMPE 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            a = stack_pop(interp);
            if (a == 0) {
                ip = operand;
            }
            break;
        case TK_JMPN:
            /* TK_JMPN 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            a = stack_pop(interp);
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
            /* TK_ADDBP 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 调整 SP 以分配局部变量 */
            interp->sp += operand / 4;
            break;
        case TK_SUBBP:
            /* TK_SUBBP 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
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
            interp->sp = interp->bp;
            break;
        case TK_pop:
            a = stack_pop(interp);
            (void)a;  /* 忽略弹出的值 */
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
            
        default:
            fprintf(stderr, "警告：未知操作码 0x%02X (%d) 在地址 %d\n", opcode, opcode, ip - 1);
            /* 尝试跳过操作数 */
            if (opcode > 0x80) {
                ip += 4;  /* 假设是带操作数的指令 */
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
    
    /* 非 debug 模式下，代码从偏移 0x10 (16) 开始 */
    /* main 函数入口即为代码起始位置 */
    uint32_t main_addr = 0x10;
    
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
    
    /* 分配局部变量空间 */
    interp->local_vars_size = 0x1000;
    interp->local_vars = (int32_t*)calloc(1, interp->local_vars_size * sizeof(int32_t));
    if (!interp->local_vars) {
        fprintf(stderr, "错误：局部变量内存分配失败\n");
        free(interp->code);
        free(interp->data);
        free(interp->stack);
        return -1;
    }
    
    /* 初始化寄存器 */
    interp->ip = main_addr;  /* 从 main 函数入口开始执行 */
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
