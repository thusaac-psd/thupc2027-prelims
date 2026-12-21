#include<bits/stdc++.h>
#define ll long long
#define pa pair<int,int>
#define fi first
#define se second
#define pb emplace_back
using namespace std;
const int N = 300010;
int n, m;
int vis[N];
int f[N], w[N];
vector<int>e[N], g[N];
struct edge
{
    int u, v, w;
}ed[N];
queue<int>qu;
int getfa(int x)
{
    if(f[x] == x)return x;
    return f[x] = getfa(f[x]);
}
void slove()
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= m; i++)
    {
        scanf("%d%d%d", &ed[i].u, &ed[i].v, &ed[i].w);
        e[ed[i].u].pb(ed[i].v);
        g[ed[i].v].pb(ed[i].u);
    }
    for(int i = 1; i <= n; i++)f[i] = i;
    int s, l;
    scanf("%d%d", &s, &l);
    vis[s] = 1;
    qu.push(s);
    for(int i = 1; i <= l; i++)
    {
        int q;
        scanf("%d", &q);
        vis[q] = 2;
        qu.push(q);
        w[q] = 1;
    }
    sort(ed + 1, ed + 1 + m, [](edge x, edge y){return x.w < y.w;});
    while(!qu.empty())
    {
        int now = qu.front();
        qu.pop();
        if(vis[now]&1)
        {
            for(int to : e[now])
            if(!(vis[to]&1))
            {
                vis[to] |= 1;
                qu.push(to);
            }
        }
        if(vis[now]&2)
        {
            for(int to : g[now])
            if(!(vis[to]&2))
            {
                vis[to] |= 2;
                qu.push(to);
            }
        }
    }
    ll ans = 0;
    for(int i = m; i; i--)
    if((vis[ed[i].u]&1) && (vis[ed[i].v]&2))
    {
        int u = getfa(ed[i].u), v = getfa(ed[i].v);
        if(u != v && w[u] + w[v] <= 1)
        {
            f[u] = v;
            w[v] += w[u];
        }
        else ans += ed[i].w;
    }
    printf("%lld\n", ans);
}
int main()
{
    int t = 1;
//    scanf("%d", &t);
    while(t--)slove();
    return 0;
}
