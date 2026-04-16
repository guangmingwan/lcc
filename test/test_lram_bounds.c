// Test lRam bounds error in 32-bit mode
// #bigram forces 32-bit address mode

#bigram

long get_addr() {
    return 0x200000;  // 2MB - beyond 1MB lRam
}

int main() {
    long ptr;
    int val;
    
    // Get address from function to prevent compile-time optimization
    ptr = get_addr();
    
    // In LavaX, (int*)ptr reads int from address ptr
    val = (int*)ptr;
    
    printf("Value: %d\n", val);
    
    return 0;
}
