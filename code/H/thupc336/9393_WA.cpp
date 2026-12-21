#include <bits/stdc++.h>
using namespace std;
const int N = 2e6 + 10;
int n, a[N], b[N], deg[N];
vector<int> G[N];
void add(int x, int y) {
	G[x].push_back(y);
}
void clear() {
	for (int i = 1; i <= n; i++) {
		deg[i] = 0;
		G[i].clear();
	}
	return;
}
void work() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i], b[i] = a[i];
	if (n == 1) {
		cout << max(0, a[1]) - a[1] << '\n';
		return;
	}
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		add(u, v), add(v, u);
		deg[u] += 1, deg[v] += 1;
	}
	queue<int> q;
	for (int i = 1; i <= n; i++) {
		if (deg[i] == 1) {
			b[i] = max(b[i], 0);
			q.push(i);
		}
	}
	while (q.size()) {
		int x = q.front(); q.pop();
		deg[x] -= 1;
		for (auto y : G[x]) {
			if (deg[y]) {
				b[y] = max(b[y], b[x]);
				deg[y]--;
				if (deg[y] == 1) q.push(y);
			}
		}
	}
	long long ans = 0, mxv = 0;
	for (int i = 1; i <= n; i++) {
		ans += b[i] - a[i];
		mxv = max(mxv, (long long)b[i]);
	}
	cout << ans + mxv << '\n';
	return;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T; 
	cin >> T;
	while (T--) {
		work();
		clear();
	}
	return 0;
}