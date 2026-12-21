#include <bits/stdc++.h>
using namespace std;


void solve()
{
    int n;
    cin >> n;
    
    vector<pair<int, int>> o;
    int M = n / 2, step = (n + 1) / 2;
    for (int i = M, j = 1; j <= step; ++j, ++i)
        o.push_back({i - M + 1, i});
    cout << o.size() << '\n';
    for (auto [l, r] : o) cout << l << " " << r << '\n';
    cout.flush();
    string s;
    cin >> s;
    if (count(s.begin(), s.end(), '1') == s.size())
    {
        cout << n / 2 << '\n';
        cout.flush();
        return ;
    }
    if (count(s.begin(), s.end(), '0') == s.size())
    {
        cout << n << '\n';
        cout.flush();
        return ;
    }
    for (int i = 1; i < step; ++i)
    {
        if (s[i - 1] == '0' && s[i] == '1')
        {
            cout << M + i << '\n';
            cout.flush();
            return ;
        }
        if (s[i - 1] == '1' && s[i] == '0')
        {
            cout << i << '\n';
            cout.flush();
            return ;
        }
    }
    cout.flush();
}

int main()
{
    ios::sync_with_stdio(0); cin.tie(0);
    cout << fixed << setprecision(15);
    int T = 1;
    // cin >> T;
    while (T--) solve();
}
