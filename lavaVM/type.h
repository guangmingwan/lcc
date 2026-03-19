/**
 * @file type.h
 * @brief LavaX 虚拟机基础数据类型定义
 * 
 * 本文件定义了 LavaX 虚拟机使用的基础数据类型别名。
 * 这些类型定义确保了跨平台的一致性和代码可读性。
 * 
 * 主要内容包括：
 * - 固定宽度整数类型定义
 * - 基础字节类型定义
 */

#ifndef	_TYPE_H

#define	_TYPE_H	1

/* ==================== 固定宽度整数类型 ==================== */

/**
 * @typedef u8
 * @brief 8位无符号整数类型
 * 
 * 用于表示单字节数据，范围 0~255
 */
typedef unsigned char u8;

/**
 * @typedef u16
 * @brief 16位无符号整数类型
 * 
 * 用于表示双字节数据，范围 0~65535
 */
typedef unsigned short u16;

/**
 * @typedef u32
 * @brief 32位无符号整数类型
 * 
 * 用于表示四字节数据，范围 0~4294967295
 * 常用于内存地址、大数值计算等场景
 */
typedef unsigned int u32;

/* ==================== 基础类型别名 ==================== */

/**
 * @typedef byte
 * @brief 字节类型
 * 
 * 等同于 unsigned char，用于表示原始字节数据。
 * 适用于内存操作、二进制数据处理等场景。
 */
typedef unsigned char byte;

#endif	/* type.h */