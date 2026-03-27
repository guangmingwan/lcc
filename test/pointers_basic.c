#encoding utf8

/* 指针测试 */
void main()
{
    int a, b;
    long p;
    addr q;
    int *pp;
    
    SetScreen(0);
    
    printf("=== 指针测试 ===\n");
    
    a = 12345;
    printf("a = %d\n", a);
    
    /* 取地址 */
    p = &a;
    printf("&a = 0x%x\n", p);
    
    /* 通过指针取值 */
    b = (int *)p;
    pp = &a;
    printf("(int *)p = %d\n", *pp);
    
    /* addr 类型 */
    q = &a;
    printf("addr: 0x%x\n", q);
    
    /* char指针简写 */
    a = 0x41424344;  /* 'ABCD' */
    q = &a;
    printf("*q = %c (0x%x)\n", *q, *q);
    
}
