#encoding utf8

struct Point {
    int x;
    int y;
};

void print_struct_ptr(struct Point *p) {
    printf("p addr = 0x%x\n", &p);
    printf("p value = 0x%x\n", *p);
}

void main() {
    struct Point pt;
    
    SetScreen(0);
    
    pt.x = 10;
    pt.y = 20;
    printf("pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    printf("&pt = 0x%x\n", &pt);
    
    print_struct_ptr(&pt);
    
    getchar();
}
