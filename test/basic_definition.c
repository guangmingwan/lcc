#encoding utf8

#define MAX 100
#define A 1+2
int main() {
    // 测试注释
    int a = MAX;
    printf("a = %d\n", a);
    {
        int b = A;
        printf("b = %d\n", b);
    }
    getchar();
    return 0;
}