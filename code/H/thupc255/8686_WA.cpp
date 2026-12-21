#include <bits/stdc++.h>
#define MAXN 2000010
using namespace std;

int T, n;
long long a[MAXN], ans;
long long c1[MAXN], c2[MAXN];
vector<int> e[MAXN]; 

void dfs(const int p, const int from) {
	long long maxc1 = 0, secc1 = 0, maxc2 = 0, secc2 = 0;
	for (int q : e[p]) if (q != from) {
		dfs(q, p);
		if (c1[q] >= maxc1) secc1 = maxc1, maxc1 = c1[q];
		else if (c1[q] > secc1) secc1 = c1[q];
		if (c2[q] >= maxc2) secc2 = maxc2, maxc2 = c2[q];
		else if (c2[q] > secc2) secc2 = c2[q];
	}
	c1[p] = secc1, c2[p] = secc2;
	a[p] += c1[p] - c2[p];
	if (a[p] < 0) c1[p] += -a[p], a[p] = 0;
	else c2[p] += a[p], a[p] = 0;
	long long d = max(min(maxc1 - c1[p], maxc2 - c2[p]), 0ll);
	c1[p] += d, c2[p] += d;
	for (int q : e[p]) if (q != from) {
		if (c1[q] > c1[p]) ans += c1[q] - c1[p];
		if (c2[q] > c2[p]) ans += c2[q] - c2[p];
	}
	if (!from) ans += c1[p] + c2[p];
	return;
}

int main()
{
	// freopen("h.in", "r", stdin);
	// freopen("h.out", "w", stdout);
	cin >> T;
	while (T--) {
		cin >> n;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i < n; ++i) {
			int u, v; cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		ans = 0;
		dfs(1, 0);
		cout << ans << "\n";
		for (int i = 1; i <= n; ++i) e[i].clear(), c1[i] = c2[i] = 0;
	}
	return 0;
}