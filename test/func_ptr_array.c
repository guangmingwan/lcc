#encoding utf8
//#include <stdio.h>
/* 定义4个函数，参数为 char* str 和 int n */
void func1(char *str, int n) {
    printf("f1: %s, %d\n", str, n);
}

void func2(char *str, int n) {
    printf("f2: %s, %d\n", str, n);
}

void func3(char *str, int n) {
    printf("f3: %s, %d\n", str, n);
}

void func4(char *str, int n) {
    printf("f4: %s, %d\n", str, n);
}
void* func_array[4] = {func1, func2, func3, func4};
int main(void) {
    /* 定义函数指针数组，存储4个函数指针 */
    
    int i;
    int n;
    char *msg;

    
    msg = "hello";
    
    printf("循环调用4个函数:\n");
    for (i = 0; i < 3000; i++) {
        n = i%3;
        func_array[n]("hello world", i);  /* 传递参数调用 */
    
    }
    getchar();    
    return 0;
}
