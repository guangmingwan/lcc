// 测试 enum（单个成员有初始值）
enum {
    VALUE_A = 1
};

int main() {
    int a;
    a = VALUE_A;
    printf("VALUE_A = %d\n", a);
    getchar();
    return 0;
}
