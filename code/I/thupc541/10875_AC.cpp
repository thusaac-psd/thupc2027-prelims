#include<bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;
int p1x, p1y, p2x, p2y, p3x, p3y, q1x, q1y, q2x, q2y, q3x, q3y;
int dist(int x1, int y1, int x2, int y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

void solve() {
    cin >> p1x >> p1y >> p2x >> p2y >> p3x >> p3y >> q1x >> q1y >> q2x >> q2y >> q3x >> q3y;
    vector<int> a = {dist(p1x, p1y, p2x, p2y), dist(p1x, p1y, p3x, p3y), dist(p3x, p3y, p2x, p2y)};
    vector<int> b = {dist(q1x, q1y, q2x, q2y), dist(q1x, q1y, q3x, q3y), dist(q3x, q3y, q2x, q2y)};
    // if(dist(p1x, p1y, p2x, p2y) != dist(q1x, q1y, q2x, q2y) || dist(p1x, p1y, p3x, p3y) != dist(q1x, q1y, q3x, q3y) || dist(p3x, p3y, p2x, p2y) != dist(q3x, q3y, q2x, q2y)) {
    //     cout << "No\n";
    //     return ;
    // }
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    if(a != b) {
        cout << "No\n";
        return ;
    }
    ll dx1 = p2x - p1x, dy1 = p2y - p1y;
    ll dx2 = p3x - p1x, dy2 = p3y - p1y;
    ll D = dx1 * dy2 - dx2 * dy1;
    auto check = [&](int qx, int qy, int diff_aa) {
        ll tx = qx - p1x, ty = qy - p1y;
        ll num1 = tx * dy2 - ty * dx2;
        ll num2 = dx1 * ty - dy1 * tx;
        if(num1 % D != 0 || num2 % D != 0) {
            return false;
        }
        int d_a = ((num1 / D) - (num2 / D)) % 3;
        if(d_a < 0) d_a +=3;
        bool flag = d_a == diff_aa;
        return flag;
    };
    if(check(q1x, q1y, 0) && check(q2x, q2y, 1) && check(q3x, q3y, 2)) {
        cout << "Yes\n";
    }
    else {
        cout << "No\n";
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int T;
    cin >> T;
    while(T--) solve();
    return 0;
}