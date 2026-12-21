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
            std::cout << f((j << (l - i + 2)) + (1 << (l - i))) + 1 << ' ' << f((j << (l - i + 2)) + (3 << (l - i))) << '\n';
        }
    }
    
    for (int i = 0; i + 1 < t; i += 2) {
        std::cout << (i << 1) + 2 << ' ' << (i << 1) + 3 << '\n';
    }

    if (t & 1) {
        std::cout << t + t - 1 << ' ' << t + t - 1 << '\n';
    }

    std::cout << std::flush;

    char ch;
    int a = 1, b = n;

    auto checkl = [&](int x, int y, int z) {
        std::cin >> ch;
        if (a >= x && b <= z) {
            assert(a == x && b == z);
            if (ch == '1') {
                b = y;
            } else {
                a = y + 1;
            }
        } else {
            assert(b < x || a > z);
        }
    };

    auto checkm = [&](int x, int y, int z, int w, int u) {
        std::cin >> ch;
        if (a >= x && b <= u) {
            assert((a == x && b == z) || (a == z + 1 && b == u));
            if (ch == '1') {
                if (a == x) {
                    a = y + 1, b = z;
                } else {
                    a = z + 1, b = w;
                }
            } else {
                if (a == x) {
                    b = y;
                } else {
                    a = w + 1;
                }
            }
        } else {
            assert(b < x || a > u);
        }
    };

    checkl(f(0) + 1, f(1 << (l - 1)), f(1 << l));

    for (int i = 2; i <= l; ++i) {
        for (int j = 0; j < 1 << (i - 2); ++j) {
            checkm(
                f((j << (l - i + 2)) + (0 << (l - i))) + 1,
                f((j << (l - i + 2)) + (1 << (l - i))),
                f((j << (l - i + 2)) + (2 << (l - i))),
                f((j << (l - i + 2)) + (3 << (l - i))),
                f((j << (l - i + 2)) + (4 << (l - i)))
            );
        }
    }

    for (int i = 0; i + 1 < t; i += 2) {
        checkm(
            (i << 1) + 1,
            (i << 1) + 1,
            (i << 1) + 2,
            (i << 1) + 3,
            (i << 1) + 4
        );
    }

    if (t & 1) {
        checkl(t + t - 1, t + t - 1, t + t);
    }


    assert(a == b);
    std::cout << a << std::endl;

    return 0;
}
