#encoding utf8

/* 字符函数测试 */
void main()
{
    SetScreen(0);
    
    /* 测试 isalpha */
    printf("=== isalpha 测试 ===\n");
    printf("'a': %d\n", isalpha('a'));
    printf("'Z': %d\n", isalpha('Z'));
    printf("'5': %d\n", isalpha('5'));
    
    /* 测试 isdigit */
    printf("\n=== isdigit 测试 ===\n");
    printf("'0': %d\n", isdigit('0'));
    printf("'9': %d\n", isdigit('9'));
    printf("'a': %d\n", isdigit('a'));
    
    /* 测试 isalnum */
    printf("\n=== isalnum 测试 ===\n");
    printf("'a': %d\n", isalnum('a'));
    printf("'5': %d\n", isalnum('5'));
    printf("'@': %d\n", isalnum('@'));
    
    /* 测试 islower/isupper */
    printf("\n=== islower/isupper 测试 ===\n");
    printf("islower('a'): %d\n", islower('a'));
    printf("islower('A'): %d\n", islower('A'));
    printf("isupper('A'): %d\n", isupper('A'));
    printf("isupper('a'): %d\n", isupper('a'));
    
    /* 测试 tolower/toupper */
    printf("\n=== tolower/toupper 测试 ===\n");
    printf("toupper('a')=%c\n", toupper('a'));
    printf("tolower('A')=%c\n", tolower('A'));
    
    /* 测试 isspace */
    printf("\n=== isspace 测试 ===\n");
    printf("' ': %d\n", isspace(' '));
    printf("'\\t': %d\n", isspace('\t'));
    printf("'a': %d\n", isspace('a'));
    
    /* 测试 ispunct */
    printf("\n=== ispunct 测试 ===\n");
    printf("',': %d\n", ispunct(','));
    printf("'.': %d\n", ispunct('.'));
    printf("'a': %d\n", ispunct('a'));
    
    /* 测试 isxdigit */
    printf("\n=== isxdigit 测试 ===\n");
    printf("'a': %d\n", isxdigit('a'));
    printf("'F': %d\n", isxdigit('F'));
    printf("'5': %d\n", isxdigit('5'));
    printf("'g': %d\n", isxdigit('g'));
    
    printf("\n请按任意键继续...");
    getchar();
}
