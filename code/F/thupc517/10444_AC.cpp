#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e5 + 5;
int T, n, p[N], q[N];
ll a[N], r[65];
vector<int> b[65][42];

struct Op { int d, x, y, z; };
vector<Op> ans;

inline ll rd() {
    ll x = 0; char c = getchar();
    while (c < '0' || c > '9') c = getchar();
    while (c >= '0' && c <= '9') x = x * 10 + (c ^ 48), c = getchar();
    return x;
}

inline void solve() {
    n = rd();
    ll S = 0;
    for (int i = 1; i <= n; ++i) a[i] = rd(), S += a[i];

    int P = 0, Q = 0;
    for (int i = 1; i <= n; ++i) {
        if (S % a[i]) { puts("No"); return; }
        ll t = S / a[i];
        p[i] = q[i] = 0;
        while (!(t & 1)) t >>= 1, ++p[i];
        while (t % 3 == 0) t /= 3, ++q[i];
        if (t != 1) { puts("No"); return; }
        if (p[i] > P) P = p[i];
        if (q[i] > Q) Q = q[i];
    }

    for (int x = 0; x <= P; ++x)
        for (int y = 0; y <= Q; ++y) b[x][y].clear();
    for (int i = 1; i <= n; ++i) b[P - p[i]][Q - q[i]].push_back(i);

    ans.clear();
    for (int y = 0; y < Q; ++y) {
        r[P] = (3 - (int)(b[P][y].size() % 3)) % 3;
        for (int x = P - 1; x >= 0; --x) {
            ll nd = 2 * r[x + 1] - (ll)b[x][y].size();
            r[x] = (nd >= 0 ? nd : (nd % 3 + 3) % 3);
            if (r[x] > n) { puts("No"); return; }
        }
        if (r[0] != 0) { puts("No"); return; }

        for (int x = 0; x <= P; ++x) {
            int u = (x < P ? (int)r[x + 1] : 0);
            auto &v = b[x][y];
            while (u--) {
                int i = v.back(); v.pop_back();
                int j = v.back(); v.pop_back();
                ans.push_back({2, i, j, 0});
                b[x + 1][y].push_back(min(i, j));
            }
            while (!v.empty()) {
                int i = v.back(); v.pop_back();
                int j = v.back(); v.pop_back();
                int k = v.back(); v.pop_back();
                ans.push_back({3, i, j, k});
                b[x][y + 1].push_back(min({i, j, k}));
            }
        }
    }

    for (int x = 0; x < P; ++x) {
        auto &v = b[x][Q];
        if (v.size() & 1) { puts("No"); return; }
        while (!v.empty()) {
            int i = v.back(); v.pop_back();
            int j = v.back(); v.pop_back();
            ans.push_back({2, i, j, 0});
            b[x + 1][Q].push_back(min(i, j));
        }
    }
    if (b[P][Q].size() != 1) { puts("No"); return; }

    puts("Yes");
    printf("%d\n", (int)ans.size());
    for (auto &o : ans) {
        if (o.d == 2) printf("2 %d %d\n", o.x, o.y);
        else printf("3 %d %d %d\n", o.x, o.y, o.z);
    }
}

int main() {
    T = rd();
    while (T--) solve();
    return 0;
}