// Test divide by zero error with backtrace

int crash() {
    int a = 10;
    int b = 0;
    return a / b;  // Divide by zero
}

int test() {
    return crash();
}

int main() {
    test();
    getchar();
    return 0;
}
