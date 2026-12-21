#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
const int N = 150005, M = 15200005, E = 31000005, mod = 1e9 + 7, base = 37;
int n, nn;
__gnu_pbds::gp_hash_table<int, int>q;
vector<int>G[N], h[N];

int head[M], nxt[E], to[E], tot;
int que[M];
string s[N];
bool vis[E];


inline void add(int u, int v) {
    if(!u || !v) return ;
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
inline void _clear() {
    tot = 0;
    memset(head, 0, sizeof(int) * (nn + 1));
    memset(vis, 0, sizeof(bool) * (nn + 1));
}
// void bfs(int x) {
//     vis[x] = 1;
//     for (int y : g[x])
//         if (!vis[y])
//             bfs(y);
// }
void bfs(int x) {
    int l = 0, r = 0;
    que[r++] = x;
    vis[x] = 1;
    while(l < r) {
        int u = que[l++];
        for(int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            if(!vis[v]) {
                vis[v] = 1, que[r++] = v;
            }
        }
    }
}
/*
4
abcd
cdxab
cdyab
cdzab
*/
int ch(int mid) {
    _clear();
    // for (int i = 1; i <= nn; i++)
    //     g[i].clear(), vis[i] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < (int)s[i].size(); j++) {
            if (j >= mid)
            add(G[i][j], i);
            if ((int)s[i].size() - j >= mid)
            add(i, h[i][j]);
        }
    }
    int f = 0;
    bfs(1);
    for (int i = 1; i <= n; i++)
        if (!vis[i])
            return 0;
    _clear();
    // for (int i = 1; i <= nn; i++)
    //     g[i].clear(), vis[i] = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j < (int)s[i].size(); j++) {
            if (j >= mid)
                add(i, G[i][j]);

                // g[i].push_back(G[i][j]);
            if ((int)s[i].size() - j >= mid)
                add(h[i][j], i);

                // g[h[i][j]].push_back(i);
        }
    }
    bfs(1);
    for (int i = 1; i <= n; i++)
        if (!vis[i])
            return 0;
    return 1;
}

signed main() {
    ios::sync_with_stdio(false), cin.tie(nullptr);
    cin >> n;
    nn = n;
    int ma = 0;
    for (int i = 1; i <= n; i++)
        cin >> s[i], ma = max(ma, (int)s[i].size());
    for (int i = 1; i <= n; i++) {
        s[i] = " " + s[i];
        G[i].resize(s[i].size() + 2);
        h[i].resize(s[i].size() + 2);
        G[i][0] = 0;
        for (int j = 1; j < (int)s[i].size(); j++) {
            G[i][j] = (1LL * G[i][j - 1] * base + s[i][j] - 'a' + 1) % mod;
        }
        int w = 1;
        h[i][s[i].size()] = 0;
        for (int j = s[i].size() - 1; j >= 1; j--) {
            h[i][j] = (h[i][j + 1] + 1LL * w * (s[i][j] - 'a' + 1)) % mod;
            w = 1LL * w * base % mod;
        }
        for (int j = 1; j < (int)s[i].size(); j++) {
            int z = G[i][j];
            int &v = q[z];
            if(!v) v = ++nn;
            G[i][j] = v;
            // if (q.find(z) == q.end())
            //     q[z] = ++nn;
            // G[i][j] = q[z];
            // z = h[i][j];
            // if (q.find(z) == q.end())
            //     q[z] = ++nn;
            // h[i][j] = q[z];
        }
    }
    for(int i = 1; i <= n; ++i) {
        for (int j = 1; j < (int)s[i].size(); j++) {
            int z = h[i][j];
            auto it = q.find(z);
            if(it == q.end()) h[i][j] = 0;
            else h[i][j] = it -> second;
        }
    }
    decltype(q)().swap(q);
    int l = 1, r = ma, ans = 0;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (ch(mid))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    std::cout << ans;

}