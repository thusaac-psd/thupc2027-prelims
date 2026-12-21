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
const int N = 2e6 + 3, inf = 1e9 + 7; const uint P = 1e9 + 7; //
int n, a[N], b[N]; ll D[N];
struct edge { int v, nx; } e[N << 1]; int h[N], ec = 0;
void lk(int u, int v) { e[++ec] = (edge) {v, h[u]}, h[u] = ec; }
std::queue<int> Q; bool vs[N];
signed Create() { int u, v;
    n = ldr(), ec = 0;
    REP(i, 1, n) a[i] = ldr(), b[i] = -std::min(a[i], 0), a[i] = std::max(a[i], 0);
    REP(i, 2, n) u = ldr(), v = ldr(), lk(u, v), lk(v, u);
    REP(x, 1, n) Q.emplace(x), vs[x] = 1;
    while (!Q.empty()) {
        int x = Q.front(); Q.pop(), vs[x] = 0; ll mx1 = 0, mx2 = 0;
        auto giv = [&](ll v) { if (mx1 < v) mx2 = mx1, mx1 = v; else if (mx2 < v) mx2 = v; };
        for (int i = h[x]; i; i = e[i].nx) { int v = e[i].v; giv(a[v] + D[v] - a[x] - D[x]), giv(b[v] + D[v] - b[x] - D[x]); }
        if (!mx2) { continue; } 
        for (int i = h[x]; i; i = e[i].nx) { 
            int v = e[i].v; if (vs[v]) continue;
            if ((a[v] + D[v] >= a[x] + D[x] && a[v] + D[v] < a[x] + D[x] + mx2) 
             || (b[v] + D[v] >= b[x] + D[x] && b[v] + D[v] < b[x] + D[x] + mx2))
                Q.emplace(v), vs[v] = 1;
        } D[x] += mx2;
    }
    ll ta = 0;
    REP(x, 1, n) {
        ta += (a[x] + D[x] + b[x] + D[x]) << 1ll;
        for (int i = h[x]; i; i = e[i].nx) 
            { int v = e[i].v; ta -= std::min(a[x] + D[x], a[v] + D[v]) + std::min(b[x] + D[x], b[v] + D[v]); }
    }
    std::cout << (ta >> 1ll) << '\n';
    return 0;
}
void FlyWheel() { mset(h, 0, n + 1), mset(D, 0, n + 1); } }
signed main() {
    std::ios::sync_with_stdio(false), std::cin.tie(0), std::cout.tie(0);
    int TEST = JoKing::ldr();
    while (TEST--) JoKing::Create(), JoKing::FlyWheel();
    return 0;
}
