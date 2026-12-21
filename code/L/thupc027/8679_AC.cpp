#include <cstdio>
#include <vector>
#include <algorithm>

int read() {
    int num = 0;
    char c = getchar(), f = 1;
    while (c < '0' || c > '9') {
        f = c ^ '-', c = getchar();
    }
    while (c >= '0' && c <= '9') {
        num = num * 10 + (c & 15), c = getchar();
    }
    return (f ? num : -num);
}

const int MOD = 1000000007;

int abs(int x) {
    return ((x > 0) ? x : -x);
}

void add(int &x, int y) {
    x += y, x -= ((x >= MOD) ? MOD : 0);
}

int n, K, head[2000], to[4000], nxt[4000], a[2000], b[2000][2000], d[2000][2000], ans, ind[4000], pre_y[2000], pre_z[2000], N[2000], cnt_ind[4000], len, P[2000], Q[2000];
std::vector<std::pair<int, int>> f[4000], tmp[2000];
std::vector<int> V[2000], C[4000];
std::pair<int, int> p[2000];

int getF(int i, int x) {
    while (ind[i] < f[i].size() && f[i][ind[i]].first < x) {
        ind[i] ++;
    }
    return ((ind[i] < f[i].size() && f[i][ind[i]].first == x) ? f[i][ind[i]].second : 0);
}

int getCnt(int i, int x) {
    int res = 0;
    while (cnt_ind[i] < C[i].size() && C[i][cnt_ind[i]] <= x) {
        res += (C[i][cnt_ind[i] ++] == x);
    }
    return res;
}

void addEdge(int id, int u, int v) {
    to[id] = v, nxt[id] = head[u], head[u] = id;
    return;
}

int count(int id, int fa, int depth, int x) {
    int res = (abs(x - a[id]) == depth + K);
    for (int i = head[id]; i; i = nxt[i]) {
        if (to[i] ^ fa) {
            res += count(to[i], id, depth + 1, x);
        }
    }
    return res;
}

void init() {
    n = read(), K = read();
    for (int i = 0; i < n; i ++) {
        head[i] = 0;
    }
    for (int i = 1; i < n; i ++) {
        int u = read() - 1, v = read() - 1;
        addEdge(i << 1, u, v), addEdge(i << 1 | 1, v, u);
    }
    for (int i = 0; i < n; i ++) {
        a[i] = read();
    }
    return;
}

void disInit(int id, int fa, int rt, int bl, int depth) {
    d[id][rt] = depth, b[id][rt] = bl;
    for (int i = head[id]; i; i = nxt[i]) {
        if (to[i] ^ fa) {
            disInit(to[i], id, rt, bl, depth + 1);
        }
    }
    return;
}

void dfsInit(int id, int up) {
    for (int i = head[id]; i; i = nxt[i]) {
        if (i ^ up) {
            dfsInit(to[i], i ^ 1), ind[i ^ 1] = cnt_ind[i] = 0;
        }
    }
    if (!~up) {
        return;
    }
    if (!K) {
        for (int x: V[id]) {
            int tmp = 0;
            for (int i = head[id]; i; i = nxt[i]) {
                if (i == up) {
                    continue;
                }
                add(tmp, getF(i ^ 1, x - 1));
            }
            if (x == a[id]) {
                add(tmp, tmp + 1);
            }
            f[up].push_back({x, tmp});
        }
        return;
    }
    for (int x: V[id]) {
        int y = 0, z = 1;
        for (int i = head[id]; i; i = nxt[i]) {
            if (i == up) {
                continue;
            }
            int p = getF(i ^ 1, x - 1), q = 1 + getCnt(i, x);
            y = (1llu * y * q + 1llu * z * p) % MOD, z = 1llu * z * q % MOD;
        }
        int res = y;
        add(res, z), add(res, MOD - 1);
        if (res) {
            f[up].push_back({x, res});
        }
    }
    return;
}

