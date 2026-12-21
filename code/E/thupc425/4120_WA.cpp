// Time: 2026-12-13 11:01:00

#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 5;

int n, m, len, cnt = 0;
string s;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    //	freopen("file.in","r",stdin);
    //	freopen("file.out","w",stdout);

    cin >> n;
    m = n >> 1, len = m + (n & 1);

    cout << m << "\n";

    for (int i = 1; i <= m; i++) cout << i << " " << i + len - 1 << "\n";

    cout.flush();

    cin >> s, s = ' ' + s;

    for (int i = 1; i <= m; i++)
        if (s[i] == '1') cnt++;

    if (cnt == 0) cout << n << "\n";
    else if (s[1] == '1') cout << cnt << "\n";
    else cout << n - cnt << "\n";
    cout.flush();

    return 0;
}
/*
1 -> 1000
2 -> 1001
3 -> 1011
4 -> 0111
5 ->
*/