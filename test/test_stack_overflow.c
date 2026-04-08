// Test infinite recursion - stack overflow
// This tests TK_ADDBP local_bp bounds error
#bigram
void recurse(int depth) {
    int arr[100];
    arr[0] = depth;
    if (depth > 0) {
        recurse(depth - 1);
    }
}

int main() {
    recurse(10000);  // Deep recursion to cause stack overflow
    return 0;
}
