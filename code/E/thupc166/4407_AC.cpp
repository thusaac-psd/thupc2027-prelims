#include<bits/stdc++.h>
#define N 100100
int read()
{
    int x=0,f=0; char ch=getchar();
    while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return f?-x:x;
}

int n;
char s[N];

main()
{
	n=read();
	if(n==1)
	{
		puts("0");
		fflush(stdout);
		read();
		puts("1");
		return 0;
	}
	int k=(n+1)/2;
	printf("%d\n",k);
	for(int i=1;i<=k;++i) printf("%d %d\n",i,i+k-1);
	fflush(stdout);
	scanf("%s",s+1);
	if(s[1]=='0'&&s[k]=='0') printf("%d\n",k+k),exit(0);
	if(s[1]=='1')
	{
		int c=0;
		for(int i=1;i<=k;++i)
			if(s[i]=='1') ++c;
			else break;
		printf("%d\n",c);
		return 0;	
	}
	int c=0;
	for(int i=k;i;--i)
		if(s[i]=='1') ++c;
		else break;
	printf("%d\n",k+k-c);
}