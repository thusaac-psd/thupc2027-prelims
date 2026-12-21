#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <stdio.h>
#include <queue>
#include <map>
using namespace std;
#define int long long
int tona[26], tonb[26];
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int r, r1, r2;

    int t;cin >> t;
    while (1)
    {
        string a, b;
        cin >> a >> b;
        if (a.length() % 2 != b.length() % 2)
        {
            cout << "0";
            continue;
        }
        for (auto ch : a) tona[ch - 'a']++;
        for (auto ch : b) tonb[ch - 'a']++;
        int minlen = min(a.length(), b.length());
        int tag = 1;
        for (r = 0;r < 26;r++) if (tona[r] % 2 != tonb[r] % 2) tag = 0;
        //cout << sum << '\n';
        if (tag) cout << "1";
        else cout << 0;
        memset(tona, 0, sizeof(a));
        memset(tonb, 0, sizeof(b));

    }
}