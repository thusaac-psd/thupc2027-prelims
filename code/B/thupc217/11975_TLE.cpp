#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;

// ====================================================================================================
// https://codeforces.com/blog/entry/60737
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
// ====================================================================================================

constexpr int MAXN = 1.5e5 + 5;
// constexpr ll MOD = 1e9 + 7;
// constexpr ll MOD = 998244353;
// constexpr ld EPS = 1e-12;
// constexpr double PI = acos(-1.0);

// const ll SH_B1 = 131, SH_M1 = 1000000007;
const uint32_t SH_B1 = 131;
const ll SH_B2 = 13331, SH_M2 = 1000000009;

// ll sh_p1[MAXN], sh_p2[MAXN];
// ll sh_h1[MAXN], sh_h2[MAXN];
// vector<int> sh_p1, sh_p2, sh_h1, sh_h2;
vector<uint32_t> sh_p1;
vector<int> sh_p2;

void sh_init_pow(int suml) {
    sh_p1.assign(suml + 1, 1);
    sh_p2.assign(suml + 1, 1);
    for (int i = 1; i <= suml; i++) {
        // sh_p1[i] = int(ll(sh_p1[i - 1]) * SH_B1 % SH_M1);
        sh_p1[i] = sh_p1[i - 1] * SH_B1;
        sh_p2[i] = int(ll(sh_p2[i - 1]) * SH_B2 % SH_M2);
    }
}

// void sh_init(const string &s) {
//     int n = int(s.size());
//     // sh_p1[0] = sh_p2[0] = 1;
//     sh_h1.resize(n + 1);
//     sh_h2.resize(n + 1);
//     sh_h1[0] = sh_h2[0] = 0;
//     for (int i = 1; i <= n; i++) {
//         // sh_p1[i] = sh_p1[i - 1] * SH_B1 % SH_M1;
//         // sh_p2[i] = sh_p2[i - 1] * SH_B2 % SH_M2;
//         sh_h1[i] = int((ll(sh_h1[i - 1]) * SH_B1 + s[i - 1]) % SH_M1);
//         sh_h2[i] = int((ll(sh_h2[i - 1]) * SH_B2 + s[i - 1]) % SH_M2);
//     }
// }

// pair<ll, ll> sh_get(int l, int r) {
//     ll x1 = (ll(sh_h1[r]) - ll(sh_h1[l - 1]) * ll(sh_p1[r - l + 1]) % SH_M1 + SH_M1) % SH_M1;
//     ll x2 = (ll(sh_h2[r]) - ll(sh_h2[l - 1]) * ll(sh_p2[r - l + 1]) % SH_M2 + SH_M2) % SH_M2;
//     return {x1, x2};
// }

struct edge {
    int u, v, w;
    edge() {}
    edge(int _u, int _v, int _w): u(_u), v(_v), w(_w) {}
};

vector<edge> es;
vector<int> wgts;
// unordered_map<ull, int> mp;

// ====================================================================================================
// https://codeforces.com/blog/entry/62393
// https://oi-wiki.org/ds/hash/#%E9%97%AD%E6%95%A3%E5%88%97%E6%B3%95
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

// struct __attribute__((packed)) slot {
struct slot {
    ull k;
    int v;
};

struct Hash {
    // vector<ull> ks;
    // vector<int> vals;
    int M;
    vector<slot> tab;
    custom_hash ch;

    Hash(int mx) {
        M = 1;
        while (M < mx * 2) M <<= 1;
        tab.assign(M, {0, 0});
    }

    int& operator[](ull n) {
        // 返回一个指向对应 Hash[Key] 的引用
        // 修改成不为 0 的值，0 时视为空
        int idx = int(ch(n)) & (M - 1);
        while (tab[idx].v != 0 && tab[idx].k != n) {
            idx = (idx + 1) & (M - 1);
        }
        tab[idx].k = n;
        return tab[idx].v;
    }
};
// ====================================================================================================

