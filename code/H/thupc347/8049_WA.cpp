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
mt19937 rd(time(0));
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
		// int id = 1;
		vector<int>v;
		for (int i = 1; i <= n; ++i) {
			if (e[i].size() <= 1) {
				// id = i;
				v.emplace_back(i);
			}
		}
		// cerr << id << '?';
		ans = 0;
		shuffle(all(v), rd);
		for (int i = 0; i < min(5, (int)v.size()); ++i) {
			// cerr << v[i] << ' ';
			dfs(v[i], v[i]);		
		}
		cout << ans << '\n';
	}
	return 0;
}