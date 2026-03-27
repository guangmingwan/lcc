#encoding utf8

// 字符函数测试
// isalpha, isdigit, isalnum, islower, isupper, tolower, toupper, isspace, ispunct, isxdigit

void main()
{
    char c;

    SetScreen(1);
    printf("=== Character Functions Test ===\n");

    c = 'A';
    printf("'%c': isalpha=%d, isdigit=%d, isalnum=%d\n",
           c, isalpha(c), isdigit(c), isalnum(c));
    printf("       islower=%d, isupper=%d, isspace=%d, ispunct=%d\n",
           islower(c), isupper(c), isspace(c), ispunct(c));

    c = '5';
    printf("'%c': isalpha=%d, isdigit=%d, isalnum=%d\n",
           c, isalpha(c), isdigit(c), isalnum(c));

    c = ' ';
    printf("' ': isspace=%d, ispunct=%d\n", isspace(c), ispunct(c));

    c = '.';
    printf("'.': ispunct=%d, isxdigit=%d\n", ispunct(c), isxdigit(c));

    c = 'f';
    printf("'f': toupper='%c', isxdigit=%d\n", toupper(c), isxdigit(c));

    c = 'A';
    printf("'A': tolower='%c', isxdigit=%d\n", tolower(c), isxdigit(c));
}
