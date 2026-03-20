#encoding utf8

/* 测试 memset */
void test_memset() {
    char buf[20];
    int i;
    for (i = 0; i < 20; i++) buf[i] = 0;
    memset(buf, 65, 10);
    buf[10] = 0;
    printf("test_memset: %s\n", buf);
}

int main() {
    test_memset();
    getchar();
    return 0;
}
