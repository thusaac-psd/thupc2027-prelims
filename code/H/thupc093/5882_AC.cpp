#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;

const int MAXN = 2000005;
const int MAXE = 4000005;

// 前向星邻接表
int head[MAXN], to[MAXE], nxt[MAXE], ecnt;
int par[MAXN], order[MAXN];
ll a[MAXN];

// 每个节点向父节点输出的断点（最多两个）
ll ov1[MAXN], ov2[MAXN];
int ocnt[MAXN];

inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

// 快速读入
namespace FastIO {
    const int SZ = 1 << 20;
    char buf[SZ]; int pos = 0, len = 0;
    inline char getc() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin); pos = 0;
            if (len == 0) return 0;
        }
        return buf[pos++];
    }
    inline ll readLL() {
        char c; do { c = getc(); } while (c != '-' && (c < '0' || c > '9'));
        int neg = 0;
        if (c == '-') { neg = 1; c = getc(); }
        ll x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getc(); }
        return neg ? -x : x;
    }
    inline int readInt() { return (int)readLL(); }
}

int main() {
    int T = FastIO::readInt();
    while (T--) {
        int n = FastIO::readInt();
        for (int i = 1; i <= n; ++i) {
            a[i] = FastIO::readLL();
            head[i] = -1;
            par[i] = 0;
            ocnt[i] = 0;
        }
        ecnt = 0;
        for (int i = 1; i < n; ++i) {
            int u = FastIO::readInt();
            int v = FastIO::readInt();
            addEdge(u, v);
            addEdge(v, u);
        }

        // 迭代 DFS：定根 1，求 parent 与遍历顺序（栈与输出用独立数组）
        static int stk[MAXN];
        int top = 0, oc = 0;
        stk[top++] = 1; par[1] = -1;
        while (top > 0) {
            int v = stk[--top];
            order[oc++] = v;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (u != par[v]) {
                    par[u] = v;
                    stk[top++] = u;
                }
            }
        }

        // 自底向上
        for (int idx = n - 1; idx >= 0; --idx) {
            int v = order[idx];
            ll lo = a[v] < 0 ? -a[v] : 0;

            // 收集所有子节点输出断点中的最大两个：m1 >= m2
            ll m1 = 0, m2 = 0; int have = 0;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int u = to[e];
                if (par[u] != v) continue;
                for (int k = 0; k < ocnt[u]; ++k) {
                    ll val = (k == 0 ? ov1[u] : ov2[u]);
                    if (have == 0) { m1 = val; have = 1; }
                    else if (have == 1) {
                        if (val >= m1) { m2 = m1; m1 = val; }
                        else { m2 = val; }
                        have = 2;
                    } else {
                        if (val > m1) { m2 = m1; m1 = val; }
                        else if (val > m2) { m2 = val; }
                    }
                }
            }

            // 有效候选：m1,m2 中 >= lo 的，再加入 lo；取最大两个 c2 >= c1
            ll c1 = lo, c2 = lo;
            if (have >= 1 && m1 >= lo) {
                c2 = m1;
                c1 = (have >= 2 && m2 >= lo) ? m2 : lo;
            }
            // 若 m1 < lo，则所有子断点都 < lo，c1=c2=lo

            ll ap = par[v] > 0 ? a[par[v]] : 0;  // 虚拟父节点权值 0
            ll delta = a[v] - ap;

            ll L = c1 + (delta < 0 ? delta : 0);
            ll U = c2 + (delta > 0 ? delta : 0);

            ocnt[v] = 0;
            if (L > 0) { ov1[v] = L; ocnt[v] = 1; }
            if (U > 0) {
                if (ocnt[v] == 0) ov1[v] = U;
                else ov2[v] = U;
                ++ocnt[v];
            }
        }

        // 根节点输出断点之和即答案
        ll ans = 0;
        if (ocnt[1] >= 1) ans += ov1[1];
        if (ocnt[1] >= 2) ans += ov2[1];
        printf("%lld\n", ans);
    }
    return 0;
}
