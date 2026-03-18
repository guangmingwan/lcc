#encoding utf8

#bigram

#define	RAM_4	0xfffffffc
#define	N1		7
#define	N2		8
#define N3		3
#define	N4		9

struct ABC
{
	char a;
	int b[N3][N4];
	long c;
	char d;
};

char laji;

struct ABC gs[N1][N2];

void main()
{
    struct ABC* s;
	char llaji;
	struct ABC ls[N1][N2];
	addr s_addr,gs_addr,ls_addr;
	int i,j;
	
	printf("%d\n", sizeof(s)); printf("请按任意键继续..."); getchar();
	
	s_addr=&laji+1;
	gs_addr=(s_addr+3)&RAM_4;
	if (gs==gs_addr) printf("结构对齐OK!");
	if (sizeof(struct ABC)==((2+N3*N4*2+3)&RAM_4)+8) printf("\n结构size OK!");
	
	for (i=0;i<N1;i++) {
		if (gs[i]!=gs_addr+sizeof(struct ABC)*i*N2) {
			printf("\nN1级别error!");
			return;
		}
	}
	printf("\nN1级别OK!");
	
	for (i=0;i<N1;i++) {
		for (j=0;j<N2;j++) {
			if (gs[i][j]!=gs_addr+sizeof(struct ABC)*(i*N2+j)) {
				printf("\nN2级别error!");
				return;
			}
		}
	}
	printf("\nN2级别OK!");
	
	if (gs[0][0].b!=gs_addr+2) printf("\nError!"); 
	for (i=0;i<N3;i++) {
		if (gs[0][0].b[i]!=gs_addr+2+i*N4*2) {
			printf("\nN3级别error!");
			return;
		}
	}
	printf("\nN3级别OK!");
	
	for (i=0;i<N3;i++) {
		for (j=0;j<N4;j++) {
			if (&gs[0][0].b[i][j]!=gs_addr+2+(i*N4+j)*2) {
				printf("\nN4级别error!");
				return;
			}
		}
	}
	printf("\nN4级别OK!");
	
	
	s_addr=&llaji+1;
	ls_addr=(s_addr+3)&RAM_4;
	if (ls==ls_addr) printf("\n结构对齐OK!");
	
	for (i=0;i<N1;i++) {
		if (ls[i]!=ls_addr+sizeof(struct ABC)*i*N2) {
			printf("\nLN1级别error!");
			return;
		}
	}
	printf("\nLN1级别OK!");
	
	for (i=0;i<N1;i++) {
		for (j=0;j<N2;j++) {
			if (ls[i][j]!=ls_addr+sizeof(struct ABC)*(i*N2+j)) {
				printf("\nLN2级别error!");
				return;
			}
		}
	}
	printf("\nLN2级别OK!");
	
	if (ls[0][0].b!=ls_addr+2) printf("\nError!"); 
	for (i=0;i<N3;i++) {
		if (ls[0][0].b[i]!=ls_addr+2+i*N4*2) {
			printf("\nLN3级别error!");
			return;
		}
	}
	printf("\nLN3级别OK!");
	
	for (i=0;i<N3;i++) {
		for (j=0;j<N4;j++) {
			if (&ls[0][0].b[i][j]!=ls_addr+2+(i*N4+j)*2) {
				printf("\nLN4级别error!");
				return;
			}
		}
	}
	printf("\nLN4级别OK!");
}