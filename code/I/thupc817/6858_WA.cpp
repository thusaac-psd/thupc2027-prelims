#include <bits/stdc++.h>

struct Point {
    long long x, y;
} a[3], b[3];

int d[3];

bool check() {
    long long x = b[0].x - a[0].x, y = b[0].y - a[0].y;
    for (int i = 1; i <= 2; ++i)
        if (x != b[i].x - a[i].x || y != b[i].y - a[i].y)
            return false;
    // return (x % (std::__gcd(a[1].x - a[0].x, a[2].x - a[0].x) * 3) == 0) &&
    //        (y % (std::__gcd(a[1].y - a[0].y, a[2].y - a[0].y) * 3) == 0);
    if((x % (std::__gcd(a[1].x - a[0].x, a[2].x - a[0].x) * 3) == 0) && (y % (std::__gcd(a[1].y - a[0].y, a[2].y - a[0].y) * 3) == 0)){
        long long k1=x / (std::__gcd(a[1].x - a[0].x, a[2].x - a[0].x) * 3);
        long long k2=y / (std::__gcd(a[1].y - a[0].y, a[2].y - a[0].y) * 3);
        return k1==k2;
        // return 1;
    }
    return 0;
}
std::mt19937 rng(3313);

void solve() {
    for (int i = 0; i < 3; ++i)
        std::cin >> a[i].x >> a[i].y;
    for (int i = 0; i < 3; ++i)
        std::cin >> b[i].x >> b[i].y;
    if (check())
        return std::cout << "Yes\n", void();
    d[0] = 0, d[1] = 1, d[2] = 2;
    for (int i = 0; i < 1000; ++i) {
        std::swap(d[0], d[rng() % 3]);
        a[d[0]].x = a[d[1]].x + a[d[2]].x - a[d[0]].x;
        a[d[0]].y = a[d[1]].y + a[d[2]].y - a[d[0]].y;
        if (check())
            return std::cout << "Yes\n", void();
    }
    std::cout << "No\n";
}

int main() {
    std::cin.tie(0), std::cout.tie(0), std::ios::sync_with_stdio(false);
    int t;
    std::cin >> t;
    while (t--)
        solve();
    return 0;
}