// 指针解引用测试
int main()
{
    int a = 10;
    int *p = &a;

    // 解引用赋值
    *p = 20;
    if (a == 20) {
        printf("pointer deref ok\n");
    }

    // 指针运算
    int arr[5];
    arr[0] = 100;
    arr[1] = 200;
    p = arr;
    if (*p == 100 && p[1] == 200) {
        printf("pointer arith ok\n");
    }

    getchar();
    return 0;
}
