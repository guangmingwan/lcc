typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

int main() {
    Point p1;
    Point p2;
    p1.x = 1;
    p1.y = 2;
    
    // 测试结构体整体赋值
    p2 = p1;
    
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
