#include<set>
#include<map>
#include<queue>
#include<vector>
#include<algorithm>
#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pll pr<ll,ll>
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
bool va[300005],vb[300005];
vector<int> e[300005],f[300005];
piii p[300005];
void dfs(int x)
{
	if(va[x]) return;
	va[x]=1;
	for(int t:e[x]) dfs(t);
}
void df2(int x)
{
	if(vb[x]) return;
	vb[x]=1;
	for(int t:f[x]) df2(t);
}
int fa[300005];
int ff(int x)
{
	return fa[x]==x?x:fa[x]=ff(fa[x]);
}
int main()
{
	ios_base::sync_with_stdio(0);
	int n,m;
	cin>>n>>m;
	int u,v,w;
	for(int i=0;i<m;i++)
	{
		cin>>u>>v>>w;
		u--;
		v--;
		e[u].push_back(v);
		f[v].push_back(u);
		p[i]=mp(w,mp(u,v));
	}
	for(int i=0;i<n;i++) fa[i]=i;
	sort(p,p+m);
	int k,x,lx;
	cin>>x;
	x--;
	dfs(x);
	cin>>k>>lx;
	lx--;
	df2(lx);
	for(int i=1;i<k;i++)
	{
		cin>>x;
		x--;
		df2(x);
		fa[ff(x)]=ff(lx);
	}
	reverse(p,p+m);
	ll ans=0;
	for(int i=0;i<m;i++)
	{
		int a=p[i].s.f,b=p[i].s.s;
		if(va[a]&&vb[b])
		{
			if(ff(a)==ff(b)) ans+=p[i].f;
			else fa[ff(a)]=ff(b);
		}
	}
	cout<<ans<<endl;
	return 0;
}