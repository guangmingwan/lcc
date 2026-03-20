#encoding utf8

/* 测试新实现的指令 - 完整版本 */

/* 测试 memset */
void test_memset() {
    char buf[20];
    int i;
    for (i = 0; i < 20; i++) buf[i] = 0;
    memset(buf, 65, 10);  /* 填充 10 个 'A' */
    buf[10] = 0;
    printf("test_memset: %s\n", buf);
}

/* 测试 memcpy */
void test_memcpy() {
    char dest[20];
    char *src = "Hello LavaX";
    int i;
    for (i = 0; i < 20; i++) dest[i] = 0;
    memcpy(dest, src, 12);
    printf("test_memcpy: %s\n", dest);
}

/* 测试 memmove */
void test_memmove() {
    char buf[20];
    char *src = "abcdefghij";
    int i;
    for (i = 0; i < 20; i++) buf[i] = 0;
    memcpy(buf, src, 10);
    memmove(buf + 2, buf, 8);  /* 向后移动 */
    buf[10] = 0;
    printf("test_memmove: %s\n", buf);
}

/* 测试 sprintf */
void test_sprintf() {
    char buf[50];
    int num = 123;
    char *fmt = "num=%d";
    sprintf(buf, fmt, num);
    printf("test_sprintf: %s\n", buf);
}

/* 测试 abs */
void test_abs() {
    int a = -50;
    int b = 30;
    int abs_a = abs(a);
    int abs_b = abs(b);
    printf("test_abs: abs(%d)=%d, abs(%d)=%d\n", a, abs_a, b, abs_b);
}

/* 测试 rand */
void test_rand() {
    int r1, r2;
    r1 = rand();
    r2 = rand();
    printf("test_rand: %d, %d\n", r1, r2);
}

/* 测试 strlen */
void test_strlen() {
    char *str = "Hello";
    int len = strlen(str);
    printf("test_strlen: len=%d\n", len);
}

/* 测试 strcpy */
void test_strcpy() {
    char dest[20];
    char *src = "LavaX Interpreter";
    strcpy(dest, src);
    printf("test_strcpy: %s\n", dest);
}

/* 测试 Delay */
void test_delay() {
    printf("test_delay: before\n");
    Delay(100);  /* 延时 100ms */
    printf("test_delay: after\n");
}

int main() {
    printf("=== 测试新实现的指令 ===\n\n");
    
    test_memset();
    test_memcpy();
    test_memmove();
    test_sprintf();
    test_abs();
    test_rand();
    test_strlen();
    test_strcpy();
    test_delay();
    
    printf("\n=== 测试完成 ===\n");
    getchar();
    return 0;
}
