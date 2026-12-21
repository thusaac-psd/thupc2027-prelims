#include <bits/stdc++.h>
using namespace std;
int T;
string s, t;
int mp[26];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> T;
    while (T--)
    {
        cin >> s >> t;
        int fg = 1;
        memset(mp, 0, sizeof mp);
        for (char x : s)
            mp[x - 'a']++;
        for (char x : t)
            mp[x - 'a']--;
        for (int i = 0; i < 26; i++)
        {
            if (mp[i] % 2 != 0)
                fg = 0;
        }
        cout << fg;
    }
}
