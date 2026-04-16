/*
 * platform_win.c - Windows 平台实现
 *
 * 提供与 POSIX 兼容的函数实现
 * 注意：utf8_to_gb 和 utf8_to_gb_static 已在 lavaRuntime/utf8gb.c 中定义
 */

#include "platform.h"

#ifdef _WIN32

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

/* Windows 没有 ssize_t 类型，需要定义 */
#ifndef _SSIZE_T_DEFINED
typedef SSIZE_T ssize_t;
#define _SSIZE_T_DEFINED
#endif

/*
 * GetModuleFileName_Wrap - 获取当前可执行文件的完整路径
 *
 * Windows 原生 API 包装
 *
 * 参数:
 *   buffer - 输出缓冲区
 *   size   - 缓冲区大小
 *
 * 返回:
 *   成功返回 buffer，失败返回 NULL
 */
char* GetModuleFileName_Wrap(char* buffer, size_t size)
{
    DWORD len;
    
    if (buffer == NULL || size == 0) {
        return NULL;
    }

    len = GetModuleFileNameA(NULL, buffer, (DWORD)size);
    if (len > 0 && len < size) {
        return buffer;
    }

    return NULL;
}

/*
 * stpcpy - 复制字符串并返回末尾指针
 *
 * Windows 某些版本没有此函数，提供兼容实现
 *
 * 参数:
 *   dest - 目标缓冲区
 *   src  - 源字符串
 *
 * 返回:
 *   指向目标字符串末尾的指针
 */
char* stpcpy(char* dest, const char* src)
{
    size_t len = strlen(src);
    memcpy(dest, src, len + 1);
    return dest + len;
}

/*
 * readlink - 读取符号链接（Windows 模拟实现）
 *
 * Windows 不支持符号链接，此函数仅用于兼容
 *
 * 参数:
 *   path   - 路径（未使用）
 *   buf    - 输出缓冲区
 *   bufsize - 缓冲区大小
 *
 * 返回:
 *   -1（Windows 不支持）
 */
ssize_t readlink(const char* path, char* buf, size_t bufsize)
{
    /* Windows 不支持 readlink，使用 GetModuleFileName 替代 */
    (void)path; /* 未使用参数 */
    
    if (buf == NULL || bufsize == 0) {
        return -1;
    }
    
    return GetModuleFileName_Wrap(buf, bufsize) ? (ssize_t)strlen(buf) : -1;
}

/*
 * __errno - errno 访问（Windows 兼容）
 *
 * 返回:
 *   errno 的指针
 */
int* __errno(void)
{
    /* Windows 使用 errno 宏或 _errno() 函数 */
    /* 在 MinGW 中，直接使用 &errno 即可 */
    return &errno;
}

#endif /* _WIN32 */
