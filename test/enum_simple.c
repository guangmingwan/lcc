#encoding utf8
// 简单测试 enum

enum {
    VALUE_A = 0,
    VALUE_B
};

int main() {
    int a,b;
    a = VALUE_A;
    b = VALUE_B;
    printf("VALUE_A = %d, VALUE_A = %d\n", a,b);
    getchar();
    return 0;
}
