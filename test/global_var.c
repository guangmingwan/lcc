#encoding utf8

// 测试全局变量读取
int g_value = 5;

void main() {
    int x;
    x = g_value;
    printf("g_value = %d\n", x);
    getchar();
}
