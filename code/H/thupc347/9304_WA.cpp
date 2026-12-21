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
int n, a[N], c[N], cnt;
ll ans, sum, s;
vector<int>e[N];
void dfs(int u, int f)
{
	c[++cnt] = a[u];
	int t = c[cnt] - c[cnt - 1], d = 0;
	// cerr << t << ' ';
	if ((s < 0 && t > 0) || (s > 0 && t < 0)) d = min((ll)abs(t), abs(s));
	sum += d;
	s += t;
	ans = max(ans, sum + abs(s));
	for (int v : e[u]) {
		if (v != f) {
			dfs(v, u);
		}
	}
	s -= t;
	sum -= d;
	--cnt;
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
		int id = max_element(a + 1, a + 1 + n) - a;
		// cerr << id << '?';
		ans = 0;
		dfs(id, id);
		id = min_element(a + 1, a + 1 + n) - a;
		dfs(id, id);
		cout << ans << '\n';
	}
	return 0;
}