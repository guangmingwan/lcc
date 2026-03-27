int c[][3] = {1, 2, 3, 4, 5, 6};
int d[2][3] = {1, 2, 3, 4, 5, 6};
int e[2][3] = {{1, 2, 3}, {4, 5, 6}};
int a[][3] = {{1, 2, 3}, {4, 5, 6}};
int b[][3] = {{1, 0, 0}, {2, 0, 0}};
int test()
{
    if (a[0][0] != 1)
        return 1;
    if (a[1][2] != 6)
        return 2;
    if (b[0][1] != 0)
        return 3;
    if (b[1][0] != 2)
        return 4;
    if (b[1][2] != 0)
        return 5;
    if (c[0][0] != 1)
        return 6;
    if (d[1][1] != 5)
        return 7;
    if (e[1][2] != 6)
        return 8;
    return 0;
}
int main()
{
    printf("error: %d\n", test());
}
