#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m;
string s;

signed main()
{
	ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> n;
    m = (n + 1) / 2;
    cout << m << "\n";
    for (int i = 1; i <= m; i++)
    {
        cout << i + 1 << " " << min(m + i, n) << "\n";
    }
    cout.flush();
    cin >> s;
    int ans = 1;
    if (s[0] == '1')
    {
        for (int i = 0; i < m; i++)
        {
            if (s[i] == '1') ans = i + 2;
        }
    }
    else
    {
        for (int i = 0; i < m; i++)
        {
            if (s[i] == '1')
            {
                ans = m + i + 1;
                break;
            }
        }
    }
    cout << ans << "\n";
	return 0;
}
