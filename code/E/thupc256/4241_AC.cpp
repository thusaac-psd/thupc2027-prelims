#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 10;

int d[N], e[N];

signed main()
{
    int n; cin >> n;
    if (n % 2)
    {
        cout << (n + 1) / 2 << '\n';
        for (int i = 1; i <= (n + 1) / 2; i++) cout << i << ' ' << i + n / 2 << '\n';
        int cnt = 0;
        for (int i = 1; i <= (n + 1) / 2; i++)
        {
            char x; cin >> x;
            if (x == '1') d[i]++, d[i + n / 2 + 1]--, cnt++;
            else e[i]++, e[i + n / 2 + 1]--;
        }
        for (int p = 1; p <= n; p++)
        {
            d[p] += d[p - 1], e[p] += e[p - 1];
            if (d[p] == cnt && !e[p])
            {
                cout << p << endl;
                return 0;
            }
        }
    }
    else
    {
        cout << n / 2 << '\n';
        for (int i = 1; i <= n / 2; i++) cout << i << ' ' << i + (n - 1) / 2 << '\n';
        int cnt = 0;
        for (int i = 1; i <= n / 2; i++)
        {
            char x; cin >> x;
            if (x == '1') d[i]++, d[i + n / 2]--, cnt++;
            else e[i]++, e[i + n / 2]--;
        }
        for (int p = 1; p <= n - 1; p++)
        {
            d[p] += d[p - 1], e[p] += e[p - 1];
            if (d[p] == cnt && !e[p])
            {
                cout << p << endl;
                return 0;
            }
        }
        cout << n << endl;
        return 0;
    }
}
