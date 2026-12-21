#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

const int N=2e3+10;
const ll mod=1e9+7;

ll a[N],pw[N],fa[N],to[N],d[N],ch[N],c[N],inv[N],n,k,rt,ans;
vector<int> e[N];

ll qp(ll x,ll y)
{
    ll res=1;
    while(y)
    {
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}

void dfs1(int u)
{
    if(d[u]<-k/2) to[u]=0;
    else if(d[u]==-k/2) to[u]=rt;
    else to[u]=ch[to[fa[u]]];
    if(make_pair(a[u],1ll*u)>make_pair(a[rt],rt)&&a[u]==a[rt]+d[u]+k)
    {
        if(k) c[ch[to[u]]]++;
        else c[to[u]]++;
    }
    for(int v:e[u])
    {
        if(v==fa[u]) continue;
        fa[v]=u;
        ch[u]=v;
        d[v]=d[u]+1;
        dfs1(v);
    }
}

void dfs2(int u,ll s)
{
    if(k==0)
    {
        if(u^rt) ans=(ans+s*(pw[c[u]]-1))%mod;
        for(int v:e[u])
        {
            if(v==fa[u]) continue;
            dfs2(v,s*pw[c[u]]%mod);
        }
    }
    else
    {
        ll sum=1;
        for(int v:e[u]) if(v^fa[u]) sum=sum*(c[v]+1)%mod;
        if(u^rt) ans=(ans+s*(sum-1))%mod;
        for(int v:e[u])
        {
            if(v==fa[u]) continue;
            dfs2(v,s*sum%mod*inv[c[v]+1]%mod);
        }
    }
}

void Solve()
{
    cin >> n >> k;
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++) cin >> a[i];
    pw[0]=1;
    for(int i=1;i<=n;i++)
    {
        pw[i]=pw[i-1]*2%mod;
        inv[i]=qp(i,mod-2);
    }
    ans=n;
    for(rt=1;rt<=n;rt++)
    {
        fa[rt]=d[rt]=0;
        for(int i=1;i<=n;i++) c[i]=0;
        dfs1(rt);
        if(k>0||k%2)
        {
            for(int i=1;i<rt;i++) if(d[i]+k==abs(a[rt]-a[i])) ans++;
            continue;
        }
        dfs2(rt,1);
    }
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