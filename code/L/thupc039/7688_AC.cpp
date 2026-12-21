#include <bits/stdc++.h>
using namespace std;

template<int mod>
struct ModInt {
    using u64 = unsigned long long;
    using u128 = __uint128_t;

    int v;

    static constexpr u64 im = u64(-1) / mod + 1;

    static int reduce(u64 z) {
        u64 x = (u128(z) * im) >> 64;
        u64 y = x * mod;
        return z - y + (z < y ? mod : 0);
    }

    ModInt(int x = 0) {
        v = x;
    }

    ModInt& operator+=(const ModInt &o) {
        v += o.v;
        if (v >= mod) v -= mod;
        return *this;
    }

    ModInt& operator-=(const ModInt &o) {
        v -= o.v;
        if (v < 0) v += mod;
        return *this;
    }

    ModInt& operator*=(const ModInt &o) {
        v = reduce((u64)v * o.v);
        return *this;
    }

    ModInt pow(long long n) const {
        ModInt a = *this, res = 1;
        while (n) {
            if (n & 1) res *= a;
            a *= a, n >>= 1;
        }
        return res;
    }

    ModInt inv() const {
        return pow(mod - 2);
    }

    ModInt& operator/=(const ModInt &o) {
        return *this *= o.inv();
    }

    friend ModInt operator+(ModInt a, const ModInt &b) { return a += b; }
    friend ModInt operator-(ModInt a, const ModInt &b) { return a -= b; }
    friend ModInt operator*(ModInt a, const ModInt &b) { return a *= b; }
    friend ModInt operator/(ModInt a, const ModInt &b) { return a /= b; }

    ModInt operator-() const {
        return v ? ModInt(mod - v) : ModInt(0);
    }

    friend ostream& operator<<(ostream &os, const ModInt &x) {
        return os << x.v;
    }
};

const int N = 2000;
using mint = ModInt<1000000007>;

int n, k;
vector<int> adj[N + 10];
int a[N + 10], id[N + 10], cnt[N + 10], dep[N + 10], stk[N + 10];
mint dp[N + 10];

void dfs(int pa, int u, mint &res, int rt) {
    stk[dep[u]] = u; int flag = (a[u] > a[rt] || (a[u] == a[rt] && u > rt)) && a[u] - a[rt] == dep[u] + k;
    if (flag) {
        if (k % 2 != 0 || k > 0) res += 1;
        else if (k != 0) ++cnt[stk[dep[u] + k / 2 + 1]];
    }
    mint f = 1, g = 0;
    for (int v : adj[u]) if (v != pa) {
        dep[v] = dep[u] + 1; dfs(u, v, res, rt);
        g = g * (cnt[v] + 1) + f * dp[v]; f *= (cnt[v] + 1);
    }
    if (k == 0) dp[u] = (g + 1) * (flag + 1) - 1;
    else dp[u] = f + g - 1;
}

mint solve(int rt) {
    mint res = 0; fill(cnt + 1, cnt + n + 1, 0), dep[rt] = 0;
    dfs(0, rt, res, rt); return res + dp[rt] + 1;
}

void work() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) adj[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) cin >> a[i];

    mint ans = 0;
    for (int i = 1; i <= n; ++i) ans += solve(i);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T; cin >> T; while (T--) work();
    return 0;
}