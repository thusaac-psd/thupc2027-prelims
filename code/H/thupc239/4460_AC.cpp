bool ST_Mem;
# include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
# define int long long 
# define lc (u << 1)
# define rc (u << 1 | 1)
# define fi first
# define se second
# define endl '\n'
const int N = 2000005; 

int n;
int a[N];
vector <int> e[N];
int fa[N];
void dfs (int u, int fat)
{
    fa[u] = fat;
    for (int v : e[u])
    {
        if (v == fat)
            continue;
        dfs (v, u);
    }
}
int q[N], hh, tt;
void bfs (int s)
{
    hh = 1, tt = 0; q[ ++ tt ] = s;
    while (hh <= tt)
    {
        int u = q[hh ++ ];
        for (int v : e[u])
        {
            if (v == fa[u])
                continue;
            fa[v] = u;
            q[ ++ tt] = v;
        }
    }
}
int pos[N], neg[N];
int L[N], R[N], w[N];
void solve ()
{
    cin >> n;
    for (int i = 1; i <= n; i ++ )
    {
        cin >> a[i];
        e[i].clear ();
    }
    for (int i = 1; i < n; i ++ )
    {
        int u, v; cin >> u >> v;
        e[u].push_back (v), e[v].push_back (u);
    }
    bfs (1);
    priority_queue <int> pq;
    for (int i = n; i >= 1; i -- )
    {
        int u = q[i];
        while (!pq.empty ())
            pq.pop ();
        for (int v : e[u])
        {
            if (v == fa[u])
                continue;
            int s1 = max (0ll, a[v]) - max (0ll, a[u]);
            int s2 = max (0ll, -a[v]) - max (0ll, -a[u]);
            pq.push (L[v] + min (s1, s2)), pq.push (R[v] + max (s1, s2));
        }
        if (pq.empty ()) L[u] = R[u] = 0;
        else
        {
            int mx1 = pq.top (); pq.pop ();
            int mx2 = pq.top (); pq.pop ();
            L[u] = max (0ll, mx2), R[u] = max (0ll, mx1);
        }
    }
    w[1] = L[1];
    for (int i = 1; i <= n; i ++ )
    {
        int u = q[i];
        for (int v : e[u])
        {
            if (v == fa[u])
                continue;
            int s1 = max (0ll, a[v]) - max (0ll, a[u]);
            int s2 = max (0ll, -a[v]) - max (0ll, -a[u]);
            w[v] = max (L[v], min (R[v], w[u] - min (s1, s2)));
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; i ++ )
    {
        pos[i] = max (0ll, a[i]) + w[i], neg[i] = max (0ll, -a[i]) + w[i];
        ans += pos[i] + neg[i];
    }
    for (int u = 1; u <= n; u ++ )
    {
        for (int v : e[u])
        {
            if (u >= v)
                continue;
            ans -= (min (pos[u], pos[v]) + min (neg[u], neg[v]));
        }
    }
    cout << ans << endl;
}
/*
pos_u - neg_u = -a_u, pos_u, neg_u >= 0


*/
bool ED_Mem;
signed main ()
{
    // freopen ("test.in", "r", stdin); freopen ("test.out", "w", stdout);
    ios::sync_with_stdio (0); cin.tie (0); cout.tie (0);
    int T = 1; cin >> T;
    while (T -- )
        solve ();
    cerr << "Used Time : " << (double)clock () / CLOCKS_PER_SEC << "s" << endl;
    cerr << "Used Memory : " << abs (&ED_Mem - &ST_Mem) / 1024 / 1024 << "MiB\n";
    return 0;
}
/*
g++ -std=c++14 -Wall -Wextra -O2 "-Wl,--stack=200000000" genshin.cpp -o genshin.exe
genshin.exe

*/
