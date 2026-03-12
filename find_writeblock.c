#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TK_WRITEBLOCK = 137 (0x89)
enum { TK_WRITEBLOCK = 137 };

int main() {
    FILE *f = fopen("/home/netwan/myprojects/Lvm-linux/LavaXOS/PROGRAM/Lava/博士失踪记.app/博士失踪记.lav", "rb");
    if (!f) return 1;
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    unsigned char *code = malloc(size);
    fread(code, 1, size, f);
    fclose(f);
    
    printf("Looking for TK_CALL to 0x89 (WRITEBLOCK) and nearby functions:\n");
    
    // TK_CALL = 0x3D
    for (long i = 0x1098; i < size - 2; i++) {
        if (code[i] == 0x3D) {
            int addr = code[i+1] | (code[i+2] << 8);
            // 显示所有函数调用
            if (addr >= 0x10 && addr < 0x8000) {
                printf("0x%04lX: CALL -> 0x%04X\n", i, addr);
            }
            i += 2;
        }
    }
    
    free(code);
    return 0;
}
