#include <bits/stdc++.h>
using i64 = long long;
int main() {
//	freopen("in.txt", "r", stdin);
	// freopen("std.txt", "w", stdout);
	std::ios::sync_with_stdio(false), std::cin.tie(0);
	int T;
	std::cin >> T;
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
		std::vector<i64> cnt0(n), cnt1(n), cnt01(n);
		i64 ans = 0;
		std::function<void(int, int)> dfs = [&] (int u, int par) {
			if(~par) G[u].erase(std::find(G[u].begin(), G[u].end(), par));
			if(G[u].empty()) {
				if(a[u] > 0) cnt0[u] = a[u];
				else cnt1[u] = -a[u];
				ans += std::abs(a[u]);
				return ;
			}
			std::vector<i64> cnt[2];
			for(auto v : G[u]) {
				dfs(v, u);
				cnt[0].emplace_back(cnt0[v] + cnt01[v]);
				cnt[1].emplace_back(cnt1[v] + cnt01[v]);
				ans += cnt01[v];
			}
			std::sort(cnt[0].begin(), cnt[0].end());
			std::sort(cnt[1].begin(), cnt[1].end());
			i64 cur = cnt[0].back() - cnt[1].back();
			i64 more0 = cnt[0].back() - (G[u].size() == 1 ? 0 : cnt[0].end()[-2]); 
			i64 more1 = cnt[1].back() - (G[u].size() == 1 ? 0 : cnt[1].end()[-2]); 
			int idx0 = -1, idx1 = -1;
			for(auto v : G[u]) {
				if(cnt0[v] + cnt01[v] == cnt[0].back()) idx0 = v;
				if(cnt1[v] + cnt01[v] == cnt[1].back()) idx1 = v;
			}
			if(idx0 == idx1) {
				cnt01[u] = std::min({more0, more1, cnt01[idx0]});
				ans -= cnt01[u];
				cnt[0].back() -= cnt01[u];
				cnt[1].back() -= cnt01[u];
				more0 -= cnt01[u];
				more1 -= cnt01[u];
			}
			for(int i = 0; i + 1 < cnt[0].size(); i ++) {
				ans -= cnt[0][i];
			}
			for(int i = 0; i + 1 < cnt[1].size(); i ++) {
				ans -= cnt[1][i];
			}
			cnt0[u] = cnt[0].back();
			cnt1[u] = cnt[1].back();
			if(cur < a[u]) {
				i64 tmp = std::min(a[u] - cur, more1);
				cur += tmp;
				cnt1[u] -= tmp;
				cnt01[u] += tmp;
				if(cur < a[u]) {
					ans += a[u] - cur;
					cnt0[u] += a[u] - cur;
				}
			}
			if(cur > a[u]) {
				i64 tmp = std::min(cur - a[u], more0);
				cur -= tmp;
				cnt0[u] -= tmp;
				cnt01[u] += tmp;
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