// Test deep call chain with error at the end

int level5() {
    int x = 10;
    int y = 0;
    return x / y;  // Error here
}

int level4() {
    return level5();
}

int level3() {
    return level4();
}

int level2() {
    return level3();
}

int level1() {
    return level2();
}

int main() {
    int result = level1();
    printf("Result: %d\n", result);
    return 0;
}
