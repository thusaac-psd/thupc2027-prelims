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
const int N = 1e5 + 3, inf = 1e9 + 7; const uint P = 1e9 + 7; //
struct vc { 
    ll x, y; 
    vc(ll A = 0, ll B = 0) { x = A, y = B; }
    friend vc operator + (const vc &A, const vc &B) { return vc(A.x + B.x, A.y + B.y); }
    friend vc operator - (const vc &A, const vc &B) { return vc(A.x - B.x, A.y - B.y); }
} p[3], q[3];
signed Create() {
    REP(i, 0, 2) p[i].x = ldr(), p[i].y = ldr();
    REP(i, 0, 2) q[i].x = ldr(), q[i].y = ldr();
    vc T = p[0]; REP(i, 0, 2) p[i] = p[i] - T, q[i] = q[i] - T;
    vc Ix = p[1], Iy = p[2];
    // cx * Ix.x * Ix.y + cy * Iy.x * Ix.y = q[i].x * Ix.y;
    // cx * Ix.y * Ix.x + cy * Iy.y * Ix.x = q[i].y * Ix.x;
    // cx * Ix.x * Iy.y + cy * Iy.x * Iy.y = q[i].x * Iy.y;
    // cx * Ix.y * Iy.x + cy * Iy.y * Iy.x = q[i].y * Iy.x;
    REP(i, 0, 2) {
        vc c(0, 0);
        {
        ll dn = Iy.x * Ix.y - Iy.y * Ix.x;
        ll up = q[i].x * Ix.y - q[i].y * Ix.x;
        if (up % dn) return std::cout << "No\n", 0;
        c.y = up / dn;
        }
        {
        ll dn = Ix.x * Iy.y - Ix.y * Iy.x;
        ll up = q[i].x * Iy.y - q[i].y * Iy.x;
        if (up % dn) return std::cout << "No\n", 0;
        c.x = up / dn;
        }
        if (((c.x - c.y) % 3 + 3) % 3 != i)
            return std::cout << "No\n", 0;
        q[i] = c;
    }
    REP(i, 0, 2) REP(j, 0, 2) 
        if (std::abs(q[i].x - q[j].x) > 1 || std::abs(q[i].y - q[j].y) > 1) 
            return std::cout << "No\n", 0;
    std::cout << "Yes\n";
    return 0;
}
void FlyWheel() { } }
signed main() {
    std::ios::sync_with_stdio(false), std::cin.tie(0), std::cout.tie(0);
    int TEST = JoKing::ldr();
    while (TEST--) JoKing::Create(), JoKing::FlyWheel();
    return 0;
}
