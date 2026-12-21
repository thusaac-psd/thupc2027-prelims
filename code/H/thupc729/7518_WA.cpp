#include<bits/stdc++.h>
#define offline 0
#define poly vector<int>
#define ll long long 
#define int ll
using namespace std;
const int N=1000005;
int n,a[N];
poly G[N];
int ans;
int dp[N][2];
void dfs(int k,int fa)
{
    dp[k][0]=max(0ll,a[k]),dp[k][1]=0;
    for (auto u:G[k])
    {
        if (u==fa) continue;
        dfs(u,k);
        ans=max(ans,dp[k][0]+dp[u][1]);
        ans=max(ans,dp[k][1]+dp[u][0]);
        dp[k][0]=max(dp[k][0],max(0ll,a[k]-a[u])+dp[u][0]);
        dp[k][1]=max(dp[k][1],max(0ll,-a[k]+a[u])+dp[u][1]);
    }
    ans=max({ans,dp[k][0],dp[k][1]});
}
void dfs1(int k,int fa)
{
    dp[k][0]=max(0ll,-a[k]),dp[k][1]=0;
    for (auto u:G[k])
    {
        if (u==fa) continue;
        dfs1(u,k);
        ans=max(ans,dp[k][0]+dp[u][1]);
        ans=max(ans,dp[k][1]+dp[u][0]);
        dp[k][0]=max(dp[k][0],max(0ll,-a[k]+a[u])+dp[u][0]);
        dp[k][1]=max(dp[k][1],max(0ll,a[k]-a[u])+dp[u][1]);
    }
    ans=max({ans,dp[k][0],dp[k][1]});
}
void BellaKira()
{
    cin>>n;
    for (int i=1;i<=n;i++)
        cin>>a[i];
    for (int i=1;i<n;i++)
    {
        int x,y;
        cin>>x>>y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    ans=0;
    dfs(1,0);
    dfs1(1,0);
    cout<<ans<<'\n';
    for (int i=1;i<=n;i++) poly().swap(G[i]);
}
signed main()
{
    if (offline)
    {
        freopen("1.in","r",stdin);
        freopen("1.out","w",stdout);
    }
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    cin>>T;
    while (T--)
    {
        BellaKira();
    }
}