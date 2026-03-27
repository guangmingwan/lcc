#encoding utf8

struct Point {
    int x;
    int y;
};

void modify_by_ptr(struct Point *p) {
    printf("p->x=%d, p->y=%d\n", p->x, p->y);
    p->x = 1000;
    p->y = 2000;
}

void main() {
    struct Point pt;
    
    SetScreen(0);
    
    pt.x = 10;
    pt.y = 20;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    modify_by_ptr(&pt);
    printf("调用后: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    getchar();
}