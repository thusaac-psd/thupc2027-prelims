#include<cstdio>
#include<algorithm>
#include<array>
#include<vector>
#define F(i,l,r) for(int i=(l),i##_end=(r);i<i##_end;++i)
using namespace std;
typedef long long ll;
constexpr int N=3e5+5;
int n,m,f[N];
vector<int> s{-1},t;
vector<array<int,2>> e[N];
array<int,3> ee[N];
int re[N];
bool vis[N];
template<int dir>void dfs(int u)
{
	vis[u]=true;
	for(const auto &[v,i]:e[u])if((i>>31)==dir)
	{
		++re[i^dir];
		if(!vis[v])dfs<dir>(v);
	}
}
int find(int x){return f[x]==x?x:f[x]=find(f[x]);}
int main()
{
	scanf("%d%d",&n,&m);
	F(i,0,m)
	{
		int x,y,w;scanf("%d%d%d",&x,&y,&w);--x,--y;
		ee[i]={x,y,w};
		e[x].push_back({y,i});
		e[y].push_back({x,~i});
	}
	scanf("%d",&s[0]);--s[0];
	int l;scanf("%d",&l);
	t.resize(l);
	F(i,0,l)scanf("%d",&t[i]),--t[i];
	for(int u:s)if(!vis[u])dfs<0>(u);
	F(i,0,n)vis[i]=false;
	for(int v:t)if(!vis[v])dfs<-1>(v);
	ll ans=0;
	F(i,0,m)
	{
		if(re[i]==2)ans+=ee[i][2];
		else ee[i][2]=0;
	}
	sort(ee,ee+m,[](const auto &x,const auto &y){return x[2]>y[2];});
	F(i,0,n)f[i]=i;
	for(int u:s)f[find(u)]=find(s.front());
	for(int u:t)f[find(u)]=find(t.front());
	F(i,0,m)
	{
		if(find(ee[i][0])!=find(ee[i][1]))
		{
			f[find(ee[i][0])]=find(ee[i][1]);
			ans-=ee[i][2];
		}
	}
	printf("%lld\n",ans);
	return 0;
}
