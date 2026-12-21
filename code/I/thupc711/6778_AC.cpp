#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll p(ll a, ll b, ll c, ll d)
{
    return a * d - b * c;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        ll x[7], y[7];
        for (int i = 1; i <= 6; i++)
        {
            cin >> x[i];
        }
        for (int i = 1; i <= 6; i++)
        {
            cin >> y[i];
        }
        ll a = x[3] - x[1];
        ll b = x[4] - x[2];
        ll c = x[5] - x[1];
        ll d = x[6] - x[2];
        ll e = y[3] - y[1];
        ll f = y[4] - y[2];
        ll g = y[5] - y[1];
        ll h = y[6] - y[2];
        ll i = y[1] - x[1];
        ll j = y[2] - x[2];
        ll k = p(a, b, c, d);
        ll l = p(i, j, c, d);
        ll m = p(a, b, i, j);
        ll w[7][5] = {{0, 0, 0, 0, 0}, {a, b, c, d, 0}, {c - a, d - b, c, d, 0}, {a, b, a - c, b - d, 0}, {c - a, d - b, -a, -b, 0}, {-c, -d, a - c, b - d, 0}, {-c, -d, -a, -b, 0}};
        int o = 0;
        if (l % k == 0 && m % k == 0 && (l / k - m / k) % 3 == 0)
        {
            for (int q = 1; q <= 6; q++)
            {
                if (w[q][0] == e && w[q][1] == f && w[q][2] == g && w[q][3] == h)
                {
                    o = 1;
                }
            }
        }
        if (o)
        {
            cout << "Yes\n";
        }
        else
        {
            cout << "No\n";
        }
    }
    return 0;
}