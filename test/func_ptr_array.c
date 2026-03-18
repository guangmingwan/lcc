#encoding utf8

/* 定义4个函数，参数为 char* str 和 int n */
void func1(char *str, int n) {
    printf("函数1: str=%s, n=%d\n", str, n);
}

void func2(char *str, int n) {
    printf("函数2: str=%s, n=%d\n", str, n);
}

void func3(char *str, int n) {
    printf("函数3: str=%s, n=%d\n", str, n);
}

void func4(char *str, int n) {
    printf("函数4: str=%s, n=%d\n", str, n);
}

int main(void) {
    /* 定义函数指针数组，存储4个函数指针 */
    void (*func_array[4])(char*, int) = {func1, func2, func3, func4};
    
    int i;
    char *msg = "hello";
    
    printf("循环调用4个函数:\n");
    for (i = 0; i < 4; i++) {
        func_array[i](msg, i);  /* 传递参数调用 */
    }
    
    return 0;
}
