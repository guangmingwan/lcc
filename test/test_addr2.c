#encoding utf8

char s0[] = "AB";
char s1[] = "馬";

void main()
{
    int a0, a1;
    a0 = s0;
    a1 = s1;
    printf("s0 addr=%d\n", a0);
    printf("s1 addr=%d\n", a1);
    printf("s0=%s\n", s0);
    printf("s1=%s\n", s1);
    printf("s1[0]=%02x s1[1]=%02x s1[2]=%02x\n", s1[0], s1[1], s1[2]);
}
