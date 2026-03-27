#encoding utf8

struct Point {
    int x;
    int y;
};

void print_addr(addr p) {
    printf("p = 0x%x\n", p);
}

void main() {
    struct Point pt;
    addr ptr;
    
    SetScreen(0);
    
    pt.x = 10;
    pt.y = 20;
    printf("pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    ptr = &pt;
    printf("&pt = 0x%x\n", ptr);
    
    print_addr(&pt);
    
    getchar();
}
