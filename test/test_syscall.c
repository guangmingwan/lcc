/* 测试系统调用 */
int main() {
    char buf[20];
    char *src = "Hello";
    int len;
    
    /* 测试 memset */
    memset(buf, 0, 20);
    printf("memset done\n");
    
    /* 测试 memcpy */
    memcpy(buf, src, 6);
    printf("memcpy: %s\n", buf);
    
    /* 测试 strlen */
    len = strlen(src);
    printf("strlen: %d\n", len);
    
    /* 测试 strcpy */
    memset(buf, 0, 20);
    strcpy(buf, src);
    printf("strcpy: %s\n", buf);
    
    /* 测试 abs */
    printf("abs(-50)=%d\n", abs(-50));
    
    /* 测试 rand */
    printf("rand: %d\n", rand());
    
    /* 测试 Delay */
    printf("before delay\n");
    Delay(100);
    printf("after delay\n");
    
    return 0;
}
