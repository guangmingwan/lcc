// 隐式除零测试 - backtrace 功能验证
// 除数来自函数返回值，静态无法判断为零

int get_value() {
    int x = 3;
    x = x - 3;
    return x;
}

int compute(int a, int b) {
    return a / b;
}

int middle() {
    int d = get_value();
    return compute(100, d);
}

int main() {
    middle();
    return 0;
}
