/* Native 编译全面测试 - 所有非 GUI 指令 */

int g_a;
int g_b;

int main()
{
    int a;
    int b;
    int c;
    int i;
    int sum;
    int result;
    
    /* 算术运算测试 */
    a = 100;
    b = 50;
    
    c = a + b;
    if (c != 150) return 1;
    
    c = a - b;
    if (c != 50) return 2;
    
    c = a * 2;
    if (c != 200) return 3;
    
    c = a / 4;
    if (c != 25) return 4;
    
    c = a % 7;
    if (c != 2) return 5;
    
    /* 位运算测试 */
    a = 15;
    b = 85;
    
    c = a & b;
    if (c != 5) return 6;
    
    c = a | b;
    if (c != 95) return 7;
    
    c = a ^ b;
    if (c != 90) return 8;
    
    c = a << 2;
    if (c != 60) return 9;
    
    c = b >> 2;
    if (c != 21) return 10;
    
    /* 逻辑运算测试 */
    a = 5;
    b = 0;
    
    c = (a && b);
    if (c != 0) return 11;
    
    c = (a && 1);
    if (c != 1) return 12;
    
    c = (a || b);
    if (c != 1) return 13;
    
    c = !a;
    if (c != 0) return 14;
    
    c = !b;
    if (c != 1) return 15;
    
    /* 比较运算测试 */
    a = 10;
    b = 5;
    
    c = (a == b);
    if (c != 0) return 16;
    
    c = (a == 10);
    if (c != 1) return 17;
    
    c = (a != b);
    if (c != 1) return 18;
    
    c = (a > b);
    if (c != 1) return 19;
    
    c = (b > a);
    if (c != 0) return 20;
    
    c = (a < b);
    if (c != 0) return 21;
    
    c = (b < a);
    if (c != 1) return 22;
    
    c = (a >= b);
    if (c != 1) return 23;
    
    c = (a >= 10);
    if (c != 1) return 24;
    
    c = (b <= a);
    if (c != 1) return 25;
    
    c = (b <= 5);
    if (c != 1) return 26;
    
    /* 快速运算测试 */
    a = 100;
    
    c = a + 1;
    if (c != 101) return 27;
    
    c = a - 1;
    if (c != 99) return 28;
    
    c = a * 2;
    if (c != 200) return 29;
    
    c = a / 4;
    if (c != 25) return 30;
    
    c = a % 7;
    if (c != 2) return 31;
    
    c = 15 << 3;
    if (c != 120) return 32;
    
    c = 100 >> 2;
    if (c != 25) return 33;
    
    /* 快速比较测试 */
    a = 50;
    
    c = (a == 50);
    if (c != 1) return 34;
    
    c = (a == 51);
    if (c != 0) return 35;
    
    c = (a != 50);
    if (c != 0) return 36;
    
    c = (a != 51);
    if (c != 1) return 37;
    
    c = (a > 40);
    if (c != 1) return 38;
    
    c = (a > 50);
    if (c != 0) return 39;
    
    c = (a < 60);
    if (c != 1) return 40;
    
    c = (a < 50);
    if (c != 0) return 41;
    
    c = (a >= 50);
    if (c != 1) return 42;
    
    c = (a <= 50);
    if (c != 1) return 43;
    
    /* 跳转指令测试 */
    a = 5;
    if (a == 5) {
        c = 100;
    } else {
        c = 200;
    }
    if (c != 100) return 44;
    
    if (a == 6) {
        c = 100;
    } else {
        c = 200;
    }
    if (c != 200) return 45;
    
    if (a != 5) {
        c = 100;
    } else {
        c = 200;
    }
    if (c != 200) return 46;
    
    /* 循环测试 */
    sum = 0;
    i = 1;
    while (i <= 10) {
        sum = sum + i;
        i = i + 1;
    }
    if (sum != 55) return 47;
    
    /* 嵌套循环 */
    sum = 0;
    i = 1;
    while (i <= 3) {
        int j;
        j = 1;
        while (j <= 3) {
            sum = sum + 1;
            j = j + 1;
        }
        i = i + 1;
    }
    if (sum != 9) return 48;
    
    /* 全局变量测试 */
    g_a = 100;
    g_b = 200;
    
    c = g_a + g_b;
    if (c != 300) return 49;
    
    g_a = g_b;
    if (g_a != 200) return 50;
    
    /* 三目运算符测试 */
    a = 10;
    b = 20;
    
    c = (a > b) ? 100 : 200;
    if (c != 200) return 51;
    
    c = (a < b) ? 100 : 200;
    if (c != 100) return 52;
    
    /* 复合赋值测试 */
    a = 10;
    
    a = a + 5;
    if (a != 15) return 53;
    
    a = a - 3;
    if (a != 12) return 54;
    
    a = a * 2;
    if (a != 24) return 55;
    
    a = a / 4;
    if (a != 6) return 56;
    
    a = a % 4;
    if (a != 2) return 57;
    
    /* 复杂表达式测试 */
    a = 2;
    b = 4;
    c = 1;
    
    result = a + b * c - 1;
    if (result != 5) return 58;
    
    result = (a + b) * (c - 1);
    if (result != 0) return 59;
    
    result = ((a + 1) * (b + 1)) + c;
    if (result != 16) return 60;
    
    /* 边界值测试 */
    a = 32767;
    if (a != 32767) return 61;
    
    a = 0;
    b = 0;
    c = a + b;
    if (c != 0) return 62;
    
    /* 所有测试通过 */
    return 255;
}
