#encoding utf8

/* 内层结构体 */
struct Point {
    int x;
    int y;
};

/* 外层结构体，包含一个结构体属性 */
struct Rect {
    struct Point origin;  /* 嵌套的结构体属性 */
    int width;
    int height;
};

/* 嵌套结构体：带两个结构体属性 */
struct Line {
    struct Point start;
    struct Point end;
};

/* ============================================
 * 测试1：将嵌套的结构体属性传值到函数
 * 问题：数据可能会丢失
 * ============================================ */
void print_point_by_value(struct Point p) {
    printf("  [传值函数] p.x=%d, p.y=%d\n", p.x, p.y);
}

/* 通过指针传参（正常方式） */
void print_point_by_ptr(struct Point *p) {
    printf("  [传指针函数] p->x=%d, p->y=%d\n", p->x, p->y);
}

/* 修改嵌套结构体属性（传值） */
void modify_point_by_value(struct Point p) {
    printf("  [传值修改前] p.x=%d, p.y=%d\n", p.x, p.y);
    p.x = 9999;
    p.y = 8888;
    printf("  [传值修改后] p.x=%d, p.y=%d\n", p.x, p.y);
}

/* 修改嵌套结构体属性（传指针） */
void modify_point_by_ptr(struct Point *p) {
    printf("  [传指针修改前] p->x=%d, p->y=%d\n", p->x, p->y);
    p->x = 1111;
    p->y = 2222;
    printf("  [传指针修改后] p->x=%d, p->y=%d\n", p->x, p->y);
}

void main() {
    struct Rect rect;
    struct Line line;
    
    SetScreen(0);
    
    /* ========== 测试1：Rect 的 origin 属性传值 ========== */
    printf("========================================\n");
    printf("测试1: Rect.origin 属性传值到函数\n");
    printf("========================================\n");
    
    rect.origin.x = 100;
    rect.origin.y = 200;
    rect.width = 50;
    rect.height = 80;
    
    printf("调用前: rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    printf("调用前: rect.width=%d, rect.height=%d\n", 
           rect.width, rect.height);
    
    printf("\n--- 传值调用 print_point_by_value(rect.origin) ---\n");
    print_point_by_value(rect.origin);
    
    printf("\n--- 传指针调用 print_point_by_ptr(&rect.origin) ---\n");
    print_point_by_ptr(&rect.origin);
    
    printf("\n调用后检查原结构体:\n");
    printf("rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    
    getchar();
    
    /* ========== 测试2：修改嵌套属性 ========== */
    printf("\n========================================\n");
    printf("测试2: 修改嵌套属性对比\n");
    printf("========================================\n");
    
    /* 重置 */
    rect.origin.x = 500;
    rect.origin.y = 600;
    printf("初始值: rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    
    printf("\n--- 传值修改 modify_point_by_value(rect.origin) ---\n");
    modify_point_by_value(rect.origin);
    printf("传值修改后原结构体: rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    printf("(传值不应影响原结构体)\n");
    
    printf("\n--- 传指针修改 modify_point_by_ptr(&rect.origin) ---\n");
    modify_point_by_ptr(&rect.origin);
    printf("传指针修改后原结构体: rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    printf("(传指针会修改原结构体)\n");
    
    getchar();
    
    /* ========== 测试3：Line 的两个结构体属性 ========== */
    printf("\n========================================\n");
    printf("测试3: Line 结构体两个嵌套属性\n");
    printf("========================================\n");
    
    line.start.x = 10;
    line.start.y = 20;
    line.end.x = 100;
    line.end.y = 200;
    
    printf("初始值:\n");
    printf("  line.start: x=%d, y=%d\n", line.start.x, line.start.y);
    printf("  line.end:   x=%d, y=%d\n", line.end.x, line.end.y);
    
    printf("\n--- 传值调用 print_point_by_value(line.start) ---\n");
    print_point_by_value(line.start);
    
    printf("\n--- 传值调用 print_point_by_value(line.end) ---\n");
    print_point_by_value(line.end);
    
    printf("\n--- 传指针调用 print_point_by_ptr(&line.start) ---\n");
    print_point_by_ptr(&line.start);
    
    printf("\n--- 传指针调用 print_point_by_ptr(&line.end) ---\n");
    print_point_by_ptr(&line.end);
    
    printf("\n最终检查:\n");
    printf("  line.start: x=%d, y=%d\n", line.start.x, line.start.y);
    printf("  line.end:   x=%d, y=%d\n", line.end.x, line.end.y);
    
    getchar();
    
    /* ========== 测试4：多层访问 ========== */
    printf("\n========================================\n");
    printf("测试4: 直接访问嵌套属性 vs 传值\n");
    printf("========================================\n");
    
    rect.origin.x = 777;
    rect.origin.y = 888;
    
    printf("rect.origin.x=%d, rect.origin.y=%d\n", 
           rect.origin.x, rect.origin.y);
    
    /* 直接通过属性访问 */
    printf("\n直接访问并打印:\n");
    printf("  rect.origin.x=%d\n", rect.origin.x);
    printf("  rect.origin.y=%d\n", rect.origin.y);
    
    /* 通过临时变量 */
    printf("\n通过临时结构体变量:\n");
    {
        struct Point temp;
        temp = rect.origin;
        printf("  temp.x=%d, temp.y=%d\n", temp.x, temp.y);
    }
    
    /* 再次传值确认 */
    printf("\n再次传值调用:\n");
    print_point_by_value(rect.origin);
    
    printf("\n测试结束，按任意键退出...\n");
    getchar();
}
