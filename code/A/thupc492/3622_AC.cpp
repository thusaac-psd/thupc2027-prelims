#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve() {
	string a, b; cin >> a >> b;
	int n = a.size(), m = b.size();
	a = ' ' + a, b = ' ' + b;
	vector<int> mp1(26, 0), mp2(26, 0);
	for (int i = 1; i <= n; i ++) mp1[a[i] - 'a'] ++;
	for (int i = 1; i <= m; i ++) mp2[b[i] - 'a'] ++;
	int can = 1;
	for (char c = 0; c < 26; c ++)
		if (mp1[c] % 2 != mp2[c] % 2) can = 0;
	cout << can;
}

signed main() {
	cin.tie(0) -> sync_with_stdio(0);
	int T; cin >> T;
	while (T --) solve();
	cout << '\n';
}