#include <bits/stdc++.h>
#define ll long long
using namespace std;
struct v
{
    ll x;
    ll y;
};
void solve()
{
    v p1, p2, p3, q1, q2, q3;

    cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
    cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
    v e1 = {p2.x - p1.x, p2.y - p1.y};
    v e2 = {p3.x - p1.x, p3.y - p1.y};
    v vq1 = {q1.x - p1.x, q1.y - p1.y};
    v vq2 = {q2.x - p1.x, q2.y - p1.y};
    v vq3 = {q3.x - p1.x, q3.y - p1.y};
    ll a1, b1, a2, b2, a3, b3;
    if ((vq1.x * e1.y - vq1.y * e1.x) % (e2.x * e1.y - e1.x * e2.y) != 0 ||
        (vq1.x * e2.y - vq1.y * e2.x) % (e1.x * e2.y - e2.x * e1.y) != 0)
    {
        cout << "NO" << endl;
        return;
    }
    if ((vq2.x * e1.y - vq2.y * e1.x) % (e2.x * e1.y - e1.x * e2.y) != 0 ||
        (vq2.x * e2.y - vq2.y * e2.x) % (e1.x * e2.y - e2.x * e1.y) != 0)
    {
        cout << "NO" << endl;
        return;
    }
    if ((vq3.x * e1.y - vq3.y * e1.x) % (e2.x * e1.y - e1.x * e2.y) != 0 ||
        (vq3.x * e2.y - vq3.y * e2.x) % (e1.x * e2.y - e2.x * e1.y) != 0)
    {
        cout << "NO" << endl;
        return;
    }
    a1 = (vq1.x * e2.y - vq1.y * e2.x) / (e1.x * e2.y - e2.x * e1.y);
    b1 = (vq1.x * e1.y - vq1.y * e1.x) / (e2.x * e1.y - e1.x * e2.y);
    a2 = (vq2.x * e2.y - vq2.y * e2.x) / (e1.x * e2.y - e2.x * e1.y);
    b2 = (vq2.x * e1.y - vq2.y * e1.x) / (e2.x * e1.y - e1.x * e2.y);
    a3 = (vq3.x * e2.y - vq3.y * e2.x) / (e1.x * e2.y - e2.x * e1.y);
    b3 = (vq3.x * e1.y - vq3.y * e1.x) / (e2.x * e1.y - e1.x * e2.y);
    ll da1 = a2 - a1;
    ll db1 = b2 - b1;
    ll da2 = a3 - a1;
    ll db2 = b3 - b1;
    if (a1 % 3 == b1 % 3 && (da1 % 3 + 3) % 3 == ((db1 % 3 + 3) % 3 + 1) % 3 && ((da2 % 3 + 3) % 3 + 1) % 3 == db2 % 3)
    {
        cout << "YES" << endl;
        return;
    }
    cout << "NO" << endl;
}
int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}