#include <iostream>

#define int __int128

int read() {
    int f = 1, x = 0;
    char c = getchar();
    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar();
    }
    do {
        x = (x << 3) + (x << 1) + (c ^ 48);
        c = getchar();
    } while (c >= '0' && c <= '9');
    return x * f;
}

std::pair<int, int> par(std::pair<int, int> og, std::pair<int, int> u, std::pair<int, int> v) {
    return {u.first + v.first - og.first, u.second + v.second - og.second};
}

std::pair<int, int> operator-(const std::pair<int, int> a, const std::pair<int, int> b) {
    return {a.first - b.first, a.second - b.second};
}
std::pair<int, int> operator+(const std::pair<int, int> a, const std::pair<int, int> b) {
    return {a.first + b.first, a.second + b.second};
}

void solve() {
    std::pair<int, int> a1, b1, c1, ax, bq, cq;
    a1.first = read();
    a1.second = read();
    b1.first = read();
    b1.second = read();
    c1.first = read();
    c1.second = read();
    ax.first = read();
    ax.second = read();
    bq.first = read();
    bq.second = read();
    cq.first = read();
    cq.second = read();
    auto d1 = par(a1, b1, c1) - a1;
    auto d2 = par(a1, b1, par(c1, a1, b1)) - a1;
    auto d = ax - a1;
    int g1 = d1.first * d2.second - d2.first * d1.second, g2 = d.first * d2.second - d.second * d2.first;
    if (g1 != 0) {
        if (g2 % g1) {
            std::cout << "No\n";
            return;
        }
    }
    g1 = d1.second * d2.first - d2.second * d1.first, g2 = d.first * d1.second - d.second * d1.first;
    if (g1 != 0) {
        if (g2 % g1) {
            std::cout << "No\n";
            return;
        }
    }
    auto bx = ax + (b1 - a1);
    auto cx = ax + (c1 - a1);
    auto bxp = par(bx, ax, cx);
    auto cxp = par(cx, ax, bxp);
    auto cxpp = par(cx, ax, bx);
    auto bxpp = par(bx, ax, cxpp);
    if (bq == bx && cq == cx
     || bq == bxp && cq == cx
     || bq == bxp && cq == cxp
     || bq == bxpp && cq == cxp
     || bq == bxpp && cq == cxpp
     || bq == bx && cq == cxpp) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

signed main() {
    int t = read();
    while (t--) {
        solve();
    }

    return 0;
}