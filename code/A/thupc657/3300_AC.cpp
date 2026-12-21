#include<bits/stdc++.h>
using namespace std;
const int NR=1e6+10;
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
	return x*f;
}
char s1[NR],s2[NR];
int cnt[30];
void work()
{
	memset(cnt,0,sizeof(cnt));
	scanf("%s%s",s1+1,s2+1);
	int n=strlen(s1+1),m=strlen(s2+1);
	for(int i=1;i<=n;i++)cnt[s1[i]-'a'+1]++;
	for(int i=1;i<=m;i++)cnt[s2[i]-'a'+1]++;bool flag=1;
	for(int i=1;i<=26;i++)if(cnt[i]&1)flag=0;
	printf("%d",flag);
}
int main()
{
//	freopen("1.in","r",stdin);;
	int T=read();while(T--)work(); 
	return 0;
}
