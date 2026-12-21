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

			vector<long long> pos, neg;

			for (auto &v: path[u]) {
				if (parent[v] == u) {
					ans[u] += ans[v];
					if (rs[v] < nums[u]) pos.emplace_back(nums[u] - rs[v]);
					if (ls[v] > nums[u]) neg.emplace_back(ls[v] - nums[u]);
				}
			}

			long long w_pos = 0, w_neg = 0;
			for (auto &x: pos) w_pos = max(w_pos, x);
			for (auto &x: neg) w_neg = max(w_neg, x);

			ans[u] += w_pos + w_neg;

			ls[u] = nums[u] - w_pos + w_neg;
			rs[u] = nums[u] - w_pos + w_neg;

			{
				long long p1 = 0, p2 = 0;
				for (auto &x: pos) {
					if (x > p1) swap(p1, p2), p1 = x;
					else p2 = max(x, p2);
				}

				rs[u] += (p1 - p2);
			}

			{
				long long p1 = 0, p2 = 0;
				for (auto &x: neg) {
					if (x > p1) swap(p1, p2), p1 = x;
					else p2 = max(x, p2);
				}

				ls[u] -= (p1 - p2);
			}
		}

		if (ls[0] > 0) ans[0] += ls[0];
		if (rs[0] < 0) ans[0] -= rs[0];

		cout << ans[0] << '\n';
	}

	return 0;
}