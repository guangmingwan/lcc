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
    for (i = 0; i < 50; i++) {
        Point(10 + i * 2, 10, 0);
    }
    
    // 3. 画线 Line(x1, y1, x2, y2, color)
    Line(10, 20, 110, 20, 0);
    Line(10, 20, 10, 60, 0);
    Line(10, 60, 110, 20, 0);
    
    // 4. 画矩形 Box(x1, y1, x2, y2, mode, color)
    Box(120, 10, 200, 50, 0, 0);
    Box(210, 10, 290, 50, 1, 0);
    
    // 5. 画圆 Circle(x, y, r, reserved, color)
    Circle(40, 100, 25, 0, 0);
    Circle(100, 100, 30, 0, 0);
    
    // 6. WriteBlock 测试
    WriteBlock(140, 70, 16, 16, 1, smiley);
    
    // 7. 文本输出 TextOut(x, y, str, mode)
    TextOut(10, 140, "TextOut Test:", 0);
    TextOut(10, 155, "Hello LAV!", 0);
    TextOut(170, 90, "WriteBlock OK", 0);
    
    // 刷新屏幕
    Refresh();
    
    printf("GUI Test Complete.\n");
}