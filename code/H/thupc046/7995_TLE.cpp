#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

const int N=2e6+10;

ll a[N],b[N],n;
vector<int> e[N];

void work(int u)
{
    vector<ll> A;
    ll mx1=-Inf,mx2=-Inf;
    for(int v:e[u])
    {
        if(a[v]>mx1) mx2=mx1,mx1=a[v];
        else mx2=max(mx2,a[v]);
    }
    A.push_back(mx1-a[u]);
    A.push_back(mx2-a[u]);
    mx1=-Inf,mx2=-Inf;
    for(int v:e[u])
    {
        if(b[v]>mx1) mx2=mx1,mx1=b[v];
        else mx2=max(mx2,b[v]);
    }
    A.push_back(mx1-b[u]);
    A.push_back(mx2-b[u]);
    if(A[0]<A[2]) swap(A[0],A[2]);
    ll t=max({A[1],A[2],A[3]});
    vector<ll> B=A;
    if(t>0)
    {
        a[u]+=t;
        b[u]+=t;
    }
}

void dfs1(int u,int fa)
{
    for(int v:e[u]) if(v^fa) dfs1(v,u);
    work(u);
}

void dfs2(int u,int fa)
{
    work(u);
    for(int v:e[u]) if(v^fa) dfs2(v,u);
}

void Solve()
{
    cin >> n;
    for(int i=1;i<=n;i++)
    {
        ll x;
        cin >> x;
        if(x>0) a[i]=x,b[i]=0;
        else a[i]=0,b[i]=-x;
    }
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int Q=10;
    while(Q--)
    {
        dfs1(1,0);
        dfs2(1,0);
    }
    ll ans=0;
    for(int i=1;i<=n;i++) ans+=a[i]+b[i];
    for(int i=1;i<=n;i++) for(int j:e[i]) if(i<j) ans-=min(a[i],a[j])+min(b[i],b[j]);
    cout << ans << '\n';
}

int main()
{
    // int t=clock();
    // freopen("gdx.in","r",stdin);
    // freopen("gdx.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while(T--)
    Solve();
    // cerr << clock()-t << '\n';
    return 0;
}