#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define IO(s) freopen(s".in", "r", stdin), freopen(s".out", "w", stdout)
#define rep(i, a, b) for (int i = (a); i <= (b); i ++)
#define per(i, a, b) for (int i = (a); i >= (b); i --)
int n;
typedef pair <int, int> pii;
void solve() {
    cin >> n;
    int len = (n + 1) / 2;
    vector <pii> ans;
    int l = 1;
    while (1) {
    	ans.push_back({l, l + len - 1});
    	if(l + len - 1 == n - (n % 2 == 0)) break ;
    	l ++;
    }
    cout << ans.size() << endl;
    for (auto [u, v] : ans) cout << u << ' ' << v << endl;
    cout.flush();
	string s;
	cin >> s;
	int pos = 0;
	while (pos < s.size() && s[pos] != '1') pos ++;
	if(pos == s.size()) cout << n << endl;
	else {
		int pos2 = s.size() - 1;
		while (pos2 >= 0 && s[pos2] != '1') pos2 --;
		if(pos > 0) cout << ans[pos - 1].second + 1 << endl;
		else cout << ans[pos2].first << endl;
	}
	cout.flush();
}
signed main(void) {
    // IO("");
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int tt;
    // cin >> tt;
    tt = 1;
    
    while (tt --) solve();
    return 0;
}