
#include <algorithm>
#include <iostream>
#include <vector>
#include <array>
#include <atcoder/modint>
using namespace std;
using namespace atcoder;

#define MAXN 2003

using mint = modint1000000007;
using ll = long long;
using pii = pair<int, int>;

int n;
ll k;

struct Edge
{
    int u, v;
} es[MAXN];
int eid = 0;
vector<pii> e[MAXN];

ll a[MAXN];

int d[MAXN];

namespace CALC1
{

    void dfs0(int p, int f, int dep)
    {
        d[p] = dep;
        for (auto [u, i] : e[p])
        {
            if (u == f)
            {
                continue;
            }
            dfs0(u, p, dep + 1);
        }
    }

}

mint calc1(bool same)
{
    using namespace CALC1;
    mint res = 0;
    for (int i = 1; i <= n; i++)
    {
        dfs0(i, i, 0);
        for (int j = 1; j <= n; j++)
        {
            if (i == j)
            {
                continue;
            }
            if (abs(a[j] - a[i]) == d[j] + k)
            {
                if (same)
                {
                    res++;
                }
                else
                {
                    res += a[j] != a[i];
                }
            }
        }
    }
    return res;
}

namespace CALC0
{
    mint p2[MAXN];

    mint cres = 0;

    void dfs0(int p, int f, int c, int r, int dep)
    {
        if (p != r && dep == a[p] - a[r])
        {
            // clog << p << ' ' << r << ' ' << a[p] - a[r] << ' ' << c << ' ' << dep << endl;
            cres += p2[c];
            c++;
        }
        for (auto [u, i] : e[p])
        {
            if (u == f)
            {
                continue;
            }
            dfs0(u, p, c, r, dep + 1);
        }
    }
}

mint calc0()
{
    using namespace CALC0;
    p2[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        p2[i] = p2[i - 1] * 2;
    }
    cres = 0;
    for (int x = 1; x <= n; x++)
    {
        dfs0(x, x, 0, x, 0);
    }
    return cres;
}

mint inv[MAXN];

vector<ll> buc[MAXN << 1];

void dfs1(int p, int f, int d, int r)
{
    if (d == (k >> 1))
    {
        buc[r].push_back(a[p]);
        return;
    }
    for (auto [u, i] : e[p])
    {
        if (u == f)
        {
            continue;
        }
        dfs1(u, p, d + 1, r);
    }
}

int calc(vector<ll> &b, ll v)
{
    return upper_bound(b.begin(), b.end(), v) - lower_bound(b.begin(), b.end(), v);
}

mint pf[MAXN], f[MAXN];

mint res;

void dfs2(int p, int fa, ll ca, mint val)
{
    mint cur = 1;
    for (auto [u, i] : e[p])
    {
        if (u == fa)
        {
            continue;
        }
        int c = calc(buc[i], ca);
        f[i] = ++c;
        pf[i] = cur;
        cur *= c;
    }
    // clog << "  " << p << ' ' << val.val() << ' ' << (cur - 1).val() << endl;
    res += val * (cur - 1);
    cur = 1;
    for (size_t j = e[p].size(); j--; )
    {
        auto [u, i] = e[p][j];
        if (u == fa)
        {
            continue;
        }
        dfs2(u, p, ca + 1, val * pf[i] * cur);
        cur *= f[i];
    }
}

void solve()
{
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
    {
        inv[i] = mint(i).inv();
        e[i].clear();
    }
    inv[n + 1] = mint(n + 1).inv();
    eid = 0;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        es[++eid] = {u, v};
        e[u].emplace_back(v, eid << 1);
        e[v].emplace_back(u, eid << 1 | 1);
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    res = n;
    if (k > 0 || (k & 1))
    {
        res += calc1(true) / 2;
        cout << res.val() << '\n';
        return;
    }
    if (k == 0)
    {
        res += calc0();
        cout << res.val() << '\n';
        return;
    }
    k = -k;
    for (int i = 1; i <= eid; i++)
    {
        auto [u, v] = es[i];
        dfs1(v, u, 1, i << 1);
        dfs1(u, v, 1, i << 1 | 1);
    }
    vector<ll> as;
    for (int i = 1; i <= n; i++)
    {
        as.push_back(a[i]);
    }
    sort(as.begin(), as.end());
    as.erase(unique(as.begin(), as.end()), as.end());
    for (int g = 1; g <= n; g++)
    {
        for (ll ca : as)
        {
            bool ok = false;
            mint cur = 1, su = 0;
            for (auto [u, i] : e[g])
            {
                int c = calc(buc[i], ca);
                ok |= c;
                su += c;
                f[i] = ++c;
                pf[i] = cur;
                cur *= f[i];
            }
            if (!ok)
            {
                continue;
            }
            mint ores = res;
            // clog << g << ' ' << ca << ' ' << cur.val() << ' ' << su.val() << endl;
            res += cur - 1 - su;
            cur = 1;
            for (size_t j = e[g].size(); j--; )
            {
                auto [u, i] = e[g][j];
                dfs2(u, g, ca + 1, pf[i] * cur - 1);
                cur *= f[i];
            }
            // clog << ' ' << (res - ores).val() << endl;
        }
    }
    cout << res.val() << '\n';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
