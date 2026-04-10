#encoding utf8

char *say = "hi";
char *strs[] = {
	"你好",
	"world"
};

int main()
{
	printf("%s,%s %s\n", say, strs[0], strs[1]);
	return 0;
}
