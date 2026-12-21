#include <bits/stdc++.h>
using namespace std;

using lll = __int128;
using ulll = __uint128_t;
istream &operator>>(istream &cin, lll &x) { bool flg = 0; x = 0; static string s; cin >> s; if (s[0] == '-') flg = 1, s = s.substr(1); for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, lll x) { static char s[60]; if (x < 0) cout << '-', x = -x; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }
istream &operator>>(istream &cin, ulll &x) { bool flg = 0; x = 0; static string s; cin >> s; for (char c : s) x = x * 10 + (c - '0'); if (flg) x = -x; return cin; }
ostream &operator<<(ostream &cout, ulll x) { static char s[60]; int tp = 1; s[0] = '0' + (x % 10); while (x /= 10) s[tp++] = '0' + (x % 10); while (tp--) cout << s[tp]; return cout; }


struct V {
    lll x, y;
    V(lll x=0, lll y=0) : x(x), y(y) {}
    V operator + (const V& t) const {
        return V(x+t.x, y+t.y);
    }
    V operator - (const V& t) const {
        return V(x-t.x, y-t.y);
    }
    V operator * (const lll& t) const {
        return V(x*t, y*t);
    }
    bool operator == (const V& t) const {
        return x == t.x && y == t.y;
    }
    lll operator * (const V& t) const {
        return x*t.y - y*t.x;
    }
};

const V v_eof(-1e18, -1e18);

V P(array<V,2> e, V d) {
    lll D = e[0].x*e[1].y - e[0].y*e[1].x;
    lll u = d.x * e[1].y - d.y * e[1].x;
    lll v = d.y * e[0].x - d.x * e[0].y;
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

mt19937 rnd(999); 
const int M = 1e9;
void solve() {
    array<V,3> p, q;
//    do {
//        for (int i=0; i<3; ++i) p[i] = V(rnd() % (2*M+1) - M, rnd() % (2*M+1) - M);
//    } while ((p[1]-p[0]) * (p[2]-p[0]) == 0);
//
//    q = p;
//    int t = rnd() % 15;
//    for (int i=0; i<t; ++i) {
//        int d = rnd() % 3;
//        V v(0, 0);
//        for (int j=0; j<2; ++j) v = v + q[j + (j >= d)];
//        v = v - q[d];
//        q[d] = v;
//    }
    swap(q[0], q[1]);

    for (int i=0; i<3; ++i) cin >> p[i].x >> p[i].y;
    for (int i=0; i<3; ++i) cin >> q[i].x >> q[i].y;
    p = {p[0]+p[1], p[1]+p[2], p[2]+p[0]};
    q = {q[0]+q[1], q[1]+q[2], q[2]+q[0]};

    array<V, 2> e({(p[1]-p[0])*2, (p[2]-p[0])*2});
    for (int i=0; i<3; ++i) {
        V s = P(e, q[i]-p[0]);
        if (s == v_eof) continue;
        lll cnt = s.y - s.x;
        // cout << i << ' ' << s.x << ' ' << s.y << '\n';
        lll r = (cnt % 3 + 3) % 3;
        int id[2];
        for (int j=0; j<2; ++j) id[j] = j + (j>=i);
        array<int,3> w;
        if      (q[id[0]]-q[i] == p[1]-p[0] && q[id[1]]-q[i] == p[2]-p[0]) w = {i, id[0], id[1]}, r = 2*r;
        else if (q[id[0]]-q[i] == p[0]-p[1] && q[id[1]]-q[i] == p[0]-p[2]) w = {i, id[0], id[1]}, r = 2*r+1;
        else if (q[id[1]]-q[i] == p[1]-p[0] && q[id[0]]-q[i] == p[2]-p[0]) w = {i, id[1], id[0]}, r = 2*r;
        else if (q[id[1]]-q[i] == p[0]-p[1] && q[id[0]]-q[i] == p[0]-p[2]) w = {i, id[1], id[0]}, r = 2*r+1;
        if (w == B[r]) { cout << "Yes\n"; return; }
    }
    /*
    for (int i=0; i<3; ++i) cout << p[i].x << ' ' << p[i].y << ' ';
    cout << '\n';
    for (int i=0; i<3; ++i) cout << q[i].x << ' ' << q[i].y << ' ';
    cout << endl;
    */
    cout << "No\n";
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while (T--) solve();
}