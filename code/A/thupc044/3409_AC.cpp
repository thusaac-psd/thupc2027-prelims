#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

const int N = 2e6 + 10;

#define emp emplace_back
#define fi first
#define se second

using pii = pair<int, int>;
using ll = long long;
using ull = unsigned long long;

int c[26], _c[26];

signed main()
{
    // freopen("data.in", "r", stdin); freopen("data.out", "w", stdout);
    ios :: sync_with_stdio(false), cin.tie(0), cout.tie(0);

    int T; cin >> T;
    while (T--)
    {
        string s, t; cin >> s >> t;
        int n = s.size(), m = t.size();
        for (int i = 0; i < n; i++) c[s[i] - 'a']++;
        for (int i = 0; i < m; i++) _c[t[i] - 'a']++;
        for (int i = 0; i < 26; i++)
        {
            int qwq = abs(c[i] - _c[i]);
            if (qwq & 1)
            {
                cout << 0;
                goto END;
            }
        }
        cout << 1;
        END:;
        for (int i = 0; i < 26; i++) c[i] = 0, _c[i] = 0;
    }
    cout << '\n';

    return 0;
}