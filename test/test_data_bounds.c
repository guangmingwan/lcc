// Test data segment bounds error
// Access memory beyond the data segment with very large address

int read_bad_addr() {
    int *ptr;
    ptr = (int*)0xFFFF0000;  // Very large address, way beyond any segment
    return *ptr;  // This should cause data_read error
}

int main() {
    int result;
    result = read_bad_addr();
    printf("Result: %d\n", result);
    return 0;
}
