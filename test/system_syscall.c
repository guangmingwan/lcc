#encoding utf8
struct TIME
{
    int year;
    char month;
    char day;
    char hour;
    char minute;
    char second;
    char week;
};
/* 系统函数测试 */
void main()
{
    char c;
    int tick;
    
    struct TIME timebuf;
    SetScreen(0);
    
    /* 测试 Delay */
    printf("=== Delay 测试 ===\n");
    printf("延时500ms...\n");
    Delay(500);
    printf("完成!\n");
    
    /* 测试 Getms */
    printf("\n=== Getms 测试 ===\n");
    tick = Getms();
    printf("tick=%d\n", tick);
    
    /* 测试 GetTime */
    printf("\n=== GetTime 测试 ===\n");
    GetTime(timebuf);
    printf("当前时间: %02d:%02d:%02d\n", timebuf.hour, timebuf.minute, timebuf.second);
    
    /* 测试 Inkey */
    printf("\n=== Inkey 测试 ===\n");
    printf("5秒内检测按键...\n");
    c = 0;
    for (tick = 0; tick < 50; tick++) {
        Delay(100);
        c = Inkey();
        if (c) {
            printf("检测到按键: %d\n", c);
            break;
        }
    }
    if (!c) {
        printf("未检测到按键\n");
    }
    
}
