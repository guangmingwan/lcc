#encoding utf8

/* 字符串函数测试 */
char s1[] = "Hello";
char s2[] = "World";
void main()
{
    char buf[50];
    addr p;
    int len, cmp;
    
    SetScreen(0);
    
    /* 测试 strlen */
    printf("=== strlen 测试 ===\n");
    printf("strlen(\"%s\")=%d\n", s1, strlen(s1));
    printf("strlen(\"%s\")=%d\n", s2, strlen(s2));
    
    /* 测试 strcpy */
    printf("\n=== strcpy 测试 ===\n");
    strcpy(buf, s1);
    printf("strcpy结果: %s\n", buf);
    
    /* 测试 strcat */
    printf("\n=== strcat 测试 ===\n");
    strcat(buf, " ");
    strcat(buf, s2);
    printf("strcat结果: %s\n", buf);
    
    /* 测试 strcmp */
    printf("\n=== strcmp 测试 ===\n");
    cmp = strcmp("abc", "abc");
    printf("strcmp(\"abc\",\"abc\")=%d\n", cmp);
    cmp = strcmp("abc", "abd");
    printf("strcmp(\"abc\",\"abd\")=%d\n", cmp);
    cmp = strcmp("abd", "abc");
    printf("strcmp(\"abd\",\"abc\")=%d\n", cmp);
    
    /* 测试 strchr */
    printf("\n=== strchr 测试 ===\n");
    p = strchr(buf, 'W');
    if (p) {
        printf("strchr找到'W': %s\n", p);
    }
    
    /* 测试 strstr */
    printf("\n=== strstr 测试 ===\n");
    p = strstr(buf, "World");
    if (p) {
        printf("strstr找到: %s\n", p);
    }
    
    /* 测试 sprintf */
    printf("\n=== sprintf 测试 ===\n");
    sprintf(buf, "值=%d, 字符串=%s", 42, "test");
    printf("sprintf结果: %s\n", buf);
    
    printf("\n请按任意键继续...");
    getchar();
}
