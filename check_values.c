#include <stdio.h>
#include "comm.h"

int main() {
    printf("LVINT=%d, LVLONG=%d, LVCHAR=%d\n", LVINT, LVLONG, LVCHAR);
    printf("TK_ADD=%d, TK_SUB=%d\n", TK_ADD, TK_SUB);
    printf("GCHAR=%d, GINT=%d, GLONG=%d\n", GCHAR, GINT, GLONG);
    printf("CONCHAR=%d, CONINT=%d, CONLONG=%d\n", CONCHAR, CONINT, CONLONG);
    printf("VCHAR=%d, VINT=%d, VLONG=%d\n", VCHAR, VINT, VLONG);
    return 0;
}
