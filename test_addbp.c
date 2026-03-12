#include <stdio.h>

int main() {
    // 测试 TK_ADDBP 操作码
    // 0x3E = TK_ADDBP
    // 字节码: 3E 05 00 00 01
    // 如果 RamBits=16: local_var_size = 05 00 = 5, many = 00
    // 如果 RamBits>16: local_var_size = 05 00 00 = 5, many = 01
    
    unsigned char code[] = {0x3E, 0x05, 0x00, 0x00, 0x01};
    int ip = 0;
    int RamBits = 16;
    
    printf("测试 TK_ADDBP 解析:\n");
    printf("操作码: 0x%02X (TK_ADDBP)\n", code[ip++]);
    
    if (RamBits > 16) {
        int lvs = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
        ip += 3;
        printf("local_var_size (3字节): %d\n", lvs);
    } else {
        int lvs = code[ip] | (code[ip+1] << 8);
        ip += 2;
        printf("local_var_size (2字节): %d\n", lvs);
    }
    
    printf("many: %d\n", code[ip]);
    printf("many * 4 = %d 字节参数\n", code[ip] * 4);
    
    // 如果 many = 0，没有参数要复制
    printf("\n如果 many=0，不复制参数\n");
    
    return 0;
}