void solve() {
    int n;
    cin >> n;
    vector<string> s(n + 1);
    int mx = 0, mi = INT_MAX / 2;
    int suml = 0;
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        int l = s[i].size();
        mx = max(mx, l);
        mi = min(mi, l);
        suml += l;
    }
    sh_init_pow(mx);
    es.reserve(suml * 2);
    wgts.assign(mi + 1, -1);
    int m = n;
    {
        Hash mp(suml);
        for (int i = 1; i <= n; i++) {
            // sh_init(s[i]);
            int l = s[i].size();
            uint32_t h1 = 0;
            ll h2 = 0;
            for (int j = 1; j <= l; j++) {
                // h1 = (h1 * SH_B1 + s[i][j - 1]) % SH_M1;
                h1 = h1 * SH_B1 + uint32_t(s[i][j - 1]);
                h2 = (h2 * SH_B2 + s[i][j - 1]) % SH_M2;
                ull k = (ull(h1) << 32 | ull(h2)) + 1ull;
                int &idx = mp[k];
                if (idx == 0) {
                    idx = ++m;
                }
                edge e = edge(idx, i, wgts[min(j, mi)]);
                es.push_back(e);
                wgts[min(j, mi)] = es.size() - 1;
            }
        }
        for (int i = 1; i <= n; i++) {
            // sh_init(s[i]);
            int l = s[i].size();
            uint32_t h1 = 0;
            ll h2 = 0;
            for (int j = 1; j <= l; j++) {
                // auto [k1, k2] = sh_get(l - j + 1, l);
                // h1 = (h1 + ll(s[i][l - j]) * sh_p1[j - 1]) % SH_M1;
                h1 += uint32_t(s[i][l - j]) * sh_p1[j - 1];
                h2 = (h2 + ll(s[i][l - j]) * sh_p2[j - 1]) % SH_M2;
                ull k = (ull(h1) << 32 | ull(h2)) + 1ull;
                // auto it = mp.find(k);
                // if (it != mp.end()) {
                //     edge e = edge(i, it->second, wgts[min(j, mi)]);
                //     es.push_back(e);
                //     wgts[min(j, mi)] = es.size() - 1;
                // }
                int idx = mp[k];
                if (idx != 0) {
                    edge e = edge(i, idx, wgts[min(j, mi)]);
                    es.push_back(e);
                    wgts[min(j, mi)] = es.size() - 1;
                }
            }
        }
    }
    vector<string>().swap(s);
    vector<uint32_t>().swap(sh_p1);
    vector<int>().swap(sh_p2);
    // vector<int>().swap(sh_h1);
    // vector<int>().swap(sh_h2);

    // for (auto e : es) {
    //     cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
    // }
    int ans = mi;

    vector<int> nxt(es.size(), -1);
    queue<int> q;
    vector<int> dis(m + 1, 0);
    vector<int> hds(m + 1, -1);
    dis[1] = mi;
    int seen = 1;
    for (int j = mi; j >= 1 && seen < n; j--) {
        for (int eid = wgts[j]; eid != -1; eid = es[eid].w) {
            nxt[eid] = hds[es[eid].u];
            hds[es[eid].u] = eid;
            if (dis[es[eid].u] > 0 && dis[es[eid].v] == 0) {
                dis[es[eid].v] = j;
                if (es[eid].v <= n) seen++;
                q.push(es[eid].v);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int eid = hds[u]; eid != -1; eid = nxt[eid]) {
                if (dis[es[eid].v] == 0) {
                    dis[es[eid].v] = j;
                    q.push(es[eid].v);
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        ans = min(ans, dis[i]);
    }
    if (ans == 0) {
        cout << ans << '\n';
        return;
    }

    dis.assign(m + 1, 0);
    hds.assign(m + 1, -1);
    dis[1] = mi;
    seen = 1;
    for (int j = mi; j >= 1 && seen < n; j--) {
        for (int eid = wgts[j]; eid != -1; eid = es[eid].w) {
            nxt[eid] = hds[es[eid].v];
            hds[es[eid].v] = eid;
            if (dis[es[eid].v] > 0 && dis[es[eid].u] == 0) {
                dis[es[eid].u] = j;
                if (es[eid].u <= n) seen++;
                q.push(es[eid].u);
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int eid = hds[u]; eid != -1; eid = nxt[eid]) {
                if (dis[es[eid].u] == 0) {
                    dis[es[eid].u] = j;
                    q.push(es[eid].u);
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        ans = min(ans, dis[i]);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    // cin >> T;
    T = 1;
    while (T--) solve();
}
