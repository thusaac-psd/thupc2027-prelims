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
using ll = int64_t;
using ull = uint64_t;
using ld = long double;

static void solve() {
    size_t n;
    std :: cin >> n;

    const size_t x = (n + 1) / 2;
    std :: cout << x << std::endl;

    if (n == 2) {
        std :: cout << 1 << ' ' << 1 << std::endl;
        std :: string ans;
        std :: cin >> ans;
        if (ans == "1") std :: cout << 1 <<std::endl;
        else std :: cout << 2 << std::endl;
        return ;
    }

    size_t l = 3;
    std :: vector< std :: pair<size_t, size_t> > d;
    d.push_back({2, 3});
    if(n == 3) d.push_back({3, 3});
    while (l < n) {
        if (l + 2 < n) {
            // std :: cout << l << ' ' << l + 2 << std::endl;
            d.push_back({l, l + 2});
            l += 2;
        } else if (l + 2 == n) {
            // std :: cout << l << ' ' << l + 2 << std::endl;
            // std :: cout << l + 2 << ' ' << l + 2 << std::endl;
            d.push_back({l, l + 2});
            d.push_back({l + 2, l + 2});
            break;
        } else {
            // std :: cout << l << ' ' << l + 1 << std::endl;
            d.push_back({l, l + 1});
            break;
        }
    }

    for (auto [p, q] : d) {
        std :: cout << p << ' ' << q << std::endl;
    }

    std :: string ans;
    std :: cin >> ans;
    std :: vector<ll> p(n + 2, 0);
    // size_t id = 0;
    for (size_t i = 0; i < ans.size(); i ++) {
        if (ans[i] == '1') {
            if (i != ans.size() - 1) {
                if (ans[i + 1] == '1') {
                    std :: cout << d[i].second << std::endl;
                    return ;
                } else {
                    std :: cout << (d[i].first + d[i].second) / 2 << std::endl;
                    return ;
                }
            } else {
                std :: cout << (d[i].first + d[i].second + 1) / 2  << std::endl;
                return ;
            }
        }
    }

    std :: cout << 1 << std::endl;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(20);
    // int size(256 << 20); // 256M
    // __asm__ ( "movq %0, %%rsp\n"::"r"((char *) malloc(size) + size));

    size_t t = 1;
    // std::cin >> t;
    while (t--)
        solve();

    std::exit(EXIT_SUCCESS);
}