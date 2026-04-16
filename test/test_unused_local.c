int g_global = 10;
int main() {
  int a = 1;
  int x = g_global;  // 未使用
  printf("Hello\n");
  printf("a = %d\n", a);
  return 0;
}
