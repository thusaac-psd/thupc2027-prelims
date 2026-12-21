#include <bits/stdc++.h>

/*
 */
using ll = long long;

template <typename T> std::ostream &operator<<(std::ostream &os, const std::vector<T> &v) {
    os << "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i)
            os << ", ";
        os << v[i];
    }
    os << "]\n";
    return os;
}

void solve() {

    int T;
    std::cin >> T;
    std::vector<int> ans(T, 0);
    for (int t = 0; t < T; t++) {
        std::string A, B;
        std::cin >> A;
        std::cin >> B;

        if (A.length() % 2 == B.length() % 2) {
            std::vector<int> aCnt(26, 0);
            std::vector<int> bCnt(26, 0);
            for (int i = 0; i < A.length(); i++) {
                aCnt[A[i] - 'a']++;
            }

            for (int i = 0; i < B.length(); i++) {
                bCnt[B[i] - 'a']++;
            }

            bool success = true;
            for (int i = 0; i < 26; i++) {
                if (aCnt[i] % 2 != bCnt[i] % 2) {
                    success = false;
                    break;
                }
            }

            if (success) {
                ans[t] = 1;
            }
        }
    }

    for (int i = 0; i < T; i++) {
        std::cout << ans[i];
    }
    std::cout << std::endl;
}

int main() {

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}