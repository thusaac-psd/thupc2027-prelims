#include <bits/stdc++.h>

using i64 = long long;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;

    std::string ans;
    while (T--) {
        std::string s, t;
        std::cin >> s >> t;

        std::map<char, int> cnts, cntt;
        std::set<char> se;

        for (auto c : s) {
            cnts[c]++;
            se.insert(c);
        }
        for (auto c : t) {
            cntt[c]++;
            se.insert(c);
        }

        bool ok = true;
        for (auto c : se) {
            int o;
            if (cnts.count(c) && cntt.count(c)) {
                o = std::abs(cntt[c] - cnts[c]);
            } else if (cnts.count(c)) {
                o = cnts[c];
            } else {
                o = cnts[c];
            }
            if (o & 1) {
                ok = false;
                break;
            }
        }

        ans += (ok ? '1' : '0');
    }
    std::cout << ans << '\n';

    return 0;
}
