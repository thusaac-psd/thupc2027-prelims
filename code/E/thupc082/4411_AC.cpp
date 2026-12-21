#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
	int n; cin >> n;
	if(n == 1) { cout << 0 << '\n'; cout.flush(); cout << 1 << '\n'; cout.flush(); return; }
	int mid = (n + 1) / 2; cout << mid << '\n';
	for(int i = 1; i <= mid; i++) {
		cout << i << ' ' << i + ((n - 1) / 2) << '\n';
	} cout.flush();
	string S; cin >> S;
	if(S[0] == '1') {
		int ans = 0;
		for(int i = 0; i < S.length(); i++)
			if(S[i] == '1') ans++;
			else break;
		cout << ans << '\n';
	} else {
		int ans = n + (n % 2);
		for(int i = S.length() - 1; i >= 0; i--)
			if(S[i] == '1') ans--;
			else break;
		cout << ans << '\n';
	} cout.flush();
}

signed main() {
	ios::sync_with_stdio(false);
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	// For Problem with file IO
	// #ifndef CPH
	//   freopen(".in", "r", stdin);
	//   freopen(".out", "w", stdout);
	// #endif
	int t = 1;
	// cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}