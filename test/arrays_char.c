#encoding utf8
char arr[][10] = {"Hello", "world", "你好", "世界"};
char* strings[] = {"你","好"};
int main() {
	for(int i=0; i<4; i++) {
	printf("arr[0]:%s\n", arr[i]);
	}
	printf("%s %s\n", strings[0],strings[1]);
}
