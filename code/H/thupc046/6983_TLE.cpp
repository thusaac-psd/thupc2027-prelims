#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

const int N=2e6+10;

ll a[N],b[N],c[N],vis[N],n;
vector<int> e[N];
queue<int> q;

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
    for(int i=1;i<=n;i++) c[i]=vis[i]=0,e[i].clear();
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
        if(a[u]<a[v]) c[u]++;
        if(a[u]>a[v]) c[v]++;
        if(b[u]<b[v]) c[u]++;
        if(b[u]>b[v]) c[v]++;
    }
    for(int i=1;i<=n;i++) if(c[i]>=2) vis[i]=1,q.push(i);
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        vis[u]=0;
        int cnt=0;
        for(int v:e[u])
        {
            if(a[u]<a[v]) cnt++;
            if(b[u]<b[v]) cnt++;
        }
        if(cnt<2) continue;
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
        sort(A.begin(),A.end(),greater<ll>());
        for(int v:e[u])
        {
            if(a[u]>a[v]) c[v]--;
            if(b[u]>b[v]) c[v]--;
        }
        a[u]+=A[1];
        b[u]+=A[1];
        for(int v:e[u])
        {
            if(a[u]>a[v]) c[v]++;
            if(b[u]>b[v]) c[v]++;
            if(c[v]>=2&&vis[v]==0)
            {
                vis[v]=1;
                q.push(v);
            }
        }
        c[u]=0;
        for(int v:e[u])
        {
            if(a[u]<a[v]) c[u]++;
            if(b[u]<b[v]) c[u]++;
        }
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