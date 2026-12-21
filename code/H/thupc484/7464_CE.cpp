#include <bits/stdc++.h>
using i64 = long long;
int main() {
	//freopen("in.txt", "r", stdin);
	std::ios::sync_with_stdio(false), std::cin.tie(0);
	int T;
	std::cin >> T;
	std::vector<std::vector<std::vector<int>>> vec(B2, std::vector<std::vector<int>>(B3));
	while(T --) {
		int n;
		std::cin >> n;
		std::vector<std::vector<int>> G(n);
		std::vector<int> a(n);
		for(auto &x : a) std::cin >> x;
		for(int i = 1; i < n ; i ++) {
			int u, v;
			std::cin >> u >> v;
			u --, v --;
			G[u].emplace_back(v);
			G[v].emplace_back(u);
		}
		std::vector<i64> cnt0(n), cnt1(n);
		i64 ans = 0;
		std::function<void(int, int)> dfs = [&] (int u, int par) {
			if(~par) G[u].erase(std::find(G[u].begin(), G[u].end(), par));
			if(G[u].empty()) {
				if(a[u] > 0) cnt0[u] = a[u];
				else cnt1[u] = -a[u];
				ans += std::abs(a[u]);
				return ;
			}
			std::vector<int> cnt[2];
			for(auto v : G[u]) {
				dfs(v, u);
				cnt[0].emplace_back(cnt0[v]);
				cnt[1].emplace_back(cnt1[v]);
			}
			std::sort(cnt[0].begin(), cnt[0].end());
			std::sort(cnt[1].begin(), cnt[1].end());
			i64 cur = cnt[0].back() - cnt[1].back();
			i64 more0 = cnt[0].back() - (G[u].size() == 1 ? 0 : cnt[0].end()[-2]); 
			i64 more1 = cnt[1].back() - (G[u].size() == 1 ? 0 : cnt[1].end()[-2]); 
			// std::cout << u << ":" << ans << '\n';
			for(int i = 0; i + 1 < cnt[0].size(); i ++) {
				ans -= cnt[0][i];
			}
			for(int i = 0; i + 1 < cnt[1].size(); i ++) {
				ans -= cnt[1][i];
			}
			// std::cout << u << ":" << ans << ' ' << cur << ' ' << a[u] << '\n';;
			cnt0[u] = cnt[0].back();
			cnt1[u] = cnt[1].back();
			if(cur < a[u]) {
				i64 tmp = std::min(a[u] - cur, more1);
				cur += tmp;
				cnt1[u] -= tmp;
				if(cur < a[u]) {
					ans += a[u] - cur;
					cnt0[u] += a[u] - cur;
				}
			}
			if(cur > a[u]) {
				i64 tmp = std::min(cur - a[u], more0);
				cur -= tmp;
				cnt0[u] -= tmp;				
				if(cur > a[u]) {
					ans += cur - a[u];
					cnt1[u] += cur - a[u];
				}
			}
			// std::cout << u << ":" << ans << ' ' << cnt0[u] << ' ' << cnt1[u] << '\n';

		};
		dfs(0, -1);
		std::cout << ans << '\n';

	}
	return 0;
}