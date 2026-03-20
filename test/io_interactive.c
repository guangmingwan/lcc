#encoding utf8

/* 交互式输入测试 */

void main()
{
    char name[32];
    int i;
    int c;
    
    printf("请输入你的名字: ");
    
    /* 逐字符读取输入 */
    i = 0;
    while (i < 30) {
        c = getchar();
        if (c == '\n' || c == '\r' || c < 0) {
            break;
        }
        name[i] = c;
        i++;
    }
    name[i] = '\0';
    
    printf("\n你好, %s!\n", name);
}
