#encoding utf8

/* 全局变量 */
int counter = 100;

/* 测试局部变量遮蔽全局变量 */
void test_local_shadow() {
    int counter;
    counter = 999;
    printf("局部变量 counter = %d (应为 999)\n", counter);
}

void main() {
    SetScreen(0);
    
    printf("===== 局部变量遮蔽全局变量测试 =====\n");
    printf("全局变量 counter = %d\n\n", counter);
    
    test_local_shadow();
    
    printf("\n调用后全局变量 counter = %d (应为 100)\n", counter);
    
    if (counter == 100) {
        printf("\n测试通过：局部变量正确遮蔽全局变量\n");
    } else {
        printf("\n测试失败：全局变量被修改为 %d\n", counter);
    }
    
    getchar();
}
