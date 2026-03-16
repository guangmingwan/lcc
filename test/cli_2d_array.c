#encoding utf8

/* 二维数组测试 - 写入文件 */

void main()
{
    int arr[2][3];
    int i, j;
    int val;
    
    char str[3][10];
    char fp;
    
    arr[0][0] = 1;
    arr[0][1] = 2;
    arr[0][2] = 3;
    arr[1][0] = 4;
    arr[1][1] = 5;
    arr[1][2] = 6;
    
    strcpy(str[0], "Hello");
    strcpy(str[1], "World");
    strcpy(str[2], "LavaX");
    
    fp = fopen("log.txt", "w");
    if (fp == 0) {
        printf("Cannot open file\n");
        return;
    }
    
    fwrite("=== int 2D array ===\n", 1, 20, fp);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            val = arr[i][j];
            if (val == 1) fwrite("1 ", 1, 2, fp);
            else if (val == 2) fwrite("2 ", 1, 2, fp);
            else if (val == 3) fwrite("3 ", 1, 2, fp);
            else if (val == 4) fwrite("4 ", 1, 2, fp);
            else if (val == 5) fwrite("5 ", 1, 2, fp);
            else if (val == 6) fwrite("6 ", 1, 2, fp);
            else fwrite("? ", 1, 2, fp);
        }
        fwrite("\n", 1, 1, fp);
    }
    
    fwrite("\n=== string 2D array ===\n", 1, 23, fp);
    fwrite("str[0]=", 1, 7, fp);
    fwrite(str[0], 1, strlen(str[0]), fp);
    fwrite("\n", 1, 1, fp);
    fwrite("str[1]=", 1, 7, fp);
    fwrite(str[1], 1, strlen(str[1]), fp);
    fwrite("\n", 1, 1, fp);
    fwrite("str[2]=", 1, 7, fp);
    fwrite(str[2], 1, strlen(str[2]), fp);
    fwrite("\n", 1, 1, fp);
    
    fclose(fp);
    
    SetScreen(0);
    printf("Done! Check log.txt\n");
    getchar();
}
