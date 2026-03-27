#encoding utf8

// 测试各种指针数组初始化
char *names[] = {
    "alice",
    "bob",
    "charlie"
};
char *single = "hello";
char buffer[] = "world";
int main() {
    printf("%s\n", names[0]);
    printf("%s\n", single);
    printf("%s\n", buffer);
    return 0;
}
