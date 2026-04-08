// Test crash with backtrace
// This program intentionally causes a crash to test the debug symbol backtrace

void crash() {
    int arr[2];
    arr[0] = 1;
    arr[1] = 2;
    // Access out of bounds to trigger error
    arr[1000] = 999;  // This should crash
}

void test() {
    crash();
}

int main() {
    test();
    return 0;
}
