#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *f = fopen("/home/netwan/myprojects/Lvm-linux/LavaXOS/PROGRAM/Lava/博士失踪记.app/博士失踪记.lav", "rb");
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *code = malloc(size);
    fread(code, 1, size, f);
    fclose(f);
    
    printf("Code at 0x3C3D: ");
    for (int i = 0x3C3D; i < 0x3C50; i++) {
        printf("%02X ", code[i]);
    }
    printf("\n");
    
    // 0x3C3D 处的操作码
    int op = code[0x3C3D];
    printf("Opcode at 0x3C3D: 0x%02X\n", op);
    printf("This is likely a stack operation that requires operands\n");
    
    // 检查附近的代码
    printf("\nContext around 0x3C3D:\n");
    for (int i = 0x3C30; i < 0x3C50; ) {
        printf("0x%04X: ", i);
        unsigned char op = code[i];
        printf("%02X ", op);
        i++;
        // 跳过一些操作数
        if (op == 0x3D) { // TK_CALL
            printf("(CALL to 0x%04X) ", code[i] | (code[i+1] << 8));
            i += 2;
        } else if (op >= 0x01 && op <= 0x03) { // CONCHAR, CONINT, CONLONG
            if (op == 0x01) i += 1; // CONCHAR
            else if (op == 0x02) i += 2; // CONINT
            else i += 4; // CONLONG
        }
        printf("\n");
    }
    
    free(code);
    return 0;
}
