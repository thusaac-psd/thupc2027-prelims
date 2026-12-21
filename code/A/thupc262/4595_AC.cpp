#include <bits/stdc++.h>
using namespace std;
int T, a[26], b[26], f;
string s, t;
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	for (cin >> T; T--; ) {
		memset(a, 0, sizeof a);
		memset(b, 0, sizeof b);
		cin >> s >> t; f = 1;
		for (auto i : s)
			a[i - 'a'] ^= 1;
		for (auto i : t)
			b[i - 'a'] ^= 1;
		for (int i = 0; i < 26; ++i)
			f &= a[i] == b[i];
		cout << f;
	}
	return 0;
}