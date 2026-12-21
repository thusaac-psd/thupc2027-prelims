#include <bits/stdc++.h>

#define int long long

void solve() {
	std::string s, t;
	std::cin >> s >> t;
	int n = s.size();
	int m = t.size();
	if (n % 2 != m % 2) {
		std::cout << 0;
		return ;
	}
	std::vector<int> cnt1(26), cnt2(26);
	for (int i = 0; i < n; i++) {
		cnt1[s[i] - 'a']++;
	}
	for (int i = 0; i < m; i++) {
		cnt2[t[i] - 'a']++;
	}
	for (int i = 0; i < 26; i++) {
		if (cnt1[i] % 2 && cnt2[i] % 2 == 0) {
			std::cout << 0;
			return ;
		}
		if (cnt1[i] % 2 == 0 && cnt2[i] % 2) {
			std::cout << 0;
			return ;
		}
	}
	std::cout << 1;
}

signed main() {
	#ifdef LOCAL
		freopen("data.in", "r", stdin);
//		freopen("data.out", "w", stdout);
	#endif
	
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	int t = 1;
	
	std::cin >> t;
	
	while (t--) {
		solve();
	}
	
	return 0;
}
