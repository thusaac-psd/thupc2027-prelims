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
const int N = 1e6 + 3, M = 203, inf = 1e9 + 7; const uint P = 1e9 + 7; //
int cA[26], cB[26]; std::string A, B;
signed Create() {
    std::cin >> A >> B;
    for (char ch : A) ++cA[ch - 'a'];
    for (char ch : B) ++cB[ch - 'a'];
    REQ(c, 0, 26) if ((cA[c] ^ cB[c]) & 1)
        return std::cout << '0', 0;
    return std::cout << '1', 0;
}
void FlyWheel() { mset(cA, 0, 26), mset(cB, 0, 26); } }
signed main() {
    std::ios::sync_with_stdio(false), std::cin.tie(0), std::cout.tie(0);
    int TEST = 0; std::cin >> TEST;
    while (TEST--) JoKing::Create(), JoKing::FlyWheel();
    std::cout << '\n';
    return 0;
}
