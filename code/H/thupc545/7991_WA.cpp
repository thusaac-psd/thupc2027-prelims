#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;
#define int long long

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

			// 假设根节点 X 次加， Y 次减，变成的数是 nums[i] + X - Y 
			// [l - Y, r + X] 到 nums[i] + X - Y 的距离

			// sum max(0, l - nums[i] - X) + sum max(0, nums[i] - Y - r) + X + Y

			auto f = [&] (long long x) -> long long {
				long long ans = x;
				for (auto &[l, r]: intervals) {
					ans += max(0ll, l - nums[u] - x);
				}
				return ans;
			};

			auto g = [&] (long long x) -> long long {
				long long ans = x;
				for (auto &[l, r]: intervals) {
					ans += max(0ll, nums[u] - x - r);
				}
				return ans;
			};

			vector<long long> opl, opr;
			{
				long long l = 0, r = 2e9;

				while (l <= r) {
					long long mid = l + (r - l) / 2;
					if (f(mid) > f(mid + 1)) l = mid + 1;
					else r = mid - 1;
				}

				long long vl = l, w = f(l);
				ans[u] += w;

				l = l, r = 2e9;

				while (l <= r) {
					long long mid = l + (r - l) / 2;
					if (f(mid) > w) r = mid - 1;
					else l = mid + 1;
				}

				long long vr = r;
				opl = {vl, vr};
			}

			{
				long long l = 0, r = 2e9;

				while (l <= r) {
					long long mid = l + (r - l) / 2;
					if (g(mid) > g(mid + 1)) l = mid + 1;
					else r = mid - 1;
				}

				long long vl = l, w = g(l);
				ans[u] += w;

				l = l, r = 2e9;

				while (l <= r) {
					long long mid = l + (r - l) / 2;
					if (g(mid) > w) r = mid - 1;
					else l = mid + 1;
				}

				long long vr = r;
				opr = {vl, vr};
			}

			long long dl = inf, dr = -inf;

			for (auto &x: opl) {
				for (auto &y: opr) {
					dl = min(dl, x - y);
					dr = max(dr, x - y);
				}
			}

			ls[u] = nums[u] + dl;
			rs[u] = nums[u] + dr;
		}

		if (ls[0] > 0) ans[0] += ls[0];
		if (rs[0] < 0) ans[0] -= rs[0];

		cout << ans[0] << '\n';
	}

	return 0;
}