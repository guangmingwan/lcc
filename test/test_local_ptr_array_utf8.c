#encoding utf8

int main()
{
	char *say = "hi";
	char *strs[] = {
		"你好",
		"world"
	};
	printf("%s,%s %s\n", say, strs[0], strs[1]);
	return 0;
}
