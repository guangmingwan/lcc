// Test backtrace with function call chain
// Compile with: lc -g test_backtrace.c -o test_backtrace.lav

void crash(int x) {
    int a;
    a = 1 / x;  // Divide by zero if x==0
}

void test() {
    crash(0);  // Line 9
}

int main() {
    test();   // Line 13
    return 0;
}
