typedef struct {
    int x;
    int y;
} Point;

void test_point(Point p) {
    printf("p.x = %d\n", p.x);
}

int main() {
    Point pt;
    pt.x = 100;
    pt.y = 200;
    test_point(pt);
    return 0;
}
