#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P {
    ll x, y;
};

struct S {
    ll a, b, c, d;
    bool operator<(const S& o) const {
        if (a != o.a) return a < o.a;
        if (b != o.b) return b < o.b;
        if (c != o.c) return c < o.c;
        return d < o.d;
    }
};

P p[3], q[3];
S st[100005];
int sn;
map<S, int> mp;
bool inq[100005];
queue<int> Q;
int to[100005][3];
P of[100005][3];
P po[100005];
P cyc[1000005];
int cn;
P so[100005];
int son;
P bas[105];
int bn;
int tid;

int gid(S s) {
    map<S, int>::iterator it = mp.find(s);
    if (it != mp.end()) return it->second;
    int id = sn++;
    mp[s] = id;
    st[id] = s;
    return id;
}

ll al(P p) {
    return (p.x > 0 ? p.x : -p.x) + (p.y > 0 ? p.y : -p.y);
}

void dfs(int u, int m, P o) {
    po[u] = o;
    if (u == tid) so[son++] = o;
    for (int i = 0; i < 3; i++) {
        P no = {o.x + of[u][i].x, o.y + of[u][i].y};
        int v = to[u][i];
        if ((m >> v) & 1) {
            cyc[cn++] = {no.x - po[v].x, no.y - po[v].y};
        } else {
            dfs(v, m | (1 << v), no);
        }
    }
}

void ab(P v) {
    for (int i = 0; i < bn; i++) {
        while (al(v) < al(bas[i])) {
            P t = v;
            v = bas[i];
            bas[i] = t;
        }
        if (bas[i].x == 0 && bas[i].y == 0) continue;
        ll d = bas[i].x != 0 ? v.x / bas[i].x : v.y / bas[i].y;
        v.x -= d * bas[i].x;
        v.y -= d * bas[i].y;
    }
    if (v.x != 0 || v.y != 0) bas[bn++] = v;
}

bool cb(P v) {
    while (1) {
        bool ch = 0;
        for (int i = 0; i < bn; i++) {
            ll d = 0;
            if (bas[i].x != 0) d = v.x / bas[i].x;
            else if (bas[i].y != 0) d = v.y / bas[i].y;
            if (d != 0) {
                v.x -= d * bas[i].x;
                v.y -= d * bas[i].y;
                ch = 1;
            }
        }
        if (!ch) break;
    }
    return v.x == 0 && v.y == 0;
}

void slv() {
    for (int i = 0; i < 3; i++) cin >> p[i].x >> p[i].y;
    for (int i = 0; i < 3; i++) cin >> q[i].x >> q[i].y;
    P u0 = {p[1].x - p[0].x, p[1].y - p[0].y};
    P v0 = {p[2].x - p[0].x, p[2].y - p[0].y};
    P uq = {q[1].x - q[0].x, q[1].y - q[0].y};
    P vq = {q[2].x - q[0].x, q[2].y - q[0].y};
    ll Q0 = u0.x * u0.x - u0.x * u0.y + u0.y * u0.y;
    ll Qq = uq.x * uq.x - uq.x * uq.y + uq.y * uq.y;
    if (Q0 != Qq) {
        cout << "No\n";
        return;
    }
    mp.clear();
    sn = 0;
    while (!Q.empty()) Q.pop();
    int sid = gid({u0.x, u0.y, v0.x, v0.y});
    Q.push(sid);
    inq[sid] = 1;
    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();
        S s = st[u];
        S ns[3] = {
            {-s.c, -s.d, -s.a, -s.b},
            {s.c - s.a, s.d - s.b, s.c, s.d},
            {s.a, s.b, s.a - s.c, s.b - s.d}
        };
        for (int i = 0; i < 3; i++) {
            int v = gid(ns[i]);
            if (!inq[v]) {
                inq[v] = 1;
                Q.push(v);
            }
        }
    }
    bool ok = 0;
    for (int i = 0; i < sn; i++) {
        if (st[i].a == uq.x && st[i].b == uq.y && st[i].c == vq.x && st[i].d == vq.y) {
            ok = 1;
            break;
        }
    }
    if (!ok) {
        cout << "No\n";
        return;
    }
    for (int i = 0; i < sn; i++) {
        S s = st[i];
        to[i][0] = gid({-s.c, -s.d, -s.a, -s.b});
        of[i][0] = {s.a + s.c, s.b + s.d};
        to[i][1] = gid({s.c - s.a, s.d - s.b, s.c, s.d});
        of[i][1] = {0, 0};
        to[i][2] = gid({s.a, s.b, s.a - s.c, s.b - s.d});
        of[i][2] = {0, 0};
    }
    cn = 0;
    son = 0;
    tid = gid({uq.x, uq.y, vq.x, vq.y});
    dfs(sid, 1 << sid, {0, 0});
    bn = 0;
    for (int i = 0; i < cn; i++) ab(cyc[i]);
    for (int i = 0; i < son; i++) {
        P df = {q[0].x - p[0].x - so[i].x, q[0].y - p[0].y - so[i].y};
        if (cb(df)) {
            cout << "Yes\n";
            return;
        }
    }
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin>>T;
	while (T--) slv();
    return 0;
}