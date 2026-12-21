#include <bits/stdc++.h>
#define int long long
#define rep(i, a, b) for(int i = a; i <= b; i++)
#define rev(i, a, b) for(int i = a; i >= b; i--)
using namespace std;
constexpr int N = 5e5 + 10;
constexpr int Inf = 1e9 + 10;
string a, b;


void solve() {
    cin >> a >> b;
    vector<int> c(26), d(26);
    rep(i, 0, a.length() - 1) c[a[i] - 'a'] ^= 1;
    rep(i, 0, b.length() - 1) d[b[i] - 'a'] ^= 1;


    rep(i, 0, 25) if(c[i] != d[i]) {
        cout << 0;
        return;
    }
    cout << 1;
}


signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    int T = 1;
    cin >> T;
    while(T--) {
        solve();
    }

    return 0;
}