#include <functional>
#include <iostream>
#include <unordered_map>
#include <vector>

#include <cstddef>
#include <cstdint>

namespace cp::inline defs
{

using i8 = std::int8_t;
using u8 = std::uint8_t;
using i16 = std::int16_t;
using u16 = std::uint16_t;
using i32 = std::int32_t;
using u32 = std::uint32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;
using isize = std::ptrdiff_t;
using usize = std::size_t;
using f32 = float;
using f64 = double;

#define DEF_I(t) \
    inline t operator""_##t(unsigned long long x) { return (t)x; }
#define DEF_F(t) \
    inline t operator""_##t(long double x) { return (t)x; }
DEF_I(i8) DEF_I(i16) DEF_I(i32) DEF_I(i64) DEF_I(i128) DEF_I(isize)
DEF_I(u8) DEF_I(u16) DEF_I(u32) DEF_I(u64) DEF_I(u128) DEF_I(usize)
DEF_F(f32) DEF_F(f64)
#undef DEF_I
#undef DEF_F
}  // namespace cp::inline defs
#include <algorithm>
#include <cassert>
#include <optional>
#include <random>
#include <stdexcept>
#include <type_traits>


namespace cp
{

namespace detail
{

#define C inline constexpr
struct MontInfo {
    u32 P, P2 = P * 2, P_INV = [](u32 P) {
        u32 x = P % 2;
        for (int i = 0; i < 5; i++) x *= (2u - P * x);
        return -x;
    }(P);
    u32 R = (1ull << 32) % P, R2 = (u64)R * R % P, R3 = (u64)R2 * R % P;

    C u32 to_mont(u32 x) const { return mul(x, R2); }
    C u32 from_mont(u32 x) const { return x = redc(x), x < P ? x : x - P; }
    C u32 redc(u64 t) const { return (t + u64(u32(t) * P_INV) * P) >> 32; }
    C u32 add(u32 x, u32 y) const { return x += y, x >= P2 ? x - P2 : x; }
    C u32 sub(u32 x, u32 y) const { return x < y ? x + P2 - y : x - y; }
    C u32 mul(u32 x, u32 y) const { return redc(u64(x) * y); }
    C u32 inv(u32 a) const {
        i64 c = a, x = 1, y = 0, t = 0;
        for (i64 b = P; b; std::swap(c, b), std::swap(x, y))
            t = c / b, c -= t * b, x -= t * y;
        return mul(x < 0 ? x + P : x, R3);
    }
};

template <typename D>
class ModintBase {
public:
    C ModintBase(): _val{0} {}
    C ModintBase(i32 x): _val{m.to_mont(x + (1 << 31) / m.P * m.P)} {}
    C ModintBase(u32 x): _val{m.to_mont(x)} {}
    C ModintBase(i64 x): _val{m.to_mont(x % m.P + m.P)} {}
    C ModintBase(u64 x): _val{m.to_mont(x % m.P)} {}
    C bool operator==(D other) const {
        u32 delta = _val >= other._val ? _val - other._val : other._val - _val;
        return delta == 0 || delta == m.P;
    }
    C bool operator!=(D other) const { return !(*this == other); }
    C u32 operator()() const { return m.from_mont(_val); }
    C D inv() const { return D(0, m.inv(_val)); }
    C D strict() const { return D(0, _val < m.P ? _val : _val - m.P); }
    C u32 raw() const { return _val; }

#define DEF_OP_ARI(op, expr)                                        \
    friend C D operator op(D lhs, D rhs) { return lhs op## = rhs; } \
    C D& operator op## = (D rhs) { return _val = (expr), *this; }
#define DEF_OP_INC(op, expr)                            \
    C D& operator op() { return _val = (expr), *this; } \
    C D operator op(int) {                              \
        D res(*this);                                   \
        return op(*this), res;                          \
    }
#define DEF_OP_UNARY(op, expr) \
    C D operator op() const { return D(0, (expr)); }

    DEF_OP_ARI(+, m.add(_val, rhs._val))
    DEF_OP_ARI(-, m.sub(_val, rhs._val))
    DEF_OP_ARI(*, m.mul(_val, rhs._val))
    DEF_OP_ARI(/, m.mul(_val, m.inv(rhs._val)))
    DEF_OP_INC(++, m.add(_val, m.R))
    DEF_OP_INC(--, m.sub(_val, m.R))
    DEF_OP_UNARY(+, _val)
    DEF_OP_UNARY(-, _val ? m.P2 - _val : 0)

#undef DEF_OP_ARI
#undef DEF_OP_INC
#undef DEF_OP_UNARY

private:
    static C const MontInfo& m = D::mont;

    C ModintBase(int, u32 x): _val{x} {}
    C operator D() const { return *static_cast<const D*>(this); }
    C operator D&() { return *static_cast<D*>(this); }

    u32 _val;
};

}  // namespace detail

template <u32 P>
struct SModint: detail::ModintBase<SModint<P>> {
    static_assert(P > 0 && P < (1 << 30), "P must be in [0, 2^{30})");

