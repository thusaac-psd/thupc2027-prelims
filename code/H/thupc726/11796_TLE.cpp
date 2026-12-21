#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=2e6+5;
int T,n,fl;
ll a[maxn],add[maxn],mns[maxn],ans;
vector<int> g[maxn];
void dfs1(int u,int fa)
{
	ll mx=0,w;
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs1(v,u);
        mx=max(mx,add[v]);
    }
    w=max(0ll,mx-add[u]);
    add[u]+=w,mns[u]+=w;
    fl|=(w!=0);
}
void dfs2(int u,int fa)
{
    ll mx=0,w;
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs2(v,u);
        mx=max(mx,mns[v]);
    }
    w=max(0ll,mx-mns[u]);
    add[u]+=w,mns[u]+=w;
    fl|=(w!=0);
}
int rt;
int main()
{
	//freopen("H.in","r",stdin);
    int u,v;
    cin>>T;
    while(T--)
    {
		ans=0;
        cin>>n;
        rt=1;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
			add[i]=mns[i]=0;
			if(a[i]>0) mns[i]=a[i];
			else add[i]=-a[i];
		}
        for(int i=1;i<n;i++)
        {
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        fl=1;
        while(fl)
		{
			fl=0;
			rt=1;
			for(int i=1;i<=n;i++) if(add[rt]<add[i]) rt=i;
			dfs1(rt,0);
			rt=1;
			for(int i=1;i<=n;i++) if(mns[rt]<mns[i]) rt=i;
			dfs2(rt,0);
		} 
		rt=1;
		for(int i=1;i<=n;i++) if(add[rt]<add[i]) rt=i;
		ans+=add[rt];
		rt=1;
		for(int i=1;i<=n;i++) if(mns[rt]<mns[i]) rt=i;
		ans+=mns[rt];
		cout<<ans<<'\n';
        for(int i=1;i<=n;i++) g[i].clear(); 
    }
    return 0;
}