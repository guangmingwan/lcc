/* 测试循环中数组访问 */
#encoding utf8
void main()
{
    int arr[3];
    int i;
    
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    
    printf("=== 循环数组测试 ===\n");
    
    for (i = 0; i < 3; i++) {
        printf("arr[%d]=%d\n", i, arr[i]);
    }
}
