#encoding utf8

typedef struct {
    int x;
    int y;
} Point;

void test_point(Point p) {
    int a;
    a = p.x;  // 单独访问成员
    printf("a = %d\n", a);
}

int main() {
    Point pt;
    pt.x = 100;
    pt.y = 200;
    test_point(pt);
    return 0;
}
