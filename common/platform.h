#ifndef PLATFORM_H
#define PLATFORM_H

/* 统一 MAX_PATH 定义 */
#ifndef MAX_PATH
#define MAX_PATH 260
#endif

#ifdef _WIN32
    /* Windows 平台 */
    #include <windows.h>
    #include <stdio.h>
    #define PATH_SEP '\\'

    /* Windows: printf 字符串转码为 GBK */
    int utf8_to_gb(char* utf8, char* gb);
    char* utf8_to_gb_static(const char* utf8_str);
    #define printf(fmt, ...) printf(utf8_to_gb_static(fmt), ##__VA_ARGS__)
    
    /* Windows: fprintf stderr 也转码为 GBK */
    #define eprintf(fmt, ...) fprintf(stderr, utf8_to_gb_static(fmt), ##__VA_ARGS__)
    
    /* Windows 版 GetModuleFileName
     * 获取当前可执行文件的完整路径
     * 参数：buffer - 输出缓冲区，size - 缓冲区大小
     * 返回：成功返回 buffer，失败返回 NULL
     */
    char* GetModuleFileName_Wrap(char* buffer, size_t size);
    #define GetModuleFileName(buf, sz) GetModuleFileName_Wrap(buf, sz)
#else
    /* POSIX/Linux 平台 */
    #define PATH_SEP '/'

    #include <limits.h>
    #include <unistd.h>
    #include <string.h>
    #include <stdio.h>
    #include <stdlib.h>
    
    /* Linux 不需要转码 */
    #define eprintf(fmt, ...) fprintf(stderr, fmt, ##__VA_ARGS__)

    /* POSIX 版 GetModuleFileName
     * 获取当前可执行文件的完整路径
     * 参数：buffer - 输出缓冲区，size - 缓冲区大小
     * 返回：成功返回 buffer，失败返回 NULL
     */
    char* GetModuleFileName(char* buffer, size_t size);
#endif

/* 跨平台路径分隔符字符串 */
#ifdef _WIN32
    #define PATH_SEP_STR "\\"
#else
    #define PATH_SEP_STR "/"
#endif

#endif /* PLATFORM_H */
