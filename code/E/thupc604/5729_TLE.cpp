#include <bits/stdc++.h>
#define int long long
using namespace std;

int n;

void solve() {
    cin >> n;
    cout << n - 1 << endl;
    for(int i = 1; i < n ;i++) {
        cout << i << " " << i << endl;
    }
    string res;
    cin >> res;
    for(int i = 0; i < n - 1; i++) {
        if(res[i] - '0') return cout << i + 1 << endl, void();
    } 
    cout << n << endl;
}

signed main() {
    // freopen(".in", "r", stdin);
    int T; for(cin >> T; T; T--) solve();
    return 0;
}
