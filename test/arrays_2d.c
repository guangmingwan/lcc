#encoding utf8
#define BOARD_ROWS 10                          
#define BOARD_COLS 9
int ROOK_POSITION[BOARD_ROWS][BOARD_COLS] = {
    { 0,  0,  0,  0,  0,  0,  0,  0,  0},
    { 7,  6,  8, 10, 12, 10,  8,  6,  7},
    { 6,  8, 10, 12, 14, 12, 10,  8,  6},
    { 6,  8, 10, 14, 16, 14, 10,  8,  6},
    { 6,  8, 10, 12, 14, 12, 10,  8,  6},
    { 6,  8, 10, 12, 14, 12, 10,  8,  6},
    { 6,  8, 10, 12, 14, 12, 10,  8,  6},
    { 4,  6,  8, 10, 12, 10,  8,  6,  4},
    { 2,  4,  6,  8, 10,  8,  6,  4,  2},
    { 0,  0,  0,  0,  0,  0,  0,  0,  0}
};

void main()
{
    int arr[2][3];
    int i, j;
    int val;
    
    char str[3][10];
    char fp;
    
    arr[0][0] = 1;
    arr[0][1] = 2;
    arr[0][2] = 3;
    arr[1][0] = 4;
    arr[1][1] = 5;
    arr[1][2] = 6;
    
    strcpy(str[0], "Hello");
    strcpy(str[1], "World");
    strcpy(str[2], "LavaX");
    
    printf("=== int 2D array ===\n");
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            val = arr[i][j];
            if (val == 1) printf("1 ");
            else if (val == 2) printf("2 ");
            else if (val == 3) printf("3 ");
            else if (val == 4) printf("4 ");
            else if (val == 5) printf("5 ");
            else if (val == 6) printf("6 ");
            else printf("? ");
        }
        printf("\n");
    }

    printf("\n=== string 2D array ===\n");
    printf("str[0]=%s\n", str[0]);
    printf("str[1]=%s\n", str[1]);
    printf("str[2]=%s\n", str[2]);

    SetScreen(0);
}
