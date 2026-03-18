// 简单测试 enum - 无 encoding

enum {
    VALUE_A = 0,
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
