#encoding utf8

/* 文件函数测试 */
void main()
{
    char fp;
    char buf[100];
    int n;
    long pos;
    
    SetScreen(0);
    
    /* 测试 fopen/fwrite/fread/fclose */
    printf("=== 文件操作测试 ===\n");
    
    fp = fopen("/tmp/lav_test.dat", "w+");
    if (fp == 0) {
        printf("创建文件失败!\n");
        printf("请按任意键继续...");
        getchar();
        return;
    }
    
    printf("文件创建成功, fp=%d\n", fp);
    
    /* 写入数据 */
    strcpy(buf, "Hello, LavaX File Test!");
    n = fwrite(buf, 1, strlen(buf) + 1, fp);
    printf("写入 %d 字节\n", n);
    
    /* 测试 ftell */
    pos = ftell(fp);
    printf("当前位置: %d\n", pos);
    
    /* 测试 rewind */
    rewind(fp);
    pos = ftell(fp);
    printf("rewind后位置: %d\n", pos);
    
    /* 读取数据 */
    memset(buf, 0, 100);
    n = fread(buf, 1, 50, fp);
    printf("读取 %d 字节: %s\n", n, buf);
    
    /* 测试 fseek */
    fseek(fp, 0, 0);
    pos = ftell(fp);
    printf("fseek后位置: %d\n", pos);
    
    fclose(fp);
    printf("文件关闭\n");
    
    /* 测试 DeleteFile */
    printf("\n删除测试文件...\n");
    if (DeleteFile("/tmp/lav_test.dat")) {
        printf("删除成功!\n");
    } else {
        printf("删除失败!\n");
    }
    
    printf("\n请按任意键继续...");
    getchar();
}
