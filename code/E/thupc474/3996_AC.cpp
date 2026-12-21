#include<bits/stdc++.h>
using namespace std;
int read(){int x=0;char f=1,ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();return x*f;}
const int N=2e5+10;
char s[N];
int main(){
	int n=read(),m=(n+1)>>1;
	printf("%d\n",m);
	for(int i=1;i<=m;++i)
		printf("%d %d\n",i,i+m-1);
	fflush(stdout);
	scanf("%s",s+1);
	int l=0,r=0;
	for(int i=1;i<=m;++i)
		if(s[i]=='1'){
			if(!l)
				l=i;
			r=i;
		}
	if(!l)
		printf("%d\n",n);
	else if(l==1)
		printf("%d\n",r);
	else printf("%d\n",l+m-1);
	return 0;
}