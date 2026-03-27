#encoding utf8

/* 结构体定义 */
struct Point {
    int x;
    int y;
};

/* ============================================
 * 方式一：传指针（struct Point *p）
 * C 风格的结构体指针传参
 * 调用时使用 &pt 传递地址
 * ============================================ */
void modify_by_ptr(struct Point *p) {
    printf("传指针函数内部修改前: p->x=%d, p->y=%d\n", p->x, p->y);
    p->x = 1000;
    p->y = 2000;
    printf("传指针函数内部修改后: p->x=%d, p->y=%d\n", p->x, p->y);
}

/* ============================================
 * 方式二：传值（struct Point p）
 * 结构体拷贝传参，函数内修改不影响原结构体
 * ============================================ */
void modify_by_value(struct Point p) {
    printf("传值函数内部修改前: p.x=%d, p.y=%d\n", p.x, p.y);
    p.x = 5000;
    p.y = 6000;
    printf("传值函数内部修改后: p.x=%d, p.y=%d\n", p.x, p.y);
}

/* 只读函数，计算 Point 的和 */
int sum_point(struct Point *p) {
    return p->x + p->y;
}

/* 返回结构体的函数 */
/*struct Point create_point(int x, int y) {
    struct Point p;
    p.x = x;
    p.y = y;
    return p;
}*/

void main() {
    struct Point pt;
    int result;
    
    SetScreen(0);
    
    /* ========== 测试传指针 ========== */
    printf("===== 测试传指针（struct Point *p）=====\n");
    pt.x = 10;
    pt.y = 20;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    modify_by_ptr(&pt);
    printf("调用后: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    printf("结论: 传指针会修改原结构体\n\n");
    
    getchar();
    
    /* ========== 测试传值 ========== */
    printf("===== 测试传值（struct Point p）=====\n");
    pt.x = 100;
    pt.y = 200;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    modify_by_value(pt);
    printf("调用后: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    printf("结论: 传值会修改原结构体\n\n");
    
    getchar();
    
    /* ========== 测试只读函数 ========== */
    printf("===== 测试只读函数 =====\n");
    pt.x = 100;
    pt.y = 200;
    printf("调用前: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    result = sum_point(&pt);
    printf("sum_point 返回: %d\n", result);
    printf("调用后: pt.x=%d, pt.y=%d (未改变)\n", pt.x, pt.y);
    
    getchar();
    
    /* ========== 测试返回结构体 ========== */
    //printf("===== 测试返回结构体 =====\n");
    //pt = create_point(77, 88);
    //printf("create_point(77, 88) 返回: pt.x=%d, pt.y=%d\n", pt.x, pt.y);
    
    //getchar();
}
