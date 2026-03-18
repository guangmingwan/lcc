// 测试 enum（无初始值）
enum {
    VALUE_A,
    VALUE_B,
    VALUE_C
};

int main() {
    int a;
    a = VALUE_A;
    printf("VALUE_A = %d\n", a);
    a = VALUE_B;
    printf("VALUE_B = %d\n", a);
    a = VALUE_C;
    printf("VALUE_C = %d\n", a);
    getchar();
    return 0;
}
