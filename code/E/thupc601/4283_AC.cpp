#include <bits/stdc++.h>

#define int long long

void solve() {
	int n;
	
	std::cin >> n;
	
	std::vector<std::pair<int, int>> ans;
	
	int k = (n - 1) / 2;
	
	for (int i = 1; i <= (n + 1) / 2; i++) {
		ans.push_back({i, i + k});
	}
	
	int m = ans.size();
	
	std::cout << m << '\n';
	for (auto [x, y] : ans) {
		std::cout << x << ' ' << y << '\n';
	}
	std::cout.flush();
	
	std::string s;
	std::cin >> s;
	
	std::vector<int> sum(n + 2);
	
	for (int i = 0; i < m; i++) {
		auto [x, y] = ans[i];
		if (s[i] == '1') {
			sum[1]++;
			sum[x]--;
			sum[y + 1]++;
		} else {
			sum[x]++;
			sum[y + 1]--;
		}
	}
	
	int p = 0;
	
	for (int i = 1; i <= n; i++) {
		sum[i] += sum[i - 1];
		if (!sum[i]) {
			p = i;
			break;
		}
	}
	
	std::cout << p << '\n';
	std::cout.flush();
}

signed main() {
	#ifdef LOCAL
//		freopen("data.in", "r", stdin);
//		freopen("data.out", "w", stdout);
	#endif
	
//	std::ios::sync_with_stdio(false);
//	std::cin.tie(nullptr);
	
	int t = 1;
	
//	std::cin >> t;
	
	while (t--) {
		solve();
	}
	
	return 0;
}
