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

void solve() { std::cout << "Mirror\n"; }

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