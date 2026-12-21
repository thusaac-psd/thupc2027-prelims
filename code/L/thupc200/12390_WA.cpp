#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vec;
constexpr int N = 2005, mod = 1e9 + 7;
int n, k;
vec adj[N];
int a[N];
bool ok[N];
int S;
vec ar[N << 1];
int tot, dfn[N], ed[N];
void dfs0(int p, int fa, int dep) {
	dfn[p] = ++tot;
	ok[p] = (p == S || (a[p] < a[S] || a[p] == a[S] && p < S) && a[S] - a[p] == dep + k);
	if (p == S && ok[p])
		ar[dep].emplace_back(dfn[p]);
	for (int v : adj[p]) {
		if (v == fa)
			continue;
		dfs0(v, p, dep + 1);
	}
	ed[p] = 1;
}
int res;
ll pw[N];
inline int qry(vec &a, int l, int r) {
	return upper_bound(a.begin(), a.end(), r) - lower_bound(a.begin(), a.end(), l);
}
void dfs1(int p, int fa, int dep, int now) {
	res = (res + pw[now] * (pw[qry(ar[dep + -k / 2], dfn[p], ed[p])] - 1)) % mod;
	for (int v : adj[p]) {
		if (v == fa)
			continue;
		dfs1(v, p, dep + 1, now + qry(ar[dep + (-k / 2)], dfn[p], ed[p]) - qry(ar[dep + (-k / 2)], dfn[v], ed[v]));
	}
}
void work() {
	cin >> n >> k;
	res = 0;
	pw[0] = 1;
	for (int i = 1; i <= n; i++)
		adj[i].clear(), pw[i] = (pw[i - 1] << 1) % mod;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].emplace_back(v), adj[v].emplace_back(u);
	}
	for (int i = 1; i <= n; i++)
		cin >> a[i];
	if (k <= 0 && !((-k) & 1)) {
	for (S = 1; S <= n; S++) {
		for (int j = 1; j <= n; j++)
			ok[j] = 0;
		ok[S] = 1;
		tot = 0;
		dfs0(S, 0, 0);
		dfs1(S, 0, 0, 0);
		for (int i = 0; i <= n; i++)
			ar[i].clear();
	}
	} else {
		for (S = 1; S <= n; S++) {
			for (int j = 1; j <= n; j++)
				ok[j] = 0;
			tot = 0;
			dfs0(S, 0, 0);
			for (int i = 0; i <= n; i++)
				ar[i].clear();
			for (int j = 1; j <= n; j++)
				if (j != S && ok[j])
					++res;
		}
	}
	cout << res << '\n';
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	int T;
	cin >> T;
	while (T--)
		work();
	return 0;
}