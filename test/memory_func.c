#encoding utf8

/* 内存函数测试 */
char src[] = "Hello, World!";
char dst[50];

void main()
{
    int crc;
    
    SetScreen(0);
    
    /* 测试 memcpy */
    printf("=== memcpy 测试 ===\n");
    memcpy(dst, src, strlen(src) + 1);
    printf("memcpy结果: %s\n", dst);
    
    /* 测试 memset */
    printf("\n=== memset 测试 ===\n");
    memset(dst, 'X', 5);
    dst[5] = 0;
    printf("memset结果: %s\n", dst);
    
    /* 测试 memmove */
    printf("\n=== memmove 测试 ===\n");
    strcpy(dst, "ABCDEFGHIJ");
    memmove(dst + 2, dst, 5);
    printf("memmove结果: %s\n", dst);
    
    /* 测试 Crc16 */
    printf("\n=== Crc16 测试 ===\n");
    crc = Crc16(src, strlen(src));
    printf("Crc16(\"%s\")=%d\n", src, crc);
    
    printf("\n请按任意键继续...");
    getchar();
}
