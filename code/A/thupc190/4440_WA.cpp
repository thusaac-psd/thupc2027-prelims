#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=a;i<=b;++i)
#define per(i,a,b) for(int i=a;i>=b;--i)
using namespace std;
const int N=2e6+10;
int rd()
{
	int x=0,y=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')y=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1)+(x<<3)+(ch^48);
	return x*y;
}
char s[N],t[N],ss[N],tt[N];
int ts,ta;
int nxt[N];
void get_nxt()
{
	nxt[1]=0;
	int j=1;
	rep(i,2,ta)
	{
		while(j>1&&tt[j]!=tt[i])j=nxt[j-1]+1;
		if(tt[i]==tt[j])++j;
		nxt[i]=j-1;
	}
}
bool kmp()
{
	int j=1;
	rep(i,1,ts)
	{
		while(j>1&&ss[i]!=tt[j])j=nxt[j-1]+1;
		if(ss[i]==tt[j])++j;
		//printf("%d %d\n",i,j);
		if(j==ta+1)
		{
			j=nxt[j-1]+1;
		//	printf("%d ",i-ta+1);puts("");
			return (i-ta+1<=ts);
		}
	}
	return 0;
}
void mian()
{
	scanf("%s%s",s+1,t+1);ts=ta=0;
	int ls=strlen(s+1),lt=strlen(t+1);
	if(ls%2!=lt%2){printf("0");return;}
	rep(i,1,ls)
	{
		if(ts>0&&ss[ts]==s[i]){--ts;continue;}
		if(ts>1&&ss[ts-1]==s[i]){ts--;ss[ts]=ss[ts+1];continue;}
		ss[++ts]=s[i];
	}
	rep(i,1,lt)
	{
		if(ta>0&&tt[ta]==t[i]){--ta;continue;}
		if(ta>1&&tt[ta-1]==t[i]){ta--;tt[ta]=tt[ta+1];continue;}
		tt[++ta]=t[i];
	}
	rep(i,ts+1,ts<<1)ss[i]=ss[i-ts];ts<<=1;
	//rep(i,1,ts)printf("%c",ss[i]);puts("");
	//rep(i,1,ta)printf("%c",tt[i]);puts("");
	get_nxt();
	if(kmp()||!ta||!ts)printf("1");
	else printf("0");
}
int main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	int T=rd();
	while(T--)mian();
	return 0;
}

