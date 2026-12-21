#include <bits/stdc++.h>
using namespace std;

string a, b;

void solve() {
	cin >> a >> b;
	vector < int > cnt1(26, 0), cnt2(26, 0);
	for (int i = 0; i < (int)a.size(); i ++) 
		cnt1[a[i] - 'a'] ++;
	for (int i = 0; i < (int)b.size(); i ++) 
		cnt2[b[i] - 'a'] ++;
	bool ans = 1;
	for (int i = 0; i < 26; i ++) ans &= (cnt1[i] % 2 == cnt2[i] % 2);
	cout << ans;
}

int main() {
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int t; cin >> t;
	while (t --) solve();
	cout << "\n";
	
	return 0;
}
