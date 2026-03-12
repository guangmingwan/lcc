#include <stdio.h>
#include <stdlib.h>

int main() {
    // 读取 lav 文件
    FILE *f = fopen("/home/netwan/myprojects/Lvm-linux/LavaXOS/PROGRAM/Lava/博士失踪记.app/博士失踪记.lav", "rb");
    if (!f) { printf("cannot open file\n"); return 1; }
    
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    unsigned char *code = malloc(size);
    fread(code, 1, size, f);
    fclose(f);
    
    // TK_ADDBP = 0x3E
    // 查找函数 0x1178 处的 ADDBP
    int addr = 0x1179; // 0x1178 应该是前一条指令结尾，检查 0x1179
    printf("Code at 0x1178: ");
    for (int i = 0x1178; i < 0x1190; i++) {
        printf("%02X ", code[i]);
    }
    printf("\n");
    
    // 假设 TK_ADDBP 在 0x1179
    // 格式: 操作码(1) + local_var_size(2 for RamBits=16) + many(1)
    int op = code[0x1179];
    printf("Opcode at 0x1179: 0x%02X (TK_ADDBP=0x3E)\n", op);
    
    // 如果是 TK_ADDBP
    if (op == 0x3E) {
        int local_var_size = code[0x117A] | (code[0x117B] << 8);
        int many = code[0x117C];
        printf("local_var_size = %d (0x%04X)\n", local_var_size, local_var_size);
        printf("many = %d\n", many);
        printf("num_params = %d\n", many - 1);
    }
    
    free(code);
    return 0;
}
