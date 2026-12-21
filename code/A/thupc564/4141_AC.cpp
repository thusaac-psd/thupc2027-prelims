#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        string s, t;
        cin >> s >> t;
        vector<int>cnts(135), cntt(135);
        for (auto c : s)cnts[c]++;
        for (auto c : t)cntt[c]++;
        bool f = 1;
        for (int i = 0; i < 135; i++)if ((cnts[i] - cntt[i]) % 2)f = 0;
        cout << f;
    }
    return 0;
}