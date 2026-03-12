#include <stdio.h>
#include <stdlib.h>
#include "comm.h"

const char* op_name(int op) {
    static char buf[32];
    switch(op) {
        case CONCHAR: return "CONCHAR";
        case CONINT: return "CONINT";
        case TK_pop: return "pop";
        case TK_JMP: return "JMP";
        case TK_CALL: return "CALL";
        case TK_ADDBP: return "ADDBP";
        case TK_SUBBP: return "SUBBP";
        case TK_SUB: return "SUB";
        case TK_ADD: return "ADD";
        case TK_MUL: return "MUL";
        case LVINT: return "LVINT";
        case LVCHAR: return "LVCHAR";
        default: sprintf(buf, "op(0x%02X)", op); return buf;
    }
}

int main() {
    FILE *f = fopen("/home/netwan/myprojects/Lvm-linux/LavaXOS/PROGRAM/Lava/博士失踪记.app/博士失踪记.lav", "rb");
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *code = malloc(size);
    fread(code, 1, size, f);
    fclose(f);
    
    printf("函数 0x1178 的代码:\n");
    for (int i = 0x1178; i < 0x11B0; ) {
        printf("0x%04X: ", i);
        int op = code[i];
        printf("%s ", op_name(op));
        i++;
        
        if (op == TK_CALL) {
            int addr = code[i] | (code[i+1] << 8);
            printf("-> 0x%04X", addr);
            i += 2;
        } else if (op == TK_ADDBP) {
            int lvs = code[i] | (code[i+1] << 8);
            int many = code[i+2];
            printf("lvs=%d many=%d (params=%d)", lvs, many, many);
            i += 3;
        } else if (op == TK_JMP || op == TK_JMPE || op == TK_JMPN) {
            int addr = code[i] | (code[i+1] << 8) | (code[i+2] << 16);
            printf("-> 0x%04X", addr);
            i += 3;
        } else if (op == CONINT || op == LVINT) {
            int val = code[i] | (code[i+1] << 8);
            printf("= %d (0x%04X)", val, val);
            i += 2;
        } else if (op == CONCHAR || op == LVCHAR) {
            printf("= %d", code[i++]);
        } else if (op >= 128) {
            printf("(syscall %d)", op);
        }
        printf("\n");
    }
    
    free(code);
    return 0;
}
