#encoding utf8

void main() {
    char src[50];
    char dest[50];
    
    strcpy(src, "你好世界");
    printf("源字符串：%s\n", src);
    strcpy(dest, src);
    printf("目标字符串：%s\n", dest);
    
    getchar();
}
