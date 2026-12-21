#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct V {
    ll x, y;
    V(ll x=0, ll y=0) : x(x), y(y) {}
    V operator + (const V& t) const {
        return V(x+t.x, y+t.y);
    }
    V operator - (const V& t) const {
        return V(x-t.x, y-t.y);
    }
    V operator * (const ll& t) const {
        return V(x*t, y*t);
    }
    bool operator == (const V& t) const {
        return x == t.x && y == t.y;
    }
};

const V v_eof(-1e18, -1e18);

V P(array<V,2> e, V d) {
    ll D = e[0].x*e[1].y - e[0].y*e[1].x;
    ll u = d.x * e[1].y - d.y * e[1].x;
    ll v = d.y * e[0].x - d.x * e[0].y;
    // cout << u << ' ' << v << ' ' << D << '\n';
    if (u%D || v%D) return v_eof;
    return V(u/D, v/D);
}

const array<int,3> B[6] = {
    {0,1,2},
    {0,2,1},
    {1,2,0},
    {1,0,2},
    {2,0,1},
    {2,1,0}
};

void solve() {
    array<V,3> p, q;
    for (int i=0; i<3; ++i) cin >> p[i].x >> p[i].y;
    for (int i=0; i<3; ++i) cin >> q[i].x >> q[i].y;
    p = {p[0]+p[1], p[1]+p[2], p[2]+p[0]};
    q = {q[0]+q[1], q[1]+q[2], q[2]+q[0]};

    array<V, 2> e({(p[1]-p[0])*2, (p[2]-p[0])*2});
    for (int i=0; i<3; ++i) {
        V s = P(e, q[i]-p[0]);
        if (s == v_eof) continue;
        ll cnt = s.y - s.x;
        // cout << i << ' ' << s.x << ' ' << s.y << '\n';
        ll r = (cnt % 3 + 3) % 3;
        int id[2];
        for (int j=0; j<2; ++j) id[j] = j + (j>=i);
        array<int,3> w;
        if      (q[id[0]]-q[i] == p[1]-p[0] && q[id[1]]-q[i] == p[2]-p[0]) w = {i, id[0], id[1]}, r = 2*r;
        else if (q[id[0]]-q[i] == p[0]-p[1] && q[id[1]]-q[i] == p[0]-p[2]) w = {i, id[0], id[1]}, r = 2*r+1;
        else if (q[id[1]]-q[i] == p[1]-p[0] && q[id[0]]-q[i] == p[2]-p[0]) w = {i, id[1], id[0]}, r = 2*r;
        else if (q[id[1]]-q[i] == p[0]-p[1] && q[id[0]]-q[i] == p[0]-p[2]) w = {i, id[1], id[0]}, r = 2*r+1;
        if (w == B[r]) { cout << "Yes\n"; return; }
    }
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while (T--) solve();
}