#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define IO(s) freopen(s".in", "r", stdin), freopen(s".out", "w", stdout)
#define rep(i, a, b) for (int i = (a); i <= (b); i ++)
#define per(i, a, b) for (int i = (a); i >= (b); i --)
const int N = 1e6 + 10;
char a[N], b[N];
int cnt[26];
int n, m;
void solve() {
	// cout << "Test\n";
    cin >> (a + 1) >> (b + 1);
    rep(i, 0, 25) cnt[i] = 0;
    n = strlen(a + 1), m = strlen(b + 1);
    rep(i, 1, n) {
    	cnt[a[i] - 'a'] ++;
    }
    rep(i, 1, m) {
    	cnt[b[i] - 'a'] --;
    }
    rep(i, 0, 25) {
    	// cout << cnt[i] << ' ' << i << endl;
    	if(abs(cnt[i]) & 1) return cout << 0, void();
    }
    cout << 1;
}
signed main(void) {
    // IO("");
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt;
    cin >> tt;
    // tt = 1;
    
    while (tt --) solve();
    return 0;
}