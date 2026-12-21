// Time: 2026-12-13 12:04:57

#include <bits/stdc++.h>
#define int __int128
#define double long double
#define abs fabsl
using namespace std;

const double EPS = 1e-8;

long long T;
pair<long long, long long> p1, p2, p3, q1, q2, q3;

struct Matrix22 {
    double a = 1, b = 0, c = 0, d = 1;
    /*
    | a b |
    | c d |
    */

    Matrix22 inverse() {
        double det = a * d - b * c;
        Matrix22 res;
        if (abs(det) < EPS) return res;
        res.a = d / det, res.b = -b / det;
        res.c = -c / det, res.d = a / det;
        return res;
    }
};

struct Vector2 {
    double x, y;

    Vector2(pair<double, double> p) {
        x = p.first, y = p.second;
    }
};

Vector2 Mat_times_Vec(const Matrix22 &m, const Vector2 &v) {
    Vector2 res({m.a * v.x + m.b * v.y, m.c * v.x + m.d * v.y});
    return res;
}

bool check(Vector2 v) {
    bool flag1 = abs(round(v.x) - v.x) < EPS;
    bool flag2 = abs(round(v.y) - v.y) < EPS;
    return flag1 && flag2;
}

int val(Vector2 v) {
    int tmp = round(v.x) - round(v.y);
    return (tmp % 3 + 3) % 3;
}

void print(Matrix22 inv) {
    cerr << "[" << inv.a << " " << inv.b << "]\n";
    cerr << "[" << inv.c << " " << inv.d << "]\n";
}

bool check2(Vector2 v1, Vector2 v2) {
    bool flag1 = abs(v1.x - v2.x) <= 1 + EPS;
    bool flag2 = abs(v1.y - v2.y) <= 1 + EPS;
    return flag1 && flag2;
}
signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    //	freopen("file.in","r",stdin);
    //	freopen("file.out","w",stdout);

    cin >> T;
    while (T--) {
        cin >> p1.first >> p1.second >> p2.first >> p2.second >> p3.first >> p3.second;
        cin >> q1.first >> q1.second >> q2.first >> q2.second >> q3.first >> q3.second;

        p2.first -= p1.first, p2.second -= p1.second;
        p3.first -= p1.first, p3.second -= p1.second;
        q1.first -= p1.first, q1.second -= p1.second;
        q2.first -= p1.first, q2.second -= p1.second;
        q3.first -= p1.first, q3.second -= p1.second;
        p1.first = p1.second = 0;

        Matrix22 A = {p2.first, p2.second, p3.first, p3.second}, inv = A.inverse();

        Vector2 v1(q1), v2(q2), v3(q3);

        v1 = Mat_times_Vec(inv, v1);
        v2 = Mat_times_Vec(inv, v2);
        v3 = Mat_times_Vec(inv, v3);

        // cerr << " =======\n";
        // cerr << v1.x << " " << v1.y << "\n";
        // cerr << v2.x << " " << v2.y << "\n";
        // cerr << v3.x << " " << v3.y << "\n";
        // print(A), print(inv);

        if (!check(v1) || !check(v2) || !check(v3)) {
            cout << "No\n";
            continue;
        }

        if (val(v1) != 0) {
            cout << "No\n";
            continue;
        }

        if (val(v2) != 1) {
            cout << "No\n";
            continue;
        }

        if (val(v3) != 2) {
            cout << "No\n";
            continue;
        }

        if (!check2(v1, v2)) {
            cout << "No\n";
            continue;
        }
        if (!check2(v3, v2)) {
            cout << "No\n";
            continue;
        }
        if (!check2(v1, v3)) {
            cout << "No\n";
            continue;
        }

        cout << "Yes\n";
    }

    return 0;
}