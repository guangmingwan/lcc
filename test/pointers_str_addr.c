#encoding utf8

/* 测试数组地址传递 */

void main()
{
    char str[32];
    
    str[0] = 'H';
    str[1] = 'i';
    str[2] = '\0';
    
    /* 直接打印数组元素 - 正常 */
    printf("str[0]=%c, str[1]=%c\n", str[0], str[1]);
    
    /* 用数组名打印 */
    printf("用str打印字符串: %s\n", str);
}