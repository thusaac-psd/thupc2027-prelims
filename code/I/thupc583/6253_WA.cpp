#include <bits/stdc++.h>

using i64 = long long;

struct Vec {
    i64 x, y;
};

const Vec Inf = {-1198313481, 173433312721};

Vec operator-(Vec a, Vec b) {
    return {a.x - b.x, a.y - b.y};
}

Vec get(Vec a, Vec b, Vec c){
    i64 p, q;
    if ((c.x * a.y - c.y * a.x) % (a.y * b.x - a.x * b.y)) {
        return Inf;
    } else {
        p = (c.x * a.y - c.y * a.x) / (a.y * b.x - a.x * b.y);
    }
    if ((c.x * b.y - c.y * b.x) % (a.x * b.y - a.y * b.x)) {
        return Inf;
    } else {
        q = (c.x * b.y - c.y * b.x) / (a.x * b.y - a.y * b.x);
    }
    return {p, q};
}

i64 calc(i64 x) {
    return (x % 3 + 3) % 3;
}

void read(Vec &p) {
    std::cin >> p.x >> p.y;
}

void solve() {
    Vec p1, p2, p3, q1, q2, q3;
    read(p1), read(p2), read(p3);
    read(q1), read(q2), read(q3);
    
    Vec e1 = p2 - p1, e2 = p3 - p1;
    q1 = q1 - p1;
    q2 = q2 - p1;
    q3 = q3 - p1;
    Vec u1 = get(e1, e2, q1);
    Vec u2 = get(e1, e2, q2);
    Vec u3 = get(e1, e2, q3);

    if (calc(u1.y - u1.x) == 0 && calc(u2.y - u2.x) == 1 && calc(u3.y - u3.x) == 2) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
}

int main() {
    std::cin.tie(0)->sync_with_stdio(0);

    int T;
    std::cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}