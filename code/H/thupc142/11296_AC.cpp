#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct edge{
	int to,nxt;
};
void add(int u,int v)
{
	
}
ll solve()
{
	int n;
	cin>>n;
	vector<ll>a(n+1),down(n+1);
	ll dm=0;
	for(int i=1;i<=n;++i)
	{
		cin>>a[i];
		down[i]=abs(a[i]);
		dm=max(down[i]*2,dm);
	}
	vector<int> head(n+1,-1);
	vector<edge> e;
	e.reserve(2*(n-1));
	for(int i=1;i<n;++i)
	{
		int u,v;
		cin>>u>>v;
		e.push_back({v,head[u]});
		head[u]=e.size()-1;
		swap(u,v);
		e.push_back({v,head[u]});
		head[u]=e.size()-1;
	}
	vector<int> parent(n+1),order;
	order.reserve(n);
	order.push_back(1);
	for(int i=0;i<n;++i)
	{
		int u=order[i];
		for(int j=head[u];j!=-1;j=e[j].nxt)
		{
			int v=e[j].to;
			if(v==parent[u])continue;
			parent[v]=u;
			order.push_back(v);
		}
	}
	for(int i=n-1;i;--i)
	{
		int u=order[i],p=parent[u];
		ll d=down[u]+abs(a[u]-a[p]);
		dm=max(dm,down[p]+d);
		down[p]=max(down[p],d);
	}
	return dm/2;
}
int main()
{
	ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if(!(cin>>t))return 0;
    while(t--)cout<<solve()<<endl;
    return 0;
}