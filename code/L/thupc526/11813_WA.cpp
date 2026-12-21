// 15.20
#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N = 2050;
const int MOD = 1e9 + 7;
const int INF = 0x3f3f3f3f;

inline void add(int &a, int b) { a += b; (a >= MOD) && (a -= MOD); }
inline int lg(int x) { return 31 ^ __builtin_clz(x); }

struct Edge {
    int v, next;
} pool[2 * N]; int ne, head[N];
inline void addEdge(int u, int v) {
    pool[++ne] = {v, head[u]}, head[u] = ne;
}

int T, n, k, k0, ans;
int a[N], a1[N], inv[N], rt;

namespace segt {
    int n1;
    int tr[N << 1];
    void build(int _n) {
        n1 = 1 << lg(_n + 3) + 1;
        for(int i = 1; i < 2 * n1; i++) tr[i] = 1;
    }
    void mul(int l, int r, int v) {
        for(l += n1 - 1, r += n1 + 1; l ^ r ^ 1; l >>= 1, r >>= 1) {
            if(~l & 1) tr[l ^ 1] = (ll)tr[l ^ 1] * v % MOD;
            if(r & 1) tr[r ^ 1] = (ll)tr[r ^ 1] * v % MOD;
        }
    }
    int query(int p) {
        int res = 1;
        for(p += n1; p; p >>= 1) res = (ll)res * tr[p] % MOD;
        return res;
    }
}

int dep[N], dfn[N], sz[N], deg[N], dt;
vector<int> b[N]; int cur[N];
void dfs1(int u, int a0) {
    dep[u] = dep[a0] + 1, dfn[u] = ++dt, sz[u] = 1, deg[u] = 0;
    if(a1[u] > a1[rt] && a[u] - a[rt] + 2 * k == dep[u] - 1) b[dep[u]].push_back(u);
    for(int e = head[u]; e; e = pool[e].next) {
        int v = pool[e].v; if(v == a0) continue;
        ++deg[u];
        dfs1(v, u), sz[u] += sz[v];
    }
}

void dfs2(int u, int a0) {
    vector<int> c[deg[u] + 2]; bool self = false;
    if(k == 0) {
        int t = dep[u];
        if(cur[t] < b[t].size() && b[t][cur[t]] == u) {
            self = true;
            segt::mul(a1[u], n, 2);
        }
    } else for(int e = head[u], i = -1; e; e = pool[e].next) {
        int v = pool[e].v; if(v == a0) continue; i++;
        int t = dep[u] + k;
        if(t > n) continue;
        while(cur[t] < b[t].size() && dfn[b[t][cur[t]]] < dfn[v] + sz[v])
            c[i].push_back(a1[b[t][cur[t]++]]);
        sort(c[i].begin(), c[i].end()), c[i].push_back(n + 1);
        for(int j = c[i].size() - 2; j >= 0; j--) {
            segt::mul(c[i][j], c[i][j + 1] - 1, j + 2);
        }
    }
    if(a1[u] > a1[rt] && a[u] - a[rt] == dep[u] - 1 + k0) {
        add(ans, segt::query(a1[u] - 1));
    }
    for(int e = head[u], i = -1; e; e = pool[e].next) {
        int v = pool[e].v; if(v == a0) continue; i++;
        for(int j = c[i].size() - 2; j >= 0; j--) {
            segt::mul(c[i][j], c[i][j + 1] - 1, inv[j + 2]);
        }
        dfs2(v, u);
        for(int j = c[i].size() - 2; j >= 0; j--) {
            segt::mul(c[i][j], c[i][j + 1] - 1, j + 2);
        }
    }
    if(k == 0) {
        if(self) segt::mul(a1[u], n, inv[2]);
    } else {
        for(int i = 0; i < deg[u]; i++) {
            for(int j = c[i].size() - 2; j >= 0; j--) {
                segt::mul(c[i][j], c[i][j + 1] - 1, inv[j + 2]);
            }
        }
    }
}

void lisanhua() {
    static int num[N], nn; nn = 0;
    for(int i = 1; i <= n; i++) num[++nn] = a[i];
    sort(num + 1, num + 1 + nn);
    for(int i = 1; i <= n; i++) a1[i] = lower_bound(num + 1, num + 1 + nn, a[i]) - num, num[a1[i]]--;
}

void clear() {
    ne = 0; ans = 0;
    for(int i = 1; i <= n; i++) head[i] = 0;
}

int main() {

    inv[1] = 1;
    for(int i = 2; i < N; i++) inv[i] = MOD - (ll)inv[MOD % i] * (MOD / i) % MOD;

    cin >> T;
    while(T--) {
        cin >> n >> k; clear();
        for(int i = 1; i <= n - 1; i++) {
            int u, v; cin >> u >> v;
            addEdge(u, v), addEdge(v, u);
        }
        for(int i = 1; i <= n; i++) cin >> a[i];
        lisanhua();
        k0 = k;
        if(k > 0 || (k & 1)) k = INF;
        else k = -k / 2;
        segt::build(n);
        for(rt = 1; rt <= n; rt++) {
            dt = 0;
            for(int i = 1; i <= n; i++) b[i].clear(), cur[i] = 0;
            dfs1(rt, 0);
            dfs2(rt, 0);
        }
        add(ans, n);
        cout << ans << '\n';
    }

    return 0;
}