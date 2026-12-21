#include <bits/stdc++.h>
using namespace std;

#define int __int128

struct Vec {
    int x, y;
    Vec(int xx = 0, int yy = 0): x(xx), y(yy) {}
};

int ab(int x) {
    return x > 0 ? x : -x;
}

Vec operator+(Vec a, Vec b) {
    return Vec(a.x + b.x, a.y + b.y);
}

Vec operator-(Vec a, Vec b) {
    return Vec(a.x - b.x, a.y - b.y);
}


bool change(Vec a, Vec b, Vec c, Vec& res, int delt) {
    res.x = c.x * b.y - c.y * b.x;
    res.y = c.y * a.x - c.x * a.y;
    if (ab(res.x) % ab(delt))
        return false;
    if (ab(res.y) % ab(delt))
        return false;
    res.x /= delt;
    res.y /= delt;
    return true;
}

int mod(int x, int y) {
    return (x % y + y) % y;
}

void work() {
    long long ax, ay, bx, by, cx, cy, px, py, qx, qy, rx, ry;
    Vec a, b, c;
    cin >> ax >> ay >> bx >> by >> cx >> cy;
    Vec p, q, r;
    cin >> px >> py >> qx >> qy >> rx >> ry;
    a.x = ax;
    a.y = ay;
    b.x = bx;
    b.y = by;
    c.x = cx;
    c.y = cy;
    p.x = px;
    p.y = py;
    q.x = qx;
    q.y = qy;
    r.x = rx;
    r.y = ry;
    a = a - c;
    b = b - c;
    p = p - c;
    q = q - c;
    r = r - c;
    int delt = a.x * b.y - b.x * a.y;
    Vec x, y, z;
    if (!change(a, b, p, x, delt)) {
        puts("No");
        return;
    }
    if (!change(a, b, q, y, delt)) {
        puts("No");
        return;
    }
    if (!change(a, b, r, z, delt)) {
        puts("No");
        return;
    }
    if (mod(x.x - x.y, 3) != 1) {
        puts("No");
        return;
    }
    if (mod(y.x - y.y, 3) != 2) {
        puts("No");
        return;
    }
    if (mod(z.x - z.y, 3) != 0) {
        puts("No");
        return;
    }

    auto f = [&](Vec x, Vec y, Vec z) {
        auto t = x - y;
        auto u = x - z;
        if ((ab(t.x) != 1 || t.y != 0) && (t.x != 0 || ab(t.y) != 1))
            return false;
        if ((ab(u.x) != 1 || u.y != 0) && (u.x != 0 || ab(u.y) != 1))
            return false;
        return t.x * u.x + t.y * u.y == 0;
    };
    if (f(x, y, z) || f(y, z, x) || f(z, x, y)) {
        puts("Yes");
        return;
    }
    puts("No");
}

signed main() {
    long long T;
    cin >> T;
    while (T--)
        work();
    return 0;
}