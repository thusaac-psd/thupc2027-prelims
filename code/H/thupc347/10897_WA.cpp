#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pii pair<int, int>
#define pll pair<ll, ll>
#define all(x) (x).begin(), (x).end()
bool be;
constexpr int N = 2e6 + 5;
constexpr ll inf = 1e18;
int n, a[N];
ll f[N][3]; // + / - / +-
vector<int>e[N];
void dfs(int u, int fa)
{
	ll m0 = -inf, m1 = -inf, m2 = -inf, m00 = -inf, m11 = -inf, m22 = -inf;
	vector<ll>pre, suf;
	for (int v : e[u]) {
		if (v != fa) {
			dfs(v, u);
			pre.emplace_back(f[v][0]);
			suf.emplace_back(f[v][1]);
			if (f[v][0] > m0) {
				m00 = m0;
				m0 = f[v][0];
			} else m00 = max(m00, f[v][0]);
			if (f[v][1] > m1) {
				m11 = m1;
				m1 = f[v][1];
			} else m11 = max(m11, f[v][1]);
			if (f[v][2] > m2) {
				m22 = m2;
				m2 = f[v][2];
			} else m22 = max(m22, f[v][2]);
		}
	}
	f[u][0] = max(m0, a[u] + max(0ll, m1));
	f[u][1] = max(m1, -a[u] + max(0ll, m0));
	f[u][2] = max({m2, a[u] + m1 + max(0ll, m11), -a[u] + m0 + max(0ll, m00)});
	for (int i = 1; i < pre.size(); ++i) {
		pre[i] = max(pre[i], pre[i - 1]);
	}
	for (int i = (int)suf.size() - 2; i >= 0; --i) {
		suf[i] = max(suf[i], suf[i + 1]);
	}
	for (int i = 1; i < pre.size(); ++i) {
		f[u][2] = max(f[u][2], pre[i - 1] + suf[i]);
	}
	// cerr << u << ' ' << f[u][0] << ' ' << f[u][1] << ' ' << f[u][2] << '\n';
}
bool en;
int main()
{
#ifdef advent
	cerr << (&be - &en) / 1024.0 / 1024 << " MB\n-----------------------" << endl;
	freopen("in.in", "r", stdin);
#endif
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) e[i].clear();
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		dfs(1, 1);
		cout << max({f[1][0], f[1][1], f[1][2]}) << '\n';
	}
	return 0;
}