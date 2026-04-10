/**
 * @file native.c
 * @brief LavaX Native 后端 - 字节码到汇编翻译
 * 
 * 将 LavaX 字节码翻译为目标平台汇编代码
 * 支持 x86_64 和 arm64 架构
 */

#include <stdio.h>
#include <string.h>
#include "code.h"  /* 包含 byte 类型和字节码定义 */

/* 全局变量起始地址（与虚拟机一致） */
#ifndef VAR_START_ADDR
#define VAR_START_ADDR 0x2000
#endif

/* 辅助：读取3字节地址 */
static inline int read_addr3(byte *bc, int *i) {
	int addr = bc[*i] | (bc[*i+1] << 8) | (bc[*i+2] << 16);
	*i += 3;
	return addr;
}

/* 辅助：读取4字节值 */
static inline int read_val4(byte *bc, int *i) {
	int val = bc[*i] | (bc[*i+1] << 8) | (bc[*i+2] << 16) | (bc[*i+3] << 24);
	*i += 4;
	return val;
}

/* 辅助：读取2字节值 */
static inline int read_val2(byte *bc, int *i) {
	int val = bc[*i] | (bc[*i+1] << 8);
	*i += 2;
	return val;
}

/* 辅助：收集跳转目标地址 */
#define MAX_LABELS 1024
static int label_addrs[MAX_LABELS];
static int label_count = 0;

static void collect_label(byte *bc, int bc_len) {
	int i = 18;  /* 跳过 LAV 文件头 */
	label_count = 0;
	
	while (i < bc_len) {
		byte op = bc[i++];
		int addr;
		
		switch (op) {
		case CONLONG: i += 4; break;
		case CONINT: i += 2; break;
		case CONCHAR: i++; break;
		case CONSTRING: i += 3; break;
		case VCHAR: case VINT: case VLONG:
		case LVCHAR: case LVINT: case LVLONG:
			i += 2; break;
		case GCHAR: case GINT: case GLONG:
		case LGCHAR: case LGINT: case LGLONG:
			i += 3; break;
		case ACHAR: case AINT: case ALONG:
		case LACHAR: case LAINT: case LALONG:
			i += 2; break;
		case TK_JMP:
		case TK_JMPE:
		case TK_JMPN:
			addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			/* 添加标签 */
			if (label_count < MAX_LABELS) {
				label_addrs[label_count++] = addr;
			}
			break;
		case TK_CALL:
			i += 3;
			break;
		case TK_SETSP:  /* 设置栈指针，2字节参数 */
			i += 2; break;
		case TK_ADDBP:  /* 调整基址指针，3字节参数 */
		case TK_SUBBP:
			i += 3; break;
		case TK_pop:    /* 弹出值，单字节指令 */
		case TK_LET:    /* 赋值，单字节指令 */
			/* TK_LET 无参数，从栈操作 */
			break;
		case TK_FUNCID:
			i += 2; break;
		/* 快速操作指令：带 2 字节立即数参数 */
		case TK_QADD: case TK_QSUB: case TK_QMUL: case TK_QDIV: case TK_QMOD:
		case TK_QLSHIFT: case TK_QRSHIFT:
		case TK_QEQU: case TK_QNEQ: case TK_QGREAT: case TK_QLESS: case TK_QGE: case TK_QLE:
			i += 2; break;
		/* 算术、比较、逻辑等无操作数的指令 */
		case TK_ADD: case TK_SUB: case TK_MUL: case TK_DIV: case TK_MOD:
		case TK_LSHIFT: case TK_RSHIFT:
		case TK_EQL: case TK_NEQ: case TK_LEQ: case TK_GEQ: case TK_GT: case TK_LS:
		case TK_AND: case TK_OR: case TK_NOT: case TK_and: case TK_or: case TK_not: case TK_xor:
		case TK_EXIT: case TK_EXIT0:
		case TK_DEC: case TK_INC: case TK_inc: case TK_dec:
			break;
		/* 指针相关指令 */
		case TK_PTR: case TK_IPTR: case TK_LPTR: case TK_CPTR:
			break;
		/* 类型转换指令 */
		case TK_IcF: case TK_FcI: case TK_LcC: case TK_LcI:
			break;
		/* 浮点指令 */
		case TK_ADDf: case TK_ADDff: case TK_ADD0f:
		case TK_SUBf: case TK_SUBff: case TK_SUB0f:
		case TK_MULf: case TK_MULff: case TK_MUL0f:
		case TK_DIVf: case TK_DIVff: case TK_DIV0f:
		case TK_LSf: case TK_GTf: case TK_EQLf: case TK_NEQf: case TK_LEQf: case TK_GEQf:
		case TK_subf: case TK_f0:
			break;
		/* 其他可能的无参数指令 */
		case TK_TEXT: case TK_GRAPH: case TK_PRESET: case TK_GBUF:
		case TK_SECRET: case TK_LOADALL:
			break;
		/* 其他可能的 2 字节参数指令 */
		case TK_LETX: case TK_IDX: case TK_PASS:
			i += 2; break;
		case 0x00:  /* 填充字节 */
			break;
		default:
			/* 未知指令，假设无参数继续 */
			break;
		}
	}
}

