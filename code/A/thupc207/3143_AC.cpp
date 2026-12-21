#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int inf=1e18,N=1e6+6;
int read()
{
	char c=getchar();
	int fl=1,x=0;
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-'){fl=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*fl;
}
char stra[N],strb[N];
int cnt[30];
signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	int T=read();
	while(T--)
	{
		scanf("%s",stra+1);
		scanf("%s",strb+1);
		int n=strlen(stra+1);
		for(int i=1;i<=n;i++)
			cnt[stra[i]-'a'+1]++;
		n=strlen(strb+1);
		for(int i=1;i<=n;i++)
			cnt[strb[i]-'a'+1]++;
		int Fl=1;
		for(int i=1;i<=26;i++)
			if(cnt[i]&1)
				Fl=0;
		if(Fl)cout<<1;
		else cout<<0;
		for(int i=1;i<=26;i++)cnt[i]=0;
	}
	return 0;
}