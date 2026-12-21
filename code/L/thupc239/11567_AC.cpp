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
const int N = 2005, mod = 1e9 + 7; 

int n, k;
int a[N];
vector <int> e[N];
int dep[N]; int stk[N], top;
bool tag[N]; int cnt[N];
void dfs1 (int u, int fa, int d, int rt)
{
    dep[u] = dep[fa] + 1, stk[ ++ top] = u;
    if (u != rt)
    {
        bool flag = 0;
        if (a[u] > a[rt] || (a[u] == a[rt] && u > rt))
            flag = 1;
        if (flag && dep[u] - 1 == a[u] - a[rt] - k)
        {
            if (!d) tag[u] = 1;
            else
                cnt[stk[top - d + 1]] ++ ;
        }
    }
    for (int v : e[u])
    {
        if (v == fa)
            continue;
        dfs1 (v, u, d, rt);
    }
    top -- ;
}
int f[N];
int pre[N], suf[N];
void dfs2 (int u, int fa, int d)
{
    for (int v : e[u])
    {
        if (v == fa)
            continue;
        dfs2 (v, u, d);
    }
    if (!d)
    {
        int sum = 0;
        for (int v : e[u])
        {
            if (v == fa)
                continue;
            sum = (sum + f[v]) % mod;
        }
        f[u] = sum;
        if (tag[u])
            f[u] = (f[u] + (sum + 1) % mod) % mod;
        return; 
    }
    vector <int> ch;
    for (int v : e[u])
    {
        if (v == fa)
            continue;
        ch.push_back (v);
    }
    int m = (int)ch.size ();
    if (!m)
    {
        f[u] = 0;
        return;
    }
    for (int i = 0; i <= m + 1; i ++ )
        pre[i] = suf[i] = 1;
    for (int i = 1; i <= m; i ++ )
        pre[i] = pre[i - 1] * (cnt[ch[i - 1]] + 1) % mod;
    for (int i = m; i >= 1; i -- )
        suf[i] = suf[i + 1] * (cnt[ch[i - 1]] + 1) % mod;
    for (int i = 0; i < m; i ++ )
        f[u] = (f[u] + f[ch[i]]) % mod; 
    int he = (pre[m] + mod - 1) % mod;
    for (int i = 0; i < m; i ++ )
        he = (he + f[ch[i]] * ((pre[i] * suf[i + 2] % mod + mod - 1) % mod) % mod) % mod;
    f[u] = (f[u] + he) % mod;
}
void solve ()
{
    cin >> n >> k;
    for (int i = 1; i <= n; i ++ )
        e[i].clear ();
    for (int i = 1; i < n; i ++ )
    {
        int u, v; cin >> u >> v;
        e[u].push_back (v), e[v].push_back (u);
    }
    for (int i = 1; i <= n; i ++ )
        cin >> a[i];
    if (k > 0 || (k < 0 && k % 2 != 0))
    {
        int ans = n;
        for (int i = 1; i <= n; i ++ )
        {
            top = 0;
            dfs1 (i, 0, 0, i);
            for (int j = i + 1; j <= n; j ++ )
            {
                if (abs (a[i] - a[j]) == dep[j] - 1 + k)
                    ans = (ans + 1) % mod;
            }
        }
        cout << ans << endl;
        return;
    }
    int d = -k / 2;
    int ans = n;
    for (int rt = 1; rt <= n; rt ++ )
    {
        for (int i = 1; i <= n; i ++ )
            cnt[i] = f[i] = tag[i] = 0;
        top = 0;
        dfs1 (rt, 0, d, rt), dfs2 (rt, 0, d);
        ans = (ans + f[rt]) % mod;
    }
    cout << ans << endl;
}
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
