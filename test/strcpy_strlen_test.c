#encoding utf8

/* 测试 TK_STRCPY 和 TK_STRLEN 系统调用 */
int main()
{
    char dest[20];
    char *src = "Hello LavaX";
    int len;
    
    /* 测试 strlen */
    len = strlen(src);
    printf("strlen test: len=%d (expected 11)\n", len);
    
    /* 测试 strcpy */
    strcpy(dest, src);
    printf("strcpy test: dest=%s\n", dest);
    
    /* 测试复制后的长度 */
    len = strlen(dest);
    printf("dest len=%d (expected 11)\n", len);
    
    printf("Done\n");
    getchar();
    return 0;
}
