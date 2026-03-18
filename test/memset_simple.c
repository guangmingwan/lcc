#encoding utf8

/* 最简单 memset 测试 */
int main() {
    char buf[10];
    memset(buf, 65, 5);
    printf("%s\n", buf);
    getchar();
    return 0;
}