void dfs(int id, int up) {
    len = 0;
    for (int i = head[id]; i; i = nxt[i]) {
        N[len ++] = i, ind[i ^ 1] = cnt_ind[i] = 0, f[i].clear();
    }
    if (!K) {
        for (int x: V[id]) {
            int sm = 0;
            for (int i = 0; i < len; i ++) {
                add(sm, getF(N[i] ^ 1, x - 1));
            }
            if (x == a[id]) {
                add(ans, sm);
            }
            for (int i = 0; i < len; i ++) {
                if (N[i] ^ up) {
                    int res = sm;
                    add(res, MOD - getF(N[i] ^ 1, x - 1));
                    if (x == a[id]) {
                        add(res, res + 1);
                    }
                    if (res) {
                        f[N[i]].push_back({x, res});
                    }
                }
            }
        }
    } else {
        for (int x: V[id]) {
            pre_y[0] = 0, pre_z[0] = 1;
            int delta = 1;
            for (int i = 0; i < len; i ++) {
                P[i] = getF(N[i] ^ 1, x - 1), Q[i] = 1 + getCnt(N[i], x);
                pre_y[i + 1] = (1llu * pre_y[i] * Q[i] + 1llu * pre_z[i] * P[i]) % MOD;
                pre_z[i + 1] = 1llu * Q[i] * pre_z[i] % MOD, add(delta, Q[i] - 1), add(delta, P[i]);
            }
            add(ans, pre_y[len]), add(ans, pre_z[len]), add(ans, MOD - delta);
            int y = 0, z = 1;
            for (int i = len - 1; ~i; i --) {
                if (N[i] ^ up) {
                    int res = (1llu * pre_y[i] * z + 1llu * pre_z[i] * (y + z) + MOD - 1) % MOD;
                    if (res) {
                        f[N[i]].push_back({x, res});
                    }
                }
                y = (1llu * y * Q[i] + 1llu * z * P[i]) % MOD, z = 1llu * z * Q[i] % MOD;
            }
        }
    }
    for (int i = head[id]; i; i = nxt[i]) {
        if (i ^ up) {
            dfs(to[i], i ^ 1);
        }
    }
    return;
}

void calculate() {
    if (K > 0 || (K & 1)) {
        int ans = 0;
        for (int i = 0; i < n; i ++) {
            ans += count(i, -1, 0, a[i]);
        }
        ans = (ans >> 1) + n;
        printf("%d\n", ans);
        return;
    }
    K = ((-K) >> 1);
    for (int i = 0; i < n; i ++) {
        V[i].clear();
    }
    for (int i = 0; i < (n << 1); i ++) {
        C[i].clear(), f[i].clear();
    }
    for (int i = 0; i < n; i ++) {
        d[i][i] = 0, b[i][i] = -1, p[i] = {a[i], i};
        for (int j = head[i]; j; j = nxt[j]) {
            disInit(to[j], i, i, j, 1);
        }
    }
    std::sort(p, p + n);
    int last = -1000000000 - n;
    for (int _ = 0; _ < n; _ ++) {
        int now = p[_].first, pos = p[_].second;
        if (now - last >= n) {
            for (int i = (last % n + n) % n; i < n; i ++) {
                for (std::pair<int, int> p: tmp[i]) {
                    if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                        V[p.second].push_back(p.first);
                    }
                }
                tmp[i].clear();
            }
            for (int i = 0; i < (last % n + n) % n; i ++) {
                for (std::pair<int, int> p: tmp[i]) {
                    if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                        V[p.second].push_back(p.first);
                    }
                }
                tmp[i].clear();
            }
        } else if ((last % n + n) % n <= (now % n + n) % n) {
            for (int i = (last % n + n) % n; i < (now % n + n) % n; i ++) {
                for (std::pair<int, int> p: tmp[i]) {
                    if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                        V[p.second].push_back(p.first);
                    }
                }
                tmp[i].clear();
            }
        } else {
            for (int i = (last % n + n) % n; i < n; i ++) {
                for (std::pair<int, int> p: tmp[i]) {
                    if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                        V[p.second].push_back(p.first);
                    }
                }
                tmp[i].clear();
            }
            for (int i = 0; i < (now % n + n) % n; i ++) {
                for (std::pair<int, int> p: tmp[i]) {
                    if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                        V[p.second].push_back(p.first);
                    }
                }
                tmp[i].clear();
            }
        }
        last = now;
        for (int i = 0; i < n; i ++) {
            if (K && d[pos][i] == K) {
                C[b[pos][i]].push_back(now + d[pos][i]);
            }
            tmp[(now % n + d[pos][i] + n) % n].push_back({now + d[pos][i], i});
        }
    }
    for (int i = (last % n + n) % n; i < n; i ++) {
        for (std::pair<int, int> p: tmp[i]) {
            if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                V[p.second].push_back(p.first);
            }
        }
        tmp[i].clear();
    }
    for (int i = 0; i < (last % n + n) % n; i ++) {
        for (std::pair<int, int> p: tmp[i]) {
            if (V[p.second].empty() || (V[p.second].back() ^ p.first)) {
                V[p.second].push_back(p.first);
            }
        }
        tmp[i].clear();
    }
    dfsInit(0, -1), ans = n, dfs(0, -1);
    printf("%d\n", ans);
    return;
}

void solve() {
    int T = read();
    while (T --) {
        init(), calculate();
    }
    return;
}

int main() {
    solve();
    return 0;
}