#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
const int MAXN = 10005;
int n, k;
long long a[MAXN];
vector<int> adj[MAXN];
long long pow2[MAXN];
long long ans;
int down_inc[MAXN], down_dec[MAXN];
int branch_id[MAXN], depth_q[MAXN];
int kd[MAXN], kg[MAXN], vis_tag[MAXN], tag_cnt = 1;
void dfs_dist(int start, int u, int p, int d) {
	if (u > start) {
		if (abs(a[start] - a[u]) == d + k) {
			ans = (ans + 1) % MOD;
		}
	}
	for (int v : adj[u]) {
		if (v != p) {
			dfs_dist(start, v, u, d + 1);
		}
	}
}
void dfs_k0(int u, int p) {
	int max_inc = 0;
	int max_dec = 0;
	bool is_top_inc = (p == 0 || a[u] - a[p] != 1);
	bool is_top_dec = (p == 0 || a[p] - a[u] != 1);
	for (int v : adj[u]) {
		if (v == p) continue;
		dfs_k0(v, u);
		if (a[v] - a[u] == 1) {
			int L = 1 + down_inc[v];
			if (is_top_inc) {
				long long cnt = L + 1;
				long long ways = (pow2[cnt] - 1 - cnt + MOD) % MOD;
				long long cnt2 = cnt * (cnt - 1) / 2 % MOD;
				ways = (ways - cnt2 + MOD) % MOD;
				ans = (ans + ways) % MOD;
			}
			max_inc = max(max_inc, L);
		}
		if (a[u] - a[v] == 1) {
			int L = 1 + down_dec[v];
			if (is_top_dec) {
				long long cnt = L + 1;
				long long ways = (pow2[cnt] - 1 - cnt + MOD) % MOD;
				long long cnt2 = cnt * (cnt - 1) / 2 % MOD;
				ways = (ways - cnt2 + MOD) % MOD;
				ans = (ans + ways) % MOD;
			}
			max_dec = max(max_dec, L);
		}
	}
	down_inc[u] = max_inc;
	down_dec[u] = max_dec;
}
void dfs_branch(int u, int p, int bid, int d) {
	branch_id[u] = bid;
	depth_q[u] = d;
	for (int v : adj[u]) {
		if (v != p) {
			dfs_branch(v, u, bid, d + 1);
		}
	}
}
void solve() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		adj[i].clear();
		down_inc[i] = down_dec[i] = 0;
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	ans = n % MOD;
	for (int i = 1; i <= n; i++) {
		dfs_dist(i, i, 0, 0);
	}
	if (k == 0) {
		dfs_k0(1, 0);
	} else if (k < 0 && k % 2 == 0) {
		int d_target = -k / 2;
		if (d_target <= n) {
			for (int q = 1; q <= n; q++) {
				if (adj[q].size() < 3) continue;
				int bid = 0;
				for (int v : adj[q]) {
					bid++;
					dfs_branch(v, q, bid, 1);
				}
				vector<pair<long long, pair<int, int>>> vec;
				vec.reserve(n - 1);
				for (int x = 1; x <= n; x++) {
					if (x == q) continue;
					long long c_prime = a[x] + depth_q[x];
					vec.push_back({c_prime, {branch_id[x], depth_q[x]}});
				}
				sort(vec.begin(), vec.end());
				int i = 0;
				while (i < vec.size()) {
					int j = i;
					while (j < vec.size() && vec[j].first == vec[i].first) j++;
					vector<int> touched;
					for (int idx = i; idx < j; idx++) {
						int b = vec[idx].second.first;
						int d = vec[idx].second.second;
						if (vis_tag[b] != tag_cnt) {
							vis_tag[b] = tag_cnt;
							touched.push_back(b);
							kd[b] = 0;
							kg[b] = 0;
						}
						if (d == d_target) kd[b]++;
						if (d > d_target) kg[b]++;
					}
					tag_cnt++;
					long long dp0[4] = {1, 0, 0, 0};
					long long dp1[4] = {0, 0, 0, 0};
					for (int b : touched) {
						long long _kd = kd[b];
						long long _kg = kg[b];
						long long ndp0[4] = {0}, ndp1[4] = {0};
						ndp0[0] = dp0[0];
						ndp0[1] = (dp0[1] + dp0[0] * _kd) % MOD;
						ndp0[2] = (dp0[2] + dp0[1] * _kd) % MOD;
						ndp0[3] = (dp0[3] * (1 + _kd) % MOD + dp0[2] * _kd) % MOD;
						ndp1[0] = dp1[0];
						ndp1[1] = (dp1[1] + dp1[0] * _kd % MOD + dp0[0] * _kg) % MOD;
						ndp1[2] = (dp1[2] + dp1[1] * _kd % MOD + dp0[1] * _kg) % MOD;
						ndp1[3] = (dp1[3] * (1 + _kd) % MOD + dp1[2] * _kd % MOD + dp0[2] * _kg % MOD + dp0[3] * _kg) % MOD;
						for (int m = 0; m < 4; m++) {
							dp0[m] = ndp0[m];
							dp1[m] = ndp1[m];
						}
					}
					ans = (ans + dp0[3] + dp1[3]) % MOD;
					i = j;
				}
			}
		}
	}
	cout << ans << "\n";
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	pow2[0] = 1;
	for (int i = 1; i < MAXN; i++) pow2[i] = (pow2[i - 1] * 2) % MOD;
	int t;
	if (cin >> t) {
		while (t--) {
			solve();
			tag_cnt = 1;
		}
	}
	return 0;
}