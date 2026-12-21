// 我是坚固版 后面忘了 沙比吧欧克啊哈哈哈噫噫噫胡五五啊哈哈哇哈哈嘀嘀嘀喀喀喀比一部外币八部
#include<bits/stdc++.h>
using ll = long long; using ull = unsigned long long; using uint = unsigned int;
#define cmd std::cerr
#define cprt(...) fprintf(stderr, __VA_ARGS__)
#define REQ(i, l, r) for (int i = l; i <  r; ++i)
#define REP(i, l, r) for (int i = l; i <= r; ++i)
#define PER(i, l, r) for (int i = l; i >= r; --i)
namespace JoKing { const int _L = 1 << 20; char _bf[_L], *_p1 = _bf, *_p2 = _bf;
#define gc() (_p1 == _p2 && (_p2 = (_p1 = _bf) + fread(_bf, 1, _L, stdin), _p1 == _p2) ? EOF : *_p1++)
inline ll ldr() { char ch = gc(); bool f = 0; ll x = 0; while (ch < '0' || '9' < ch) f = (ch == '-'), ch = gc(); while ('0' <= ch && ch <= '9') x = (x << 3) + (x << 1) + (ch & 15), ch = gc(); return f ? -x : +x; }
inline char ldc() { char ch = gc(); while (isspace(ch)) ch = gc(); return ch; }
#define eb emplace_back
#define mset(a, v, n) memset((a), (v), sizeof((a)[0]) * (n))
#define mcpy(a, b, n) memcpy((a), (b), sizeof((a)[0]) * (n))
struct TECH { ~TECH() { cmd << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n"; } } _MB_TECH;
const int N = 3e5 + 5, M = 6e5 + 7, inf = 1e9 + 7; const uint P = 1e9 + 7; //
int n, m, S, K, T[N]; bool vs1[N], vs2[N];
struct edge { int u, v, w; } e[M];
std::vector<int> G[N], NG[N]; std::queue<int> Q;
int df[N];
int gf(int x) { return df[x] == x ? x : (df[x] = gf(df[x])); }
signed Create() {
    n = ldr(), m = ldr();
    REP(i, 1, m) e[i].u = ldr(), e[i].v = ldr(), e[i].w = ldr(), G[e[i].u].eb(e[i].v), NG[e[i].v].eb(e[i].u);
    S = ldr(), K = ldr();
    REP(k, 1, K) T[k] = ldr();
    Q.emplace(S), vs1[S] = 1;
    while (!Q.empty()) {
        int x = Q.front(); Q.pop();
        for (int v : G[x]) if (!vs1[v]) Q.emplace(v), vs1[v] = 1;
    }
    REP(k, 1, K) Q.emplace(T[k]), vs2[T[k]] = 1;
    while (!Q.empty()) {
        int x = Q.front(); Q.pop();
        for (int v : NG[x]) if (!vs2[v]) Q.emplace(v), vs2[v] = 1;
    }
    ll ta = 0; int tm = 0;
    REP(i, 1, m) if (vs1[e[i].u] && vs2[e[i].v]) 
        e[++tm] = e[i], ta += e[i].w;
    REP(k, 1, K) if (vs1[T[k]] && vs2[T[k]]) 
        e[++tm] = (edge) {T[k], n + 1, inf};
    m = tm, std::sort(e + 1, e + m + 1, [](edge &A, edge &B) { return A.w > B.w; });
    REP(x, 1, n + 1) df[x] = x;
    REP(i, 1, m) {
        int u = gf(e[i].u), v = gf(e[i].v);
        if (u == v) continue;
        df[u] = v, ta -= e[i].w == inf ? 0 : e[i].w;
    }
    std::cout << ta << '\n';
    return 0;
}
void FlyWheel() { } }
signed main() {
    std::ios::sync_with_stdio(false), std::cin.tie(0), std::cout.tie(0);
    int TEST = 1;
    while (TEST--) JoKing::Create(), JoKing::FlyWheel();
    return 0;
}
