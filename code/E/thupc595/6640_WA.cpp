#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using l64 = long double;
typedef pair<int, int> PII;
const int inf = 1e9;
// 切勿焦躁
void solve()
{
    int n;
    cin >> n;
    int m = (n + 1) / 2;
    cout << m << endl;
    int l = 1, r = n / 2;
    for (int i = 1; i <= m; i++)
    {
        cout << l << ' ' << r << endl;
        l++, r++;
    }
    string s;
    cin >> s;
    s = ' ' + s;
    if (count(s.begin(), s.end(), '1') == m)
    {
        cout << m << endl;
        return;
    }
    if (n % 2 == 0 && count(s.begin(), s.end(), '1') == 0)
    {
        cout << n << endl;
        return;
    }
    if (s[1] == '0')
    {
        for (int i = 1; i <= m; ++i)
        {
            if (s[i] == '1')
            {
                cout << i + m - 1 << endl;
                return;
            }
        }
    }
    else
    {
        for (int i = 1; i <= m; ++i)
        {
            if (s[i] == '0')
            {
                cout << i - 1 << endl;
                return;
            }
        }
    }
}
//=====================================
signed main()
{
#ifdef LOCAL
    bool _be;
    freopen("in.in", "r", stdin);
    freopen("out.out", "w", stdout);
    clock_t __c1 = clock();
#endif
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    //=====================================
    int t;
    t = 1;
    while (t--)
    {
        solve();
    }
//=====================================
#ifdef LOCAL
    bool _ed;
    cerr << fabs(&_ed - &_be) / 1048576.0 << "MB" << endl;
    cerr << "Time used: " << clock() - __c1 << " ms" << endl;
#endif
    return 0;
}