#encoding utf8

/* 数组地址测试 */

void main()
{
    char str[32];
    int i;
    
    printf("=== 数组地址测试 ===\n");
    
    /* 赋值 */
    str[0] = 'H';
    str[1] = 'i';
    str[2] = '\0';
    
    /* 打印数组内容 */
    printf("str[0]=%c, str[1]=%c, str[2]=%d\n", str[0], str[1], str[2]);
    
    /* %s 打印 */
    printf("用%%s打印str: %s\n", str);
    
    /* 逐字节打印前10个字节 */
    printf("内存内容:\n");
    for (i = 0; i < 3; i++) {
        printf("  str[%d]=%d (ASCII '%c')\n", i, str[i], str[i]);
    }
    getchar();
}
