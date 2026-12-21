#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=2e6+5;
int T,n;
ll a[maxn],add[maxn],mns[maxn],ans;
vector<int> g[maxn];
void dfs(int u,int fa)
{
    ll mxa=0,sa=0,sm=0,mxm=0;
    add[u]=mns[u]=0;
    for(int v:g[u])
    {
        if(v==fa) continue;
        dfs(v,u);
        if(add[v]>mxa) sa=mxa,mxa=add[v];
        else sa=max(sa,add[v]);
        if(mns[v]>mxm) sm=mxm,mxm=mns[v];
        else sm=max(sm,mns[v]);
    }
    a[u]+=sa-sm,add[u]=sa,mns[u]=sm;
    if(a[u]==0)
	{
		ll w=min(mxa-sa,mxm-sm);
		add[u]+=w,mns[u]+=w;
		ans+=max(mxa-sa,mxm-sm)-w;
	}
    if(a[u]>0)
    {
        ans+=mxa-sa+max(0ll,(mxm-sm)-a[u]);
        mns[u]+=a[u];
    }
    if(a[u]<0)
    {
        ans+=mxm-sm+max(0ll,(mxa-sa)+a[u]);
        add[u]+=(-a[u]);
    }
}
int main()
{
	freopen("H.in","r",stdin);
    int u,v;
    cin>>T;
    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<n;i++)
        {
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        ans+=mns[1]+add[1];
        cout<<ans<<'\n';
        for(int i=1;i<=n;i++) g[i].clear(); 
    }
    return 0;
}