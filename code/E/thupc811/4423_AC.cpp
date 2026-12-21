#include <bits/stdc++.h>

int main() {
    // std::ios_base::sync_with_stdio(false);
    // std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    if (n % 2 == 0) {
        std::cout << n / 2 << '\n';
        std::cout << 1 << ' ' << n / 2 << '\n';
        for (int i = 1; i < n / 2; i++) {
            std::cout << i + 1 << ' ' << n - i << '\n';
        }
        std::cout << std::flush;

        std::string s;
        std::cin >> s;
        int cnt = std::count(s.begin() + 1, s.end(), '1');
        std::cout << (s[0] == '1' ? cnt + 1 : n - cnt) << std::endl;
    }
    else {
        std::cout << n / 2 + 1 << '\n';
        std::cout << 1 << ' ' << n / 2 << '\n';
        for (int i = 1; i < n / 2; i++) {
            std::cout << i + 1 << ' ' << n - 1 - i << '\n';
        }
        std::cout << n << ' ' << n << '\n';
        std::cout << std::flush;

        std::string s;
        std::cin >> s;
        if (s.back() == '1') {
            std::cout << n << std::endl;
        }
        else {
            int cnt = std::count(s.begin() + 1, s.end() - 1, '1');

            std::cout << (s[0] == '1' ? cnt + 1 : n - 1 - cnt) << std::endl;
        }
    }
    return 0;
}