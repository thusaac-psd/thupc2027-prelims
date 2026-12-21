#include <bits/stdc++.h>
#define int long long
#define ll __int128
using namespace std;
const int N = 10;
int T;
int x[N], y[N], u[N], v[N];
int X, Y;
int fg;
int check()
{
    // cerr << x[1] << ' ' << y[1] << " " << x[2] << " " << y[2] << " " << x[3] << " " << y[3] << endl;
    ll dx = u[1] - x[1], dy = v[1] - y[1];
    if (dx != u[2] - x[2] || dx != u[3] - x[3] || dy != v[2] - y[2] || dy != v[3] - y[3])
        return 0;
    ll vec1x = x[2] - x[1], vec2x = x[3] - x[1], vec1y = y[2] - y[1], vec2y = y[3] - y[1];
    ll d = vec1x * vec2y - vec2x * vec1y;
    if (d == 0)
        return 0;
    ll da = dx * vec2y - dy * vec2x;
    ll db = vec1x * dy - vec1y * dx;
    // cerr << da << " " << db << " " << d << endl;
    if (da % d == 0 && db % d == 0)
    {
        ll a = da / d;
        ll b = db / d;
        // cerr << ((int)a) << " " << ((int)b) << endl;
        // int t = min(a, b);
        // a -= t, b -= t;
        // if (a % 3 == 0 && b % 3 == 0)
        if ((a - b) % 3 == 0)
            return 1;
        else
            return 0;
    }
    return 0;
}
void change(int t)
{
    int sumx = x[1] + x[2] + x[3];
    int sumy = y[1] + y[2] + y[3];
    x[t] = sumx - x[t] * 2;
    y[t] = sumy - y[t] * 2;
}
mt19937 rnd(time(0));
void get()
{
    u[1] = x[1], v[1] = y[1];
    u[2] = x[2], v[2] = y[2];
    u[3] = x[3], v[3] = y[3];
    for (int i = 1; i <= 1; i++)
    {
        change(rnd() % 3 + 1);
    }
}
signed main()
{
    cin >> T;
    while (T--)
    {
        fg = 0;
        for (int i = 1; i <= 3; i++)
            cin >> x[i] >> y[i];
        for (int i = 1; i <= 3; i++)
            cin >> u[i] >> v[i];
        // for (int i = 1; i <= 3; i++)
        // {
        //     x[i] = rnd() % (int)2e9 - 1e7;
        //     y[i] = rnd() % (int)2e9 - 1e7;
        // }
        // get();
        if (check())
            fg = 1;
        if (!fg)
        {
            change(1);
            if (check())
                fg = 1;
        }
        if (!fg)
        {
            change(3);
            if (check())
                fg = 1;
        }
        if (!fg)
        {
            change(2);
            if (check())
                fg = 1;
        }
        if (!fg)
        {
            change(1);
            if (check())
                fg = 1;
        }
        if (!fg)
        {
            change(3);
            if (check())
                fg = 1;
        }
        // assert(fg);
        if (fg)
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }
}