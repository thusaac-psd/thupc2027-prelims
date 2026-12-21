#include <bits/stdc++.h>
using namespace std;
int T;
string s, t;
int cnt[26];
void solve() {
	cin >> s >> t;
	memset(cnt, 0, sizeof(cnt));
	for (auto ch : s) cnt[ch - 'a'] ^= 1;
	for (auto ch : t) cnt[ch - 'a'] ^= 1;
	for (int i = 0; i < 26; i++)
		if (cnt[i]) {
			cout << '0';
			return;
		}
	cout << '1';
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> T;
	while (T--) solve();
	cout << '\n';
	return 0;
}
