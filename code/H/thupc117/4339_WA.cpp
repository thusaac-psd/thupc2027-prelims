#include<bits/stdc++.h>
#define ll long long
#define pa pair<int,int>
#define fi first
#define se second
#define pb emplace_back
using namespace std;
const int N = 2000010;
int n;
ll a[N];
ll x[N], y[N];
ll ans = 0;
vector<int>e[N];
void dfs(int now, int fa)
{
    if(a[now] >= 0)
    {
        x[now] = a[now];
        y[now] = 0;
    }
    else
    {
        x[now] = 0;
        y[now] = -a[now];
    }
    ll maxn = 0, mx = 0;
    for(int to : e[now])
        if(to != fa)
        {
            dfs(to, now);
            ll ad = max(x[to] - x[now], 0ll);
            if(ad > maxn)mx = maxn, maxn = ad;
            else mx = max(mx, ad);
            ad = max(y[to] - y[now], 0ll);
            if(ad > maxn)mx = maxn, maxn = ad;
            else mx = max(mx, ad);
        }
    x[now] += mx;
    y[now] += mx;
    ans += x[now] + y[now];
    for(int to : e[now])
        if(to != fa)
            ans -= min(x[to], x[now]) + min(y[to], y[now]);
}
void slove()
{
    scanf("%d", &n);
    for(int i = 1; i <= n; i++)e[i].clear();
    for(int i = 1; i <= n; i++)
    {
        scanf("%lld", a + i);
    }
    for(int i = 1; i < n; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].pb(v);
        e[v].pb(u);
    }
    ans = 0;
    dfs(1, 0);
    printf("%lld\n", ans);
}
int main()
{
    int t;
    scanf("%d", &t);
    while(t--)slove();
    return 0;
}
