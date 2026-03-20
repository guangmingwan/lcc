// 字符串函数综合测试
// strcpy, strlen, strcat, strcmp, strchr, strstr

void main()
{
    char s1[100];
    char s2[100];
    char *p;

    SetScreen(1);
    printf("=== String Functions Test ===\n");

    // strlen
    strcpy(s1, "Hello");
    printf("strlen(\"Hello\") = %d\n", strlen(s1));

    // strcpy
    strcpy(s1, "World");
    strcpy(s2, "Hello");
    printf("strcpy: s1 = \"%s\"\n", s1);

    // strcat
    strcpy(s1, "Hello");
    strcat(s1, " ");
    strcat(s1, "World");
    printf("strcat: \"%s\"\n", s1);

    // strcmp
    strcpy(s1, "abc");
    strcpy(s2, "abc");
    printf("strcmp(\"abc\", \"abc\") = %d\n", strcmp(s1, s2));

    strcpy(s1, "abc");
    strcpy(s2, "abd");
    printf("strcmp(\"abc\", \"abd\") = %d\n", strcmp(s1, s2));

    // strchr
    strcpy(s1, "Hello");
    p = strchr(s1, 'l');
    if (p) {
        printf("strchr(\"Hello\", 'l') found at position %d\n", p - s1);
    }

    // strstr
    strcpy(s1, "Hello World");
    p = strstr(s1, "World");
    if (p) {
        printf("strstr(\"Hello World\", \"World\") found at position %d\n", p - s1);
    }

    // sprintf
    strcpy(s1, "");
    sprintf(s1, "Number: %d, String: %s", 42, "test");
    printf("sprintf: \"%s\"\n", s1);

    getchar();
}