    static C detail::MontInfo mont{P};
    using detail::ModintBase<SModint<P>>::ModintBase;
};

struct DModint: public detail::ModintBase<DModint> {
    inline static detail::MontInfo mont{998244353};
    using detail::ModintBase<DModint>::ModintBase;

    static void set_mod(u32 P) {
        if (P == 0 || P >= (1 << 30))
            throw std::out_of_range("P must be in [0, 2^{30})");
        mont = detail::MontInfo{P};
    }
    static u32 get_mod() { return mont.P; }
};

#undef C

}  // namespace cp

using namespace cp::defs;
using std::cin, std::cout;

constexpr i32 MAXN = 2e3, MOD = 1e9 + 7;
using Mint = cp::SModint<MOD>;

i32 n, K, a[MAXN + 5], dis[MAXN + 5][MAXN + 5];
std::vector<i32> G[MAXN + 5];

// K > 0
Mint solve1() {
    Mint ans = n;
    for (i32 s = 1; s <= n; s++) {
        auto dfs = [&](auto&& self, i32 u, i32 d, i32 fa) -> void {
            if (u < s && std::abs(a[u] - a[s]) == d + K) ans++;
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, d + 1, u);
            }
        };
        dfs(dfs, s, 0, 0);
    }
    return ans;
}

// K = 0
Mint solve2() {
    Mint ans = 0;
    for (i32 s = 1; s <= n; s++) {
        auto dfs = [&](auto&& self, i32 u, Mint cur, i32 d, i32 fa) -> void {
            if (a[u] - a[s] == d) {
                ans += cur;
                if (u != s) cur *= 2;
            }
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, cur, d + 1, u);
            }
        };
        dfs(dfs, s, 1, 0, 0);
    }
    return ans;
}

struct PairHash {
    template <typename T, typename U>
    usize operator()(const std::pair<T, U>& p) const {
        usize x = std::hash<T>{}(p.first);
        usize y = std::hash<U>{}(p.second);
        return splitmix(x) ^ splitmix(y);
    }

    static u64 splitmix(u64 z) {
        z += 0x9e3779b97f4a7c15;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9;
        z = (z ^ (z >> 27)) * 0x94d049bb133111eb;
        return z ^ (z >> 31);
    }
};

// K < 0
Mint solve3() {
    if (K % 2 != 0) return solve1();
    i32 K = -::K;
    Mint ans = n;

    std::unordered_map<std::pair<i32, i32>, i32, PairHash> bk;
    for (i32 s = 1; s <= n; s++) {
        std::vector<i32> stk;
        bk.clear();
        auto dfs1 = [&](auto&& self, i32 u, i32 d, i32 fa) -> void {
            stk.push_back(u);
            if (d >= K / 2) {
                i32 x = stk[stk.size() - 1 - (K / 2 - 1)];
                if (a[u] != a[s] || u > s) bk[{x, a[u]}]++;
            }
            for (auto& v: G[u]) {
                if (v != fa) self(self, v, d + 1, u);
            }
            stk.pop_back();
        };
        auto dfs2 = [&](auto&& self, i32 u, i32 d, Mint cur, i32 fa) -> void {
            if (d < K / 2) {
                for (auto& v: G[u]) {
                    if (v != fa) self(self, v, d + 1, cur, u);
                }
                return;
            }
            std::vector<i32> son;
            for (auto& v: G[u]) {
                if (v != fa) son.push_back(v);
            }
            if (!son.empty()) {
                i32 x = a[s] + d - K / 2, sz = son.size();
                std::vector<Mint> val(sz), pre(sz), suf(sz);
                for (i32 i = 0; i < sz; i++) {
                    i32 v = son[i];
                    auto it = bk.find({v, x});
                    val[i] = it != bk.end() ? it->second + 1 : 1;
                }
                pre.front() = suf.back() = 1;
                for (i32 i = 0; i + 1 < sz; i++) pre[i + 1] = pre[i] * val[i];
                for (i32 i = sz - 1; i > 0; i--) suf[i - 1] = suf[i] * val[i];
                for (i32 i = 0; i < sz; i++) {
                    self(self, son[i], d + 1, cur * pre[i] * suf[i], u);
                }
                Mint mul = 1;
                for (auto& i: val) mul *= i;
                ans += cur * (mul - 1);
            }
        };
        dfs1(dfs1, s, 0, 0);
        dfs2(dfs2, s, 0, 1, 0);
    }
    return ans;
}

void solve() {
    cin >> n >> K;
    for (i32 i = 1; i < n; i++) {
        i32 u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for (i32 i = 1; i <= n; i++) cin >> a[i];
    cout << ((K > 0 ? solve1() : K < 0 ? solve3() : solve2())()) << '\n';

    // clean
    for (i32 i = 1; i <= n; i++) G[i].clear();
}

int main() {
    u32 T;
#ifndef DADALZY
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);
#endif
    cin >> T;
    while (T--) solve();
    return 0;
}
/*
1
3 1
1 2
2 3
-1 1 2

*/