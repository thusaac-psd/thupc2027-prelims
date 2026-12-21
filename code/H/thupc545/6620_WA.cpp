#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	long long inf = 1e18;

	while (t --) {
		int n;
		cin >> n;

		vector<long long> nums(n);
		for (auto &x: nums) cin >> x;

		vector<vector<int>> path(n);

		for (int i = 0; i < n - 1; i ++) {
			int u, v;
			cin >> u >> v;
			u --, v --;
			path[u].emplace_back(v);
			path[v].emplace_back(u);
		}

		vector<int> parent(n, -1), que = {0};

		for (int i = 0; i < que.size(); i ++) {
			int u = que[i];
			for (auto &v: path[u]) {
				if (parent[u] != v) {
					parent[v] = u;
					que.emplace_back(v);
				}
			}
		}

		reverse(que.begin(), que.end());

		vector<int> ls(n), rs(n);
		vector<long long> ans(n);

		for (auto &u: que) {
			ans[u] = 0;

			vector<pair<long long, long long>> intervals;

			for (auto &v: path[u]) {
				if (parent[v] == u) {
					ans[u] += ans[v];
					intervals.emplace_back(ls[v], rs[v]);
				}
			}

			auto f = [&] (int x) -> long long {
				long long ans = abs(x - nums[u]);

				for (auto &[l, r]: intervals) {
					long long nl = l, nr = r;

					if (x > nums[u]) nr += x - nums[u];
					if (x < nums[u]) nl -= nums[u] - x;

					if (x < nl) ans += nl - x;
					if (x > nr) ans += x - nr;
				}

				return ans;
			};

			long long l = -2e9, r = 2e9;

			while (l <= r) {
				long long mid = l + (r - l) / 2;

				if (f(mid) > f(mid + 1)) l = mid + 1;
				else r = mid - 1;
			}

			auto w = f(l);
			ans[u] += w;
			ls[u] = l;

			l = l, r = 2e9;

			while (l <= r) {
				long long mid = l + (r - l) / 2;
				if (f(mid) > w) r = mid - 1;
				else l = mid + 1;
			}
			rs[u] = r;
		}

		if (ls[0] > 0) ans[0] += ls[0];
		if (rs[0] < 0) ans[0] -= rs[0];

		cout << ans[0] << '\n';
	}

	return 0;
}