#include<iostream>
#include<string>
#include<queue>
#include<map>
#include<vector>
#include<algorithm>
#include<stack>
#include<set>
#include<unordered_map>
#include<unordered_set>
#include<iterator>
#include<numeric>
#include<ctime>
#include<stdlib.h>
#include<functional>
#include<iomanip>
#include<math.h>
//#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
const int M = 1e9 + 7;
ll cross(ll x1, ll y1, ll x2, ll y2, ll x3, ll y3)
{
    return (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
}
void solve()
{
    ll x1, y1, x2, y2, x3, y3, u1, v1, u2, v2, u3, v3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
    if (x1 == u1 && x2 == u2 && x3 == u3 && y1 == v1 && y2 == v2 && y3 == v3)
    {
        cout << "Yes\n";
        return;
    }
    ll nx1 = x2 + x3 - x1, ny1 = y2 + y3 - y1;
    ll nx2 = x1 + x3 - x2, ny2 = y1 + y3 - y2;
    ll nx3 = x1 + x2 - x3, ny3 = y1 + y2 - y3;
    ll dx1_1 = nx1 - x1, dy1_1 = ny1 - y1;
    ll nnx1 = x2 + nx3 - x1, nny1 = y2 + ny3 - y1;
    ll dx1_2 = nnx1 - x1, dy1_2 = nny1 - y1;
    ll A = dy1_2 * (u1 - x1) - dx1_2 * (v1 - y1), B = dx1_1 * dy1_2 - dx1_2 * dy1_1;
    if (!B || A % B)
    {
        cout << "No\n";
        return;
    }
    ll dx2_1 = nx2 - x2, dy2_1 = ny2 - y2;
    ll nnx2 = x1 + nx3 - x2, nny2 = y1 + ny3 - y2;
    ll dx2_2 = nnx2 - x2, dy2_2 = nny2 - y2;
    A= dy2_2 * (u2 - x2) - dx2_2 * (v2 - y2), B = dx2_1 * dy2_2 - dx2_2 * dy2_1;
    if (!B || A % B)
    {
        cout << "No\n";
        return;
    }
    ll dx3_1 = nx3 - x3, dy3_1 = ny3 - y3;
    ll nnx3 = nx1 + x2 - x3, nny3 = ny1 + y2 - y3;
    ll dx3_2 = nnx3 - x3, dy3_2 = nny3 - y3;
    A = dy3_2 * (u3 - x3) - dx3_2 * (v3 - y3), B = dx3_1 * dy3_2 - dx3_2 * dy3_1;
    if (!B || A % B)
    {
        cout << "No\n";
        return;
    }
    ll S1 = abs(cross(x1, y1, x2, y2, x3, y3)), S2 = abs(cross(u1, v1, u2, v2, u3, v3));
    if (S1 == S2)cout << "Yes\n";
    else cout << "No\n";
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    //srand((unsigned)time(NULL));
    int t = 1;
    cin >> t;
    while (t--)solve();
    return 0;
}