static int is_label_addr(int addr) {
	for (int j = 0; j < label_count; j++) {
		if (label_addrs[j] == addr) return 1;
	}
	return 0;
}

/**
 * @brief 字节码到汇编翻译器
 * 
 * 将已生成的字节码翻译为目标架构汇编
 * 支持核心指令集：常量、算术、比较、逻辑、跳转、调用、变量访问
 * 
 * @param bc 字节码缓冲区
 * @param bc_len 字节码长度
 * @param fp 输出文件
 * @param target 目标架构
 * @return 0 成功，非0 失败
 */
int bc_to_asm(byte *bc, int bc_len, FILE *fp, const char *target)
{
	int i = 0;
	int val;
	int is_x86 = (strcmp(target, "x86_64") == 0 || strcmp(target, "x86") == 0);
	int main_addr = -1;
	static int label_id = 0;  /* 用于生成唯一标签 */
	
	/* 第一遍：收集跳转目标，第一个是 main */
	collect_label(bc, bc_len);
	if (label_count > 0) {
		main_addr = label_addrs[0];
	}
	
	fprintf(fp, "\n.section .text\n");
	fprintf(fp, ".globl _start\n");
	fprintf(fp, ".globl main\n");
	fprintf(fp, "_start:\n");
	if (is_x86) {
		fprintf(fp, "    xorq %%rbp, %%rbp\n");  /* 清除 rbp */
		fprintf(fp, "    movq %%rsp, %%rbp\n");  /* 设置栈帧基址 */
		fprintf(fp, "    andq $-16, %%rsp\n");   /* 16字节对齐栈 */
		fprintf(fp, "    call main\n");
		fprintf(fp, "    movq $60, %%rax\n");
		fprintf(fp, "    xorq %%rdi, %%rdi\n");
		fprintf(fp, "    syscall\n");
	} else {
		fprintf(fp, "    mov x29, #0\n");
		fprintf(fp, "    mov x30, #0\n");
		fprintf(fp, "    bl main\n");
		fprintf(fp, "    mov x0, #0\n");
		fprintf(fp, "    mov x8, #93\n");
		fprintf(fp, "    svc #0\n");
	}
	fprintf(fp, "\n");
	
	/* 声明全局变量（简化：声明一个大的 .bss 段） */
	fprintf(fp, ".section .bss\n");
	fprintf(fp, ".comm gvar_data, 0x10000, 8\n");
	fprintf(fp, "\n.section .text\n");
	
	while (i < bc_len) {
		/* 跳过 LAV 文件头 (18 bytes) */
		if (i < 18) { i++; continue; }
		
		/* 在标签地址处生成标签定义（在处理这个字节之前） */
		for (int j = 0; j < label_count; j++) {
			if (label_addrs[j] == i) {
				if (label_addrs[j] == main_addr) {
					fprintf(fp, "main:\n");  /* main 函数入口 */
					/* 添加函数 prologue */
					if (is_x86) {
						fprintf(fp, "    pushq %%rbp\n");
						fprintf(fp, "    movq %%rsp, %%rbp\n");
						fprintf(fp, "    subq $1024, %%rsp\n");  /* 分配栈空间 */
					} else {
						fprintf(fp, "    stp x29, x30, [sp, #-16]!\n");
						fprintf(fp, "    mov x29, sp\n");
						fprintf(fp, "    sub sp, sp, #1024\n");
					}
				} else {
					fprintf(fp, "L_%d:\n", label_addrs[j]);
				}
				break;
			}
		}
		
		byte op = bc[i++];
		
		switch (op) {
		/* ==================== 常量加载 ==================== */
		case 0x00:  /* 填充字节，跳过 */
			break;
		case TK_DEC:  /* 后置减量 (0x20) */
			if (is_x86) {
				fprintf(fp, "    # TK_DEC\n");
			} else {
				fprintf(fp, "    // TK_DEC\n");
			}
			break;
		case CONLONG: {
			int val = read_val4(bc, &i);
			/* 检测地址标记 */
			if (val & 0x800000) {
				/* 局部变量地址：bit 23 = 1，格式 0x0082xxxx */
				int offset = val & 0xFFFF;
				if (is_x86) {
					fprintf(fp, "    leaq -%d(%%rbp), %%rax\n", offset * 4);
					fprintf(fp, "    pushq %%rax\n");
				} else {
					fprintf(fp, "    sub x0, x29, #%d\n", offset * 4);
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			} else if (val & 0x020000) {
				/* 全局变量地址：bit 17 = 1，格式 0x0002xxxx
				 * 编码值：(type << 48) | gvar_offset
				 * 类型标记在 TK_LET 中解析
				 */
				int type_tag = (val >> 16) & 0x7f;
				int gvar_offset = (val & 0xFFFF) - VAR_START_ADDR;
				long long encoded = ((long long)type_tag << 48) | gvar_offset;
				if (is_x86) {
					fprintf(fp, "    movq $%lld, %%rax\n", encoded);
					fprintf(fp, "    pushq %%rax\n");
				} else {
					fprintf(fp, "    mov x0, #%lld\n", encoded);
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			} else {
				/* 普通常量 */
				if (is_x86) {
					fprintf(fp, "    pushq $%d\n", val);
				} else {
					fprintf(fp, "    mov x0, #%d\n", val);
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			}
			break;
		}
		case CONINT: {
			int val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    pushq $%d\n", val);
			} else {
				fprintf(fp, "    mov w0, #%d\n", val);
				fprintf(fp, "    str w0, [sp, #-16]!\n");
			}
			break;
		}
		case CONCHAR: {
			int val = bc[i++];
			if (is_x86) {
				fprintf(fp, "    pushq $%d\n", val);
			} else {
				fprintf(fp, "    mov w0, #%d\n", val);
				fprintf(fp, "    str w0, [sp, #-16]!\n");
			}
			break;
		}
		case CONSTRING: {
			int addr = read_addr3(bc, &i);
			if (is_x86) {
				fprintf(fp, "    leaq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, =gvar_data+%d\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		
		/* ==================== 全局变量读取 - 根据类型使用不同宽度 ==================== */
		case VCHAR: {
			int addr = read_val2(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    movzbq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldrb w0, [gvar_data, #%d]\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case VINT: {
		int addr = read_val2(bc, &i) - VAR_START_ADDR;
		if (is_x86) {
			fprintf(fp, "    movswq gvar_data+%d(%%rip), %%rax\n", addr);
			fprintf(fp, "    pushq %%rax\n");
		} else {
			fprintf(fp, "    ldrh w0, [gvar_data, #%d]\n", addr);
			fprintf(fp, "    str x0, [sp, #-16]!\n");
		}
		break;
	}
		case VLONG: {
			int addr = read_val2(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    movslq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr w0, [gvar_data, #%d]\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		
		/* ==================== 全局数组读取 - 根据类型使用不同宽度 ==================== */
		case GCHAR: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    movzbq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldrb w0, [gvar_data, #%d]\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case GINT: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    movzwq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldrh w0, [gvar_data, #%d]\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case GLONG: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    movslq gvar_data+%d(%%rip), %%rax\n", addr);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr w0, [gvar_data, #%d]\n", addr);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		
		/* ==================== 局部变量读取 - 根据类型使用不同宽度 ==================== */
		case LVCHAR: {
			int offset = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    movzbq -%d(%%rbp), %%rax\n", offset * 4);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldrb w0, [x29, #-%d]\n", offset * 4);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case LVINT: {
		int offset = read_val2(bc, &i);
		if (is_x86) {
			fprintf(fp, "    movswq -%d(%%rbp), %%rax\n", offset * 4);
			fprintf(fp, "    pushq %%rax\n");
		} else {
			fprintf(fp, "    ldrh w0, [x29, #-%d]\n", offset * 4);
			fprintf(fp, "    str x0, [sp, #-16]!\n");
		}
		break;
	}
		case LVLONG: {
			int offset = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    movslq -%d(%%rbp), %%rax\n", offset * 4);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr w0, [x29, #-%d]\n", offset * 4);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		
		/* ==================== 全局变量赋值 - 根据类型使用不同宽度 ==================== */
		case LGCHAR: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    movb %%al, gvar_data+%d(%%rip)\n", addr);
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    strb w0, [gvar_data, #%d]\n", addr);
			}
			break;
		}
		case LGINT: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    movw %%ax, gvar_data+%d(%%rip)\n", addr);
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    strh w0, [gvar_data, #%d]\n", addr);
			}
			break;
		}
		case LGLONG: {
			int addr = read_addr3(bc, &i) - VAR_START_ADDR;
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    movl %%eax, gvar_data+%d(%%rip)\n", addr);
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    str w0, [gvar_data, #%d]\n", addr);
			}
			break;
		}
		
		/* ==================== 数组访问 ==================== */
		case ACHAR:
		case AINT:
		case ALONG: {
			int offset = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");  /* index */
				if (op == ACHAR) {
					fprintf(fp, "    movq %d(%%rbp,%%rcx,1), %%rax\n", -offset);
				} else if (op == AINT) {
					fprintf(fp, "    movq %d(%%rbp,%%rcx,2), %%rax\n", -offset);
				} else {
					fprintf(fp, "    movq %d(%%rbp,%%rcx,4), %%rax\n", -offset);
				}
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* index */
				fprintf(fp, "    add x1, x29, #-%d\n", offset);
				if (op == ACHAR) {
					fprintf(fp, "    ldrb w0, [x1]\n");
				} else if (op == AINT) {
					fprintf(fp, "    ldrh w0, [x1, lsl #1]\n");
				} else {
					fprintf(fp, "    ldr x0, [x1, lsl #2]\n");
				}
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		
		/* ==================== 算术运算 ==================== */
		case TK_ADD:
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    addq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    add x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_SUB:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    subq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    sub x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_MUL:
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    imulq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    mul x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_DIV:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    sdiv x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_MOD:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    pushq %%rdx\n");  /* 余数在 rdx */
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    sdiv x2, x0, x1\n");
				fprintf(fp, "    msub x0, x2, x1, x0\n");  /* x0 = x0 - x2*x1 */
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_LSHIFT:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    shlq %%cl, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    lsl x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_RSHIFT:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    sarq %%cl, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    asr x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		
		/* ==================== 快速操作 (带立即数) ==================== */
		/* 快速操作指令：从字节码读取 2 字节立即数，与栈顶值运算 */
		case TK_QADD:  /* 快速加法：栈顶 + 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    addq $%d, %%rax\n", val);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    add x0, x0, #%d\n", val);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QSUB:  /* 快速减法：栈顶 - 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    subq $%d, %%rax\n", val);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    sub x0, x0, #%d\n", val);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QMUL:  /* 快速乘法：栈顶 * 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    imulq $%d, %%rax, %%rax\n", val);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    mov x1, #%d\n", val);
				fprintf(fp, "    mul x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QDIV:  /* 快速除法：栈顶 / 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    movq $%d, %%rcx\n", val);
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    mov x1, #%d\n", val);
				fprintf(fp, "    sdiv x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QMOD:  /* 快速取模：栈顶 % 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    movq $%d, %%rcx\n", val);
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    pushq %%rdx\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    mov x1, #%d\n", val);
				fprintf(fp, "    sdiv x2, x0, x1\n");
				fprintf(fp, "    msub x0, x2, x1, x0\n");  /* x0 = x0 - x2 * x1 */
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QLSHIFT:  /* 快速左移：栈顶 << 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    shlq $%d, %%rax\n", val);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    lsl x0, x0, #%d\n", val);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QRSHIFT:  /* 快速右移：栈顶 >> 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    sarq $%d, %%rax\n", val);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    asr x0, x0, #%d\n", val);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QEQU:  /* 快速相等：栈顶 == 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    sete %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, eq\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QNEQ:  /* 快速不等：栈顶 != 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    setne %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, ne\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QGREAT:  /* 快速大于：栈顶 > 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    setg %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, gt\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QLESS:  /* 快速小于：栈顶 < 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    setl %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, lt\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QGE:  /* 快速大于等于：栈顶 >= 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    setge %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, ge\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_QLE:  /* 快速小于等于：栈顶 <= 立即数 */
			val = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq $%d, %%rax\n", val);
				fprintf(fp, "    setle %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x0, #%d\n", val);
				fprintf(fp, "    cset w0, le\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		
		/* ==================== 比较运算 ==================== */
		case TK_EQL:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    sete %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, eq\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_NEQ:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    setne %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, ne\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_LS:  /* 小于 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    setl %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, lt\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_GT:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    setg %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, gt\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_LEQ:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    setle %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, le\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_GEQ:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    cmpq %%rcx, %%rax\n");
				fprintf(fp, "    setge %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp x1, x0\n");
				fprintf(fp, "    cset w0, ge\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		
		/* ==================== 逻辑运算 ==================== */
		case TK_AND:  /* 逻辑与：返回 1 如果两个操作数都非零，否则返回 0 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    testq %%rax, %%rax\n");
				fprintf(fp, "    setnz %%al\n");
				fprintf(fp, "    testq %%rcx, %%rcx\n");
				fprintf(fp, "    setnz %%cl\n");
				fprintf(fp, "    andb %%cl, %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp xzr, x0\n");
				fprintf(fp, "    cset w0, ne\n");
				fprintf(fp, "    cmp xzr, x1\n");
				fprintf(fp, "    cset w1, ne\n");
				fprintf(fp, "    and w0, w0, w1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_OR:  /* 逻辑或：返回 1 如果任一操作数非零，否则返回 0 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    testq %%rax, %%rax\n");
				fprintf(fp, "    setnz %%al\n");
				fprintf(fp, "    testq %%rcx, %%rcx\n");
				fprintf(fp, "    setnz %%cl\n");
				fprintf(fp, "    orb %%cl, %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp xzr, x0\n");
				fprintf(fp, "    cset w0, ne\n");
				fprintf(fp, "    cmp xzr, x1\n");
				fprintf(fp, "    cset w1, ne\n");
				fprintf(fp, "    orr w0, w0, w1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_NOT:  /* 逻辑非 */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    testq %%rax, %%rax\n");
				fprintf(fp, "    setz %%al\n");
				fprintf(fp, "    movzbq %%al, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cmp xzr, x0\n");
				fprintf(fp, "    cset w0, eq\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_xor:  /* 位异或 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    xorq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    eor x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_and:  /* 位与 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    andq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    and x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_or:  /* 位或 */
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    orq %%rcx, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    orr x0, x0, x1\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_not:  /* 位取反 */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    notq %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    mvn x0, x0\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		
		/* ==================== 跳转指令 ==================== */
		case TK_JMP: {
			int addr = read_addr3(bc, &i);
			if (is_x86) {
				if (addr == main_addr) {
					fprintf(fp, "    jmp main\n");
				} else {
					fprintf(fp, "    jmp L_%d\n", addr);
				}
			} else {
				if (addr == main_addr) {
					fprintf(fp, "    b main\n");
				} else {
					fprintf(fp, "    b L_%d\n", addr);
				}
			}
			break;
		}
		case TK_JMPE: {
			int addr = read_addr3(bc, &i);
			/* 检查 result 寄存器 (r15)，如果为 0 则跳转 */
			if (is_x86) {
				fprintf(fp, "    testq %%r15, %%r15\n");
				if (addr == main_addr) {
					fprintf(fp, "    jz main\n");
				} else {
					fprintf(fp, "    jz L_%d\n", addr);
				}
			} else {
				if (addr == main_addr) {
					fprintf(fp, "    cbz x15, main\n");
				} else {
					fprintf(fp, "    cbz x15, L_%d\n", addr);
				}
			}
			break;
		}
		case TK_JMPN: {
			int addr = read_addr3(bc, &i);
			/* 检查 result 寄存器 (r15)，如果非 0 则跳转 */
			if (is_x86) {
				fprintf(fp, "    testq %%r15, %%r15\n");
				if (addr == main_addr) {
					fprintf(fp, "    jnz main\n");
				} else {
					fprintf(fp, "    jnz L_%d\n", addr);
				}
			} else {
				if (addr == main_addr) {
					fprintf(fp, "    cbnz x15, main\n");
				} else {
					fprintf(fp, "    cbnz x15, L_%d\n", addr);
				}
			}
			break;
		}
		
		/* ==================== 函数相关 ==================== */
		case TK_SETSP: {
			int offset = read_val2(bc, &i);
			/* 已在函数 prologue 中分配栈空间，此处跳过 */
			fprintf(fp, "    # SETSP: %d (handled in prologue)\n", offset);
			break;
		}
		case TK_ADDBP: {
			int offset = read_val2(bc, &i);
			/* 调整 local_bp，在原生代码中忽略 */
			fprintf(fp, "    # ADDBP: %d (ignored)\n", offset);
			break;
		}
		case TK_SUBBP: {
			int offset = read_val2(bc, &i);
			/* 调整 local_bp，在原生代码中忽略 */
			fprintf(fp, "    # SUBBP: %d (ignored)\n", offset);
			break;
		}
		case TK_CALL: {
			int addr = read_addr3(bc, &i);
			if (is_x86) {
				fprintf(fp, "    call L_%d\n", addr);
			} else {
				fprintf(fp, "    bl L_%d\n", addr);
			}
			break;
		}
		case TK_EXIT:
		case TK_EXIT0:
			if (is_x86) {
				if (op == TK_EXIT) {
					fprintf(fp, "    popq %%rdi\n");  /* 返回值 */
				} else {
					fprintf(fp, "    xorq %%rdi, %%rdi\n");
				}
				fprintf(fp, "    movq $60, %%rax\n");
				fprintf(fp, "    syscall\n");
			} else {
				if (op == TK_EXIT) {
					fprintf(fp, "    ldr x0, [sp], #16\n");
				} else {
					fprintf(fp, "    mov x0, #0\n");
				}
				fprintf(fp, "    mov x8, #93\n");
				fprintf(fp, "    svc #0\n");
			}
			break;
		case TK_FUNCID: {
			int func_id = read_val2(bc, &i);
			fprintf(fp, "    # function id: %d\n", func_id);
			break;
		}
		
		/* ==================== 其他指令 ==================== */
		case TK_pop:
			/* pop_val：弹出值并保存到 result 寄存器 (r15/x15)
			 * 后续的 c_jmpe/c_jmpn 会检查这个值 */
			if (is_x86) {
				fprintf(fp, "    popq %%r15\n");  /* 保存到 r15 作为 result */
			} else {
				fprintf(fp, "    ldr x15, [sp], #16\n");
			}
			break;
		case TK_LET: {
			/* TK_LET 从求值栈弹出两个值进行赋值：
			 * - 栈顶是要赋的值
			 * - 栈顶-1 是目标地址
			 * 
			 * 地址类型：
			 * 1. 普通地址（局部变量、指针等）- 直接存储 64 位
			 * 2. 编码地址（全局变量）- 高 16 位为类型标记，低 48 位为 gvar_data 偏移
			 */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");      /* 值 */
				fprintf(fp, "    popq %%rdi\n");      /* 目标地址 */
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");  /* 提取类型标记 */
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jz .L_let_normal_%d\n", label_id);
				/* 编码地址（全局变量）：rdx=类型，计算实际地址 */
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $17, %%r9\n");  /* 清除高 17 位，保留低 47 位 */
				fprintf(fp, "    shrq $17, %%r9\n");
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, "    andq $0x7f, %%rdx\n");  /* 类型标记 */
				fprintf(fp, "    cmpq $1, %%rdx\n");
				fprintf(fp, "    je .L_let_char_%d\n", label_id);
				fprintf(fp, "    cmpq $2, %%rdx\n");
				fprintf(fp, "    je .L_let_int_%d\n", label_id);
				fprintf(fp, "    movl %%eax, (%%rdi)\n");  /* long (4 bytes) */
				fprintf(fp, "    jmp .L_let_done_%d\n", label_id);
				fprintf(fp, ".L_let_normal_%d:\n", label_id);
			fprintf(fp, "    movw %%ax, (%%rdi)\n");  /* 普通地址，2字节存储 */
			fprintf(fp, "    jmp .L_let_done_%d\n", label_id);
				fprintf(fp, ".L_let_char_%d:\n", label_id);
				fprintf(fp, "    movb %%al, (%%rdi)\n");
				fprintf(fp, "    jmp .L_let_done_%d\n", label_id);
				fprintf(fp, ".L_let_int_%d:\n", label_id);
				fprintf(fp, "    movw %%ax, (%%rdi)\n");
				fprintf(fp, ".L_let_done_%d:\n", label_id++);
			} else {
				/* ARM64: 简化处理 */
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    str x0, [x1]\n");
			}
			break;
		}
		
		default:
			/* 未实现的指令，输出注释 */
			fprintf(fp, "    # TODO: opcode 0x%02x at offset %d\n", op, i-1);
			break;
		}
	}
	
	return 0;
}

/**
 * @brief Native 后端存根：输出最小汇编模板
 * 
 * 当 -native 参数启用但后端未实现时，输出占位汇编文件
 * 
 * @param src_name 源文件名
 * @param obj_name 输出文件名
 * @param target 目标架构
 * @return 0 成功，非0 失败
 */
int native_emit_stub(const char *src_name, const char *obj_name, const char *target)
{
	FILE *fp = fopen(obj_name, "w");
	if (!fp) {
		printf("Error: Cannot create output file %s\n", obj_name);
		return -1;
	}
	
	// 输出最小汇编模板
	fprintf(fp, "# LavaX Native Compilation Output\n");
	fprintf(fp, "# Source: %s\n", src_name);
	fprintf(fp, "# Target: %s\n", target);
	fprintf(fp, "# Generated by lc -native (stub)\n\n");
	
	// 根据目标架构输出不同的模板
	if (strcmp(target, "x86_64") == 0 || strcmp(target, "x86") == 0) {
		fprintf(fp, ".section .text\n");
		fprintf(fp, ".globl main\n");
		fprintf(fp, "main:\n");
		fprintf(fp, "    # Native backend not implemented\n");
		fprintf(fp, "    # TODO: translate bytecode to x86 assembly\n");
		fprintf(fp, "    ret\n");
	} else if (strcmp(target, "arm64") == 0 || strcmp(target, "arm") == 0) {
		fprintf(fp, ".section .text\n");
		fprintf(fp, ".globl main\n");
		fprintf(fp, "main:\n");
		fprintf(fp, "    // Native backend not implemented\n");
		fprintf(fp, "    // TODO: translate bytecode to ARM assembly\n");
		fprintf(fp, "    ret\n");
	} else {
		fprintf(fp, "# Unknown target architecture: %s\n", target);
		fprintf(fp, "# Supported: x86_64, x86, arm64, arm\n");
	}
	
	fprintf(fp, "\n# End of stub output\n");
	fclose(fp);
	
	return 0;
}
