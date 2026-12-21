#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N = 2e5 + 10;
int f[200005];
ll a[N], p[N], q[N];
int g(int x)
{
    while (f[x] != x)
    {
        f[x] = f[f[x]];
        x = f[x];
    }
    return x;
}
void h(int x, int y)
{
    x = g(x);
    y = g(y);
    if (x != y) {
        f[y] = x;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
        for (int i = 1; i <= n; i++)
        {
            f[i] = i;
            p[i] = 0;
            q[i] = 0;
        }
        for (int i = 1; i < n; i++)
        {
            int x, y;
            cin >> x >> y;
            if (a[x] != 0 && a[y] != 0 && (a[x] > 0) == (a[y] > 0)) {
                h(x, y);
            }
        }
        for (int i = 1; i <= n; i++)
        {
            if (a[i] == 0) {
                continue;
            }
            int r = g(i);
            if (a[i] > 0) {
                p[r] = max(p[r], a[i]);
            }
            else {
                q[r] = max(q[r], -a[i]);
            }
        }
        ll z = 0;
        for (int i = 1; i <= n; i++)
        {
            if (g(i) == i) {
                z += p[i] + q[i];
            }
        }
        cout << z << '\n';
    }

    return 0;
}