#include <bits/stdc++.h>

std::pair<int, int> operator-(std::pair<int, int> a, std::pair<int, int> b) {
    return std::pair<int, int>(a.first - b.first, a.second - b.second);
}

constexpr std::pair<int64_t, int64_t> MM = std::pair<int64_t, int64_t>(INT64_MIN, INT64_MIN);

std::pair<int64_t, int64_t> solve(std::pair<int, int> a2, std::pair<int, int> a3, std::pair<int, int> uu) {
    int64_t di = int64_t(a2.first) * a3.second - int64_t(a2.second) * a3.first;
    if (di == 0) return MM;
    int64_t t1 = int64_t(uu.first) * a3.second - int64_t(uu.second) * a3.first;
    if (t1 % di) return MM;
    int64_t t2 = int64_t(a2.first) * uu.second - int64_t(a2.second) * uu.first;
    if (t2 % di) return MM;
    return std::pair<int64_t, int64_t>(t1 / di, t2 / di);
}

int64_t dd(std::pair<int64_t, int64_t> a, std::pair<int64_t, int64_t> b) {
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}

int64_t sqr(int64_t x) { return x * x; }

int64_t dis2(std::pair<int64_t, int64_t> a, std::pair<int64_t, int64_t> b) {
    return sqr(a.first - b.first) + sqr(a.second - b.second);
}

int main_single() {
    std::pair<int, int> a1, a2, a3, b1, b2, b3;
    std::cin >> a1.first >> a1.second;
    std::cin >> a2.first >> a2.second;
    std::cin >> a3.first >> a3.second;
    std::cin >> b1.first >> b1.second;
    std::cin >> b2.first >> b2.second;
    std::cin >> b3.first >> b3.second;

    // std::cout << "(" << a1.first << ", " << a1.second << "), (" << a2.first << ", " << a2.second << "), (" << a3.first << ", " << a3.second << ")" << std::endl;
    // std::cout << "(" << b1.first << ", " << b1.second << "), (" << b2.first << ", " << b2.second << "), (" << b3.first << ", " << b3.second << ")" << std::endl;

    a2 = a2 - a1, a3 = a3 - a1;
    b1 = b1 - a1, b2 = b2 - a1, b3 = b3 - a1;

    auto c1 = solve(a2, a3, b1);
    auto c2 = solve(a2, a3, b2);
    auto c3 = solve(a2, a3, b3);

    // std::cout << "(" << c1.first << ", " << c1.second << "), (" << c2.first << ", " << c2.second << "), (" << c3.first << ", " << c3.second << ")" << std::endl;

    if (c1 == MM || c2 == MM || c3 == MM) {
        std::cout << "No" << '\n';
        return 0;
    }

    if (dd(c1, c2) + dd(c2, c3) + dd(c3, c1) == 4 && dis2(c1, c2) + dis2(c2, c3) + dis2(c3, c1) == 4 && c1 != c2 && c2 != c3 && c3 != c1 && (c1.first - c1.second) % 3 == 0 && (c2.first - c2.second + 2) % 3 == 0 && (c3.first - c3.second + 1) % 3 == 0) {
        std::cout << "Yes" << '\n';
        return 0;
    }
    
    std::cout << "No" << '\n';

    return 0;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr), std::cout.tie(nullptr);

    int T = 1;
    std::cin >> T;
    while (T--) main_single();

    return 0;
}
