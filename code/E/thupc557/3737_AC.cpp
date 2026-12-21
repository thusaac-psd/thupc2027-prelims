#include <bits/stdc++.h>
#define int long long
#define rep(i, a, b) for(int i = a; i <= b; i++)
#define rev(i, a, b) for(int i = a; i >= b; i--)
using namespace std;
constexpr int N = 5e5 + 10;
constexpr int Inf = 1e9 + 10;

int n;

void solve() {
    cin >> n;

    int m = (n + 1) / 2;
    cout << m << "\n";
    rep(i, 1, m) cout << i << " " << i + m - 1 << "\n";
    cout << endl;

    string s;
    cin >> s;
    if(s[0] == '1') {
        int cnt = 1;
        while(cnt < m && s[cnt] == '1') cnt++;
        cout << cnt << endl;
    }else {
        int cnt = 0;
        while(cnt < m && s[cnt] == '0') cnt++;
        cout << cnt + m << endl;
    }
}


signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    int T = 1;
    // cin >> T;
    while(T--) {
        solve();
    }

    return 0;
}