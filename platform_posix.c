/*
 * platform_posix.c - POSIX/Linux 平台实现
 * 
 * 提供与 Windows API 兼容的函数实现
 */

#include "platform.h"

#ifndef _WIN32

/*
 * GetModuleFileName - 获取当前可执行文件的完整路径
 * 
 * 在 Linux 上通过 /proc/self/exe 符号链接获取
 * 
 * 参数:
 *   buffer - 输出缓冲区
 *   size   - 缓冲区大小
 * 
 * 返回:
 *   成功返回 buffer，失败返回 NULL
 */
char* GetModuleFileName(char* buffer, size_t size)
{
    if (buffer == NULL || size == 0) {
        return NULL;
    }
    
    /* Linux: 通过 /proc/self/exe 获取可执行文件路径 */
    ssize_t len = readlink("/proc/self/exe", buffer, size - 1);
    if (len != -1) {
        buffer[len] = '\0';
        return buffer;
    }
    
    /* 如果 /proc/self/exe 不可用，尝试其他方法 */
    #ifdef __linux__
    /* 某些嵌入式系统可能没有 /proc */
    #endif
    
    return NULL;
}

#endif /* _WIN32 */
