#encoding utf8

#bigram

struct MAN
{
    addr next;
    char name[32];
};

char names[][32] = {"A", "B", "C"};
struct MAN man[3];
addr first;

void main()
{
    int i;

    /* 这段会生成和 reference_basic 类似的
       strcpy(man[i].name, names[i]) 模式 */
    for (i = 0; i < 3; i++) {
        strcpy(man[i].name, names[i]);
    }

    /* 这段会生成和 reference_basic 类似的
       全局结构体指针赋值模式 */
    man[0].next = man[1];
    man[1].next = man[2];
    man[2].next = 0;
    first = man[0];

    printf("man[0].next=%d\n", man[0].next);
    printf("man[1].next=%d\n", man[1].next);
    printf("man[2].next=%d\n", man[2].next);
    printf("first=%d\n", first);
}
