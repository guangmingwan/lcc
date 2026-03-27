#encoding utf8

typedef struct {
    int x;
    int y;
} Point;

void test_point(Point p) {
    // 尝试通过指针方式访问
    addr pa;
    pa = p;  // p 应该是地址
    printf("pa = 0x%x\n", pa);
    printf("*pa = %d\n", *(int*)pa);  // 应该是 p.x = 100
}

int main() {
    Point pt;
    pt.x = 100;
    pt.y = 200;
    printf("&pt = 0x%x\n", &pt);
    test_point(pt);
    return 0;
}
