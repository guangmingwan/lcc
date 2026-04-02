#encoding utf8

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

// 包含 Line 的外层结构体，用于测试 xxx.line 传参
typedef struct {
    int id;
    Line line;
} Shape;

// 测试函数：接受 Line 结构体参数
void test_line(Line l) {
    printf("=== test_line function ===\n");
    printf("l.start.x = %d\n", l.start.x);
    printf("l.start.y = %d\n", l.start.y);
    printf("l.end.x = %d\n", l.end.x);
    printf("l.end.y = %d\n", l.end.y);
}

Point* get_point() {
    Point p;
    p.x = 1;
    p.y = 2;
    return &p;
}

int main() {
    Point p1;
    Point p2;
    addr p3;
    p1.x = 1;
    p1.y = 2;

    // 测试结构体整体赋值
    //p3 = get_point();
    printf("struct member assignment const test\n");
    printf("p1.x = %d, p1.y = %d\n", p1.x, p1.y);


    p2 = p1;
    printf("struct assignment test\n");
    printf("p2.x = %d, p2.y = %d\n", p2.x, p2.y);
    printf("struct member assignment test\n");
    p2.x = p1.x + 1;
    p2.y = p1.y + 1;
    printf("p2.x = %d, p2.y = %d\n", p2.x, p2.y);

    printf("struct assignment function test\n");
    //printf("p3.x = %d, p3.y = %d\n", p3.x, p3.y);
    // 测试嵌套结构体成员赋值
    Line line1;
    Line line2;
    line1.start.x = 10;
    line1.start.y = 20;
    line1.end.x = 30;
    line1.end.y = 40;

    line2.start = line1.start;
    line2.end = line1.end;

    // 测试传递 Line 结构体给函数
    printf("\n=== passing Line struct to function ===\n");

    printf("=== before values ===\n");
    printf("line1.start.x = %d\n", line1.start.x);
    printf("line1.start.y = %d\n", line1.start.y);
    printf("line1.end.x = %d\n", line1.end.x);
    printf("line1.end.y = %d\n", line1.end.y);

    printf("line2.start.x = %d\n", line2.start.x);
    printf("line2.start.y = %d\n", line2.start.y);
    printf("line2.end.x = %d\n", line2.end.x);
    printf("line2.end.y = %d\n", line2.end.y);
    test_line(line1);

    // 测试通过 xxx.line 方式传递嵌套结构体成员给函数
    printf("\n=== passing shape.line to function ===\n");
    Shape shape;
    shape.id = 100;
    shape.line.start.x = 111;
    shape.line.start.y = 222;
    shape.line.end.x = 333;
    shape.line.end.y = 444;
    printf("shape.id = %d\n", shape.id);
    test_line(shape.line);

    return p2.x + line2.end.y;
}
