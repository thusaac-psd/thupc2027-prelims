#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); i++)
#define DF(i, a, b) for (int i = (a); i >= (b); i--)
inline void chkmin(int& a, int b) { if (a > b) a = b; }
inline void chkmax(int& a, int b) { if (a < b) a = b; }

const int N = 1000010, M = N << 1, mod = 1e9 + 7;   

int h[N], e[M], ne[M], idx, a[N];
int n, k, H;
int depth[N], fa[N], cnt[N];
bool valid[N];
int dp[N];
vector<int> path;
int id;

void add(int a, int b)
{
    e[idx] = b, ne[idx] = h[a], h[a] = idx++;
}

bool cmp(int x, int y)
{
    if (a[x] == a[y]) return x < y;
    return a[x] < a[y];
}

void dfs(int u, int father)
{
    fa[u] = father;
    path.push_back(u);
    if (father != -1) depth[u] = depth[father] + 1;
    else depth[u] = 0;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dfs(j, u);
    }
    if (cmp(id, u) && depth[u] + k == a[u] - a[id])
    {
        valid[u] = true;
        if (k < 0)
        {
            if (H > 0 && k % 2 == 0) cnt[path[(int)path.size() - H]]++;
        }
    }
    else
    {
        valid[u] = false;
    }
    path.pop_back();
}

void dp_special(int u, int father)
{
    dp[u] = valid[u];
    int sum = 0;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dp_special(j, u);
        sum += dp[j];
        if (sum >= mod) sum -= mod;
    }
    if (u != id) dp[u] += (1 + valid[u]) * sum;
    else dp[u] += sum;
    if (dp[u] >= mod) dp[u] -= mod;
}

void dp_normal(int u, int father)
{
    vector<int> sons;
    for (int i = h[u]; ~i; i = ne[i])
    {
        int j = e[i];
        if (j == father) continue;
        dp_normal(j, u);
        sons.push_back(j);
    }
    dp[u] = 0;
    if (sons.size())
    {
        vector<int> pref(sons.size());
        vector<int> suff(sons.size());
        pref[0] = cnt[sons[0]] + 1;
        F(i, 1, (int)sons.size() - 1)
            pref[i] = pref[i - 1] * (1 + cnt[sons[i]]) % mod;
        suff[(int)sons.size() - 1] = cnt[sons.back()] + 1;
        DF(i, (int)sons.size() - 2, 0)
            suff[i] = suff[i + 1] * (1 + cnt[sons[i]]) % mod;
        F(i, 0, (int)sons.size() - 1)
        {
            int cur = dp[sons[i]], coef = 1;
            if (i != 0) coef = pref[i - 1];
            if (i != (int)sons.size() - 1) coef = coef * suff[i + 1] % mod;
            (dp[u] += cur * coef) %= mod;
        }
        dp[u] += pref.back() - 1 + mod;
        dp[u] %= mod;
    }
}

void solve()
{
    cin >> n >> k;
    H = -k / 2;
    F(i, 1, n) h[i] = -1;
    idx = 0;
    F(i, 1, n - 1)
    {
        int a, b; cin >> a >> b;
        add(a, b), add(b, a);
    }
    F(i, 1, n) cin >> a[i];
    int res = 0;
    for (id = 1; id <= n; id++)
    {
        F(i, 1, n) cnt[i] = 0;
        dfs(id, -1);
        if (k > 0 || k <= 0 && k % 2 != 0)
        {
            res++;
            F(i, 1, n) if (i != id) res += valid[i];
            if (res >= mod) res -= mod;
        }
        else if (k == 0)
        {
            dp_special(id, -1);
            res += dp[id] + 1;
            if (res >= mod) res -= mod;
        }
        else
        {
            dp_normal(id, -1);
            res += dp[id] + 1;
            if (res >= mod) res -= mod;
        }
    }
    cout << res % mod << "\n";
}

signed main()
{
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    int te; cin >> te;
    while (te--) solve();
    return 0;
}