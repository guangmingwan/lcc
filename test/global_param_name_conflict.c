#encoding utf8

/* 全局变量 */
int value = 100;

/* 函数1：参数名与全局变量同名 */
void func1(int value) {
    printf("func1 内部: value=%d (应为传入的参数)\n", value);
    value = 111;
    printf("func1 修改后: value=%d\n", value);
}

/* 函数2：参数名与全局变量同名 */
void func2(int value) {
    printf("func2 内部: value=%d (应为传入的参数)\n", value);
    value = 222;
    printf("func2 修改后: value=%d\n", value);
}

void main() {
    SetScreen(0);
    
    printf("===== 全局变量与函数参数同名测试 =====\n");
    printf("全局变量 value = %d\n\n", value);
    
    printf("--- 调用 func1(1) ---\n");
    func1(1);
    printf("调用后全局变量 value = %d\n\n", value);
    
    printf("--- 调用 func2(2) ---\n");
    func2(2);
    printf("调用后全局变量 value = %d\n\n", value);
    
    printf("===== 结论 =====\n");
    if (value == 100) {
        printf("全局变量未被修改，参数作用域正确隔离\n");
    } else {
        printf("全局变量被修改为 %d，可能存在作用域问题\n", value);
    }
    
    getchar();
}