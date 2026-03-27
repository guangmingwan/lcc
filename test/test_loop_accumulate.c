#encoding utf8
// 测试：循环累加变量
// 验证 LavaX 的循环和变量累加是否正常

int g_values[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

void main() {
    int score;
    int i;
    
    printf("=== 循环累加测试 ===\n");
    
    score = 0;
    printf("初始 score = %d\n", score);
    
    for (i = 0; i < 10; i++) {
        score += g_values[i];
        printf("循环中 i=%d, g_values[i]=%d, score=%d\n", i, g_values[i], score);
    }
    
    printf("循环后 score = %d (期望 55)\n", score);
    
    if (score == 55) {
        printf("测试通过\n");
    } else {
        printf("测试失败\n");
    }
    
    exit(0);
}
