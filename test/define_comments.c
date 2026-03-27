#encoding utf8

// 测试 #define 后面接各种注释的语法

// 1. #define 后面接 /**/ 注释
#define MACRO1 100  /**/

// 2. #define 后面接 // 注释
#define MACRO2 200  // 这是注释

// 3. #define 后面接 /* 多行注释 */
#define MACRO3 300  /* 这是多行注释 */

// 4. #define 后面同时接 /**/ 和 //
#define MACRO4 400  /**/  // 这也是注释

// 5. #define 后面没有注释（正常情况）
#define MACRO5 500

// 6. #define 宏值后面接注释
#define MACRO6 600  /**/

// 7. 带参数的宏，后面接注释
#define ADD(a, b) ((a) + (b))  // 加法宏

// 8. 带参数的宏，后面接 /**/
#define SUB(a, b) ((a) - (b))  /**/

// 9. 空宏定义，后面接注释
#define EMPTY_MACRO  /**/

// 10. 空宏定义，后面接 //
#define EMPTY_MACRO2  // 空宏

// 11. #define 紧跟注释，值在下一行（测试边界情况）
#define MACRO7 /**/ 700

int main() {
    int a = MACRO1 + MACRO2 + MACRO3 + MACRO4 + MACRO5 + MACRO6 + MACRO7;
    int b = ADD(10, 20);
    int c = SUB(50, 15);
    
    // 预期结果：
    // a = 100+200+300+400+500+600+700 = 2800
    // b = 30
    // c = 35
    
    printf("a + b + c = %d\n", a+b+c);
}
