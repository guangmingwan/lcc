/* Native 图形后端 smoke test：用于验证图形 opcode 能翻译成 lrt_* 调用 */

char block_data[16 * 16];
char palette[8] = {
    255, 0, 0, 0,
    0, 255, 0, 0
};

int main()
{
    int mode;
    int pixel;

    SetScreen(0);
    mode = SetGraphMode(4);
    SetBgColor(0);
    SetFgColor(3);
    ClearScreen();

    Point(4, 4, 1);
    Line(8, 8, 40, 8, 1);
    Box(10, 12, 36, 28, 0, 1);
    Block(40, 12, 70, 28, 1);
    Circle(24, 48, 10, 0, 1);
    Ellipse(64, 48, 12, 8, 1, 1);
    TextOut(2, 66, "native gfx", 0x81);
    GetBlock(0, 0, 16, 16, 1, block_data);
    WriteBlock(80, 8, 16, 16, 1, block_data);
    SetPalette(10, 2, palette);

    pixel = GetPoint(4, 4);
    Fade(8);
    Refresh();

    return mode + pixel;
}
