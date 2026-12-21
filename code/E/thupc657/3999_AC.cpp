#include<bits/stdc++.h>
using namespace std;
const int NR=1e5+10;
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
	return x*f;
}
int n;
char s[NR];
int main()
{
	n=read();
	int m=(n+1)/2;
	printf("%d\n",m);int len=(n-1)/2;
	for(int i=1;i<=m;i++){
		printf("%d %d\n",i,i+len);
	}
	fflush(stdout);
	scanf("%s",s+1);
	int cnt=0;
	for(int i=1;i<=m;i++)cnt+=(s[i]-'0');
//	cout<<"!!!!"<<cnt<<endl;
	if(n%2==0){
		if(!cnt)printf("%d\n",n);
		else{
			if(s[1]=='1')printf("%d\n",cnt);
			else printf("%d\n",n-cnt);
		}
	}else{
		if(cnt==m)printf("%d\n",m);
		else if(s[1]=='1')printf("%d\n",cnt);
		else printf("%d\n",n-cnt+1);
	}
	fflush(stdout);
	return 0;
}
