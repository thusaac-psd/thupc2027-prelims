#include<bits/stdc++.h>
#define offline 0
#define poly vector<int>
#define ll long long 
#define int ll
using namespace std;
const int N=2000314;
int n,a[N];
poly G[N];
int ans;
int dp[N][2];
int lf[N],rt[N];
void dfs(int k,int fa)
{
    lf[k]=max(0ll,a[k]);
    rt[k]=lf[k];
    for (auto u:G[k])
    {
        if (u==fa) continue;
        dfs(u,k);
        if (lf[u]>lf[k]) rt[k]=max(lf[k],rt[u]),lf[k]=lf[u];
        else rt[k]=max(rt[k],lf[u]);
    }
    // cout<<k<<" "<<lf[k]<<" "<<rt[k]<<endl;
    lf[k]+=max(0ll,a[fa]-a[k]);
    rt[k]+=min(0ll,a[fa]-a[k]);
    if (lf[k]<rt[k]) swap(lf[k],rt[k]);
    // cout<<k<<" "<<lf[k]<<" "<<rt[k]<<endl;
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
    int res=-1;
    dfs(1,0);
    cout<<lf[1]+rt[1]<<'\n';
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