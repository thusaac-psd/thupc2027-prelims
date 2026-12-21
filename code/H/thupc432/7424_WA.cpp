#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
const int N=2e6+5;

int n;
ll a[N],mx[N],mn[N];
vector<int> G[N];
ll ans=0;

void dfs0(int u,int fa)
{
	mx[u]=mn[u]=a[u];
	for(int v:G[u]) 
	{
		if(v==fa) continue;
		dfs0(v,u);
		mx[u]=max(mx[u],mx[v]);
		mn[u]=min(mn[u],mn[v]);
	}
}

void dfs(int u,int fa,ll s1,ll s2)
{	
	vector<int> v1,v2;
	v1.push_back(a[u]),v2.push_back(a[u]);
	for(int v:G[u])
	{
		if(v==fa) continue;
		v1.push_back(mx[v]);
		v2.push_back(mn[v]);
	}
	if(v1.size()>=2)
	{
		sort(v1.begin(),v1.end());
		int m=v1.size();
		if(v1[m-2]-s1>0)
			ans+=v1[m-2]-s1,s1=v1[m-2];
		sort(v2.begin(),v2.end());
		if(v2[1]+s2<0)
			ans+=-s2-v2[1],s2=-v2[1];
	}
	s1=max(min(mx[u],s1),0ll),s2=max(min(-mn[u],s2),0ll);
//	cout<<s1<<" "<<s2<<'\n';
	ans+=abs(a[u]-s1+s2);
	for(int v:G[u])
	{
		if(v==fa) continue;
		dfs(v,u,s1,s2);
	}
}

void solve()
{
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++) 
		G[i].clear(),mx[i]=-1e9,mn[i]=1e9;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<n;i++)
	{
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs0(1,0),dfs(1,0,0,0);
	cout<<ans<<'\n';
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int _;cin>>_;
	while(_--) solve();
	return 0;
}

/*

7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
*/