void test_arr(int arr[]) {
    int i = 32768;
    printf("arr[0] = %d\n", arr[32768 * i]);
}

int main() {
    int a[5];
    a[0] = 100;
    a[1] = 200;
    test_arr(a);
    return 0;
}
