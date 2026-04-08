// Test modulo by zero error

int compute(int a, int b) {
    return a % b;
}

int main() {
    int result = compute(100, 0);  // Modulo by zero
    printf("Result: %d\n", result);
    return 0;
}
