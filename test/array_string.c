char *str = "hi";
char *strs[] = {
    "hello",
    "world",
    "c"
};
int main() {
printf("%s\n",str);
str = strs[1];
printf("%s\n",strs[0]);
}
