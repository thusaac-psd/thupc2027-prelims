#include <iostream>
using namespace std;
using ll = long long;
int cnt1[26], cnt2[26];
string ans;
void solve() {
	for (int i = 0; i < 26; ++i)cnt1[i] = cnt2[i] = 0;
	string a, b;
	cin >> a >> b;
	for (char c : a)cnt1[c - 'a']++;
	for (char c : b)cnt2[c - 'a']++;
	for (int i = 0; i < 26; ++i)if ((cnt1[i] & 1) != (cnt2[i] & 1)) { ans += '0'; return; }
	ans += '1';
}
signed main() {
	int T;
	cin >> T;
	while (T--)solve();
	cout << ans;
	return 0;
}