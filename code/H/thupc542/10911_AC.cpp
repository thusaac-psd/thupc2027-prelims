#include<bits/stdc++.h>
#define ll long long
#define mdd 998244353
using namespace std;
ll n,m,t,a[2000006],p[2000006],deg[2000006],u,v,vis[2000006],degg[2000006],fa[2000006],cyh,lcy,ans,dp[2000006],cnt;
vector<ll>limk[2000006];
void dfs(ll x,ll f)
{
    ll c=limk[x].size();
    if((c+(x==1))==1){dp[x]=max(a[x],-a[x]);return;}
    for(int i=0;i<c;i++)
    if(limk[x][i]!=f)
    {
        dfs(limk[x][i],x);
        ans=max(ans,dp[x]+dp[limk[x][i]]+max(a[limk[x][i]]-a[x],a[x]-a[limk[x][i]]));
        dp[x]=max(dp[x],dp[limk[x][i]]+max(a[limk[x][i]]-a[x],a[x]-a[limk[x][i]]));
    }
    return;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>t;
    for(int ii=1;ii<=t;ii++)
    {
        cin>>n;ans=0;
        for(int i=0;i<=n+1;i++){limk[i].clear();a[i]=deg[i]=degg[i]=fa[i]=dp[i]=vis[i]=0;}
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=n-1;i++)
        {
            cin>>u>>v;
            limk[u].push_back(v);
            limk[v].push_back(u);
        }
        dfs(1,0);
        ans=max(ans,dp[1]+max(a[1],-a[1]));
        cout<<ans/2<<'\n';
    }
    return 0;
}