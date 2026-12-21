#include <bits/stdc++.h>
using namespace std;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while (T--) {
		string s;
		int cnt[26] = {0};
		cin >> s;
		for (int i = 0; i < s.length(); i++) {
			cnt[s[i] - 'a'] ^= 1;
		}
		cin >> s;
		for (int i = 0; i < s.length(); i++) {
			cnt[s[i] - 'a'] ^= 1;
		}
		int f = 1;
		for (int i = 0; i < 26; i++) {
			if (cnt[i] == 1) {
				f = 0;
				break;
			}
		}
		cout << f;
	}
	return 0;
}