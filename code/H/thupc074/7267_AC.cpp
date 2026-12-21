#include <bits/stdc++.h>
#define N 2000010
#define int long long
using namespace std;
int n, a[N];
vector<int> nxt[N];
int v1[N], v2[N];
int mx, pmx;
inline void ins(int x)
{
	if (x > mx) pmx = mx, mx = x;
	else if (x > pmx) pmx = x;
}
void dfs(int u, int f)
{
	for (int v : nxt[u]) if (v != f) dfs(v, u);
	mx = pmx = 0;
	for (int v : nxt[u]) if (v != f) ins(v1[v]), ins(v2[v]);
	int x = 0, y = 0;
	if (a[u] > 0) x += a[u];
	else y -= a[u];
	if (a[f] > 0) x -= a[f];
	else y += a[f];
	if (x < y) swap(x, y);
	v1[u] = mx + x, v2[u] = pmx + y;
}
inline void Main()
{
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i], nxt[i].clear();
	static int u, v;
	for (int i = 1; i < n; i++) cin >> u >> v, nxt[u].push_back(v), nxt[v].push_back(u);
	dfs(1, 0);
	cout << max(v1[1], 0ll) + max(v2[1], 0ll) << '\n';
}
signed main()
{
	int t;
	cin >> t;
	while (t--) Main();
	return 0;
}