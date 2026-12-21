#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

using u128 = unsigned __int128;
using i128 = __int128;

struct Point {
    i64 x;
    i64 y;
    Point(i64 x_ = i64(0), i64 y_ = i64(0)) : x(x_), y(y_) {}

    Point &operator+=(Point p) & {
        x += p.x;
        y += p.y;
        return *this;
    }
    Point &operator-=(Point p) & {
        x -= p.x;
        y -= p.y;
        return *this;
    }
    Point &operator*=(i64 v) & {
        x *= v;
        y *= v;
        return *this;
    }
    Point &operator*=(Point p) & {
        std::tie(x, y) = std::pair{
            x * p.x - y * p.y,
            x * p.y + y * p.x
        };
        return *this;
    }
    Point &operator/=(Point p) & {
        auto t = p.x * p.x + p.y * p.y;
        std::tie(x, y) = std::pair{
            (x * p.x + y * p.y) / t,
            (y * p.x - x * p.y) / t
        };
        return *this;
    }
    Point operator-() const {
        return Point(-x, -y);
    }
    friend Point operator+(Point a, Point b) {
        return a += b;
    }
    friend Point operator-(Point a, Point b) {
        return a -= b;
    }
    friend Point operator*(Point a, i64 b) {
        return a *= b;
    }
    friend Point operator*(i64 a, Point b) {
        return b *= a;
    }
    friend Point operator*(Point a, Point b) {
        return a *= b;
    }
    friend Point operator/(Point a, Point b) {
        return a /= b;
    }
    friend bool operator==(Point a, Point b) {
        return a.x == b.x && a.y == b.y;
    }
    friend std::istream &operator>>(std::istream &is, Point &p) {
        return is >> p.x >> p.y;
    }
    friend std::ostream &operator<<(std::ostream &os, Point p) {
        return os << "(" << p.x << ", " << p.y << ")";
    }
    Point conj() {
        return Point(x, -y);
    }
};

i64 cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

#ifdef LOCAL
#include "algo/debug.h"
#else
#define debug(...) 42
#endif

void solve() {
    Point p[3], q[3];
    for (int i = 0; i < 3; i++) {
        std::cin >> p[i];
    }
    for (int i = 0; i < 3; i++) {
        std::cin >> q[i];
    }

    Point dx = p[1] - p[0];
    Point dy = p[2] - p[0];

    /*
    k1 dx + k2 dy = q[0]
    k1 * (dx.x) + k2 * (dy.x) = q[0].x
    k1 * (dx.y) + k2 * (dy.y) = q[0].y
    */

    i64 den = cross(dx, dy);
    
    if (den == 0) {
        std::cout << "No\n";
        return;
    }

    std::vector<Point> k;
    for (int i = 0; i < 3; i++) {
        Point g = q[i] - p[0];
        i64 num1 = cross(g, dy);
        i64 num2 = cross(dx, g);
        if (num1 % den || num2 % den) {
            std::cout << "No\n";
            return;
        }
        i64 k1 = num1 / den;
        i64 k2 = num2 / den;

        // std::cout << "!!! " << num1 << " " << num2 << " " << den << " ????\n";
        if (((k1 - k2) % 3 + 3) % 3 != i) {
            std::cout << "No\n";
            return;
        }
        k.emplace_back(k1, k2);
    }

    for (int i = 0; i < 3; i++) {
        std::vector<Point> f;
        for (int j = 0; j < 3; j++) {
            if (i != j) {
                Point d = k[j] - k[i];
                if (d.x < 0) {
                    d.x = -d.x;
                }
                if (d.y < 0) {
                    d.y = -d.y;
                }
                f.emplace_back(d);
            }
        }

        if ((f[0] == Point(0, 1) && f[1] == Point(1, 0)) || (f[0] == Point(1, 0) && f[1] == Point(0, 1))) {
            std::cout << "Yes\n";
            return;
        }
    }

    std::cout << "No\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int T;
    std::cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}
