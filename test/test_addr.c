#encoding utf8

char s0[] = "AB";
char s1[] = "馬";

void main()
{
    printf("s0 addr=%x\n", s0);
    printf("s1 addr=%x\n", s1);
    printf("s0=%s\n", s0);
    printf("s1=%s\n", s1);
    printf("s1 bytes: %02x %02x %02x\n", s1[0], s1[1], s1[2]);
}
