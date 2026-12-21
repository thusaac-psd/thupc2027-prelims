#include <bits/stdc++.h>
using namespace std;
template <int P> class mod_int
{
    using Z = mod_int;

private:
    static int mo(int x) { return x < 0 ? x + P : x; }

public:
    int x;
    int val() const { return x; }
    mod_int() : x(0) {}
    template <class T> mod_int(const T &x_) : x(x_ >= 0 && x_ < P ? static_cast<int>(x_) : mo(static_cast<int>(x_ % P))) {}
    bool operator==(const Z &rhs) const { return x == rhs.x; }
    bool operator!=(const Z &rhs) const { return x != rhs.x; }
    Z operator-() const { return Z(x ? P - x : 0); }
    Z pow(long long k) const
    {
        Z res = 1, t = *this;
        while (k)
        {
            if (k & 1)
                res *= t;
            if (k >>= 1)
                t *= t;
        }
        return res;
    }
    Z &operator++()
    {
        x < P - 1 ? ++x : x = 0;
        return *this;
    }
    Z &operator--()
    {
        x ? --x : x = P - 1;
        return *this;
    }
    Z operator++(int)
    {
        Z ret = x;
        x < P - 1 ? ++x : x = 0;
        return ret;
    }
    Z operator--(int)
    {
        Z ret = x;
        x ? --x : x = P - 1;
        return ret;
    }
    Z inv() const { return pow(P - 2); }
    Z &operator+=(const Z &rhs)
    {
        (x += rhs.x) >= P && (x -= P);
        return *this;
    }
    Z &operator-=(const Z &rhs)
    {
        (x -= rhs.x) < 0 && (x += P);
        return *this;
    }
    Z operator-() { return -x; }
    Z &operator*=(const Z &rhs)
    {
        x = 1ULL * x * rhs.x % P;
        return *this;
    }
    Z &operator/=(const Z &rhs) { return *this *= rhs.inv(); }
#define setO(T, o)                                  \
    friend T operator o(const Z &lhs, const Z &rhs) \
    {                                               \
        Z res = lhs;                                \
        return res o## = rhs;                       \
    }
    setO(Z, +) setO(Z, -) setO(Z, *) setO(Z, /)
#undef setO
        friend istream &operator>>(istream &is, mod_int &x)
    {
        long long tmp;
        is >> tmp;
        x = tmp;
        return is;
    }
    friend ostream &operator<<(ostream &os, const mod_int &x)
    {
        os << x.val();
        return os;
    }
};
const int P = 1'000'000'007;
using Z = mod_int<P>;
void solve()
{
    int n, k;
    cin >> n >> k;
    vector<int> val(n + 1);
    vector<vector<int>> a(n + 1);
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        a[u].emplace_back(v);
        a[v].emplace_back(u);
    }
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    vector<int> rk(n + 1);
    {
        vector<tuple<int, int>> vec;
        for (int i = 1; i <= n; i++)
            vec.emplace_back(val[i], i);
        sort(vec.begin(), vec.end());
        for (int i = 0; i < n; i++)
            rk[get<1>(vec[i])] = i + 1;
        // for (int i = 1; i <= n; i++)
        //     cerr << rk[i] << ' ';
        // cerr << '\n';
    }
    if ((k > 0) || (k & 1))
    {
        Z ans = n;
        for (int u = 1; u <= n; u++)
        {
            queue<int> q;
            vector<int> dis(n + 1, -1);
            dis[u] = 0;
            int x = u;
            q.emplace(u);
            while (!q.empty())
            {
                int u = q.front();
                q.pop();
                if (rk[x] < rk[u])
                    ans += abs(val[x] - val[u]) == dis[u] + k;
                for (int v : a[u])
                {
                    if (~dis[v])
                        continue;
                    dis[v] = dis[u] + 1;
                    q.emplace(v);
                }
            }
        }
        cout << ans << '\n';
        return;
    }
    /*
    k <= 0
    k even
    */
    k = -k / 2;
    Z ans = 0;
    if (k > 0)
    {
        for (int x = 1; x <= n; x++)
        {
            vector<Z> f(n + 1, 1); // f[v]: v 子树内选距离 u 恰好为 k 的点，方案数
            // vector<Z> g(n + 1, 0);  // g[v]: v 子树内最高点距离 u 严格大于 k 时的 dp 值
            vector<Z> dp(n + 1, 0); // dp[u]: 选完所有点，向上跳 k 步，还在 u 子树内
            vector<int> stk;
            vector<int> dep(n + 1, 0);
            vector<Z> pre(n + 1, 0);
            vector<Z> suf(n + 1, 0);
            auto ok = [&](int u) { return u == x ? 1 : dep[u] == val[u] - val[x] + 2 * k && rk[u] >= rk[x]; };
            auto dfs = [&](auto self, int u, int p) -> void
            {
                // cerr << u << ' ' << p << ' ' << x << '\n';
                stk.emplace_back(u);
                for (int v : a[u])
                {
                    if (v == p)
                        continue;
                    dep[v] = dep[u] + 1;
                    self(self, v, u);
                }
                // cerr << u << ' ' << dep[u] << ' ' << val[u] - val[x] + 2 * k << ' ' << ok(u) << '\n';
                // if (ok(u)) // 合法选点
                {
                    Z prod = 1;
                    for (int i = 0; i < a[u].size(); i++)
                    {
                        int v = a[u][i];
                        if (v == p)
                            continue;
                        pre[v] = prod;
                        prod *= f[v];
                    }
                    prod = 1;
                    for (int i = a[u].size() - 1; i >= 0; i--)
                    {
                        int v = a[u][i];
                        if (v == p)
                            continue;
                        suf[v] = prod;
                        prod *= f[v];
                    }
                    for (int v : a[u])
                    {
                        if (v == p)
                            continue;
                        Z prod = pre[v] * suf[v];
                        // for (int v2 : a[u])
                        // {
                        //     if (v2 == p || v2 == v)
                        //         continue;
                        //     prod *= f[v2];
                        // }
                        dp[u] += (dp[v] - 1) * prod;
                    }
                    prod = 1;
                    for (int v : a[u])
                    {
                        if (v == p)
                            continue;
                        prod *= f[v];
                    }
                    // if (u == 1 && x == 1)
                    //     cerr << prod << '\n';
                    dp[u] += prod;
                    if (ok(u) && dep[u] >= k - 1)
                        f[stk[dep[u] - (k - 1)]]++;
                }
                // if (dep[u] >= k)
                //     g[stk[dep[u] - k]] += dp[u];
                // for (int v : a[u])
                // {
                //     if (v == p)
                //         continue;
                //     g[u] += g[v];
                // }
                stk.pop_back();
            };
            dfs(dfs, x, 0);
            // cerr << "get dp: " << x << ' ' << dp[x] << '\n';
            ans += dp[x];
            // for (int i = 1; i <= n; i++)
            //     cerr << dp[i] << ' ';
            // cerr << '\n';
        }
        cout << ans << '\n';
    }
    else
    {
        for (int x = 1; x <= n; x++)
        {
            vector<Z> f(n + 1, 0);
            vector<int> dep(n + 1, 0);
            auto ok = [&](int u) { return u == x ? 1 : dep[u] == val[u] - val[x] + 2 * k && rk[u] >= rk[x]; };
            auto dfs = [&](auto self, int u, int p) -> void
            {
                // cerr << u << ' ' << p << ' ' << x << '\n';
                int son = 0;
                for (int v : a[u])
                {
                    if (v == p)
                        continue;
                    son++;
                    dep[v] = dep[u] + 1;
                    self(self, v, u);
                }
                f[u] = 1;
                for (int v : a[u])
                {
                    if (v == p)
                        continue;
                    f[u] += f[v] - 1;
                }
                f[u] *= (u == x ? 1 : ok(u) + 1);
                // cerr << u << ' ' << f[u] << '\n';
            };
            dfs(dfs, x, 0);
            // cerr << "get dp: " << x << ' ' << dp[x] << '\n';
            ans += f[x];
            // for (int i = 1; i <= n; i++)
            //     cerr << dp[i] << ' ';
            // cerr << '\n';
        }
        cout << ans << '\n';
    }
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}