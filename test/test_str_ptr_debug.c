char *say = "hi";
char *strs[] = {
    "hello",
    "world"
};
int main() {
  printf("say addr: %x\n", say);
  printf("say: %s\n", say);
  printf("strs addr: %x\n", strs);
  printf("strs[0] addr: %x\n", strs[0]);
  printf("strs[1] addr: %x\n", strs[1]);
  printf("strs[0]: %s\n", strs[0]);
  printf("strs[1]: %s\n", strs[1]);
  return 0;
}
