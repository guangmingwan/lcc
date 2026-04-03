#encoding utf8

// 中文数字（二维数组，第一维不指定大小）

char black_piece_names[][4] = {"?", "車", "馬", "象", "士", "将", "砲", "卒"};
char cn_nums[][4] = {"一", "二", "三", "四", "五", "六", "七", "八", "九"};
void main()
{
    int i=6;
    // 测试二维字符数组
    printf("=== 测试中文二维字符数组 ===\n");
    printf("cn_nums[0]=%s\n", cn_nums[0]);
    printf("cn_nums[1]=%s\n", cn_nums[1]);
    printf("cn_nums[2]=%s\n", cn_nums[2]);
    getchar();
    printf("cn_nums[3]=%s\n", cn_nums[3]);
    printf("cn_nums[4]=%s\n", cn_nums[4]);
    printf("cn_nums[5]=%s\n", cn_nums[5]);
    printf("cn_nums[6]=%s\n", cn_nums[6]);
    getchar();
    printf("cn_nums[7]=%s\n", cn_nums[7]);
    printf("cn_nums[8]=%s\n", cn_nums[8]);
    
    // 测试单个中文字符串指针
    printf("\n=== 测试单个中文字符串 ===\n");
    char* test1;
    char* test2;
    test1 = "一";
    getchar();
    test2 = "九";
    printf("test1=%s\n", test1);
    printf("test2=%s\n", test2);
    
    // 测试一维字符数组
    printf("\n=== 测试一维字符数组 ===\n");
    getchar();
    char test3[4];
    test3[0] = 0xD2; test3[1] = 0xBB; test3[2] = 0; test3[3] = 0;
    printf("test3=%s\n", test3);
    printf("pao = %s\n", black_piece_names[0]);
    printf("pao = %s\n", black_piece_names[1]);
    printf("pao = %s\n", black_piece_names[2]);
    
    getchar();
    printf("pao = %s\n", black_piece_names[3]);
    printf("pao = %s\n", black_piece_names[4]);
    printf("pao = %s\n", black_piece_names[5]);
    printf("pao = %s\n", black_piece_names[6]);
    getchar();
    printf("pao = %s\n", black_piece_names[7]);

    printf("pao = %s\n", "馬");
    printf("\n=== 测试完毕 ===\n");
}
