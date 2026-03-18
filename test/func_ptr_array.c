//#include <stdio.h>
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
    void (*func_array[4])(char*, int);
    int i;
    char *msg;

    func_array[0] = func1;
    func_array[1] = func2;
    func_array[2] = func3;
    func_array[3] = func4;
    
    msg = "hello";
    
    printf("循环调用4个函数:\n");
    for (i = 0; i < 4; i++) {
        func_array[i](msg, i);  /* 传递参数调用 */
    }
    getchar();    
    return 0;
}
