#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned ui;
typedef pair<ll,ll> pii;
#define inf 0x3f3f3f3f
#define Inf 0x3f3f3f3f3f3f3f3fll

const int N=2e6+10;

ll a[N],b[N],c[N],n;
vector<int> e[N];
priority_queue<pair<ll,int>> q;
multiset<ll> q1[N],q2[N];

ll calc(int u)
{
    ll x=*prev(q1[u].end())-a[u],y=*prev(q2[u].end())-b[u];
    if(x>y)
    {
        if(q1[u].size()>1) y=max(y,*prev(prev(q1[u].end()))-a[u]);
    }
    else
    {
        swap(x,y);
        if(q2[u].size()>1) y=max(y,*prev(prev(q2[u].end()))-b[u]);
    }
    return a[u]+y;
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
    for(int i=1;i<=n;i++)
    {
        c[i]=0;
        e[i].clear();
        q1[i].clear();
        q2[i].clear();
    }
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
        q1[u].insert(a[v]);
        q1[v].insert(a[u]);
        q2[u].insert(b[v]);
        q2[v].insert(b[u]);
    }
    for(int i=1;i<=n;i++) if(c[i]>=2) q.push({calc(i),i});
    while(!q.empty())
    {
        int u=q.top().second;
        ll s=q.top().first;
        q.pop();
        if(a[u]>=s) continue;
        s-=a[u];
        for(int v:e[u])
        {
            q1[v].erase(q1[v].find(a[u]));
            q2[v].erase(q2[v].find(b[u]));
            if(a[u]>a[v]) c[v]--;
            if(b[u]>b[v]) c[v]--;
        }
        a[u]+=s;
        b[u]+=s;
        for(int v:e[u])
        {
            q1[v].insert(a[u]);
            q2[v].insert(b[u]);
            if(a[u]>a[v]) c[v]++;
            if(b[u]>b[v]) c[v]++;
            if(c[v]>=2) q.push({calc(v),v});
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