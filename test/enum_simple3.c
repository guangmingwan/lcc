// 测试 enum - 无初始值

enum {
    VALUE_A,
    VALUE_B
};

int main() {
    int a,b;
    a = VALUE_A;
    b = VALUE_B;
    printf("VALUE_A = %d\n", a);
    printf("VALUE_B = %d\n", b);
    getchar();
    return 0;
}
