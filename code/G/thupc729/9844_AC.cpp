#include<bits/stdc++.h>
#define offline 0
#define poly vector<int>
#define ll long long 
#define int ll
using namespace std;
const int N=1000005;
struct node
{
    int x,y,w;
}e[N];
poly G[N],rG[N];
int ans;
bool vis[N],vis1[N];
int n,m;
int a[N],fa[N];
inline int gf(int x)
{
    while (x!=fa[x]) x=fa[x]=fa[fa[x]];
    return x;
}
void dfs(int k)
{
    if (vis[k]) return;
    // cout<<"vis "<<k<<" "<<vis[k]<<endl;
    vis[k]=1;
    for (auto u:G[k]) dfs(u);
}
void dfs1(int k)
{
    if (vis1[k]) return;
    // cout<<"vis1 "<<k<<" "<<vis[k]<<endl;
    vis1[k]=1;
    for (auto u:rG[k]) dfs1(u);
}
void BellaKira()
{
    cin>>n>>m;
    for (int i=1;i<=m;i++)
    {
        cin>>e[i].x>>e[i].y>>e[i].w;
        G[e[i].x].push_back(e[i].y);
        rG[e[i].y].push_back(e[i].x);
    }
    int s,l;
    cin>>s>>l;
    poly g;
    while (l--)
    {
        int x;
        cin>>x;
        g.push_back(x);
    }
    dfs(s);
    for (auto u:g) dfs1(u);
    sort(e+1,e+m+1,[&](node x,node y)
    {
        return x.w>y.w;
    });
    for (int i=1;i<=n;i++)
        fa[i]=i;
    for (auto u:g) fa[u]=g[0];
    for (int i=1;i<=m;i++)
    {
        int x=e[i].x,y=e[i].y;
        // cout<<x<<" "<<y<<" "<<vis[x]<<" "<<vis1[y]<<endl;
        if (!(vis[x]&&vis1[y])) 
            continue;
        if (gf(x)!=gf(y)) fa[gf(x)]=gf(y);
        else ans+=e[i].w;
    }
    cout<<ans<<'\n';
}
signed main()
{
    if (offline)
    {
        freopen("1.in","r",stdin);
        // freopen("1.out","w",stdout);
    }
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T=1;
    while (T--)
    {
        BellaKira();
    }
}