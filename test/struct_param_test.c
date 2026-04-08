#bigram
/*
 * 测试结构体作为函数参数
 */

struct Data {
    int x;
    int y;
};

void call_with_struct(struct Data &d, int a, int b) {
    /* 验证结构体参数和 int 参数是否正确传递 */
    if (d.x == 10 && d.y == 20 && a == 5 && b == 15) {
        /* 测试通过 */
        printf("Test passed\n");
        //return;
    }
    /* 测试失败，进入死循环（虚拟机中可观察） */
    getchar();
}

int main() {
    struct Data d;
    d.x = 10;
    d.y = 20;
    
    call_with_struct(d, 5, 15);
    printf("Test completed\n");
    return 0;
}
