/**
 * @file native.h
 * @brief LavaX Native 后端头文件
 */

#ifndef NATIVE_H
#define NATIVE_H

#include "code.h"  /* 包含 byte 类型定义 */

/**
 * @brief 字节码到汇编翻译器
 */
int bc_to_asm(byte *bc, int bc_len, FILE *fp, const char *target, int main_bc_offset);

/**
 * @brief Native 后端存根
 */
int native_emit_stub(const char *src_name, const char *obj_name, const char *target);

#endif /* NATIVE_H */
