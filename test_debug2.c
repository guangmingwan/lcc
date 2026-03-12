#include <stdio.h>
#include <stdlib.h>

// 操作码枚举
enum { CONCHAR=1,CONINT,CONLONG,VCHAR,VINT,VLONG,GCHAR,GINT,GLONG,
    ACHAR,AINT,ALONG,CONSTRING,LVCHAR,LVINT,LVLONG,
    LGCHAR,LGINT,LGLONG,LACHAR,LAINT,LALONG,
    OFFSET,LOFFSET,LLONG,TK_TEXT,TK_GRAPH,
    TK_sub,TK_inc,TK_dec,TK_INC,TK_DEC,TK_ADD,TK_SUB,
    TK_and,TK_or,TK_not,TK_xor,TK_AND,TK_OR,TK_NOT,
    TK_MUL,TK_DIV,TK_MOD,TK_LSHIFT,TK_RSHIFT,
    TK_EQL,TK_NEQ,TK_LEQ,TK_GEQ,TK_GT,TK_LS,
    TK_LET,TK_PTR,TK_CPTR,TK_pop,TK_JMPE,TK_JMPN,TK_JMP,
    TK_SETSP=60,TK_CALL,TK_ADDBP,TK_SUBBP,TK_EXIT,TK_PRESET
};

const char* opcode_name(int op) {
    static char buf[32];
    switch(op) {
        case CONCHAR: return "CONCHAR";
        case CONINT: return "CONINT";
        case TK_pop: return "pop";
        case TK_JMP: return "JMP";
        case TK_CALL: return "CALL";
        case TK_ADDBP: return "ADDBP";
        case TK_SUBBP: return "SUBBP";
        case TK_PRESET: return "PRESET";
        case TK_SETSP: return "SETSP";
        case 0x1E: return "TK_TEXT(0x1E)";
        default: sprintf(buf, "op(0x%02X)", op); return buf;
    }
}

int main() {
    FILE *f = fopen("/home/netwan/myprojects/Lvm-linux/LavaXOS/PROGRAM/Lava/博士失踪记.app/博士失踪记.lav", "rb");
    if (!f) return 1;
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    unsigned char *code = malloc(size);
    fread(code, 1, size, f);
    fclose(f);
    
    printf("Code at 0x3C1D (entry point area):\n");
    for (int i = 0x3C1D; i < 0x3C50; ) {
        printf("0x%04X: ", i);
        int op = code[i];
        printf("%s ", opcode_name(op));
        i++;
        
        if (op == TK_CALL) {
            int addr = code[i] | (code[i+1] << 8);
            printf("-> 0x%04X", addr);
            i += 2;
        } else if (op == TK_ADDBP) {
            int lvs = code[i] | (code[i+1] << 8);
            int many = code[i+2];
            printf("lvs=%d many=%d", lvs, many);
            i += 3;
        } else if (op == TK_JMP || op == TK_JMPE || op == TK_JMPN) {
            int addr = code[i] | (code[i+1] << 8) | (code[i+2] << 16);
            printf("-> 0x%04X", addr);
            i += 3;
        } else if (op == TK_PRESET) {
            int addr = code[i] | (code[i+1] << 8);
            int len = code[i+2] | (code[i+3] << 8);
            printf("addr=0x%04X len=%d", addr, len);
            i += 4 + len;
            continue;
        } else if (op == CONINT) {
            int val = code[i] | (code[i+1] << 8);
            printf("= %d", val);
            i += 2;
        }
        printf("\n");
    }
    
    free(code);
    return 0;
}
