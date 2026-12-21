#include <bits/stdc++.h>

using std::cin, std::cout;

using LL = long long;

struct Vec2 {
    LL x, y;
};

Vec2 operator+(Vec2 a, Vec2 b) {
    return {a.x + b.x, a.y + b.y};
}

Vec2 operator-(Vec2 a, Vec2 b) {
    return {a.x - b.x, a.y - b.y};
}

bool operator==(Vec2 a, Vec2 b) {
    return a.x == b.x && a.y == b.y;
}

bool operator!=(Vec2 a, Vec2 b) {
    return a.x != b.x || a.y != b.y;
}

LL dot(Vec2 a, Vec2 b) {
    return (LL)a.x * b.x + (LL)a.y * b.y;
}

LL cross(Vec2 a, Vec2 b) {
    return (LL)a.x * b.y - (LL)a.y * b.x;
}

struct CheckError {};

LL divExact(LL u, LL v) {
    if (u % v != 0) {
        throw CheckError();
    }
    return u / v;
}

Vec2 rebase(Vec2 a, Vec2 b, Vec2 t) {
    return {
        divExact(cross(t, b), cross(a, b)),
        divExact(cross(t, a), cross(b, a))
    };
}

int main() {
    int n;
    cin >> n;
    while (n--) {
        Vec2 p1, p2, p3, q1, q2, q3;
        cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
        cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;

        try {
            Vec2 r1 = rebase(p2 - p1, p3 - p1, q1 - p1);
            Vec2 r2 = rebase(p2 - p1, p3 - p1, q2 - p1);
            Vec2 r3 = rebase(p2 - p1, p3 - p1, q3 - p1);
            if ((r1.y - r1.x) % 3 != 0
                || ((r2.y - r2.x) % 3 + 3) % 3 != 2
                || ((r3.y - r3.x) % 3 + 3) % 3 != 1
                || std::abs(r1.x - r2.x) > 1
                || std::abs(r1.x - r3.x) > 1
                || std::abs(r3.x - r3.x) > 1
                || std::abs(r1.y - r2.y) > 1
                || std::abs(r1.y - r3.y) > 1
                || std::abs(r3.y - r3.y) > 1
            ) {
                throw CheckError();
            }
            if (!(r2 == r1 + Vec2{1, 0} && r3 == r1 + Vec2{0, 1})
                && !(r3 == r2 + Vec2{1, 0} && r1 == r2 + Vec2{0, 1})
                && !(r1 == r3 + Vec2{1, 0} && r2 == r3 + Vec2{0, 1})
                && !(r2 == r1 - Vec2{0, 1} && r3 == r1 - Vec2{1, 0})
                && !(r3 == r2 - Vec2{0, 1} && r1 == r2 - Vec2{1, 0})
                && !(r1 == r3 - Vec2{0, 1} && r2 == r3 - Vec2{1, 0})
            ) {
                throw CheckError();
            }
            cout << "Yes\n";
        } catch (const CheckError &) {
            cout << "No\n";
        }
    }
    return 0;
}
