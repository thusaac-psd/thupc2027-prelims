#include <bits/stdc++.h>
using namespace std;
void solve()
{
    string s, t;
    cin >> s >> t;
    if ((s.size() & 1) != (t.size() & 1))
        return cout << 0, void();
    int cns[26] = {};
    int cnt[26] = {};
    for (int i = 0; i < s.size(); i++)
        cns[s[i] - 'a'] ^= 1;
    for (int i = 0; i < t.size(); i++)
        cnt[t[i] - 'a'] ^= 1;
    for (int i = 0; i < 26; i++)
    {
        if (cns[i] != cnt[i])
            return cout << 0, void();
    }
    cout << 1;
}
int main()
{
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}