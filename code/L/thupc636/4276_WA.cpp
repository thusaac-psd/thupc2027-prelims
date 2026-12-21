#include<bits/stdc++.h>
#define pow power
#define ll long long
#define ull unsigned long long
using namespace std;
namespace FASTIO
{
	template<typename T>inline void read(T &x)
	{
		x=0;int f=1;
		char c=getchar();
		for(;!isdigit(c)&&c!=EOF;c=getchar()) if(c=='-') f=-1;
		for(;isdigit(c)&&c!=EOF;c=getchar()) x=(x<<3)+(x<<1)+(c^48);
		x=x*f;
	}
	inline void read(char &x){while(isspace(x=getchar()));}
	inline void read(string &x)
	{
		x.clear();
		char c=getchar();
		for(;isspace(c)&&c!=EOF;c=getchar());
		for(;!isspace(c)&&c!=EOF;c=getchar()) x.push_back(c);
	}
	inline void write(char x){putchar(x);}
	inline void writeln(string x){puts(x.data());}
	inline void writeln(const char x[]){puts(x);}
	inline void write(string x){for(int i=0;i<x.size();i++) putchar(x[i]);}
	template<typename T>inline void write(T x)
	{
		if(x==0)
		{
			putchar('0');
			return;
		}
		int len=0;
		int c[55];
		if(x<0) x=-x,putchar('-');
		while(x) c[len++]=x%10+'0',x/=10;
		while(len--) putchar(c[len]);
	}
	template<typename T>inline void writeln(T x)
	{
		write(x);
		putchar('\n');
	}
	template<typename T>inline void writesp(T x)
	{
		write(x);
		putchar(' ');
	}
}
using namespace FASTIO;
const int N=2e3+5,mod=1e9+7;
int pls(int x,int y){return x+y>=mod?x+y-mod:x+y;}
int mns(int x,int y){return x-y<0?x-y+mod:x-y;}
int mul(int x,int y){return 1ull*x*y%mod;}
int pow(int x,ll k)
{
	int res=1;
	while(k)
	{
		if(k&1) res=mul(res,x);
		x=mul(x,x);
		k>>=1;
	}
	return res;
}
int dep[N];
int a[N];
vector<int> edge[N];
void dfs(int x,int fa)
{
	for(int v:edge[x])
	{
		if(v==fa) continue;
		dep[v]=dep[x]+1;
		dfs(v,x);
	}
}
int n,k;
int siz[N];
bool hve[N][N];
int deg[N];
vector<int> g[N];
bool vis[N];
void solve()
{
	read(n);read(k);
	for(int i=1;i<=n;i++) edge[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		read(u);read(v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=n;i++) 
		for(int j=1;j<=n;j++) 
			hve[i][j]=0;
	for(int i=1;i<=n;i++) deg[i]=0;
	// for(int i=1;i<=n;i++) cout<<a[i]<<" ";cout<<endl;
	for(int u=1;u<=n;u++)
	{
		dep[u]=0;dfs(u,-1);
		for(int v=1;v<=n;v++)
			if(v!=u&&dep[v]+k==abs(a[u]-a[v]))
				hve[u][v]=1,deg[u]++;
	}
	for(int i=1;i<=n;i++) g[i].clear();
	int ans=n;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			if(hve[i][j])
				ans++;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			if(hve[i][j])
				if(deg[i]<=deg[j])
					g[i].push_back(j);
				else g[j].push_back(i);
	for(int u=1;u<=n;u++)
	{
		for(int v:g[u]) vis[v]=1;
		for(int v:g[u])
			for(int w:g[v])
				if(vis[w])
					ans++;
		for(int v:g[u]) vis[v]=0;
	}
	writeln(ans);
}
int main()
{
	// freopen("tmp.in","r",stdin);
	// freopen("tmp.out","w",stdout);
	int T;
	read(T);
	while(T--) solve();
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
	return 0;
}