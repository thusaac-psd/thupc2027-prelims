#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;

struct P {
    ll x, y;
};
P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
P operator*(ll k, P a) { return {k * a.x, k * a.y}; }
bool operator==(P a, P b) { return a.x == b.x && a.y == b.y; }

i128 cross(P a, P b) { return (i128)a.x * b.y - (i128)a.y * b.x; }
int main() {
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--) {
        P p1, p2, p3, q1, q2, q3;
        cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
        cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
        P d[3] = {p2 - p3, p3 - p1, p1 - p2};
        P e[3] = {q2 - q3, q3 - q1, q1 - q2};
        P Sp = p1 + p2 + p3;
        P Sq = q1 + q2 + q3;
        P g1 = d[0] - d[1];
        P g2 = d[1] - d[2];
        i128 D = cross(g1, g2);
        if (D < 0) D = -D;
        int perm[6][3] = {
            {0, 1, 2},
            {0, 2, 1},
            {2, 1, 0},
            {1, 0, 2},
            {1, 2, 0},
            {2, 0, 1}
        };
        bool ok = false;
        for (int t = 0; t < 6 && !ok; t++) {
            if (!(d[perm[t][0]] == e[0] && d[perm[t][1]] == e[1] &&
                  d[perm[t][2]] == e[2]))
                continue;
            P r;
            switch (t) {
                case 0: r = {0, 0}; break;
                case 1: r = d[1] - d[2]; break;
                case 2: r = d[2] - d[0]; break;
                case 3: r = d[0] - d[1]; break;
                case 4: r = 3 * d[1]; break;
                default: r = -3 * d[2]; break;
            }
            P w = Sq - Sp - r;
            if (w.x % 3 != 0 || w.y % 3 != 0) continue;
            P z = {w.x / 3, w.y / 3};
            i128 a = cross(z, g2) % D;
            i128 b = cross(g1, z) % D;
            if (a < 0) a += D;
            if (b < 0) b += D;
            if (a == 0 && b == 0) ok = true;
        }
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}
