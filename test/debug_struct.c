#encoding utf8

typedef struct {
    int x;
    int y;
} Point;

void test_point(Point p) {
    addr pa;
    pa = &p;  // 获取 p 的地址（存储的地址）
    printf("pa = 0x%x\n", pa);
    printf("p.x addr = 0x%x\n", &p.x);
}

int main() {
    Point pt;
    pt.x = 100;
    pt.y = 200;
    printf("pt addr = 0x%x\n", &pt);
    test_point(pt);
    return 0;
}
