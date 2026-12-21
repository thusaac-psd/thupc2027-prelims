#include<bits/stdc++.h>

#define len(G) (LL)(G).size()
#define all(G) (G).begin(),(G).end()
#define ar(n) array<LL,n>

using namespace std;

using LL=long long;
using i128=__int128;
using ar=array<LL,2>;
using Poly=vector<LL>;

template<class T>
using ilist=initializer_list<T>;

mt19937_64 rnd(random_device{}());

constexpr LL N=2e6+9,INF=1e18;

LL n,ans;
LL a[N],f[N];
Poly G[N];

template<class T>
inline void read(T &x)
{
	x=0;int w=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')w=-1;	c=getchar();}
	while(isdigit(c)){x=x*10+(c^'0');	c=getchar();}
	if(w==-1)	x=-x;
}
template<class T,class... Args>
inline void read(T &x,Args &...args)
{
	read(x),read(args...);
}

template<class T,class U>
void chkmin(T &a,U b)
{
	if(b<a)	a=b;
}
template<class T,class U>
void chkmax(T &a,U b)
{
	if(b>a)	a=b;
}

void dfs(LL u,LL fa)
{
	f[u]=abs(a[u]);
	chkmax(ans,2*f[u]);
	
	for(auto v:G[u])
	{
		if(v==fa)	continue;
		LL w=abs(a[u]-a[v]);
		dfs(v,u);

		chkmax(ans,f[u]+f[v]+w);
		chkmax(f[u],f[v]+w);
	}
}

void solve()
{
	read(n);
	for(LL i=1;i<=n;++i)
		read(a[i]),G[i].clear();

	for(LL i=1;i<n;++i)
	{
		LL u,v;
		read(u,v);
		G[u].push_back(v);
		G[v].push_back(u);
	}

	ans=-INF;
	dfs(1,0);

	printf("%lld\n",ans/2);
}

int main()
{
	LL T;
	read(T);
	while(T--)	solve();
	return 0;
}