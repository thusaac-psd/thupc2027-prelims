#include <bits/stdc++.h>

int main_single() {
    int x = 0;
    std::string s;
    std::cin >> s;
    for (auto ch : s) x ^= 1 << (ch - 'a');
    std::cin >> s;
    for (auto ch : s) x ^= 1 << (ch - 'a');

    std::cout << !x;

    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr), std::cout.tie(nullptr);

    int T = 1;
    std::cin >> T;
    while (T--) main_single();
    std::cout << '\n';

    return 0;
}
