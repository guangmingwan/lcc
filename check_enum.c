#include <stdio.h>

enum {
    CONCHAR=1, CONINT, CONLONG, VCHAR, VINT, VLONG, GCHAR, GINT, GLONG,
    ACHAR, AINT, ALONG, CONSTRING, LVCHAR, LVINT, LVLONG,
    LGCHAR, LGINT, LGLONG, LACHAR, LAINT, LALONG,
    OFFSET, LOFFSET, LLONG,
    TK_sub=10, TK_inc, TK_dec, TK_INC, TK_DEC, TK_ADD, TK_SUB,
};

int main() {
    printf("LVINT=%d, LVLONG=%d\n", LVINT, LVLONG);
    printf("TK_ADD=%d, TK_SUB=%d\n", TK_ADD, TK_SUB);
    printf("TK_MUL=%d, TK_DIV=%d\n", TK_MUL, TK_DIV);
    printf("TK_JMP=%d, TK_CALL=%d\n", TK_JMP, TK_CALL);
    return 0;
}
