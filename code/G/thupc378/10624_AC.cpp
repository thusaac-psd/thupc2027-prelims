#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,s,l,ans,fa[300005],cnt[300005],flag[300005],q[300005];
bool vis1[300005],vis2[300005];
vector<int>vec[300005],rev[300005];
struct node{
	int u,v,w;
}e[300005];
int find(int x)
{
	if(x==fa[x]) return x;
	return fa[x]=find(fa[x]);
}
void dfs1(int p)
{
	vis1[p]=1;
	for(auto it:vec[p])
	{
		if(!vis1[it]) dfs1(it);
	}
}
void dfs2(int p)
{
	vis2[p]=1;
	for(auto it:rev[p])
	{
		if(!vis2[it]) dfs2(it);
	}
}
bool cmp(node a,node b){return a.w>b.w;}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n>>m;
	for(int i=1;i<=n;i++) fa[i]=i;
	for(int i=1;i<=m;i++)
	{
		int x,y,w;cin>>x>>y>>w;
		vec[x].push_back(y);
		rev[y].push_back(x);
		e[i].u=x,e[i].v=y,e[i].w=w;
	}
	sort(e+1,e+m+1,cmp);
	cin>>s>>l;
//	cout<<s<<" "<<l<<"\n";
	dfs1(s);
	for(int i=1;i<=l;i++) 
	{
		cin>>q[i];
		flag[q[i]]=1;
		dfs2(q[i]);
//		cout<<q[i]<<endl;
	}
//	for(int i=1;i<=n;i++) cout<<vis1[i]<<" "<<vis2[i]<<"\n";
	for(int i=1;i<=n;i++) cnt[i]=flag[i];
	int sum=0;
	for(int i=1;i<=m;i++)
	{
		int fx=find(e[i].u),fy=find(e[i].v);
		if(!vis1[e[i].u]||!vis2[e[i].v]||!vis1[e[i].v]||!vis2[e[i].u]) continue;
//		if(e[i].v==3) cout<<cnt[find(3)]<<"\n";
		sum+=e[i].w;
		if(fx==fy) continue;
		if(cnt[fx]&&cnt[fy]) continue;
		cnt[fy]+=cnt[fx],fa[fx]=fy,ans+=e[i].w;
	}
	cout<<sum-ans;
	return 0;
}