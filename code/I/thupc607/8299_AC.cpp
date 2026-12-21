#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using P = pair<ll, ll>;
P sub(P a, P b) {
    return{ a.first - b.first,a.second-b.second };
}
ll cross(P a, P b) {
    return a.first * b.second - a.second * b.first;
}
void solve() {
    P p[3], q[3];
    for (int i = 0; i < 3; i++) cin >> p[i].first >> p[i].second;
    for (int i = 0; i < 3; i++) cin >> q[i].first >> q[i].second;
    P ep[3] = { sub(p[1],p[2]),sub(p[2],p[0]) ,sub(p[0],p[1]) };
    P eq[3] = { sub(q[1],q[2]),sub(q[2],q[0]) ,sub(q[0],q[1]) };
    sort(ep, ep + 3);
    sort(eq, eq + 3);
    if (ep[0] != eq[0] || ep[1] != eq[1] || ep[2] != eq[2]) {
        cout << "No\n";
        return;
    }
    P a = sub(p[1], p[0]), b = sub(p[2], p[0]), d = sub(q[0], p[0]);
    ll D = cross(a, b);
    ll ut = cross(d, b), vt = cross(a, d);
    if (ut % D != 0 || vt % D != 0) {
        cout << "No\n";
        return;
    }
    ll u = ut / D, v = vt / D;
    if ((u % 3 - v % 3) % 3 == 0) cout << "Yes\n";
    else cout << "No\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}