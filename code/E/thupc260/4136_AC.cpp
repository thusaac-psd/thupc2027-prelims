#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

const int N = 5e5 + 10;

const i64 INF = 1e18;

std::mt19937_64 rnd(time(0));

i64 myrand (i64 l, i64 r) {
    return rnd() % (r - l + 1) + l;
}

int n;

i64 a[N];

std::string s;

void solve() {
    std::cin >> n;
    if (n & 1) {
        std::cout << n / 2 + 1 << std::endl;
        for (int i = 1; i <= n / 2 + 1; ++i) {
            std::cout << i << ' ' << i + n / 2 << std::endl;
        }
        std::cin >> s;
        if (s[0] == '1') {
            for (int i = n / 2; i >= 0; --i) {
                if (s[i] == '1') {
                    std::cout << i + 1 << std::endl;
                    break;  
                }
            }
        } else {
            for (int i = 0; i <= n / 2; ++i) {
                if (s[i] == '1') {
                    std::cout << n / 2 + 1 + i << std::endl;
                    break;
                }
            }
        }
    } else {
        std::cout << n / 2 << std::endl;
        for (int i = 1; i <= n / 2; ++i) {
            std::cout << i << ' ' << i + n / 2 - 1 << std::endl;
        }
        std::cin >> s;

        bool flag = 0;
        if (s[0] == '1') {
            for (int i = n / 2 - 1; i >= 0; --i) {
                if (s[i] == '1') {
                    flag = 1;
                    std::cout << i + 1 << std::endl;
                    break;  
                }
            }
        } else {
            for (int i = 0; i < n / 2; ++i) {
                if (s[i] == '1') {
                    flag = 1;
                    std::cout << n / 2 + i << std::endl;
                    break;
                }
            }
        }
        if (!flag) std::cout << n << std::endl;
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);
    
    int t;
    t = 1;
    // std::cin >> t;
    
    while (t--) {
        solve();
    }

    return 0;
}