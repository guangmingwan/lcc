#encoding utf8

#bigram

#define N1	10

char a[N1];
int b[N1];
long c[N1];
float d[N1];

void main()
{
    float f1,f2;
    float* pf;
	addr p;
	int i;
	
	pf = &f1;
	pf++;
        pf += 1;
	pf[0] = 3.14;
	printf("%f,%f", f1,f2);
	printf("请按任意键继续...");getchar();
	//
	p=a;
	for (i=0;i<N1;i++) {
		*p=i;
		p=p+sizeof(char);
	}
	for (i=0;i<N1;i++) printf("%d ",a[i]);
	
	p=b;
	for (i=0;i<N1;i++) {
		*(int *)p=i^1;
		p=p+sizeof(int);
	}
	for (i=0;i<N1;i++) printf("%d ",b[i]);
	
	p=c;
	for (i=0;i<N1;i++) {
		*(long *)p=N1-1-i;
		p=p+sizeof(long);
	}
	for (i=0;i<N1;i++) printf("%d ",c[i]);
	
	p=d;
	for (i=0;i<N1;i++) {
		*(float *)p=(N1-1-i)^1;
		p=p+sizeof(float);
	}
	for (i=0;i<N1;i++) printf("%f ",d[i]);
	
	printf("请按任意键继续...");
	getchar();
	
	printf("char size %d",sizeof(char));
	printf("\nint size %d",sizeof(int));
	printf("\nlong size %d",sizeof(long));
	printf("\nfloat size %d",sizeof(float));
	
	printf("请按任意键继续...");
	getchar();
	
	printf("\n%d",(char)0x12348765);
	printf("\n%d",(int)0x12348765);
	printf("\n%d",(long)0x12348765);
	printf("\n%d",(float)0x12348765);
}
