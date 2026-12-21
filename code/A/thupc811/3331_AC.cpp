#include <bits/stdc++.h>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;
    while (T--) {
        std::string s, t;
        std::cin >> s >> t;
        int c[26]{}, d[26]{};
        for (auto&& s: s)
            c[s - 'a']++;
        for (auto&& t: t)
            d[t - 'a']++;
        bool ok = true;
        for (int i = 0; i < 26; i++) {
            if ((c[i] % 2) != (d[i] % 2)) {
                ok = false;
                break;
            }
        }
        std::cout << int(ok);
    }
    std::cout << '\n';
    
    return 0;
}