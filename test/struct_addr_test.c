#encoding utf8

struct Point {
    int x;
    int y;
};

void main() {
    struct Point pt;
    addr p;
    
    SetScreen(0);
    
    pt.x = 10;
    pt.y = 20;
    printf("pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    p = &pt;
    printf("&pt = 0x%x\n", p);
    
    getchar();
}
