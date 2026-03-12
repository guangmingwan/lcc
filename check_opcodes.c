#include <stdio.h>
#include "comm.h"

int main() {
    printf("TK_pop = %d (0x%02X)\n", TK_pop, TK_pop);
    printf("TK_JMPE = %d (0x%02X)\n", TK_JMPE, TK_JMPE);
    printf("TK_JMPN = %d (0x%02X)\n", TK_JMPN, TK_JMPN);
    printf("TK_JMP = %d (0x%02X)\n", TK_JMP, TK_JMP);
    printf("TK_CALL = %d (0x%02X)\n", TK_CALL, TK_CALL);
    printf("TK_ADDBP = %d (0x%02X)\n", TK_ADDBP, TK_ADDBP);
    printf("TK_SUBBP = %d (0x%02X)\n", TK_SUBBP, TK_SUBBP);
    return 0;
}
