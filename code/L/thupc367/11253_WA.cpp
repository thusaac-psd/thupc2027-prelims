#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 2E3 + 10, mod = 998244353;

int n, m;
std::vector<int> tree[N];
int a[N], dis[N][N], dep[N];

void dfs1(int u, int fa) {
	for (int v : tree[u]) {
		if (v == fa) continue;
		dep[v] = dep[u] + 1;
		dfs1(v, u);
	}
}
int aim, cnt, res, pw[N];
void dfs2(int u, int fa) {
	if (a[u] - dep[u] == aim) {
		if (cnt) (res += pw[cnt - 1]) %= mod;
		cnt ++;
	}
	for (int v : tree[u]) {
		if (v == fa) continue;
		dep[v] = dep[u] + 1;
		dfs2(v, u);
	}
	if (a[u] - dep[u] == aim) cnt --;
}

int sum[N], nxt[N], uid, rt;
void dfs3(int u, int fa) {
	int t = uid;
	if (dep[u] > m / 2 - 1) uid = nxt[uid];
	if (dep[u] >= m && ((a[u] != a[rt] || rt < u) && a[rt] + dep[u] - m == a[u]))
		sum[uid] ++;
	for (int v : tree[u]) {
		if (v == fa) continue;
		dep[v] = dep[u] + 1;
		nxt[u] = v;
		dfs3(v, u);
	}
	uid = t;
}
int dp[N];
int ksm(int a, int b) {
	int res = 1;
	for (; b; b >>= 1, a = (i64)a * a % mod)
		if (b & 1) res = (i64)res * a % mod;
	return res;
}
void dfs4(int u, int fa) {
	int mul = 1;
	for (int v : tree[u]) {
		if (v == fa) continue;
		mul = (i64)mul * (sum[v] + 1) % mod;
	}
	for (int v : tree[u]) {
		if (v == fa) continue;
		mul = (i64)mul * ksm(sum[v] + 1, mod - 2) % mod;
		dp[v] = (i64)dp[u] * mul % mod;
		dfs4(v, u);
		mul = (i64)mul * (sum[v] + 1) % mod;
	}
	(res += (i64)dp[u] * (mul - 1) % mod) %= mod;
}

void solve() {
	cin >> n >> m;
	for (int i = pw[0] = 1; i <= n; i ++)
		pw[i] = pw[i - 1] * 2 % mod, tree[i].clear();

	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		tree[u].emplace_back(v);
		tree[v].emplace_back(u);
	}
	for (int i = 1; i <= n; i ++)
		cin >> a[i];

	for (int i = 1; i <= n; i ++) {
		dep[i] = 0, dfs1(i, -1);
		for (int j = 1; j <= n; j ++)
			dis[i][j] = dep[j];
	}

	if (m > 0 || (m & 1)) {
		int res = n;
		for (int i = 1; i <= n; i ++)
			for (int j = i + 1; j <= n; j ++)
				if (dis[i][j] + m == abs(a[i] - a[j]))
					res ++;
		cout << res << '\n';
	} else if (m == 0) {
		res = n;
		for (int i = 1; i <= n; i ++)
			aim = a[i], cnt = dep[i] = 0, dfs2(i, -1);
		cout << res << '\n';
	} else {
		if (m <= -n) cout << n << '\n';
		else {
			m = -m, res = n;
			for (int i = 1; i <= n; i ++) { // 最小值
				memset(sum, 0, 4 * (n + 1));
				rt = uid = i, dep[i] = 0, dfs3(i, -1);
				dp[i] = 1, dfs4(i, -1);
			}

			cout << res << '\n';
		}
	}
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);

	int T;
	cin >> T;

	while (T -- ) solve();

	return 0;
}
/*
8 -4
1 2
1 3
2 4
4 5
5 6
5 7
5 8
7 3 5 0 5 7 7 1 
*/