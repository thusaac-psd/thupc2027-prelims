#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
#define int long long
void solve()
{
    string a, b;
    cin >> a >> b;
    vector<int> mp(26);
    for (auto i : a)
        mp[i - 'a']++;
    for (auto i : b)
        mp[i - 'a']++;
    for (int i = 0; i < 26; i++)
    {
        if (mp[i] & 1)
        {
            cout << "0";
            return;
        }
    }
    cout << "1";
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0);
    int _ = 1;
    cin >> _;
    while (_--)
        solve();
    return 0;
}
