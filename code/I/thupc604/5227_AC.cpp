#include <bits/stdc++.h>
#define int long long
using namespace std;

struct Node { int x, y; };
Node operator-(Node a, Node b) { return {a.x - b.x, a.y - b.y}; }
int det(Node a, Node b) { return a.x * b.y - a.y * b.x; }

void solve() {
    Node p1, p2, p3, q1, q2, q3;
    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
    cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
    Node a = p2 - p1, b = p3 - p2, c = p1 - p3;   
    Node e1 = q2 - q1, e2 = q3 - q2, e3 = q1 - q3;
    vector<Node> A = {a, b, c}, B = {e1, e2, e3};
    auto cmp = [](Node u, Node v) { return u.x != v.x ? u.x < v.x : u.y < v.y; };
    sort(A.begin(), A.end(), cmp);
    sort(B.begin(), B.end(), cmp);
    for (int i = 0; i < 3; ++i)
        if (A[i].x != B[i].x || A[i].y != B[i].y) { cout << "nO\n"; return; }
    Node d = q1 - p1;
    int D = det(a, b);                 
    int nu = det(d, b), nv = det(a, d);
    if (D < 0) D = -D, nu = -nu, nv = -nv;
    if (nu % D || nv % D) { cout << "nO\n"; return; }   
    int u = nu / D, v = nv / D;
    cout << ((((u + v) % 3 + 3) % 3 == 0) ? "yEs" : "nO") << '\n';
}

signed main() {
    // freopen(".in", "r", stdin);
    int T; for(cin >> T; T; T--) solve();
    return 0;
}
