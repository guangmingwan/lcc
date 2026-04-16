/**
 * @file native.c
 * @brief LavaX Native 后端 - 字节码到汇编翻译
 *
 * 将 LavaX 字节码翻译为目标平台汇编代码
 * 支持 x86_64 和 arm64 架构
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>  /* getcwd */

/* 平台检测：Windows (PE/COFF) 不支持 ELF 的 .type/.size 伪指令 */
#if defined(_WIN32) || defined(__CYGWIN__) || defined(__MINGW32__) || defined(__MINGW64__)
#define IS_ELF_TARGET 0
#else
#define IS_ELF_TARGET 1
#endif
#include "code.h"  /* 包含 byte 类型和字节码定义 */
#include "debug.h"  /* 调试符号接口 */

/* GBK 到 UTF-8 转换函数（定义在 utf8gb.c 中） */
extern int gb_to_utf8(char *gb, char *utf8);

/* 外部调试符号表（由 debug.c 维护） */
extern int generate_ldb;  /* -g 参数，定义在 main.c */

/* 全局变量起始地址（与虚拟机一致） */
#ifndef VAR_START_ADDR
#define VAR_START_ADDR 0x2000
#endif

/* LAV 文件头大小 */
#define LAV_HEADER_SIZE 16

#define FRAME_LOCAL_SIZE 4096

/* 字符串标签计数器 */
static int g_str_id = 0;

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

static inline int local_disp(int offset) {
	/* LavaX 局部变量按 4 字节字（word）偏移分配。
	 * x86_64 上每个槽需要 8 字节以容纳指针，避免重叠。
	 * 映射：LavaX 字偏移 → x86_64 字节偏移
	 *   offset 5 → 5 * 4 - 4096 = -4076  (rbp-4076)
	 *   offset 9 → 9 * 4 - 4096 = -4060  (rbp-4060)
	 * 相邻 LavaX 字间距 4 字节，确保 8 字节指针不重叠。 */
	return offset * 4 - FRAME_LOCAL_SIZE;
}

static void emit_decode_ptr(FILE *fp, int is_x86, const char *reg, const char *scratch, int id)
{
	if (is_x86) {
		/* 解码 LavaX 编码地址为主机指针
		 * 格式 1: tag=1-127 -> gvar_data + offset
		 * 格式 2: tag=0 且值 >= 0x2000 且 < 0x10000 -> gvar_data + (val - 0x2000)
		 * 格式 3: tag=0 且值 >= 0x10000 -> 原生指针，直接使用 */
		fprintf(fp, "    movq %%%s, %%%s\n", reg, scratch);
		fprintf(fp, "    shrq $48, %%%s\n", scratch);
		fprintf(fp, "    testq %%%s, %%%s\n", scratch, scratch);
		fprintf(fp, "    jnz .L_ptr_decode_%d\n", id);
		/* tag = 0：检查是否为 LavaX 地址 */
		fprintf(fp, "    cmpq $0x2000, %%%s\n", reg);
		fprintf(fp, "    jb .L_ptr_done_%d\n", id);  /* 原生指针 */
		fprintf(fp, "    cmpq $0x10000, %%%s\n", reg);
		fprintf(fp, "    jae .L_ptr_done_%d\n", id);  /* 原生指针 */
		/* LavaX 地址：转换为 gvar_data 偏移 */
		fprintf(fp, "    subq $0x2000, %%%s\n", reg);
		fprintf(fp, "    leaq gvar_data(%%rip), %%%s\n", scratch);
		fprintf(fp, "    addq %%%s, %%%s\n", scratch, reg);
		fprintf(fp, "    jmp .L_ptr_done_%d\n", id);
		fprintf(fp, ".L_ptr_decode_%d:\n", id);
		fprintf(fp, "    cmpq $127, %%%s\n", scratch);
		fprintf(fp, "    ja .L_ptr_done_%d\n", id);  /* tag > 127: 原生指针 */
		/* 有类型标记的编码地址 */
		fprintf(fp, "    shlq $17, %%%s\n", reg);
		fprintf(fp, "    sarq $17, %%%s\n", reg);
		fprintf(fp, "    leaq gvar_data(%%rip), %%%s\n", scratch);
		fprintf(fp, "    addq %%%s, %%%s\n", scratch, reg);
		fprintf(fp, ".L_ptr_done_%d:\n", id);
	} else {
		fprintf(fp, "    lsr %s, %s, #48\n", scratch, reg);
		fprintf(fp, "    cbz %s, .L_ptr_lavax_%d\n", scratch, id);
		fprintf(fp, "    cmp %s, #127\n", scratch);
		fprintf(fp, "    bhi .L_ptr_done_%d\n", id);
		fprintf(fp, "    lsl %s, %s, #16\n", reg, reg);
		fprintf(fp, "    lsr %s, %s, #16\n", reg, reg);
		fprintf(fp, "    ldr %s, =gvar_data\n", scratch);
		fprintf(fp, "    add %s, %s, %s\n", reg, reg, scratch);
		fprintf(fp, "    b .L_ptr_done_%d\n", id);
		fprintf(fp, ".L_ptr_lavax_%d:\n", id);
		fprintf(fp, "    cmp %s, #0x2000\n", reg);
		fprintf(fp, "    blo .L_ptr_done_%d\n", id);
		fprintf(fp, "    sub %s, %s, #0x2000\n", reg, reg);
		fprintf(fp, "    ldr %s, =gvar_data\n", scratch);
		fprintf(fp, "    add %s, %s, %s\n", reg, reg, scratch);
		fprintf(fp, ".L_ptr_done_%d:\n", id);
	}
}

/* 辅助：收集跳转目标地址 */
#define MAX_LABELS 1024
static int label_addrs[MAX_LABELS];
static int label_count = 0;
static int is_func_label[MAX_LABELS];  /* 标记是否为函数入口标签 */
static int func_addrs[MAX_LABELS];
static int func_arg_cleanup[MAX_LABELS];
static int func_count = 0;

