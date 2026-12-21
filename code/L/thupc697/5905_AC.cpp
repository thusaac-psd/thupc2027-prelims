
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl "\n"
#define int long long
const int mod = 1e9 + 7;
const int maxn = 2e3 + 5;
int n, root, h, k;
int a[maxn];
vector<int> g[maxn];
int cnt[maxn], stk[maxn];
bool flag;

int dfs(int u, int fa, int dep) {
	stk[dep] = u;
	bool ok;
	if ((a[u] > a[root] || (a[u] == a[root] && u > root)) && a[u] - a[root] == dep + k) {
		ok = 1;
	} else ok = 0;

	if (flag) {
		int ans = ok;
		for (int v : g[u]) {
			if (v == fa) continue;
			ans += dfs(v, u, dep + 1);
		}
		return ans;
	}

	int self = 0;
	if (ok) {
		if (h == 0) self = 1;
		else ++cnt[stk[dep - h + 1]];
	}
	int x = 1 + self, y = 0;
	for (int v : g[u]) {
		if (v == fa) continue;
		int f = dfs(v, u, dep + 1);
		int w = cnt[v] + 1;
		y = (y * w + x * f) % mod;
		x = x * w % mod;
	}
	return (x + y - 1 + mod) % mod;
}

void Solve() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		g[i].clear();
	}
	if (k > 0 || k % 2 != 0) {
		flag = 1;
		h = 0;
	} else {
		flag = 0;
		h = -k / 2;
	}
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}

	int ans = 0;
	for (root = 1; root <= n; root++) {
		for(int i = 1; i <= n; i++) {
			cnt[i] = 0;
		}
		ans = (ans + 1 + dfs(root, 0, 0)) % mod;
	}
	cout << ans << endl;
}
signed main() {
    // freopen("l.in", "r", stdin);
    // freopen("l.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        Solve();
    }
    return  0;
}
