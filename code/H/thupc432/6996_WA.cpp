#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second

const int N = 2e6+10,mod = 998244353;

int n;
ll a[N];
vector<int> e[N];
ll f[N],x[N],y[N];

void dfs(int u,int fa)
{
    f[u] = 0;
    ll X=max(0ll,a[u]),Y=max(0ll,-a[u]);
    ll mx1=0,mx2=0;
    for(int v:e[u])
    {
        if(v == fa) continue;
        dfs(v,u);
        f[u] += f[v];
        if(x[v]-X > mx1) mx2=mx1,mx1=x[v]-X;
        else if(x[v]-X > mx2) mx2=x[v]-X;
        if(y[v]-Y > mx1) mx2=mx1,mx1=y[v]-Y;
        else if(y[v]-Y > mx2) mx2=y[v]-Y;
    }
    X += mx2,Y += mx2;
    f[u] += X+Y;
    for(int v:e[u])
    {
        if(v == fa) continue;
        f[u] -= min(x[v],X) + min(y[v],Y);
    }
    x[u] = X,y[u] = Y;
}

void solve()
{
    cin >> n;
    for(int i=1;i<=n;i++) cin >> a[i];
    for(int i=1,u,v;i<n;i++)
    {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    cout << f[1] << '\n';
}
void init()
{
    for(int i=1;i<=n;i++) e[i].clear();
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin >> T;
    while(T--)
    {
        solve();
        init();
    }
}