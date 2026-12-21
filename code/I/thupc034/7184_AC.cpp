/*
 __                          ______   __  __      ______   _____    ______
/\ \         __             /\  _  \ /\ \/\ \    /\__  _\ /\  __`\ /\__  _\
\ \ \___    /\_\     ____   \ \ \L\ \\ \ \/'/'   \/_/\ \/ \ \ \/\ \\/_/\ \/
 \ \  _ `\  \/\ \   /',__\   \ \  __ \\ \ , <       \ \ \  \ \ \ \ \  \ \ \
  \ \ \ \ \  \ \ \ /\__, `\   \ \ \/\ \\ \ \\`\      \_\ \__\ \ \_\ \  \_\ \__
   \ \_\ \_\ _\ \ \\/\____/    \ \_\ \_\\ \_\ \_\    /\_____\\ \_____\ /\_____\
    \/_/\/_//\ \_\ \\/___/      \/_/\/_/ \/_/\/_/    \/_____/ \/_____/ \/_____/
            \ \____/
             \/___/
*/

#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

using i128 = __int128;
using u128 = unsigned __int128;

struct Point {
    i64 x, y;

    bool friend operator == (const Point &lhs, const Point &rhs) {
        return lhs.x == rhs.x && lhs.y == rhs.y;
    }
    Point friend operator + (const Point &lhs, const Point &rhs) {
        return Point { lhs.x + rhs.x, lhs.y + rhs.y };
    }
    Point friend operator - (const Point &lhs, const Point &rhs) {
        return Point { lhs.x - rhs.x, lhs.y - rhs.y };
    }
    Point friend operator * (int lhs, const Point &rhs) {
        return Point { lhs * rhs.x, lhs * rhs.y };
    }
};

Point a[3], b[3];

void sol() {
    for (int i = 0; i < 3; i++) std::cin >> a[i].x >> a[i].y;
    for (int i = 0; i < 3; i++) std::cin >> b[i].x >> b[i].y;
    auto check = [](const Point &a, const Point &b, const Point &d) -> bool {
        i64 s = a.x * b.y - a.y * b.x;
        return (b.x * d.y - b.y * d.x) % s == 0 && (a.x * d.y - a.y * d.x) % s == 0;
    };
    Point v1 = a[1] - a[0], v2 = a[2] - a[0];
    for (int _ = 0; _ < 6; _++) {
        Point d = b[0] - a[0];
        if (b[1] - a[1] == d && b[2] - a[2] == d && (check(3 * v1, 3 * v2, d) || check(3 * v1, 3 * v2, d + v1 + v2) || check(3 * v1, 3 * v2, d + v1 + v1 + v2 + v2))) {
            // for (int i = 0; i < 3; i++) std::cout << a[i].x << " " << a[i].y << " ";
            std::cout << "Yes\n";
            return;
        }
        int i = _ % 3, j = (i + 1) % 3, k = (i + 2) % 3;
        a[i].x = a[j].x + a[k].x - a[i].x;
        a[i].y = a[j].y + a[k].y - a[i].y;
    }
    std::cout << "No\n";
}

int main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int T = 1;
    std::cin >> T;
    while (T--) sol();

    return 0;
}
