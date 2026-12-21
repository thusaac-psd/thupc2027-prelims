#include <bits/stdc++.h>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr), std::cout.tie(nullptr);

    int n;
    std::cin >> n;

    const int l = 31 - __builtin_clz(n), t = n ^ (1 << l);
    auto f = [&](int x) { return x + std::min(x, t); };

    std::cout << (n + 1) / 2 << '\n';

    std::cout << f(0) + 1 << ' ' << f(1 << (l - 1)) << '\n';

    for (int i = 2; i <= l; ++i) {
        for (int j = 0; j < 1 << (i - 2); ++j) {
            std::cout << f((j << l - i + 2) + (1 << l - i)) + 1 << ' ' << f((j << l - i + 2) + (3 << l - i)) << '\n';
        }
    }
    
    for (int i = 0; i + 1 < t; i += 2) {
        std::cout << (i << 2) + 2 << ' ' << (i << 2) + 3 << '\n';
    }

    if (t & 1) {
        std::cout << t + t - 1 << ' ' << t + t - 1 << '\n';
    }

    std::cout << std::flush;

    char ch;

    auto [l, r] = std::pair<int, int>((std::cin >> ch, ch == '1') ? {f(0) + 1, f(1 << (l - 1))} : {f(1 << (l - 1)) + 1, f(1 << l)});

    return 0;
}
