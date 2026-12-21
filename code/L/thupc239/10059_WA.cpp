// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
// #define int ll
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

#define ONLINE_JUDGE

constexpr int mod = 1000000007;
ll qpow(ll b, ll e) {
    b %= mod, e %= mod - 1;
    ll r = 1;
    while (e) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod, e >>= 1;
    }
    return r;
}

inline ll rev(ll x) {
    return qpow(x, mod - 2);
}

constexpr int maxn = 2010;

ll rev2;

int n;
ll k;
vector<int> V[maxn];
ll a[maxn];
int dis[maxn][maxn];

ll ans;

inline void madd(ll &r, ll d) {
    r = (r + d) % mod;
}

// 0: undecided, 1: inc, 2: dec
ll f[maxn][3];
void dfs1(int u, int s, int fr) {
    if (u != s) {
        f[u][0] = f[fr][0], f[u][1] = f[fr][1], f[u][2] = f[fr][2];
        if (a[u] == a[s] + dis[s][u])
            madd(f[u][1], (f[fr][0] + f[fr][1])), madd(ans, f[fr][0] + f[fr][1]);
        else if (a[u] == a[s] - dis[s][u])
            madd(f[u][2], (f[fr][0] + f[fr][2])), madd(ans, f[fr][0] + f[fr][2]);
    }

    for (int v : V[u]) {
        if (v != fr)
            dfs1(v, s, u);
    }
}

ll pow2[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    rev2 = rev(2);

    int T; cin >> T;
    while (T--) {
        cin >> n >> k;
        pow2[0] = 1;
        rep (i, 1, n) pow2[i] = pow2[i - 1] * 2 % mod;
        rep (i, 1, n) V[i].clear();
        rep (i, 2, n) {
            int u, v;
            cin >> u >> v;
            V[u].push_back(v);
            V[v].push_back(u);
        }
        rep (i, 1, n) cin >> a[i];

        rep (s, 1, n) {
            queue<int> que;
            que.push(s);
            vector<int> vis(n + 1, 0);
            vis[s] = 1;
            dis[s][s] = 0;
            while (!que.empty()) {
                int u = que.front(); que.pop();
                int dist = dis[s][u];
                for (int v : V[u]) {
                    if (vis[v]) continue;
                    que.push(v);
                    dis[s][v] = dist + 1;
                    vis[v] = 1;
                }
            }
        }

        ans = 0;

        if (k == 0) {
            rep (s, 1, n) {
                f[s][0] = 1;
                f[s][1] = f[s][2] = 0;
                dfs1(s, s, 0);
            }
            ans = ans * rev2 % mod;
        } else {
            if (k < 0 && k % 2 == 0) {
                vector<int> cands;
                rep (i, 1, n) cands.push_back(i);
                sort(cands.begin(), cands.end(), [](auto &u, auto &v){ return a[u] < a[v]; });
                rep (cent, 1, n) {
                    vector<int> pts;
                    for (int x : cands)
                        if (dis[cent][x] == -k / 2)
                            pts.push_back(x);

                    for (int l = 0; l < pts.size(); ++l) {
                        int r = l;
                        while (r + 1 < pts.size() && a[pts[r + 1]] == a[pts[r]])
                            ++r;
                        
                        if (r - l + 1 >= 3) {
                            ll cont = pow2[r - l + 1] - (r - l + 1) - (r - l + 1) * (r - l) / 2 - 1;
                            ans = (ans + cont) % mod;
                        }
                    }
                }   
            }

            rep (u, 1, n) rep (v, u + 1, n) {
                if (abs(a[u] - a[v]) == dis[u][v] + k)
                    ++ans;
            }
        }

        ans += n;
        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}