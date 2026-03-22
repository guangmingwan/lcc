typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;
Point get_point() {
    Point p;
    p.x = 1;
    p.y = 2;
    return p;
}

int main() {
    Point p1;
    Point p2;
    Point p3;
    p1.x = 1;
    p1.y = 2;
    
    // 测试结构体整体赋值
        p3 = get_point();
    printf("struct member assignment const test\n");
    printf("p1.x = %d, p1.y = %d\n", p1.x, p1.y);

    
    p2 = p1;
    printf("struct assignment test\n");
    printf("p2.x = %d, p2.y = %d\n", p2.x, p2.y);
    printf("struct member assignment test\n");
    p2.x = p1.x;
    p2.y = p1.y;
    printf("p2.x = %d, p2.y = %d\n", p2.x, p2.y);
    printf("struct assignment function test\n");
    printf("p3.x = %d, p3.y = %d\n", p3.x, p3.y);
    // 测试嵌套结构体成员赋值
    Line line1;
    Line line2;
    line1.start.x = 10;
    line1.start.y = 20;
    line1.end.x = 30;
    line1.end.y = 40;
    
    line2.start = line1.start;
    line2.end = line1.end;
    
    return p2.x + line2.end.y;
}
