#include<bits/stdc++.h>
#define ll long long
#define pa pair<int,int>
#define fi first
#define se second
#define pb emplace_back
using namespace std;
const int N = 2010;
const ll mod = 1000000007;
int n;
int dis[N][N];
ll k, a[N];
basic_string<int>e[N];
ll bit[N];
int vis[N];
int sb[N], ssb[N];
int sta[N], top = 0;
pa h[N];
ll f[N], ans;
int c;
void ma(ll &x, ll y)
{
    x = (x + y) % mod;
}
void dfs(int now, int fa)
{
    for(int to : e[now])
        if(to != fa)
        {
            dis[c][to] = dis[c][now] + 1;
            dfs(to, now);
        }
}
void dfs1(int now, int fa)
{
    sta[++top] = now;
    if(!vis[now] && a[now] - a[c] == dis[c][now] - (k << 1))
    {
        if(top >= k)
        {
            sb[sta[top - k]]++;
            if(k) ssb[sta[top - k + 1]]++;
        }
    }
    for(int to : e[now])
        if(to != fa)
        dfs1(to, now);
    --top;
}
void dfs2(int now, int fa)
{
    ma(ans, f[now] * (bit[sb[now]] - 1));
    for(int to : e[now])
        if(to != fa)
        {
            f[to] = f[now] * bit[sb[now] - ssb[to]] % mod;
            dfs2(to, now);
        }
}
void slove()
{
    scanf("%d%lld", &n, &k);
    for(int i = 1; i <= n; i++)e[i].clear();
    for(int i = 1; i < n; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i = 1; i <= n; i++) scanf("%lld", a + i), h[i] = {a[i], i};
    for(int i = 1; i <= n; i++)
    {
        c = i;
        dfs(i, 0);
    }
    ans = n;
    if(k > 0 || k % 2 != 0)
    {
        for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                if(abs(a[i] - a[j]) == dis[i][j] + k)
                    ans++;
        printf("%lld\n", ans);
        return;
    }
    k = -k / 2;
    sort(h + 1, h + 1 + n);
    for(int i = 1; i <= n; i++)vis[i] = 0;
    for(int i = 1; i <= n; i++)
    {
        int now = h[i].se;
        vis[now] = 1;
        memset(f, 0, sizeof(int) * (n + 1));
        memset(sb, 0, sizeof(int) * (n + 1));
        memset(ssb, 0, sizeof(int) * (n + 1));
        f[now] = 1;
        c = now;
        dfs1(now, 0);
        f[now] = 1;
        dfs2(now, 0);
    }
    printf("%lld\n", ans);
}
int main()
{
    bit[0] = 1;
    for(int i = 1; i < N; i++)bit[i] = bit[i - 1] * 2 % mod;
    int t;
    scanf("%d", &t);
    while(t--)slove();
    return 0;
}
