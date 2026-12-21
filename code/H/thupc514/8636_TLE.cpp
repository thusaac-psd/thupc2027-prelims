#include <bits/stdc++.h>
#include <ostream>
#define int long long
using namespace std;
#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using ll = long long;
using ull = unsigned long long;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vector<int>>;
using vvll = vector<vector<ll>>;

template <class T>
using pq = priority_queue<T>;
template <class T>
using pqg = priority_queue<T, vector<T>, greater<T>>;

ostream &operator<<(ostream &os, i128 x) {
    if (x == 0)
        return os << '0';
    u128 v = (u128)x;
    if (x < 0)
        os << '-', v = -v;
    string s;
    for (; v > 0; v /= 10)
        s.push_back((char)('0' + v % 10));
    reverse(s.begin(), s.end());
    return os << s;
}

#ifdef LOCAL
#define dbg(x) cerr << "[L" << __LINE__ << "] " << #x << " = " << (x) << '\n'
#else
#define dbg(x) ((void)0)
#endif

struct Node {
    int w;
    int add, neg;
};

void dfs(int u, vvi &G, vector<Node> &node, vi &a, vi &fa) {
    multiset<int> add, neg;
    int basew = 0;
    for (auto v : G[u]) {
        if (v == fa[u])
            continue;
        fa[v] = u;
        dfs(v, G, node, a, fa);
        int w, a, n;
        Node uuuuu = node[v];
        w = uuuuu.w, a = uuuuu.add, n = uuuuu.neg;
        basew += w;

        if (a != 0)
            add.emplace(a);
        if (n != 0)
            neg.emplace(n);
    }
    if (add.empty() && neg.empty()) {
        if (a[u] > 0) {
            node[u].neg = a[u], node[u].w = a[u];
        } else {
            node[u].add = -a[u], node[u].w = -a[u];
        }
        return;
    }

    // cout << "Current:" << u << "\n";
    // cout << "SETADD:" << "\n";
    // for (auto t : add) {
    // cout << t << " ";
    // }
    // cout << "\nSETNEG:" << "\n";
    // for (auto t : neg) {
    // cout << t << " ";
    // }
    // cout << "\n";

    int curneg = 0, curadd = 0;
    int bias = 0;
    if (neg.size() > 1) {
        int cnt = neg.size();
        while (!neg.empty() && neg.size() > 1) {
            cnt = neg.size();
            int n = *neg.begin();
            n -= bias;
            bias += n;
            int dlt = (cnt - 1) * n;
            basew -= dlt;
            curneg += n;
            a[u] -= n;
            neg.erase(n);
        }
    }
    bias = 0;
    if (add.size() > 1) {
        int cnt = add.size();
        while (!add.empty() && add.size() > 1) {
            cnt = add.size();
            int A = *add.begin();
            A -= bias;
            bias += A;
            int dlt = (cnt - 1) * A;
            basew -= dlt;
            curadd += A;
            a[u] += A;
            add.erase(A);
        }
    }
    if (a[u] > 0) {
        int A = 0, n = 0;
        if (!add.empty())
            A = *add.begin();
        if (!neg.empty())
            n = *neg.begin();
        if (a[u] - n >= -A) {
            curneg += n;
            a[u] -= n;
            if (a[u] < 0) {
                curadd += -a[u];
                a[u] = 0;
            }
        } else {
            a[u] += A;
            curadd += A;
            curneg += a[u];
            a[u] = 0;
        }
        basew += a[u];
        curneg += a[u];
    } else {
        int A = 0, n = 0;
        if (!add.empty())
            A = *add.begin();
        if (!neg.empty())
            n = *neg.begin();
        if (a[u] + A <= n) {
            curadd += A;
            a[u] += A;
            if (a[u] > 0) {
                curneg += a[u];
                a[u] = 0;
            }
        } else {
            a[u] -= n;
            curneg += n;
            curadd += abs(a[u]);
            a[u] = 0;
        }
        basew += -a[u];
        curadd += -a[u];
    }
    node[u].w = basew;
    node[u].neg = curneg;
    node[u].add = curadd;
};

void solve() {
    int n;
    cin >> n;

    vvi G(n + 1);
    vector<Node> node(n + 1);
    vi a(n + 1);
    vi fa(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }

    dfs(1, G, node, a, fa);

    //    for (int i = 1; i <= n; i++) {
    //        auto [w, a, n] = node[i];
    //        cout << "Weight:" << w << " Add:" << a << " Neg:" << n << "\n";
    //    }

    cout << node[1].w << "\n";
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
