#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int T;
	cin >> T;
	while (T--) {
		string s, t;
		cin >> s >> t;
		
		vector<int> cnt(26);
		for (int i = 0; i < s.size(); ++i) cnt[s[i] - 'a']++;
		for (int i = 0; i < t.size(); ++i) cnt[t[i] - 'a']++;
		
		int ans = 1;
		for (int i = 0; i < 26; ++i) if (cnt[i] % 2) ans = 0;
		cout << ans;
	}

	return 0;
}