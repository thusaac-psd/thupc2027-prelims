#include <bits/stdc++.h>
using namespace std;
const int N = 2e6 + 10;
const int M = 4e6 + 10;
#define ll long long
ll a[N];
ll d[N];
int h[N], c[M], r[M], p[N], o[N];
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
        for (int i = 1; i <= n; i++)
        {
            cin >> a[i];
            h[i] = 0;
        }
        int k = 0;
        for (int i = 1; i < n; i++)
        {
            int x, y;
            cin >> x >> y;
            c[++k] = y;
            r[k] = h[x];
            h[x] = k;
            c[++k] = x;
            r[k] = h[y];
            h[y] = k;
        }
        int m = 1;
        o[0] = 1;
        p[1] = 0;
        for (int i = 0; i < m; i++)
        {
            int u = o[i];
            for (int j = h[u]; j != 0; j = r[j])
            {
                int v = c[j];
                if (v == p[u])
                    continue;
                p[v] = u;
                o[m++] = v;
            }
        }
        ll q = 0;
        for (int i = n - 1; i >= 0; i--)
        {
            int u = o[i];
            ll x = a[u] < 0 ? -a[u] : a[u];
            ll y = x;
            for (int j = h[u]; j != 0; j = r[j])
            {
                int v = c[j];
                if (p[v] != u)
                    continue;

                ll z = d[v] + (a[u] > a[v] ? a[u] - a[v] : a[v] - a[u]);
                if (z > x)
                {
                    y = x;
                    x = z;
                }
                else if (z > y)
                {
                    y = z;
                }
            }
            d[u] = x;
            q = max(q, x + y);
        }
        cout << q / 2 << '\n';
    }
    return 0;
}