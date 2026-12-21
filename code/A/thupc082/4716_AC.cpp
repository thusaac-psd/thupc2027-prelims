#include<bits/stdc++.h>
using namespace std;
#define int long long

void solve() {
	string s; cin >> s;
	map<char, int> mp;
	for(auto c : s) mp[c] ^= 1;
	
	string t; cin >> t;
	map<char, int> temp;
	for(auto c : t) temp[c] ^= 1;
	// for(auto [x, y] : mp) cout << x << ' ' << y << '\n'; cout << '\n';
	// for(auto [x, y] : temp) cout << x << ' ' << y << '\n'; cout << '\n';
	for(auto [x, y] : mp)
		if(y == 1 && temp[x] == 0) { cout << 0; return; }
	for(auto [x, y] : temp)
		if(y == 1 && mp[x] == 0) { cout << 0; return; }
	cout << 1;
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
	cin >> t;
	while(t--) {
		solve();
	}
	return 0;
}