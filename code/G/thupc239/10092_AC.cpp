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
const int N = 600005; 

int n, m, s, l;
vector <int> e[N], re[N];
struct Edge
{
    int u, v, w;
    bool operator < (const Edge &t) const { return w > t.w; }
} E[N];
struct DSU
{
    int fa[N];
    void init (int n)
    {
        for (int i = 1; i <= n; i ++ )
            fa[i] = i;
    }
    int find_fa (int u) { return u == fa[u] ? u : fa[u] = find_fa (fa[u]); }
    bool union_fa (int u, int v)
    {
        u = find_fa (u), v = find_fa (v);
        if (u == v)
            return 0;
        fa[v] = u;
        return 1;
    }
} dsu;
bool viss[N]; 
void bfs ()
{
    queue <int> q; q.push (s);
    viss[s] = 1;
    while (!q.empty ())
    {
        int u = q.front (); q.pop ();
        for (int v : e[u])
        {
            if (!viss[v])
            {
                viss[v] = 1;
                q.push (v);
            }
        }
    }
}
bool visq[N];
int arr[N];
void bfsq ()
{
    queue <int> q;
    for (int i = 1; i <= l; i ++ )
    {
        int u = arr[i];
        visq[u] = 1;
        q.push (u);
    }
    while (!q.empty ())
    {
        int u = q.front (); q.pop ();
        for (int v : re[u])
        {
            if (!visq[v])
            {
                visq[v] = 1;
                q.push (v);
            }
        }
    }
}
int rk[N];
void solve ()
{
    cin >> n >> m;
    for (int i = 1; i <= m; i ++ )
    {
        int u, v, w; cin >> u >> v >> w;
        e[u].push_back (v), re[v].push_back (u);
        E[i] = {u, v, w};
    }
    cin >> s >> l;
    for (int i = 1; i <= l; i ++ )
    {
        cin >> arr[i];
        rk[arr[i]] = i;
    }
    bfs (), bfsq ();
    vector <Edge> ed; int sum = 0;
    for (int i = 1; i <= m; i ++ )
    {
        int u = E[i].u, v = E[i].v, w = E[i].w;
        if (viss[u] && visq[v])
        {
            int cu = rk[u] ? n + 1 : u;
            int cv = rk[v] ? n + 1 : v;
            ed.push_back ({cu, cv, w});
            sum += w;
        }
    }
    sort (ed.begin (), ed.end ());
    dsu.init (n + 1);
    for (auto it : ed)
    {
        if (dsu.union_fa (it.u, it.v))
            sum -= it.w;
    }
    cout << sum << endl;
}
bool ED_Mem;
signed main ()
{
    // freopen ("test.in", "r", stdin); freopen ("test.out", "w", stdout);
    ios::sync_with_stdio (0); cin.tie (0); cout.tie (0);
    int T = 1; 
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
