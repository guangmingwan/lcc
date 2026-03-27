#encoding utf8

struct Point {
    int x;
    int y;
};

void modify_struct(struct Point *p) {
    printf("p->x = %d\n", p->x);
    p->x = 1000;
    printf("after modify p->x = %d\n", p->x);
}

void main() {
    struct Point pt;
    
    SetScreen(0);
    
    pt.x = 10;
    pt.y = 20;
    printf("before: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    modify_struct(&pt);
    
    printf("after: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    getchar();
}
