#encoding utf8

// GUI绘图测试程序 - 覆盖所有绘图指令

// 简单的笑脸位图数据 (16x16)
char smiley[] = {
    0x00, 0x00,  // ....
    0x7F, 0xFE,  // .######.
    0x81, 0x02,  // #......#
    0x81, 0x02,  // #......#
    0x85, 0x42,  // #..#..#.
    0x85, 0x42,  // #..#..#.
    0x81, 0x02,  // #......#
    0x81, 0x02,  // #......#
    0x81, 0x02,  // #......#
    0x85, 0x42,  // #..#..#.
    0x8A, 0x82,  // #.#..#..
    0x8A, 0x82,  // #.#..#..
    0x52, 0x44,  // .#..#.#.
    0x3C, 0x3C,  // .####.#.
    0x00, 0x00,  // ........
    0x00, 0x00   // ........
};

void main() {
    int i, x, y;

    // 1. 清屏
    ClearScreen();

    // 2. 画点 Point(x, y, color)
    for (i = 0; i < 40; i++) {
        Point(10 + i * 2, 10, 0);
    }

    // 3. 画线 Line(x1, y1, x2, y2, color)
    Line(10, 20, 90, 20, 0);
    Line(10, 20, 10, 50, 0);
    Line(10, 50, 90, 20, 0);

    // 4. 画矩形 Box(x1, y1, x2, y2, mode, color)
    Box(100, 10, 160, 40, 0, 0);

    // 5. 画圆 Circle(x, y, r, reserved, color)
    Circle(35, 80, 20, 0, 0);
    Circle(80, 80, 25, 0, 0);

    // 6. WriteBlock 测试
    WriteBlock(115, 55, 16, 16, 1, smiley);

    // 7. 文本输出 TextOut(x, y, str, mode)
    TextOut(10, 110, "TextOut Test:", 0);
    TextOut(10, 125, "Hello LAV!", 0);
    TextOut(110, 80, "WriteBlock OK", 0);

    // 刷新屏幕
    Refresh();

    printf("GUI Test Complete.\n");
}
