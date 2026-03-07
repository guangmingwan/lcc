// switch 指令测试用例 - 简化版

int main()
{
    int i = 2;
    int result = 0;
    
    // 基本 switch 测试
    switch (i) {
    case 1:
        result = 100;
        break;
    case 2:
        result = 200;
        break;
    case 3:
        result = 300;
        break;
    default:
        result = -1;
    }
    
    printf("switch result = %d\n", result);
    
    return 0;
}
