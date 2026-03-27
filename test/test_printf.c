#encoding utf8

char s1[] = "馬";

void main()
{
    addr p = s1;
    printf("s1 addr=%d\n", p);
    printf("s1[0]=%02x s1[1]=%02x s1[2]=%02x\n", s1[0], s1[1], s1[2]);
    printf("s1=%s\n", s1);
    printf("direct ptr=%s\n", p);
}
