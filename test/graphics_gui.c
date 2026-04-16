#include "lava_rt_bridge.h"
// #encoding utf8

// GUI 绘图测试程序 - 覆盖所有绘图指令 (160x100 屏幕)

// 简单的笑脸位图数据 (16x16)
char smiley[] = {
    0x00, 0x00, // ....
    0x7F, 0xFE, // .######.
    0x81, 0x02, // #......#
    0x81, 0x02, // #......#
    0x85, 0x42, // #..#..#.
    0x85, 0x42, // #..#..#.
    0x81, 0x02, // #......#
    0x81, 0x02, // #......#
    0x81, 0x02, // #......#
    0x85, 0x42, // #..#..#.
    0x8A, 0x82, // #.#..#..
    0x8A, 0x82, // #.#..#..
    0x52, 0x44, // .#..#.#.
    0x3C, 0x3C, // .####.#.
    0x00, 0x00, // ........
    0x00, 0x00  // ........
};

int main() {
  int i, x, y;
  LavaRuntime *rt;
  VDC *screen;
  /* 初始化运行时环境 */
  rt = lrt_create(160, 100, NULL);

  printf("Runtime created: 160x100\n");

  screen = lrt_get_screen(rt);
  if (!screen) {
      fprintf(stderr, "Failed to get screen VDC\n");
      lrt_destroy(rt);
      return 1;
  }

  // 1. 清屏
  ClearScreen();

  // 2. 画点 Point(x, y, color) - 160x100
  for (i = 0; i < 30; i++) {
    Point(10 + i * 2, 10, 0);
  }

  // 3. 画线 Line(x1, y1, x2, y2, color) - 160x100
  Line(10, 20, 80, 20, 0);
  Line(10, 20, 10, 50, 0);
  Line(10, 50, 80, 20, 0);

  // 4. 画矩形 Box(x1, y1, x2, y2, mode, color) - 160x100
  Box(90, 10, 150, 35, 0, 0);

  // 5. 画圆 Circle(x, y, r, reserved, color) - 160x100
  Circle(30, 65, 15, 0, 0);
  Circle(70, 65, 18, 0, 0);

  // 6. WriteBlock 测试 - 160x100
  WriteBlock(100, 45, 16, 16, 1, smiley);

  // 7. 文本输出 TextOut(x, y, str, mode) - 160x100
  TextOut(10, 85, "TextOut:", 0);
  TextOut(90, 85, "OK", 0);

  // 刷新屏幕
  Refresh();

  printf("GUI Test Complete.\n");
  getchar();
}
