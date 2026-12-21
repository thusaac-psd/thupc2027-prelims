#include<bits/stdc++.h>
using namespace std;
long long t,n,m,w[26];
char a[1000005],b[1000005];
void read(long long &x)
{
	x=0;
	int w=1;
	char ch=getchar();
	while(ch<'0' or ch>'9')
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while(ch>='0' and ch<='9')
	{
		x=(x<<3)+(x<<1)+ch-48;
		ch=getchar();
	}
	x*=w;
}
void write(long long x)
{
	if(x<0){putchar('-');x=-x;}
	int sta[100],top=0;
	do
	{
		sta[top++]=x%10;
		x/=10;
	}while(x);
	while(top--) putchar(sta[top]+48);
	putchar('\n');
}
int main()
{
	read(t);
	while(t--)
	{
		scanf("%s%s",a+1,b+1);
		for(int i=1;a[i];i++) n=i;
		for(int i=1;b[i];i++) m=i;
		
		for(int i=1;i<=n;i++) (w[a[i]-'a']+=1)%=2;
		for(int i=1;i<=m;i++) (w[b[i]-'a']+=1)%=2;
		
		bool bz=1;
		for(int i=0;i<26;i++){
			if(w[i]) bz=0;
			w[i]=0;
		}
		if(bz) printf("1");
		else printf("0");
		
		for(int i=1;b[i];i++) m=i;
	}
	return 0;
}