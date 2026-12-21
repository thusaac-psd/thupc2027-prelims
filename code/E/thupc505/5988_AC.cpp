#include <bits/stdc++.h>

void cclve() {
    int n;
    std::cin >> n;

    int len = (n + 1) / 2;
    if (n & 1) {
        std::cout << len << std::endl;
        for (int i = 1; i <= len; ++i) std::cout << i << ' ' << i + len - 1 << std::endl;
        std::string res;
        std::cin >> res;
        int cnt = 0;
        for (char ch : res) {
            if (ch == '1') ++cnt;
        }
        if (res[0] == '1' && res[len - 1] == '1') {
            std::cout << len << std::endl;
        } else if (res[0] == '1') {
            std::cout << cnt << std::endl;
        } else {
            std::cout << n - cnt + 1 << std::endl;
        }
    } else {
        std::cout << len << std::endl;
        for (int i = 1; i <= len; ++i) std::cout << i << ' ' << i + len - 1 << std::endl;
        std::string res;
        std::cin >> res;
        int cnt = 0;
        for (char ch : res) {
            if (ch == '1') ++cnt;
        }
        if (!cnt) {
            std::cout << n << std::endl;
        } else if (res[0] == '1') {
            std::cout << cnt << std::endl;
        } else {
            std::cout << n - cnt << std::endl;
        }
    }
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);
    int T_T = 1;
    for (; T_T--; cclve());
}