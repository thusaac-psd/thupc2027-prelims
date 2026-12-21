#include <bits/stdc++.h>
using namespace std;

struct vec {
    long long px, py;
    vec() {px = py = 0;}
    vec(int u, int v) : px(u), py(v) {}
    bool operator < (const vec &cmp) const {
        if (cmp.px != px) return px < cmp.px;
        return py < cmp.py;
    }
    bool operator == (const vec &cmp) const {
        return make_pair(px, py) == make_pair(cmp.px, cmp.py);
    }
};

vec operator + (vec a, vec b) {
    return vec(a.px + b.px, a.py + b.py);
}
vec operator - (vec a, vec b) {
    return vec(a.px - b.px, a.py - b.py);
}
vec operator * (long long a, vec b) {
    return vec(a * b.px, a * b.py);
}
istream& operator >> (istream& in, vec& a) {
    in >> a.px >> a.py;
    return in;
}
void Solve() {
    vec u[3], v[3], w[3], z[3];
    cin >> u[0] >> u[1] >> u[2] >> v[0] >> v[1] >> v[2];
    w[0] = u[1] + u[2] - u[0];
    w[1] = u[1];
    w[2] = u[2];
    copy(v, v + 3, z);
    sort(v, v + 3);
    do {
        bool flag = true;
        for (int i = 0; i < 3; i++) flag &= (u[i] - v[i] == u[0] - v[0]);
        if (flag) {
            __int128 delx1 = u[1].px - u[0].px;
            __int128 delx2 = u[2].px - u[0].px;
            __int128 dely1 = u[1].py - u[0].py;
            __int128 dely2 = u[2].py - u[0].py;
            __int128 delx3 = v[0].px - u[0].px;
            __int128 dely3 = v[0].py - u[0].py;
            __int128 tmp = delx2 * dely1 - delx1 * dely2;
            __int128 tmp2 = delx3 * dely1 - delx1 * dely3;
            if (tmp2 % tmp == 0) {
                __int128 y = tmp2 / tmp;
                __int128 tmpx = delx3 - y * delx2;
                if (delx1 == 0 && tmpx != 0 || delx1 != 0 && tmpx % delx1 == 0) {
                    __int128 x = (delx1 == 0 ? 0 : tmpx / delx1);
                    int tmpp = (y - x) % 3 + 3;
                    if (tmpp >= 3) tmpp -= 3;
                    bool can = true;
                    for (int i = 0; i < 3; i++)
                        can &= (z[i] == u[(i + tmpp) % 3] + x * vec(delx1, dely1) + y * vec(delx2, dely2));
                    if (can) {
                        cout << "Yes\n";
                        return;
                    }
                }
            }
        }
        flag = true;
        for (int i = 0; i < 3; i++) flag &= (w[i] - v[i] == w[0] - v[0]);
        if (flag) {
            __int128 delx1 = w[1].px - w[0].px;
            __int128 delx2 = w[2].px - w[0].px;
            __int128 dely1 = w[1].py - w[0].py;
            __int128 dely2 = w[2].py - w[0].py;
            __int128 delx3 = v[0].px - w[0].px;
            __int128 dely3 = v[0].py - w[0].py;
            __int128 tmp = delx2 * dely1 - delx1 * dely2;
            __int128 tmp2 = delx3 * dely1 - delx1 * dely3;
            if (tmp2 % tmp == 0) {
                __int128 y = tmp2 / tmp;
                __int128 tmpx = delx3 - y * delx2;
                if (delx1 == 0 && tmpx == 0 || delx1 != 0 && tmpx % delx1 == 0) {
                    __int128 x = (delx1 == 0 ? 0 : tmpx / delx1);
                    int tmpp = (y - x) % 3 + 3;
                    if (tmpp >= 3) tmpp -= 3;
                    bool can = true;
                    for (int i = 0; i < 3; i++)
                        can &= (z[i] == w[(i + tmpp) % 3] + x * vec(delx1, dely1) + y * vec(delx2, dely2));
                    if (can) {
                        cout << "Yes\n";
                        return;
                    }
                }
            }
        }
    } while (next_permutation(v, v + 3));
    cout << "No\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) Solve();

    return 0;
}