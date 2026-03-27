#encoding utf8

// 位运算测试: AND, OR, XOR, NOT, 移位
void main()
{
    int a, b, c;

    SetScreen(1);
    printf("=== Bitwise Operations Test ===\n");

    // 按位与 AND
    a = 12;  // 0b1100
    b = 10;  // 0b1010
    c = a & b;
    printf("a=%d, b=%d, a&b=%d (expected 8)\n", a, b, c);

    // 按位或 OR
    c = a | b;
    printf("a=%d, b=%d, a|b=%d (expected 14)\n", a, b, c);

    // 按位异或 XOR
    c = a ^ b;
    printf("a=%d, b=%d, a^b=%d (expected 6)\n", a, b, c);

    // 按位取反 NOT
    a = 15;  // 0b1111
    c = ~a;
    printf("a=%d, ~a=%d\n", a, c);

    // 左移
    a = 3;  // 0b11
    c = a << 2;
    printf("a=%d, a<<2=%d (expected 12)\n", a, c);

    // 右移
    a = 12;  // 0b1100
    c = a >> 2;
    printf("a=%d, a>>2=%d (expected 3)\n", a, c);

    // 复合赋值
    a = 5;
    a &= 3;
    printf("5 &= 3, a=%d (expected 1)\n", a);

    a = 5;
    a |= 3;
    printf("5 |= 3, a=%d (expected 7)\n", a);

    a = 5;
    a ^= 3;
    printf("5 ^= 3, a=%d (expected 6)\n", a);
}