static void collect_label(byte *bc, int bc_len, int main_addr) {
	int i = main_addr;  /* 从代码段开始扫描，跳过 header 和数据段 */
	label_count = 0;
	func_count = 0;

	if (i < 0 || i >= bc_len) return;  /* 无效的 main_addr */

	while (i < bc_len) {
		int op_pos = i;
		byte op = bc[i++];
		int addr;
		
		switch (op) {
		case CONLONG: i += 4; break;
		case CONINT: i += 2; break;
		case CONCHAR: i++; break;
		case CONSTRING: {
			/* CONSTRING: opcode + raw string bytes + null terminator */
			while (i < bc_len && bc[i] != 0) i++;
			if (i < bc_len) i++; /* skip null terminator */
			break;
		}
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
			/* 只接受合理的标签地址（在字节码范围内） */
			if (addr > 0 && addr < bc_len) {
				if (label_count < MAX_LABELS) {
					label_addrs[label_count] = addr;
					is_func_label[label_count] = 0;
					label_count++;
				}
			}
			break;
		case TK_CALL:
			addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			if (label_count < MAX_LABELS) {
				label_addrs[label_count] = addr;
				is_func_label[label_count] = 1;  /* 函数调用目标 */
				label_count++;
			}
			break;
		case TK_SETSP:  /* 设置栈指针，2字节参数 */
			i += 2; break;
		case TK_ADDBP: { /* 函数入口 */
			int packed = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			if (func_count < MAX_LABELS) {
				func_addrs[func_count] = op_pos;
				func_arg_cleanup[func_count] = ((packed >> 16) & 0xFF) * 8;
				func_count++;
			}
			i += 3;
			break;
		}
		case TK_SUBBP:  /* 减少基址指针，无参数 */
			break;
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
		case TK_PTR: case TK_IPTR: case TK_LPTR: case TK_CPTR: case TK_CIPTR: case TK_CLPTR:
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
		case TK_TEXT: case TK_GRAPH: case TK_GBUF:
		case TK_SECRET: case TK_LOADALL:
			break;
		/* TK_PRESET: 数据初始化 - opcode + addr(2-3) + len(2) + data(len) */
		case TK_PRESET: {
			if (i + 4 < bc_len) {
				int plen = bc[i+1] | (bc[i+2] << 8);
				int pa = bc[i+3] | (bc[i+4] << 8);
				i += 5 + plen;
			} else {
				i = bc_len;  /* 跳到末尾 */
			}
			break;
		}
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

static int lookup_func_cleanup(int addr) {
	int j;
	for (j = 0; j < func_count; j++) {
		if (func_addrs[j] == addr) {
			return func_arg_cleanup[j];
		}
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
int bc_to_asm(byte *bc, int bc_len, FILE *fp, const char *target, int compiler_main_addr)
{
	int i = 0;
	int val;
	int is_x86 = (strcmp(target, "x86_64") == 0 || strcmp(target, "x86") == 0);
	int main_addr = -1;
	int screen_width = bc_len > 9 ? (bc[9] << 4) : 0;
	int screen_height = bc_len > 10 ? (bc[10] << 4) : 0;
	static int label_id = 0;  /* 用于生成唯一标签 */
	int generate_debug = generate_ldb;  /* 使用全局 -g 参数 */

	if (screen_width == 0) screen_width = 160;
	if (screen_height == 0) screen_height = 80;

	/* 使用编译器提供的主函数偏移（文件偏移） */
	main_addr = compiler_main_addr;
	
	fprintf(stderr, "[DEBUG native] main_addr=%d, bc_len=%d\n", main_addr, bc_len);

	/* 如果启用调试，生成 DWARF 调试信息 */
	if (generate_debug) {
		/* 声明源文件（使用 GCC 兼容格式，转换为绝对路径） */
		const char *src_file = ldb_func_count > 0 ? ldb_funcs[0].file : "unknown.c";
		char abs_path[512];
		
		/* 尝试转换为绝对路径 */
		if (src_file[0] != '/') {
			/* 相对路径，获取当前工作目录 */
			char cwd[256];
			if (getcwd(cwd, sizeof(cwd)) != NULL) {
				snprintf(abs_path, sizeof(abs_path), "%s/%s", cwd, src_file);
			} else {
				strncpy(abs_path, src_file, sizeof(abs_path) - 1);
			}
		} else {
			strncpy(abs_path, src_file, sizeof(abs_path) - 1);
		}
		abs_path[sizeof(abs_path) - 1] = '\0';
		
		/* Windows: convert backslash to forward slash for DWARF compatibility */
		for (char *p = abs_path; *p; p++) {
			if (*p == '\\') *p = '/';
		}
		fprintf(fp, "\t.file\t1\t\"%s\"\n", abs_path);
		
		/* 生成编译注释 */
		fprintf(fp, "# DWARF2 行号映射\n");
		fprintf(fp, "# 源文件: %s\n", abs_path);
		fprintf(fp, "# 调试符号: %d 行号记录, %d 函数记录\n", ldb_line_count, ldb_func_count);
	}

	/* 向前查找 TK_SETSP（数据段结束标记）
	 * main_addr 可能指向函数体内（TK_ADDBP 之后），
	 * 但数据段实际在 TK_SETSP 之前结束。 */
	int data_end = main_addr;
	for (int si = main_addr - 1; si >= 16; si--) {
		if (bc[si] == 0x3C) {  /* TK_SETSP */
			data_end = si;
			break;
		}
	}
	int data_section_len = data_end;

		/* 找到主入口：TK_SETSP 后的 TK_JMP 目标 */
	int entry_addr = main_addr;
	for (int si = data_end; si < data_end + 10; si++) {
		if (bc[si] == 0x3B) {  /* TK_JMP */
			entry_addr = bc[si+1] | (bc[si+2] << 8);
			break;
		}
	}
	
	fprintf(stderr, "[DEBUG native] entry_addr=%d, data_end=%d\n", entry_addr, data_end);

	/* x86_64 上指针为 8 字节，但 LavaX 分配局部变量按 4 字节对齐
	 * 需要重新计算偏移映射 */

	/* 第二遍：收集跳转目标（函数标签）
	 * 从 entry_addr 开始扫描，只处理代码段，跳过 header、数据段和字符串常量 */
	label_count = 0;
	func_count = 0;
	{
		int si = entry_addr;  /* 从 entry_addr 开始扫描，这是真正的代码入口 */
		if (si < 0) si = main_addr;  /* 回退到 main_addr */
		if (si < 0) si = 16;  /* 最后回退到 header 之后 */
		fprintf(stderr, "[DEBUG] Second pass scan from %d to %d\n", si, bc_len);
		while (si < bc_len) {
			int op_pos = si;
			byte op = bc[si]; si++;
			int addr;

			switch (op) {
			case CONLONG: si += 4; break;
			case CONINT: si += 2; break;
			case CONCHAR: si++; break;
			case CONSTRING: {
				while (si < bc_len && bc[si] != 0) si++;
				if (si < bc_len) si++;
				break;
			}
			case VCHAR: case VINT: case VLONG:
			case LVCHAR: case LVINT: case LVLONG:
				si += 2; break;
			case GCHAR: case GINT: case GLONG:
			case LGCHAR: case LGINT: case LGLONG:
				si += 3; break;
			case ACHAR: case AINT: case ALONG:
			case LACHAR: case LAINT: case LALONG:
				si += 2; break;
			case LLONG:
				si += 2; break;
			case TK_JMP:
			case TK_JMPE:
			case TK_JMPN:
				addr = bc[si] | (bc[si+1] << 8);
				si += 2;
				if (addr > 0 && addr < bc_len) {
					if (label_count < MAX_LABELS) {
						label_addrs[label_count] = addr;
						is_func_label[label_count] = 0;
						label_count++;
					}
				}
				break;
			case TK_SETSP:
				si += 2; break;
			case TK_ADDBP: {
				int packed = bc[si] | (bc[si+1] << 8);
				int argc = bc[si+2];
				if (func_count < MAX_LABELS) {
					func_addrs[func_count] = op_pos;
					func_arg_cleanup[func_count] = argc * 8;
					func_count++;
				}
				si += 3;
				break;
			}
			case TK_SUBBP:
			case TK_pop:
			case TK_LET:
			case TK_EXIT: case TK_EXIT0:
			case TK_ADD: case TK_SUB: case TK_MUL: case TK_DIV: case TK_MOD:
			case TK_AND: case TK_OR: case TK_NOT: case TK_xor:
			case TK_LSHIFT: case TK_RSHIFT:
			case TK_EQL: case TK_NEQ: case TK_LEQ: case TK_GEQ:
			case TK_GT: case TK_LS:
			case TK_PTR: case TK_IPTR: case TK_LPTR:
			case TK_CPTR: case TK_CIPTR: case TK_CLPTR: case TK_INC: case TK_DEC:
			case TK_ADDff: case TK_SUBff: case TK_MULff: case TK_DIVff:
			case TK_ADDf: case TK_SUBf: case TK_MULf: case TK_DIVf:
			case TK_ADD0f: case TK_SUB0f: case TK_MUL0f: case TK_DIV0f:
			case TK_subf: case TK_LSf: case TK_GTf:
			case TK_EQLf: case TK_NEQf: case TK_LEQf: case TK_GEQf:
			case TK_f0:
			case TK_TEXT: case TK_GRAPH: case TK_GBUF:
			case TK_SECRET: case TK_LOADALL:
			case TK_SETSCREEN: case TK_UPDATELCD: case TK_REFRESH:
			case TK_CLEARSCREEN: case TK_POINT: case TK_LINE:
			case TK_BOX: case TK_CIRCLE: case TK_ELLIPSE:
			case TK_BLOCK: case TK_RECTANGLE: case TK_GETPOINT:
			case TK_WRITEBLOCK: case TK_GETBLOCK: case TK_TEXTOUT:
			case TK_SETGRAPH: case TK_SETBG: case TK_SETFG:
			case TK_SETPALETTE: case TK_FADE:
			case TK_PUTCHAR: case TK_GETCHAR:
			case TK_PRINTF:
				/* 无参数指令，直接跳过 */
				break;
			case TK_PRESET: {
				/* TK_PRESET: 数据初始化块，需要跳过数据 */
				if (si + 4 < bc_len) {
					int plen = bc[si+1] | (bc[si+2] << 8);
					si += 5 + plen;
				} else {
					si = bc_len;
				}
				break;
			}
			/* 快速操作指令：2 字节立即数参数 */
			case TK_QADD: case TK_QSUB: case TK_QMUL: case TK_QDIV: case TK_QMOD:
			case TK_QLSHIFT: case TK_QRSHIFT:
			case TK_QEQU: case TK_QNEQ: case TK_QGREAT: case TK_QLESS: case TK_QGE: case TK_QLE:
				si += 2; break;
			case TK_LETX: case TK_IDX: case TK_PASS:
				si += 2; break;
			case TK_CALL: {
				addr = bc[si] | (bc[si+1] << 8) | (bc[si+2] << 16);
				fprintf(stderr, "[DEBUG] TK_CALL at offset %d, addr=%d\n", op_pos, addr);
				si += 3;
				if (addr > 0 && addr < bc_len) {
					if (label_count < MAX_LABELS) {
						label_addrs[label_count] = addr;
						is_func_label[label_count] = 1;
						label_count++;
					}
				}
				break;
			}
			case 0x00:
				break;
			default:
				/* 未知指令，跳过 */
				break;
			}
		}
	}

	/* 确保 entry_addr 在标签列表中 */
	{
		int found = 0;
		for (int j = 0; j < label_count; j++) {
			if (label_addrs[j] == entry_addr) { found = 1; break; }
		}
		if (!found && label_count < MAX_LABELS) {
			label_addrs[label_count] = entry_addr;
			is_func_label[label_count] = 1;
			label_count++;
		}
	}
	/* 把函数地址也加入标签列表，并标记为函数入口 */
	for (int fi = 0; fi < func_count; fi++) {
		int found = 0;
		for (int li = 0; li < label_count; li++) {
			if (label_addrs[li] == func_addrs[fi]) {
				found = 1;
				is_func_label[li] = 1;  /* 更新为函数入口 */
				break;
			}
		}
		if (!found && label_count < MAX_LABELS) {
			label_addrs[label_count] = func_addrs[fi];
			is_func_label[label_count] = 1;
			label_count++;
		}
	}

	/* data_section_len 已在上面计算（通过向前扫描 TK_SETSP） */

	fprintf(fp, "\n.section .text\n");
	fprintf(fp, ".globl _start\n");
	fprintf(fp, ".globl main\n");
	fprintf(fp, "_start:\n");
	if (is_x86) {
		fprintf(fp, "    xorq %%rbp, %%rbp\n");  /* 清除 rbp */
		fprintf(fp, "    movq %%rsp, %%rbp\n");  /* 设置栈帧基址 */
		fprintf(fp, "    andq $-16, %%rsp\n");   /* 16字节对齐栈 */
		fprintf(fp, "    call main\n");
		fprintf(fp, "    movq %%rax, %%rdi\n");
		fprintf(fp, "    call exit\n");
	} else {
		fprintf(fp, "    mov x29, #0\n");
		fprintf(fp, "    mov x30, #0\n");
		fprintf(fp, "    bl main\n");
		fprintf(fp, "    mov x0, x0\n");
		fprintf(fp, "    bl exit\n");
	}
	fprintf(fp, "\n");
	fprintf(fp, "main:\n");
	if (is_x86) {
		fprintf(fp, "    pushq %%rbp\n");
		fprintf(fp, "    movq %%rsp, %%rbp\n");
#ifdef _WIN32
		/* Windows x86_64: rcx, rdx, r8, r9 */
		fprintf(fp, "    movq $%d, %%rcx\n", screen_width);
		fprintf(fp, "    movq $%d, %%rdx\n", screen_height);
		fprintf(fp, "    xorq %%r8, %%r8\n");
#else
		/* Linux x86_64: rdi, rsi, rdx */
		fprintf(fp, "    movq $%d, %%rdi\n", screen_width);
		fprintf(fp, "    movq $%d, %%rsi\n", screen_height);
		fprintf(fp, "    xorq %%rdx, %%rdx\n");
#endif
		fprintf(fp, "    call lrt_create\n");
		fprintf(fp, "    movq %%rax, %%r12\n");
		if (data_section_len > 16) {
#ifdef _WIN32
			fprintf(fp, "    leaq .L_lav_data(%%rip), %%rcx\n");
			fprintf(fp, "    movq $%d, %%rdx\n", data_section_len - 16);
#else
			fprintf(fp, "    leaq .L_lav_data(%%rip), %%rdi\n");
			fprintf(fp, "    movq $%d, %%rsi\n", data_section_len - 16);
#endif
			fprintf(fp, "    call lrt_init_data\n");
		}
		fprintf(fp, "    call L_%d\n", entry_addr);
		fprintf(fp, "    movq %%rax, %%r13\n");
#ifdef _WIN32
		fprintf(fp, "    movq %%r12, %%rcx\n");
#else
		fprintf(fp, "    movq %%r12, %%rdi\n");
#endif
		fprintf(fp, "    call lrt_destroy\n");
		fprintf(fp, "    movq %%r13, %%rax\n");
		fprintf(fp, "    leave\n");
		fprintf(fp, "    ret\n");
	} else {
		fprintf(fp, "    stp x29, x30, [sp, #-16]!\n");
		fprintf(fp, "    mov x29, sp\n");
		fprintf(fp, "    mov x0, #%d\n", screen_width);
		fprintf(fp, "    mov x1, #%d\n", screen_height);
		fprintf(fp, "    mov x2, #0\n");
		fprintf(fp, "    bl lrt_create\n");
		fprintf(fp, "    mov x19, x0\n");
		if (data_section_len > 16) {
			fprintf(fp, "    adr x0, .L_lav_data\n");
			fprintf(fp, "    mov x1, #%d\n", data_section_len - 16);
			fprintf(fp, "    bl lrt_init_data\n");
		}
		fprintf(fp, "    bl L_%d\n", entry_addr);
		fprintf(fp, "    mov x20, x0\n");
		fprintf(fp, "    mov x0, x19\n");
		fprintf(fp, "    bl lrt_destroy\n");
		fprintf(fp, "    mov x0, x20\n");
		fprintf(fp, "    ldp x29, x30, [sp], #16\n");
		fprintf(fp, "    ret\n");
	}
	fprintf(fp, "\n");
	
	/* 声明全局变量（简化：声明一个大的 .bss 段） */
	fprintf(fp, ".section .bss\n");
	fprintf(fp, ".comm gvar_data, 0x10000, 8\n");
	fprintf(fp, "\n.section .text\n");

	/* 嵌入 LAV 数据段用于初始化 gvar_data */
	if (data_section_len > 16) {
		fprintf(fp, "\n.section .rodata\n");
		fprintf(fp, ".L_lav_data:\n");
		for (int k = 16; k < data_section_len; k++) {
			fprintf(fp, "    .byte %d\n", (unsigned char)bc[k]);
		}
		fprintf(fp, "    .byte 0\n");  /* 终止标记 */
		fprintf(fp, "\n.section .text\n");
	}

	int stk = 0;  /* 跟踪栈深度：每 push +8, 每 pop -8 */
	int current_func_label = 0;  /* 当前函数的标签地址 */

	/* 辅助函数：查找字节码偏移对应的源码行号 */
	int find_line_for_addr(int addr) {
		for (int li = 0; li < ldb_line_count; li++) {
			if (ldb_lines[li].code_addr == addr) {
				return ldb_lines[li].line;
			}
		}
		return -1;  /* 未找到 */
	}

	/* 辅助函数：查找字节码偏移对应的源文件索引 */
	int find_file_for_addr(int addr) {
		for (int li = 0; li < ldb_line_count; li++) {
			if (ldb_lines[li].code_addr == addr) {
				return ldb_lines[li].file_index;
			}
		}
		return 0;  /* 默认文件 0 */
	}

	int last_line = -1;  /* 跟踪上次插入的 .loc，避免重复 */

	while (i < bc_len) {
		/* 跳过文件头和数据段（由 lrt_init_data 处理） */
		if (i < entry_addr) { i++; continue; }

		/* 如果启用调试，在标签定义前插入 .loc */
		if (generate_debug) {
			for (int j = 0; j < label_count; j++) {
				if (label_addrs[j] == i) {
					/* 查找函数定义的行号 */
					int func_line = -1;
					for (int fi = 0; fi < ldb_func_count; fi++) {
						if (ldb_funcs[fi].start_addr == i) {
							func_line = ldb_funcs[fi].line;
							break;
						}
					}
					if (func_line > 0) {
						int file_idx = 0;
						for (int fi = 0; fi < ldb_func_count; fi++) {
							if (ldb_funcs[fi].start_addr == i) {
								/* 查找文件索引 */
								for (int fii = 0; fii < ldb_file_count; fii++) {
									if (strcmp(ldb_files[fii], ldb_funcs[fi].file) == 0) {
										file_idx = fii + 1;  /* .file 索引从 1 开始 */
										break;
									}
								}
								break;
							}
						}
						fprintf(fp, "\t.loc 1 %d 1  # 函数定义\n", func_line);
						last_line = func_line;
					}
					break;
				}
			}
			
			/* 为普通指令插入 .loc（跳过数据段） */
			if (i >= main_addr && last_line != -2) {
				int line = find_line_for_addr(i);
				if (line > 0 && line != last_line) {
					fprintf(fp, "\t.loc 1 %d 1\n", line);
					last_line = line;
				}
			}
		}
		
		/* 在标签地址处生成标签定义（在处理这个字节之前） */
		for (int j = 0; j < label_count; j++) {
			if (label_addrs[j] == i) {
				/* 函数入口标签：添加 .globl 和 .type 声明 */
				if (is_func_label[j]) {
					if (generate_debug) {
						fprintf(fp, "\t.globl\tL_%d\n", label_addrs[j]);
						if (IS_ELF_TARGET) fprintf(fp, "\t.type\tL_%d, @function\n", label_addrs[j]);
					}
				}
				fprintf(fp, "L_%d:\n", label_addrs[j]);
				/* 仅函数入口标签添加 prologue */
				if (is_func_label[j]) {
					current_func_label = label_addrs[j];  /* 记录当前函数标签 */
					if (is_x86) {
						/* 添加 DWARF/CFI 调试信息 */
						if (generate_debug) {
							fprintf(fp, ".LFB%d:\n", label_addrs[j]);
							fprintf(fp, "\t.cfi_startproc\n");
						}
						fprintf(fp, "    pushq %%rbp\n");
						if (generate_debug) {
							fprintf(fp, "\t.cfi_def_cfa_offset 16\n");
							fprintf(fp, "\t.cfi_offset 6, -16\n");
						}
						fprintf(fp, "    movq %%rsp, %%rbp\n");
						if (generate_debug) {
							fprintf(fp, "\t.cfi_def_cfa_register 6\n");
						}
						fprintf(fp, "    subq $%d, %%rsp\n", FRAME_LOCAL_SIZE);
					} else {
						fprintf(fp, "    stp x29, x30, [sp, #-16]!\n");
						fprintf(fp, "    mov x29, sp\n");
						fprintf(fp, "    sub sp, sp, #%d\n", FRAME_LOCAL_SIZE);
					}
				}
				break;
			}
		}

		byte op = bc[i++];

		switch (op) {
			break;
		case TK_DEC:  /* 后置减量 x-- (0x20) */
			/* 栈顶是变量地址，读取旧值push，减1写回 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    movl (%%rdi), %%eax\n");    /* 读取旧值 */
				fprintf(fp, "    pushq %%rax\n");           /* push 旧值（后置返回旧值）*/
				fprintf(fp, "    decl %%eax\n");            /* 值-1 */
				fprintf(fp, "    movl %%eax, (%%rdi)\n");    /* 写回 */
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr w1, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");   /* push 旧值 */
				fprintf(fp, "    sub w1, w1, #1\n");
				fprintf(fp, "    str w1, [x0]\n");
			}
			break;
		case TK_inc:  /* 前置增量 ++x (29) */
			/* 加1后push新值 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    movl (%%rdi), %%eax\n");
				fprintf(fp, "    incl %%eax\n");
				fprintf(fp, "    movl %%eax, (%%rdi)\n");
				fprintf(fp, "    pushq %%rax\n");           /* push 新值 */
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr w1, [x0]\n");
				fprintf(fp, "    add w1, w1, #1\n");
				fprintf(fp, "    str w1, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_INC:  /* 后置增量 x++ (31) */
			/* push旧值，加1写回，需要解码LavaX编码地址 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jz .L_inc_plain_%d\n", label_id);
				fprintf(fp, "    cmpq $127, %%rdx\n");
				fprintf(fp, "    ja .L_inc_plain_%d\n", label_id);
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $16, %%r9\n");
				fprintf(fp, "    sarq $16, %%r9\n");
				fprintf(fp, "    testq %%r9, %%r9\n");
				fprintf(fp, "    js .L_inc_local_%d\n", label_id);
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, "    jmp .L_inc_decode_%d\n", label_id);
				fprintf(fp, ".L_inc_local_%d:\n", label_id);
				fprintf(fp, "    leaq 0(%%rbp,%%r9,1), %%rdi\n");
				fprintf(fp, ".L_inc_decode_%d:\n", label_id);
				fprintf(fp, ".L_inc_plain_%d:\n", label_id);
				fprintf(fp, "    movl (%%rdi), %%eax\n");    /* 读取旧值 */
				fprintf(fp, "    pushq %%rax\n");           /* push 旧值 */
				fprintf(fp, "    incl %%eax\n");            /* 值+1 */
				fprintf(fp, "    movl %%eax, (%%rdi)\n");    /* 写回 */
				label_id++;
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr w1, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");   /* push 旧值 */
				fprintf(fp, "    add w1, w1, #1\n");
				fprintf(fp, "    str w1, [x0]\n");
			}
			break;
		case TK_dec:  /* 前置减量 --x */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    movl (%%rdi), %%eax\n");
				fprintf(fp, "    decl %%eax\n");
				fprintf(fp, "    movl %%eax, (%%rdi)\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr w1, [x0]\n");
				fprintf(fp, "    sub w1, w1, #1\n");
				fprintf(fp, "    str w1, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case CONLONG: {
			int val = read_val4(bc, &i);
			/* 检测地址标记 */
			if (val & 0x800000) {
				/* 局部变量地址：bit 23 = 1，格式 0x00XYxxxx
				 * XY 的高 7 位是类型标记：1=char, 2=int, 3+=long
				 * xxxx 是相对于 local_bp 的偏移
				 * 需要将类型标记编码进 push 的地址值，供 TK_LET 使用
				 */
				int type_tag = (val >> 16) & 0x7f;
				int offset = val & 0xFFFF;
				int rbp_offset = local_disp(offset);
				/* 编码格式：(type_tag << 48) | rbp_offset
				 * 使用符号扩展保留负值 */
				long long encoded = ((long long)type_tag << 48) | ((long long)rbp_offset & 0xFFFFFFFFFFFFLL);
				if (is_x86) {
					fprintf(fp, "    movabs $%lld, %%rax\n", encoded);
					fprintf(fp, "    pushq %%rax\n");
				} else {
					fprintf(fp, "    mov x0, #%lld\n", encoded);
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
			/* CONSTRING: opcode + raw string bytes (GBK) + null terminator
			 * LavaX 字节码中的字符串使用 GBK 编码，原生平台需要转换为 UTF-8 */
			int str_start = i;
			int str_len = 0;
			while (i < bc_len && bc[i] != 0) { i++; str_len++; }
			if (i < bc_len) i++; /* skip null terminator */

			/* 将 GBK 字符串转换为 UTF-8 */
			char gk_buf[512];
			char utf8_buf[1024];
			if (str_len < 512) {
				memcpy(gk_buf, bc + str_start, str_len);
				gk_buf[str_len] = 0;
				gb_to_utf8(gk_buf, utf8_buf);
			} else {
				/* 超长字符串，回退到原始字节 */
				memcpy(utf8_buf, bc + str_start, str_len);
				utf8_buf[str_len] = 0;
			}

			/* 写入 .rodata 段（使用 UTF-8 编码） */
			int utf8_len = strlen(utf8_buf);
			fprintf(fp, ".section .rodata\n");
			fprintf(fp, ".L_str_%d:\n", g_str_id);
			fprintf(fp, "    .byte ");
			{
				int k;
				for (k = 0; k < utf8_len; k++) {
					if (k > 0) fprintf(fp, ", ");
					fprintf(fp, "0x%02x", (unsigned char)utf8_buf[k]);
				}
			}
			fprintf(fp, ", 0\n");
			fprintf(fp, ".section .text\n");

			if (is_x86) {
				fprintf(fp, "    leaq .L_str_%d(%%rip), %%rax\n", g_str_id);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    adr x0, .L_str_%d\n", g_str_id);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			g_str_id++;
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
		case GLONG: {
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
		
		/* ==================== 局部变量读取 - 根据类型使用不同宽度 ==================== */
		case LVCHAR: {
			int offset = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    movzbq %d(%%rbp), %%rax\n", local_disp(offset));
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldrb w0, [x29, #%d]\n", local_disp(offset));
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case LVINT: {
		int offset = read_val2(bc, &i);
		if (is_x86) {
			fprintf(fp, "    movswq %d(%%rbp), %%rax\n", local_disp(offset));
			fprintf(fp, "    pushq %%rax\n");
		} else {
			fprintf(fp, "    ldrh w0, [x29, #%d]\n", local_disp(offset));
			fprintf(fp, "    str x0, [sp, #-16]!\n");
		}
		break;
	}
		case LVLONG: {
			/* push_lvlong: 从局部变量读取 long 值
			 * 注意：x86_64 上指针为 8 字节，使用 movq */
			int offset = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    movq %d(%%rbp), %%rax\n", local_disp(offset));
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr w0, [x29, #%d]\n", local_disp(offset));
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case LAINT: {
			/* push_laint: 压入局部数组整数元素地址（带类型标记）
			 * 编码格式：(type_tag << 48) | rbp_offset, type_tag = 2 (int) */
			int offset = read_val2(bc, &i);
			int rbp_offset = local_disp(offset);
			long long encoded = ((long long)2 << 48) | (rbp_offset & 0xFFFFFFFFFFFFLL);
			if (is_x86) {
				fprintf(fp, "    movq $%lld, %%rax\n", encoded);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    mov x0, #%lld\n", encoded);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case LLONG: {
			/* push_llong: 压入局部变量地址（通用地址，由后续 TK_CPTR/TK_CIPTR/TK_CLPTR 决定类型）
			 * 编码格式：(type_tag << 48) | rbp_offset, type_tag = 0 (待定) */
			int offset = read_val2(bc, &i);
			int rbp_offset = local_disp(offset);
			long long encoded = rbp_offset & 0xFFFFFFFFFFFFLL;
			if (is_x86) {
				fprintf(fp, "    movq $%lld, %%rax\n", encoded);
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    mov x0, #%lld\n", encoded);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case TK_CPTR: {
			/* char* 类型标记：设置栈顶值的类型标记为 1 (char) */
			if (is_x86) {
				fprintf(fp, "    movq (%%rsp), %%rax\n");
				fprintf(fp, "    movabs $0xFFFFFFFFFFFF, %%r8\n");
				fprintf(fp, "    andq %%r8, %%rax\n");
				fprintf(fp, "    movabs $0x1000000000000, %%r8\n");
				fprintf(fp, "    orq %%r8, %%rax\n");
				fprintf(fp, "    movq %%rax, (%%rsp)\n");
			} else {
				fprintf(fp, "    ldr x0, [sp]\n");
				fprintf(fp, "    and x0, x0, #0xFFFFFFFFFFFF\n");
				fprintf(fp, "    orr x0, x0, #0x1000000000000\n");
				fprintf(fp, "    str x0, [sp]\n");
			}
			break;
		}
		case TK_CIPTR: {
			/* int* 类型标记：设置栈顶值的类型标记为 2 (int) */
			if (is_x86) {
				fprintf(fp, "    movq (%%rsp), %%rax\n");
				fprintf(fp, "    movabs $0xFFFFFFFFFFFF, %%r8\n");
				fprintf(fp, "    andq %%r8, %%rax\n");
				fprintf(fp, "    movabs $0x2000000000000, %%r8\n");
				fprintf(fp, "    orq %%r8, %%rax\n");
				fprintf(fp, "    movq %%rax, (%%rsp)\n");
			} else {
				fprintf(fp, "    ldr x0, [sp]\n");
				fprintf(fp, "    and x0, x0, #0xFFFFFFFFFFFF\n");
				fprintf(fp, "    orr x0, x0, #0x2000000000000\n");
				fprintf(fp, "    str x0, [sp]\n");
			}
			break;
		}
		case TK_CLPTR: {
			/* long* 类型标记：设置栈顶值的类型标记为 4 (long) */
			if (is_x86) {
				fprintf(fp, "    movq (%%rsp), %%rax\n");
				fprintf(fp, "    movabs $0xFFFFFFFFFFFF, %%r8\n");
				fprintf(fp, "    andq %%r8, %%rax\n");
				fprintf(fp, "    movabs $0x4000000000000, %%r8\n");
				fprintf(fp, "    orq %%r8, %%rax\n");
				fprintf(fp, "    movq %%rax, (%%rsp)\n");
			} else {
				fprintf(fp, "    ldr x0, [sp]\n");
				fprintf(fp, "    and x0, x0, #0xFFFFFFFFFFFF\n");
				fprintf(fp, "    orr x0, x0, #0x4000000000000\n");
				fprintf(fp, "    str x0, [sp]\n");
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
					fprintf(fp, "    movzbq %d(%%rbp,%%rcx,1), %%rax\n", local_disp(offset));
				} else if (op == AINT) {
					fprintf(fp, "    movswq %d(%%rbp,%%rcx,2), %%rax\n", local_disp(offset));
				} else {
					fprintf(fp, "    movslq %d(%%rbp,%%rcx,4), %%rax\n", local_disp(offset));
				}
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* index */
				fprintf(fp, "    add x1, x29, #%d\n", local_disp(offset));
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
				/* 除零保护：除数为 0 时结果为 0 */
				fprintf(fp, "    testq %%rcx, %%rcx\n");
				fprintf(fp, "    jz .L_divz_%d\n", label_id);
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    jmp .L_div_done_%d\n", label_id);
				fprintf(fp, ".L_divz_%d:\n", label_id);
				fprintf(fp, "    xorq %%rax, %%rax\n");
				fprintf(fp, ".L_div_done_%d:\n", label_id);
				fprintf(fp, "    pushq %%rax\n");
				label_id++;
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cbz x1, .L_divz_%d\n", label_id);
				fprintf(fp, "    sdiv x0, x0, x1\n");
				fprintf(fp, "    b .L_div_done_%d\n", label_id);
				fprintf(fp, ".L_divz_%d:\n", label_id);
				fprintf(fp, "    mov x0, #0\n");
				fprintf(fp, ".L_div_done_%d:\n", label_id);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
				label_id++;
			}
			break;
		case TK_MOD:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");
				fprintf(fp, "    popq %%rax\n");
				/* 除零保护：除数为 0 时余数为被除数 */
				fprintf(fp, "    testq %%rcx, %%rcx\n");
				fprintf(fp, "    jz .L_modz_%d\n", label_id);
				fprintf(fp, "    cqto\n");
				fprintf(fp, "    idivq %%rcx\n");
				fprintf(fp, "    movq %%rdx, %%rax\n");
				fprintf(fp, "    jmp .L_mod_done_%d\n", label_id);
				fprintf(fp, ".L_modz_%d:\n", label_id);
				/* rax 已经是被除数 */
				fprintf(fp, ".L_mod_done_%d:\n", label_id);
				fprintf(fp, "    pushq %%rax\n");
				label_id++;
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    cbz x1, .L_modz_%d\n", label_id);
				fprintf(fp, "    sdiv x2, x0, x1\n");
				fprintf(fp, "    msub x0, x2, x1, x0\n");  /* x0 = x0 - x2*x1 */
				fprintf(fp, "    b .L_mod_done_%d\n", label_id);
				fprintf(fp, ".L_modz_%d:\n", label_id);
				/* x0 已经是被除数 */
				fprintf(fp, ".L_mod_done_%d:\n", label_id);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
				label_id++;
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
			if (val == 0) {
				/* 除数为 0：弹出被除数，push 0 */
				if (is_x86) {
					fprintf(fp, "    popq %%rax\n");
					fprintf(fp, "    xorq %%rax, %%rax\n");
					fprintf(fp, "    pushq %%rax\n");
				} else {
					fprintf(fp, "    ldr x0, [sp], #16\n");
					fprintf(fp, "    mov x0, #0\n");
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			} else if (is_x86) {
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
			if (val == 0) {
				/* 除数为 0：保留被除数作为余数，不做任何额外操作 */
				if (is_x86) {
					fprintf(fp, "    popq %%rax\n");
					fprintf(fp, "    pushq %%rax\n");
				} else {
					/* ldr + str 保留原值 */
					fprintf(fp, "    ldr x0, [sp], #16\n");
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			} else if (is_x86) {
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

		/* ==================== 图形/运行时 API ==================== */
		case TK_SETSCREEN:
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    andq $0xff, %%rdi\n");
				fprintf(fp, "    call lrt_set_screen\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    and x0, x0, #0xff\n");
				fprintf(fp, "    bl lrt_set_screen\n");
			}
			break;
		case TK_UPDATELCD:
		case TK_REFRESH:
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    call lrt_refresh\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    bl lrt_refresh\n");
			}
			break;
		case TK_WRITEBLOCK:
			if (is_x86) {
				fprintf(fp, "    popq %%r9\n");   /* data */
				emit_decode_ptr(fp, 1, "r9", "r10", label_id++);
				fprintf(fp, "    popq %%r8\n");   /* mode */
				fprintf(fp, "    popq %%rcx\n");  /* h */
				fprintf(fp, "    popq %%rdx\n");  /* w */
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_write_block\n");
			} else {
				fprintf(fp, "    ldr x5, [sp], #16\n");  /* data */
				emit_decode_ptr(fp, 0, "x5", "x6", label_id++);
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* mode */
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* h */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* w */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_write_block\n");
			}
			break;
		case TK_TEXTOUT:
			if (is_x86) {
				fprintf(fp, "    popq %%rcx\n");  /* mode */
				fprintf(fp, "    popq %%rdx\n");  /* str */
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_textout\n");
			} else {
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* mode */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* str */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_textout\n");
			}
			break;
		case TK_BLOCK:
		case TK_RECTANGLE:
			if (is_x86) {
				fprintf(fp, "    popq %%r9\n");   /* type/mode */
				fprintf(fp, "    andq $0x3, %%r9\n");
				fprintf(fp, "    popq %%rcx\n");  /* y1 */
				fprintf(fp, "    popq %%rdx\n");  /* x1 */
				fprintf(fp, "    popq %%rsi\n");  /* y0 */
				fprintf(fp, "    popq %%rdi\n");  /* x0 */
				fprintf(fp, "    movq $%d, %%r8\n", op == TK_BLOCK ? 1 : 0);
				fprintf(fp, "    call lrt_box\n");
			} else {
				fprintf(fp, "    ldr x5, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x5, x5, #0x3\n");
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* y1 */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* x1 */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y0 */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x0 */
				fprintf(fp, "    mov x4, #%d\n", op == TK_BLOCK ? 1 : 0);
				fprintf(fp, "    bl lrt_box\n");
			}
			break;
		case TK_CLEARSCREEN:
			if (is_x86) {
				fprintf(fp, "    call lrt_clear_screen\n");
			} else {
				fprintf(fp, "    bl lrt_clear_screen\n");
			}
			break;
		case TK_POINT:
			if (is_x86) {
				fprintf(fp, "    popq %%rdx\n");  /* type/mode */
				fprintf(fp, "    andq $0x3, %%rdx\n");
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_point\n");
			} else {
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x2, x2, #0x3\n");
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_point\n");
			}
			break;
		case TK_GETPOINT:
			if (is_x86) {
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_get_pixel\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_get_pixel\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_GETBLOCK:
			if (is_x86) {
				fprintf(fp, "    popq %%r9\n");   /* data */
				emit_decode_ptr(fp, 1, "r9", "r10", label_id++);
				fprintf(fp, "    popq %%r8\n");   /* mode */
				fprintf(fp, "    popq %%rcx\n");  /* h */
				fprintf(fp, "    popq %%rdx\n");  /* w */
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_get_block\n");
			} else {
				fprintf(fp, "    ldr x5, [sp], #16\n");  /* data */
				emit_decode_ptr(fp, 0, "x5", "x6", label_id++);
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* mode */
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* h */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* w */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_get_block\n");
			}
			break;
		case TK_LINE:
			if (is_x86) {
				fprintf(fp, "    popq %%r8\n");   /* type/mode */
				fprintf(fp, "    andq $0x3, %%r8\n");
				fprintf(fp, "    popq %%rcx\n");  /* y1 */
				fprintf(fp, "    popq %%rdx\n");  /* x1 */
				fprintf(fp, "    popq %%rsi\n");  /* y0 */
				fprintf(fp, "    popq %%rdi\n");  /* x0 */
				fprintf(fp, "    call lrt_line\n");
			} else {
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x4, x4, #0x3\n");
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* y1 */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* x1 */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y0 */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x0 */
				fprintf(fp, "    bl lrt_line\n");
			}
			break;
		case TK_BOX:
			if (is_x86) {
				fprintf(fp, "    popq %%r9\n");   /* type/mode */
				fprintf(fp, "    andq $0x3, %%r9\n");
				fprintf(fp, "    popq %%r8\n");   /* fill */
				fprintf(fp, "    popq %%rcx\n");  /* y1 */
				fprintf(fp, "    popq %%rdx\n");  /* x1 */
				fprintf(fp, "    popq %%rsi\n");  /* y0 */
				fprintf(fp, "    popq %%rdi\n");  /* x0 */
				fprintf(fp, "    call lrt_box\n");
			} else {
				fprintf(fp, "    ldr x5, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x5, x5, #0x3\n");
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* fill */
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* y1 */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* x1 */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y0 */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x0 */
				fprintf(fp, "    bl lrt_box\n");
			}
			break;
		case TK_CIRCLE:
			if (is_x86) {
				fprintf(fp, "    popq %%r8\n");   /* type/mode */
				fprintf(fp, "    andq $0x3, %%r8\n");
				fprintf(fp, "    popq %%rcx\n");  /* fill */
				fprintf(fp, "    popq %%rdx\n");  /* r */
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_circle\n");
			} else {
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x4, x4, #0x3\n");
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* fill */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* r */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_circle\n");
			}
			break;
		case TK_ELLIPSE:
			if (is_x86) {
				fprintf(fp, "    popq %%r9\n");   /* type/mode */
				fprintf(fp, "    andq $0x3, %%r9\n");
				fprintf(fp, "    popq %%r8\n");   /* fill */
				fprintf(fp, "    popq %%rcx\n");  /* b */
				fprintf(fp, "    popq %%rdx\n");  /* a */
				fprintf(fp, "    popq %%rsi\n");  /* y */
				fprintf(fp, "    popq %%rdi\n");  /* x */
				fprintf(fp, "    call lrt_ellipse\n");
			} else {
				fprintf(fp, "    ldr x5, [sp], #16\n");  /* type/mode */
				fprintf(fp, "    and x5, x5, #0x3\n");
				fprintf(fp, "    ldr x4, [sp], #16\n");  /* fill */
				fprintf(fp, "    ldr x3, [sp], #16\n");  /* b */
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* a */
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* y */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* x */
				fprintf(fp, "    bl lrt_ellipse\n");
			}
			break;
		case TK_SETGRAPH:
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    movq %%rdi, %%rax\n");
				fprintf(fp, "    andq $0xff, %%rdi\n");
				fprintf(fp, "    call lrt_set_graph_mode\n");
				fprintf(fp, "    pushq $0\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    and x0, x0, #0xff\n");
				fprintf(fp, "    bl lrt_set_graph_mode\n");
				fprintf(fp, "    mov x0, #0\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		case TK_SETBG:
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    call lrt_set_bgcolor_global\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    bl lrt_set_bgcolor_global\n");
			}
			break;
		case TK_SETFG:
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    call lrt_set_fgcolor_global\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    bl lrt_set_fgcolor_global\n");
			}
			break;
		case TK_SETPALETTE:
			if (is_x86) {
				fprintf(fp, "    popq %%rdx\n");  /* data */
				emit_decode_ptr(fp, 1, "rdx", "r10", label_id++);
				fprintf(fp, "    popq %%rsi\n");  /* count */
				fprintf(fp, "    popq %%rdi\n");  /* start */
				fprintf(fp, "    call lrt_set_palette_block\n");
			} else {
				fprintf(fp, "    ldr x2, [sp], #16\n");  /* data */
				emit_decode_ptr(fp, 0, "x2", "x6", label_id++);
				fprintf(fp, "    ldr x1, [sp], #16\n");  /* count */
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* start */
				fprintf(fp, "    bl lrt_set_palette_block\n");
			}
			break;
		case TK_FADE:
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    call lrt_fade\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    bl lrt_fade\n");
			}
			break;
		
		/* ==================== 跳转指令 ==================== */
		case TK_JMP: {
			int addr = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    jmp L_%d\n", addr);
			} else {
				fprintf(fp, "    b L_%d\n", addr);
			}
			break;
		}
		case TK_JMPE: {
			int addr = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    testq %%r15, %%r15\n");
				fprintf(fp, "    jz L_%d\n", addr);
			} else {
				fprintf(fp, "    cbz x15, L_%d\n", addr);
			}
			break;
		}
		case TK_JMPN: {
			int addr = read_val2(bc, &i);
			if (is_x86) {
				fprintf(fp, "    testq %%r15, %%r15\n");
				fprintf(fp, "    jnz L_%d\n", addr);
			} else {
				fprintf(fp, "    cbnz x15, L_%d\n", addr);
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
			int packed = read_addr3(bc, &i);
			int local_size = packed & 0xFFFF;
			int many = (packed >> 16) & 0xFF;
			fprintf(fp, "    # ADDBP: local_size=%d, args=%d\n", local_size, many);
			if (is_x86) {
				int arg;
				for (arg = 0; arg < many; arg++) {
					int src_off = 16 + (many - 1 - arg) * 8;
					int dst_off = local_disp(5 + arg * 4);
					fprintf(fp, "    movl %d(%%rbp), %%eax\n", src_off);
					fprintf(fp, "    movl %%eax, %d(%%rbp)\n", dst_off);
				}
			}
			break;
		}
		case TK_SUBBP: {
			/* 函数返回，恢复调用者栈帧 */
			fprintf(fp, "    # SUBBP (function return)\n");
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    leave\n");
				fprintf(fp, "    ret\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    add sp, sp, #%d\n", FRAME_LOCAL_SIZE);
				fprintf(fp, "    ldp x29, x30, [sp], #16\n");
				fprintf(fp, "    ret\n");
			}
			break;
		}
		case TK_CALL: {
			int addr = read_addr3(bc, &i);
			int cleanup = lookup_func_cleanup(addr);
			fprintf(stderr, "[DEBUG] GENERATE TK_CALL at offset %d, addr=%d\n", i-3, addr);
			
			/* 区分内部函数和外部函数调用 */
			if (addr >= bc_len) {
				/* 外部函数调用：地址格式为 (func_id << 16) | param_count */
				int func_id = (addr >> 16) & 0xFF;
				int param_count = addr & 0xFFFF;
				
				/* 生成外部函数调用 */
				if (is_x86) {
					/* 外部函数调用不需要 cleanup（调用者已清理栈） */
					fprintf(fp, "    # CALL external func_id=%d, params=%d\n", func_id, param_count);
					
					/* 根据函数 ID 生成对应的调用 */
					switch (func_id) {
						case 130: /* TK_PRINTF */
							fprintf(fp, "    # printf call\n");
							if (param_count <= 1) {
								/* 只有格式字符串，直接调用 printf */
								fprintf(fp, "    popq %%rdi\n");
								fprintf(fp, "    xorl %%eax, %%eax\n");
								fprintf(fp, "    call printf\n");
							} else {
								/* 多个参数，使用 lrt_stack_printf */
								fprintf(fp, "    movq $%d, %%rcx\n", param_count);
								fprintf(fp, "    leaq 8(%%rsp), %%rdx\n");
								fprintf(fp, "    call lrt_stack_printf\n");
								/* 清理栈上的参数 */
								fprintf(fp, "    addq $%d, %%rsp\n", param_count * 8);
							}
							break;
						case 128: /* TK_PUTCHAR */
							fprintf(fp, "    # putchar call\n");
							fprintf(fp, "    popq %%rdi\n");
							fprintf(fp, "    call putchar\n");
							break;
						case 129: /* TK_GETCHAR */
							fprintf(fp, "    # getchar call\n");
							fprintf(fp, "    call getchar\n");
							fprintf(fp, "    pushq %%rax\n");
							break;
						default:
							/* 其他外部函数：使用通用调用模式 */
							fprintf(fp, "    # external func_id=%d not implemented\n", func_id);
							fprintf(fp, "    # TODO: implement external function call\n");
							fprintf(fp, "    xorq %%rax, %%rax\n");  /* 返回 0 作为占位符 */
							break;
					}
					
					/* 非void函数需要push返回值 */
					if (func_id != 128 && func_id != 130) {  /* PUTCHAR 和 printf 已经处理 */
						fprintf(fp, "    pushq %%rax\n");
					}
				} else {
					/* ARM64 处理 */
					fprintf(fp, "    # CALL external func_id=%d, params=%d\n", func_id, param_count);
					fprintf(fp, "    # TODO: implement ARM64 external function call\n");
					fprintf(fp, "    mov x0, #0\n");
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			} else {
				/* 内部函数调用 */
				if (is_x86) {
					fprintf(fp, "    # CALL cleanup=%d\n", cleanup);
					fprintf(fp, "    call L_%d\n", addr);
					if (cleanup > 0) {
						fprintf(fp, "    addq $%d, %%rsp\n", cleanup);
					}
					fprintf(fp, "    pushq %%rax\n");
				} else {
					fprintf(fp, "    bl L_%d\n", addr);
					fprintf(fp, "    str x0, [sp, #-16]!\n");
				}
			}
			break;
		}
		case TK_EXIT:
		case TK_EXIT0:
			if (is_x86) {
				if (op == TK_EXIT) {
					fprintf(fp, "    popq %%rax\n");  /* 返回值 */
				} else {
					fprintf(fp, "    xorq %%rax, %%rax\n");
				}
				if (generate_debug) {
					fprintf(fp, "\t.cfi_def_cfa 7, 8\n");
				}
				fprintf(fp, "    leave\n");
				if (generate_debug) {
					fprintf(fp, "\t.cfi_endproc\n");
					fprintf(fp, ".LFE%d:\n", current_func_label);
					if (IS_ELF_TARGET) fprintf(fp, "\t.size\tL_%d, .LFE%d-L_%d\n", current_func_label, current_func_label, current_func_label);
				}
				fprintf(fp, "    ret\n");
			} else {
				if (op == TK_EXIT) {
					fprintf(fp, "    ldr x0, [sp], #16\n");
				} else {
					fprintf(fp, "    mov x0, #0\n");
				}
				fprintf(fp, "    add sp, sp, #%d\n", FRAME_LOCAL_SIZE);
				fprintf(fp, "    ldp x29, x30, [sp], #16\n");
				fprintf(fp, "    ret\n");
			}
			break;
		case TK_FUNCID: {
			int func_id = read_val2(bc, &i);
			fprintf(fp, "    # function id: %d\n", func_id);
			break;
		}
		
		/* ==================== 其他指令 ==================== */
		case TK_pop:
			/* pop_val：从栈顶弹出值到 r15
			 * r15 用于 TK_JMPE/TK_JMPN 的条件判断
			 * 必须弹出以维持栈平衡 */
			if (is_x86) {
				fprintf(fp, "    popq %%r15\n");
			} else {
				fprintf(fp, "    ldr x15, [sp], #16\n");
			}
			break;
		case TK_LET: {
			/* TK_LET 从求值栈弹出两个值进行赋值：
			 * - 栈顶是要赋的值
			 * - 栈顶-1 是目标地址
			 * 赋值后将值 push 回去（VM 的 put_val 语义）
			 * 注意：x86_64 上所有指针都是 8 字节，使用 movq */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");      /* 值 */
				fprintf(fp, "    popq %%rdi\n");      /* 目标地址 */
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");  /* 提取高 16 位 = 类型标记 */
				/* 检查是否为编码地址：类型标记 1-127 */
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jz .L_let_normal_%d\n", label_id);  /* 0 = 普通地址/原生指针 */
				fprintf(fp, "    cmpq $127, %%rdx\n");
				fprintf(fp, "    ja .L_let_normal_%d\n", label_id);  /* > 127 = 原生指针 */
				/* 编码地址：rdx = 类型标记 */
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $16, %%r9\n");
				fprintf(fp, "    sarq $16, %%r9\n");
				fprintf(fp, "    testq %%r9, %%r9\n");
				fprintf(fp, "    js .L_let_local_%d\n", label_id);
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, "    jmp .L_let_write_%d\n", label_id);
				fprintf(fp, ".L_let_local_%d:\n", label_id);
				fprintf(fp, "    leaq (%%rbp,%%r9,1), %%rdi\n");
				fprintf(fp, ".L_let_write_%d:\n", label_id);
				/* x86_64 上指针都是 8 字节，使用 movq 存储完整值 */
				fprintf(fp, "    movq %%rax, (%%rdi)\n");
				fprintf(fp, "    pushq %%rax\n");  /* put_val */
				fprintf(fp, "    jmp .L_let_done_%d\n", label_id);
				fprintf(fp, ".L_let_normal_%d:\n", label_id);
				fprintf(fp, "    movq %%rax, (%%rdi)\n");  /* 原生指针：8 字节存储 */
				fprintf(fp, "    pushq %%rax\n");  /* put_val */
				fprintf(fp, "    jmp .L_let_done_%d\n", label_id);
				fprintf(fp, ".L_let_done_%d:\n", label_id++);
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldr x1, [sp], #16\n");
				fprintf(fp, "    str x0, [x1]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");  /* put_val */
			}
			break;
		}

		/* ==================== 系统函数调用 ==================== */
		case TK_PRINTF: {
			/* printf(fmt, arg1, arg2, ...)
			 * 栈布局（从低到高）：arg1, arg2, ..., fmt, n
			 * n 是参数个数（包括 fmt）
			 * 对于 n=1（只有格式字符串），直接调用 printf */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");          /* n */
				fprintf(fp, "    cmpq $1, %%rax\n");
				fprintf(fp, "    jne .L_printf_complex_%d\n", label_id);
				/* 简单情况：直接调用 printf */
				fprintf(fp, "    popq %%rdi\n");          /* fmt */
				fprintf(fp, "    xorl %%eax, %%eax\n");   /* 无变参 */
#ifdef _WIN32
				fprintf(fp, "    call printf\n");
#else
				fprintf(fp, "    call printf@PLT\n");
#endif
				fprintf(fp, "    jmp .L_printf_done_%d\n", label_id);
				fprintf(fp, ".L_printf_complex_%d:\n", label_id);
#ifdef _WIN32
				/* Windows x86_64: rcx=n, rdx=stack
				 * 栈布局（从低到高）：arg1, arg2, ..., fmt
				 * rsp 指向 fmt
				 * 先保存 n 到 r8，用于后续栈清理 */
				fprintf(fp, "    movq %%rax, %%r8\n");    /* r8 = n (保存用于栈清理) */
				fprintf(fp, "    movq %%rax, %%rcx\n");   /* rcx = n */
				fprintf(fp, "    movq %%rsp, %%rdx\n");   /* rdx = 指向 fmt */
#else
				/* Linux x86_64: rdi=n, rsi=stack */
				fprintf(fp, "    movq %%rax, %%r8\n");    /* r8 = n (保存用于栈清理) */
				fprintf(fp, "    movq %%rax, %%rdi\n");   /* rdi = n */
				fprintf(fp, "    movq %%rsp, %%rsi\n");   /* rsi = 指向 fmt */
#endif
				fprintf(fp, "    call lrt_stack_printf\n");
				/* 清理栈上的参数：n 个参数（n 保存在 r8 中）*/
				fprintf(fp, "    shlq $3, %%r8\n");       /* n * 8 */
				fprintf(fp, "    addq %%r8, %%rsp\n");    /* 清理所有参数 */
				fprintf(fp, ".L_printf_done_%d:\n", label_id);
				label_id++;
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");  /* n = TK_VOID 值 */
				fprintf(fp, "    mov x1, sp\n");          /* stack pointer */
				fprintf(fp, "    mov x2, x0\n");          /* save n */
				fprintf(fp, "    bl lrt_stack_printf\n");
				fprintf(fp, "    lsl x2, x2, #4\n");       /* n * 16 (ARM64 栈槽 16B) */
				fprintf(fp, "    add sp, sp, x2\n");       /* 清理栈上残留 */
			}
			break;
		}

		case TK_PUTCHAR: {
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    call putchar\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    bl putchar\n");
			}
			break;
		}

		case TK_GETCHAR: {
			if (is_x86) {
				fprintf(fp, "    call getchar\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    bl getchar\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}

		/* ==================== 数据初始化 ==================== */
		case TK_PRESET: {
			/* TK_PRESET: 从字节码复制数据到 gvar_data
			 * 格式: opcode + addr(2 bytes) + len(2 bytes) + data(len bytes)
			 * 在 native 中，由 lrt_init_data 在运行时处理，此处只需跳过 */
			int pa = bc[i+1] | (bc[i+2] << 8);
			int plen = bc[i+3] | (bc[i+4] << 8);
			i += 5 + plen;
			break;
		}
		case TK_GBUF: {
			/* 图形缓冲区查询 - 在 native 中 push 0 */
			if (is_x86) {
				fprintf(fp, "    pushq $0\n");
			} else {
				fprintf(fp, "    str xzr, [sp, #-16]!\n");
			}
			break;
		}
		case TK_SECRET:
		case TK_LOADALL:
			/* 平台特定指令 - 跳过 */
			break;

		/* ==================== 指针解引用 ==================== */
		/* TK_PTR: 读取 1 字节 (char *)
		 * TK_IPTR: 读取 2 字节 (int *, sign-extended)
		 * TK_LPTR: 读取 4 字节 (long *)
		 * 栈顶是地址（可能是编码地址或原生指针），解引用后 push 值 */
		case TK_PTR: {
			/* char* 解引用：读取 1 字节 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    # PTR: decode address\n");
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");
				fprintf(fp, "    cmpq $127, %%rdx\n");
				fprintf(fp, "    ja .L_ptr_native_%d\n", label_id);
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jnz .L_ptr_decode_%d\n", label_id);
				/* tag = 0：检查是否为 LavaX 地址 */
				fprintf(fp, "    cmpq $0x2000, %%rdi\n");
				fprintf(fp, "    jae .L_ptr_lavax_%d\n", label_id);
				/* 原生指针 */
				fprintf(fp, ".L_ptr_native_%d:\n", label_id);
				fprintf(fp, "    movzbq (%%rdi), %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
				fprintf(fp, "    jmp .L_ptr_done_%d\n", label_id);
				/* LavaX 地址 */
				fprintf(fp, ".L_ptr_lavax_%d:\n", label_id);
				fprintf(fp, "    cmpq $0x10000, %%rdi\n");
				fprintf(fp, "    jae .L_ptr_native_%d\n", label_id);
				fprintf(fp, "    subq $0x2000, %%rdi\n");
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdx\n");
				fprintf(fp, "    addq %%rdx, %%rdi\n");
				fprintf(fp, "    movzbq (%%rdi), %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
				fprintf(fp, "    jmp .L_ptr_done_%d\n", label_id);
				/* 编码地址 */
				fprintf(fp, ".L_ptr_decode_%d:\n", label_id);
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $17, %%r9\n");
				fprintf(fp, "    sarq $17, %%r9\n");
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, "    movzbq (%%rdi), %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
				fprintf(fp, ".L_ptr_done_%d:\n", label_id);
				label_id++;
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    # PTR: decode address (simplified)\n");
				fprintf(fp, "    ldrb w0, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case TK_IPTR: {
			/* int* 解引用：读取 2 字节，符号扩展 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    # IPTR: decode address\n");
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");
				fprintf(fp, "    cmpq $127, %%rdx\n");
				fprintf(fp, "    ja .L_iptr_native_%d\n", label_id);
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jz .L_iptr_native_%d\n", label_id);
				/* 编码地址 */
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $17, %%r9\n");
				fprintf(fp, "    shrq $17, %%r9\n");
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, ".L_iptr_native_%d:\n", label_id);
				fprintf(fp, "    movswq (%%rdi), %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
				label_id++;
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldrsh x0, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case TK_LPTR: {
			/* long* 解引用：读取 4 字节 */
			if (is_x86) {
				fprintf(fp, "    popq %%rdi\n");
				fprintf(fp, "    # LPTR: decode address\n");
				fprintf(fp, "    movq %%rdi, %%rdx\n");
				fprintf(fp, "    shrq $48, %%rdx\n");
				fprintf(fp, "    cmpq $127, %%rdx\n");
				fprintf(fp, "    ja .L_lptr_native_%d\n", label_id);
				fprintf(fp, "    testq %%rdx, %%rdx\n");
				fprintf(fp, "    jz .L_lptr_native_%d\n", label_id);
				/* 编码地址 */
				fprintf(fp, "    movq %%rdi, %%r9\n");
				fprintf(fp, "    shlq $17, %%r9\n");
				fprintf(fp, "    shrq $17, %%r9\n");
				fprintf(fp, "    leaq gvar_data(%%rip), %%rdi\n");
				fprintf(fp, "    addq %%r9, %%rdi\n");
				fprintf(fp, ".L_lptr_native_%d:\n", label_id);
				fprintf(fp, "    movslq (%%rdi), %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
				label_id++;
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    ldrsw x0, [x0]\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		/* ==================== 辅助指令 ==================== */
		case TK_VOID: {
			/* 参数个数标记，通常作为 CONLONG 被 push 到栈上
			 * 在函数调用时用于标记参数数量，native 中为 no-op */
			break;
		}
		case TK_TEXT: {
			/* 文本输出指令（VM 内部使用），native 中跳过 */
			break;
		}
		case TK_LcI: {
			/* long → int 截断：取低 16 位并符号扩展 */
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    movswq %%ax, %%rax\n");
				fprintf(fp, "    pushq %%rax\n");
			} else {
				fprintf(fp, "    ldr x0, [sp], #16\n");
				fprintf(fp, "    sxth x0, w0\n");
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case TK_IcF:
		case TK_FcI:
		case TK_LcC: {
			/* 类型转换：native 中暂时跳过 */
			break;
		}
		case TK_AX:
		case TK_IDX: {
			/* 数组下标运算：VM 内部处理，在 native 中通常为 no-op
			 * （编译器已在编译期计算好地址偏移） */
			break;
		}

		default:
			/* 未实现的指令，输出注释 */
			fprintf(fp, "    # TODO: opcode 0x%02x at offset %d\n", op, i-1);
			break;
		}
	}

	if (IS_ELF_TARGET) fprintf(fp, "\n.section .note.GNU-stack,\"\",@progbits\n");
	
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
