/**
 * @file native.c
 * @brief LavaX Native 后端 - 字节码到汇编翻译
 * 
 * 将 LavaX 字节码翻译为目标平台汇编代码
 * 支持 x86_64 和 arm64 架构
 */

#include <stdio.h>
#include <string.h>
#include "comm.h"

/**
 * @brief 字节码到汇编翻译器
 * 
 * 将已生成的字节码翻译为目标架构汇编
 * 目前支持最小指令集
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
	int is_x86 = (strcmp(target, "x86_64") == 0 || strcmp(target, "x86") == 0);
	
	fprintf(fp, "\n.section .text\n");
	
	while (i < bc_len) {
		byte op = bc[i++];
		
		// 跳过 LAV 文件头 (18 bytes)
		if (i <= 18) continue;
		
		switch (op) {
		case CONLONG: {
			int val = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16) | (bc[i+3] << 24);
			i += 4;
			if (is_x86) {
				fprintf(fp, "    pushq $%d\n", val);
			} else {
				fprintf(fp, "    mov x0, #%d\n", val);
				fprintf(fp, "    str x0, [sp, #-16]!\n");
			}
			break;
		}
		case CONINT: {
			int val = bc[i] | (bc[i+1] << 8);
			i += 2;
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
		case TK_JMP: {
			int addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			fprintf(fp, "L_%d:\n", addr);
			if (is_x86) {
				fprintf(fp, "    jmp L_%d\n", addr);
			} else {
				fprintf(fp, "    b L_%d\n", addr);
			}
			break;
		}
		case TK_JMPE: {
			int addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    testq %%rax, %%rax\n");
				fprintf(fp, "    jz L_%d\n", addr);
			} else {
				fprintf(fp, "    ldr w0, [sp], #16\n");
				fprintf(fp, "    cbz w0, L_%d\n", addr);
			}
			break;
		}
		case TK_JMPN: {
			int addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			if (is_x86) {
				fprintf(fp, "    popq %%rax\n");
				fprintf(fp, "    testq %%rax, %%rax\n");
				fprintf(fp, "    jnz L_%d\n", addr);
			} else {
				fprintf(fp, "    ldr w0, [sp], #16\n");
				fprintf(fp, "    cbnz w0, L_%d\n", addr);
			}
			break;
		}
		case TK_EXIT:
			if (is_x86) {
				fprintf(fp, "    movq $60, %%rax\n");
				fprintf(fp, "    xorq %%rdi, %%rdi\n");
				fprintf(fp, "    syscall\n");
			} else {
				fprintf(fp, "    mov x0, #0\n");
				fprintf(fp, "    mov x8, #93\n");
				fprintf(fp, "    svc #0\n");
			}
			break;
		case TK_CALL: {
			int addr = bc[i] | (bc[i+1] << 8) | (bc[i+2] << 16);
			i += 3;
			if (is_x86) {
				fprintf(fp, "    call L_%d\n", addr);
			} else {
				fprintf(fp, "    bl L_%d\n", addr);
			}
			break;
		}
		default:
			// 未实现的指令，输出注释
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
