void test_arr(int arr[]) {
    printf("arr[0] = %d\n", arr[0]);
}

int main() {
    int a[5];
    a[0] = 100;
    a[1] = 200;
    test_arr(a);
    return 0;
}
