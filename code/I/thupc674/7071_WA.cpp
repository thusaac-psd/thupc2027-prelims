// #define NDEBUG
#include <bits/stdc++.h>
#include <cassert>

#if defined(LOCAL_DBG) && !defined(ONLINE_JUDGE)
#define dbg(x) std::println(std::cerr, "\x1b[94m{}:\x1b[39;49m {}", #x, x)
#else
#define dbg(x)
#define size_t uint64_t
#endif

using uc = unsigned char;
using ll = __int128_t;
using ull = uint64_t;
using ld = long double;
using i128 = __int128_t;

constexpr ll INF = 0x3f3f3f3f3f3f3f3f;

constexpr static i128 abss(const i128 x) {
    return x >= 0 ? x : -x;
}

template<typename T>
static constexpr T euclid_mod(const T a, const T b) {
    return (a % b + abss(b)) % b;
}

static void solve() {
    std::array<std::valarray<ll>, 6> points;
    std::fill(points.begin(), points.end(), std::valarray<ll>(2));

    for (size_t i = 0; i < 6; ++i) {
        long long x, y;
        std::cin >> x >> y;
        points[i] = {x, y};
    }

    for (size_t i = 1; i < 6; ++i)
        points[i] -= points[0];

    ll det = points[1][0] * points[2][1] - points[2][0] * points[1][1];

    for (size_t i = 3; i < 6; ++i) {
        std::valarray<ll> np{
            +points[i][0] * points[2][1] - points[i][1] * points[2][0],
            -points[i][0] * points[1][1] + points[i][1] * points[1][0]
        };

        if (np[0] % det || np[1] % det) {
            std::cout << "No\n";
            return;
        }

        np[0] /= det;
        np[1] /= det;

        if ((i == 3 && euclid_mod(np[0] - np[1], ll{3}))
            || (i == 4 && euclid_mod(np[0] - 1 - np[1], ll{3}))
            || (i == 5 && euclid_mod(np[1] - 1 - np[0], ll{3}))) {
            std::cout << "No\n";
            return;
        }

        points[i] = np;
    }

    auto is_adjacent = [&] (std::valarray<ll> p, std::valarray<ll> q) {
        q -= p;
        q[0] = abs(q[0]);
        q[1] = abs(q[1]);
        return (!q[0] && q[1] == 1) || (!q[1] && q[0] == 1);
    };

    std::cout << (is_adjacent(points[3], points[4])
                  + is_adjacent(points[3], points[5])
                  + is_adjacent(points[4], points[5]) >= 2
                      ? "Yes\n"
                      : "No\n");
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(20);
    // int size(256 << 20); // 256M
    // __asm__ ( "movq %0, %%rsp\n"::"r"((char *) malloc(size) + size));

    size_t t = 1;
    std::cin >> t;
    while (t--)
        solve();

    std::exit(EXIT_SUCCESS);
}
