#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;

using u128 = unsigned __int128;
using i128 = __int128;
std::istream &operator>>(std::istream &is, i128 &n) {
    n = 0;
    std::string s;
    is >> s;

    for (auto c : s) {
        n = 10 * n + c - '0';
    }
    return is;
}
std::ostream &operator<<(std::ostream &os, i128 n) {
    if (n == 0) {
        return os << 0;
    }
    std::string s;
    while (n > 0) {
        s += '0' + n % 10;
        n /= 10;
    }
    std::reverse(s.begin(), s.end());
    return os << s;
}


struct Point {
    i128 x;
    i128 y;
    Point(i128 x_ = i128(0), i128 y_ = i128(0)) : x(x_), y(y_) {}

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
    Point &operator*=(i128 v) & {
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
    friend Point operator*(Point a, i128 b) {
        return a *= b;
    }
    friend Point operator*(i128 a, Point b) {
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

i128 cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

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

    i128 den = cross(dx, dy);
    
    if (den == 0) {
        std::cout << "No\n";
        return;
    }

    std::vector<Point> k;
    for (int i = 0; i < 3; i++) {
        Point g = q[i] - p[0];
        i128 num1 = cross(g, dy);
        i128 num2 = cross(dx, g);
        if (num1 % den || num2 % den) {
            std::cout << "No\n";
            return;
        }
        i128 k1 = num1 / den;
        i128 k2 = num2 / den;
        if (((k1 - k2) % 3 + 3) % 3 != i) {
            std::cout << "No\n";
            return;
        }
        k.emplace_back(k1, k2);
    }

    for (int i = 0; i < 3; i++) {
        std::vector<Point> f;

        bool ok = true;
        for (int j = 0; j < 3; j++) {
            if (i != j) {
                Point d = k[j] - k[i];
                if (d.x && d.y) {
                    ok = false;
                }
                if (d.x < 0) {
                    d.x = -d.x;
                }
                if (d.y < 0) {
                    d.y = -d.y;
                }
                f.emplace_back(d);
            }
        }

        if ((f[0] == Point(0, 1) && f[1] == Point(1, 0)) || (f[0] == Point(1, 0) && f[1] == Point(0,  1)) && ok) {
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
