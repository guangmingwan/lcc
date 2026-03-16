#encoding utf8

#bigram

#define MAN_NUM	3

struct MAN
{
	addr next;
	char name[32];
};

char names[][32]={"Jack","Tom","LavaX"};

struct MAN man[3];
addr first;

void bianli(addr st)
{
	struct MAN &this;
	
	&this=st;
xxx:
	printf("\n%s",this.name);
	if (this.next) {
		//bianli(this.next);
		&this=this.next;
		goto xxx;
	}
}

void suzu()
{
	char &s[];
	
	&s=names[0];
	printf(s);
	&s=names[1];
	printf(s);
	&s=names[2];
	printf(s);
	
	putchar(s[0]);
	putchar(s[2]);
	putchar(s[4]);
}

void main()
{
	int i;
	
	for (i=0;i<MAN_NUM;i++) {
		strcpy(man[i].name,names[i]);
	}
	man[0].next=man[1];
	man[1].next=man[2];
	man[2].next=0;
	first=man[0];
	bianli(first);
	
	suzu();
	
	printf("请按任意键继续...");
	getchar();
}