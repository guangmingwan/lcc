int g_global = 10;
int main() {
  int a = 1;
  int x = g_global;  // 使用全局变量
  printf("Hello\n");
  printf("a = %d\n", a);
  return 0;
}
