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
const int N=2e6+5;
vector<int> edge[N];
ll p[N],q[N],f[N];
int a[N];
ll TMPp[2],TMPq[2];
void dfs(int x,int fa)
{
	p[x]=q[x]=f[x]=0;
	for(int v:edge[x])
	{
		if(v==fa) continue;
		dfs(v,x);
		f[x]+=f[v];
	}
	TMPp[0]=TMPp[1]=0;
	TMPq[0]=TMPq[1]=0;
	TMPp[0]=max(0,-a[x]);
	TMPq[0]=max(0,a[x]);
	for(int v:edge[x])
	{
		if(v==fa) continue;
		if(p[v]>TMPp[0]) TMPp[1]=TMPp[0],TMPp[0]=p[v];
		else if(p[v]>TMPp[1]) TMPp[1]=p[v];
	}
	for(int v:edge[x])
	{
		if(v==fa) continue;
		if(q[v]>TMPq[0]) TMPq[1]=TMPq[0],TMPq[0]=q[v];
		else if(q[v]>TMPq[1]) TMPq[1]=q[v];
	}
	p[x]=TMPp[1];q[x]=TMPq[1];
	p[x]+=max(0ll,-(a[x]+p[x]-q[x]));
	q[x]+=max(0ll,(a[x]+p[x]-q[x]));
	for(int v:edge[x])
	{
		if(v==fa) continue;
		f[x]+=max(0ll,p[v]-p[x]);
		f[x]+=max(0ll,q[v]-q[x]);
	}
}
int n;
void solve()
{
	// read(n);
	cin>>n;
	// for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) edge[i].clear();
	for(int i=1;i<n;i++)
	{
		int u,v;
		read(u);read(v); 
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,-1);
	cout<<f[1]+p[1]+q[1]<<endl;
	// writeln(f[1]+p[1]+q[1]);
}
int main()
{
	//freopen("tmp.in","r",stdin);
	//freopen("tmp.out","w",stdout);
	int T;
	read(T);
	while(T--) solve();
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
	return 0;
}