#encoding utf8

/* printf 测试 */

void main()
{
    char str[32];
    int a;
    
    printf("=== printf 测试 ===\n");
    
    /* 基本输出 */
    printf("Hello World\n");
    printf("整数: %d\n", 12345);
    printf("字符串: %s\n", "Test");
    printf("字符: %c\n", 'A');
    
    /* 数组赋值后打印 */
    str[0] = 'H';
    str[1] = 'i';
    str[2] = '\0';
    
    printf("str = %s\n", str);
    printf("str[0] = %c, str[1] = %c\n", str[0], str[1]);
    
    /* 整数变量 */
    a = 100;
    printf("a = %d\n", a);
    
    /* 多参数 */
    printf("多参数: %d, %d, %s\n", 1, 2, "three");
}