#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

signed main() {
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

		long long ans = 0;
		vector<long long> dp(n, 0);

		for (auto &u: que) {
			long long nval = abs(nums[u]);
			long long w1 = abs(nums[u]), w2 = 0;

			for (auto &v: path[u]) {
				if (parent[v] == u) {
					long long w = dp[v] + abs(nums[u] - nums[v]);
					nval = max(nval, w);

					if (w > w1) swap(w1, w2), w1 = w;
					else w2 = max(w, w2);
				}
			}

			ans = max(ans, w1 + w2);
			ans = max(ans, w1 + abs(nums[u]));

			dp[u] = nval;
		}

		cout << ans / 2 << '\n';
	}

	return 0;
}