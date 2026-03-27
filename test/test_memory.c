#encoding utf8

char s1[] = "馬";

void main()
{
    // 直接读取内存字节
    addr p = s1;
    printf("s1 addr=%d\n", p);
    printf("s1[0]=%02x\n", s1[0]);
    printf("s1[1]=%02x\n", s1[1]);
    printf("s1[2]=%02x\n", s1[2]);
    printf("bytes at addr: %02x %02x %02x\n", 
           *(char*)p, *(char*)(p+1), *(char*)(p+2));
}
