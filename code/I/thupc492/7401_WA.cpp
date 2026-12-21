#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;
using ll = long long;

struct V {
    ll x, y;
    V() : x(0), y(0) {}
    V(ll _x, ll _y) : x(_x), y(_y) {}

    V operator+(const V& o) const { return V(x + o.x, y + o.y); }
    V operator-(const V& o) const { return V(x - o.x, y - o.y); }
    V operator*(ll k) const { return V(x * k, y * k); }
    V operator-() const { return V(-x, -y); }
};

i128 det(V a, V b) {
    return (i128)a.x * b.y - (i128)a.y * b.x;
}

i128 abs128(i128 x) {
    return x < 0 ? -x : x;
}

bool divOK(i128 x, i128 mod) {
    if (mod < 0) mod = -mod;
    x %= mod;
    if (x < 0) x += mod;
    return x == 0;
}

struct State {
    int id[3]; 
    int sg[3];
    V add;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        V p[3], q[3];

        for (int i = 0; i < 3; i++) {
            cin >> p[i].x >> p[i].y;
        }
        for (int i = 0; i < 3; i++) {
            cin >> q[i].x >> q[i].y;
        }

        V u = p[1] - p[0];
        V v = p[2] - p[0];

        i128 area = abs128(det(u, v));

        V S0 = p[0] + p[1] + p[2];
        V R0[3];
        for (int i = 0; i < 3; i++) {
            R0[i] = p[i] * 3 - S0;
        }

        V SQ = q[0] + q[1] + q[2];
        V RQ[3];
        for (int i = 0; i < 3; i++) {
            RQ[i] = q[i] * 3 - SQ;
        }

        auto inL = [&](V w) -> bool {
            return divOK(det(w, v), area) &&
                   divOK(det(u, w), area);
        };

        bool ok = true;
        for (int i = 0; i < 3; i++) {
            if (!inL(q[i] - p[0])) {
                ok = false;
                break;
            }
        }

        if (!ok) {
            cout << "No\n";
            continue;
        }

        vector<State> states;

        State init;
        init.id[0] = 0;
        init.id[1] = 1;
        init.id[2] = 2;
        init.sg[0] = init.sg[1] = init.sg[2] = 1;
        init.add = V(0, 0);
        states.push_back(init);

        auto same = [](const State& a, const State& b) {
            for (int i = 0; i < 3; i++) {
                if (a.id[i] != b.id[i]) return false;
                if (a.sg[i] != b.sg[i]) return false;
            }
            return true;
        };

        for (int pos = 0; pos < (int)states.size(); pos++) {
            State cur = states[pos];

            for (int k = 0; k < 3; k++) {
                V curR = R0[cur.id[k]] * cur.sg[k];

                State nxt;
                nxt.add = cur.add - curR;

                if (k == 0) {
                    nxt.id[0] = cur.id[0];
                    nxt.sg[0] = -cur.sg[0];

                    nxt.id[1] = cur.id[2];
                    nxt.sg[1] = -cur.sg[2];

                    nxt.id[2] = cur.id[1];
                    nxt.sg[2] = -cur.sg[1];
                } else if (k == 1) {
                    nxt.id[0] = cur.id[2];
                    nxt.sg[0] = -cur.sg[2];

                    nxt.id[1] = cur.id[1];
                    nxt.sg[1] = -cur.sg[1];

                    nxt.id[2] = cur.id[0];
                    nxt.sg[2] = -cur.sg[0];
                } else {
                    nxt.id[0] = cur.id[1];
                    nxt.sg[0] = -cur.sg[1];

                    nxt.id[1] = cur.id[0];
                    nxt.sg[1] = -cur.sg[0];

                    nxt.id[2] = cur.id[2];
                    nxt.sg[2] = -cur.sg[2];
                }

                bool have = false;
                for (auto& s : states) {
                    if (same(s, nxt)) {
                        have = true;
                        break;
                    }
                }

                if (!have) states.push_back(nxt);
            }
        }

        int target = -1;

        for (int s = 0; s < (int)states.size(); s++) {
            bool match = true;

            for (int i = 0; i < 3; i++) {
                V now = R0[states[s].id[i]] * states[s].sg[i];

                if (now.x != RQ[i].x || now.y != RQ[i].y) {
                    match = false;
                    break;
                }
            }

            if (match) {
                target = s;
                break;
            }
        }

        if (target == -1) {
            cout << "No\n";
            continue;
        }

        V z = (SQ - S0) - states[target].add;

        i128 mod9 = 9 * area;

        bool ans = divOK(det(z, v), mod9) && divOK(det(u, z), mod9);

        cout << (ans ? "Yes\n" : "No\n");
    }

    return 0;
}