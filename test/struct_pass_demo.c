#encoding utf8

struct Point {
    int x;
    int y;
};

/* 结构体参数 - 按地址传递，类似数组 */
void modify_struct(struct Point p) {
    printf("函数内修改前: p.x=%d, p.y=%d\n", p.x, p.y);
    p.x = 999;
    p.y = 888;
    printf("函数内修改后: p.x=%d, p.y=%d\n", p.x, p.y);
}

/* 结构体指针参数 - 显式指针 */
void modify_struct_ptr(struct Point *p) {
    printf("指针函数修改前: p->x=%d, p->y=%d\n", p->x, p->y);
    p->x = 1111;
    p->y = 2222;
    printf("指针函数修改后: p->x=%d, p->y=%d\n", p->x, p->y);
}

void main() {
    struct Point pt;
    
    SetScreen(0);
    
    printf("===== 测试1: struct Point p =====\n");
    pt.x = 10;
    pt.y = 20;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    modify_struct(pt);
    printf("调用后: pt.x=%d, pt.y=%d (已被修改)\n", pt.x, pt.y);
    
    getchar();
    
    printf("\n===== 测试2: struct Point *p =====\n");
    pt.x = 100;
    pt.y = 200;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    modify_struct_ptr(&pt);
    printf("调用后: pt.x=%d, pt.y=%d (已被修改)\n", pt.x, pt.y);
    
    getchar();
}
