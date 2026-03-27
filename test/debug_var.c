#encoding utf8

typedef struct {
    int x;
    int y;
} Point;

int global_var;  // 全局变量

void test_point(Point p) {
    printf("p.x = %d\n", p.x);  // p 是结构体参数
}

int main() {
    Point pt;  // 局部变量
    pt.x = 100;
    pt.y = 200;
    test_point(pt);
    return 0;
}
