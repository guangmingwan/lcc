#encoding utf8

struct Point {
    int x;
    int y;
};

void modify_by_value(struct Point p) {
    printf("传值函数: p.x=%d, p.y=%d\n", p.x, p.y);
    p.x = 5000;
    p.y = 6000;
    printf("传值函数修改后: p.x=%d, p.y=%d\n", p.x, p.y);
}

void main() {
    struct Point pt;
    
    SetScreen(0);
    
    pt.x = 100;
    pt.y = 200;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    modify_by_value(pt);
    
    printf("调用后: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    getchar();
}
