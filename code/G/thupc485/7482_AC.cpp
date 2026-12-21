#include<bits/stdc++.h>
using namespace std;
int main()
{
	ios_base::sync_with_stdio(false);
	int n,m;
	cin>>n>>m;
	vector<int> pa(n+5);
	function<int(int)> find=[&](int x){return pa[x]?pa[x]=find(pa[x]):x;};
	vector<vector<pair<int,int>>> G(n+5),rG(n+5);
	vector<tuple<int,int,int>> edges;
	for(int i=1;i<=m;i++)
	{
		int u,v,w;
		cin>>u>>v>>w;
		G[u].emplace_back(v,w);
		rG[v].emplace_back(u,w);
		edges.emplace_back(u,v,w);
	}
	int S,l;
	cin>>S>>l;
	vector<int> T(l+5);
	for(int i=1;i<=l;i++)
		cin>>T[i];
	vector<int> vis(n+5);
	queue<int> q;
	q.push(S);
	vis[S]|=1;
	while(not q.empty())
	{
		int u=q.front();q.pop();
		for(auto [v,w]:G[u])
		{
			if((vis[v]&1)==0)
			{
				q.push(v);
				vis[v]|=1;
			}
		}
	}
	for(int i=1;i<=l;i++)
	{
		q.push(T[i]);
		vis[T[i]]|=2;
	}
	while(not q.empty())
	{
		int u=q.front();q.pop();
		for(auto [v,w]:rG[u])
		{
			if((vis[v]&2)==0)
			{
				q.push(v);
				vis[v]|=2;
			}
		}
	}
	sort(edges.begin(),edges.end(),[&](const auto &p, const auto &q){return get<2>(p)>get<2>(q);});
	for(int i=2;i<=l;i++)
	{
		int u=T[1],v=T[i];
		if(find(u)!=find(v))
			pa[find(v)]=find(u);
	}
	long long ans=0;
	for(auto [u,v,w]:edges)
	{
		if(vis[u]==3 and vis[v]==3)
		{
			if(find(u)!=find(v))
				pa[find(v)]=find(u);
			else
				ans+=w;
		}
	}
	cout<<ans<<endl;
	return 0;
}