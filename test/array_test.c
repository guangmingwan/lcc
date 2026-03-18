#encoding utf8

/* 字符数组赋值和读取测试 */

void main()
{
    char name[32];
    int i;
    
    printf("=== 字符数组测试 ===\n");
    
    /* 手动赋值 */
    name[0] = 'H';
    name[1] = 'i';
    name[2] = '\0';
    
    printf("手动赋值后: %s\n", name);
    printf("name[0]=%c (ASCII %d)\n", name[0], name[0]);
    printf("name[1]=%c (ASCII %d)\n", name[1], name[1]);
    printf("name[2]=%c (ASCII %d)\n", name[2], name[2]);
    
    /* 循环赋值 */
    for (i = 0; i < 5; i++) {
        name[i] = 'A' + i;
    }
    name[5] = '\0';
    
    printf("\n循环赋值后: %s\n", name);
    for (i = 0; i < 6; i++) {
        printf("name[%d]=%c (ASCII %d)\n", i, name[i], name[i]);
    }
    
    /* strcpy 测试 */
    strcpy(name, "Hello");
    printf("\nstrcpy后: %s\n", name);
    for (i = 0; i < 6; i++) {
        printf("name[%d]=%c (ASCII %d)\n", i, name[i], name[i]);
    }
}