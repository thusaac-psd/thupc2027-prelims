#include<bits/stdc++.h>
#define int long long
using namespace std;
const int yry=2e5+5;
int add[yry],del[yry],ans,a[yry];
vector<int>g[yry];
void dfs(int u,int fa)
{
	vector<int>v1,v2;
	for(int v:g[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		v1.push_back(add[v]);
		v2.push_back(del[v]);
		ans-=add[v],ans-=del[v];
	}
	sort(v1.begin(),v1.end());
	sort(v2.begin(),v2.end());
	if(!v1.size())
	{
		if(a[u]<=0)add[u]=-a[u];
		else del[u]=a[u];
		ans+=add[u]+del[u];
		return;
	}
	if(a[u]>=0)
	{
		if(v1.size()==1||v1.back()!=v1[v1.size()-2])
		{
			if(v1.size()>1)add[u]=v1[v1.size()-2];
			ans+=v1.back()-(v1.size()>1?v1[v1.size()-2]:0);
			
		}
		else add[u]=v1.back();
		del[u]=add[u]+a[u];
		if(del[u]<v2.back())
		{
			int d=v2.back();
			if(v2.size()==1)d=0,ans+=v2.back()-max(d,del[u]);
			else if(v2.back()!=v2[v2.size()-2])d=v2[v2.size()-2],ans+=v2.back()-max(d,del[u]);
			if(del[u]<d)del[u]=d,add[u]=del[u]-a[u];
		}
	}
	else
	{
		if(v2.size()==1||v2.back()!=v2[v2.size()-2])
		{
			if(v2.size()>1)del[u]=v2[v2.size()-2];
			ans+=v2.back()-(v2.size()>1?v2[v2.size()-2]:0);
			
		}
		else del[u]=v2.back();
		add[u]=del[u]-a[u];
		if(add[u]<v1.back())
		{
			int d=v1.back();
			if(v1.size()==1)d=0,ans+=v1.back()-max(d,add[u]);
			else if(v1.back()!=v1[v1.size()-2])d=v1[v1.size()-2],ans+=v1.back()-max(d,add[u]);
			if(add[u]<d)add[u]=d,del[u]=add[u]+a[u];
		}
	}
	ans+=add[u]+del[u];
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--)
	{
		ans=0;
		int n;cin>>n;
		for(int i=1;i<=n;i++)cin>>a[i],g[i].clear(),add[i]=del[i]=0;
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}