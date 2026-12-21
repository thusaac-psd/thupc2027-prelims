#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 2e6 + 5;

int T, n, a[N], b[N], res;

vector <int> g[N];

void dfs (int u, int fa) {
	if (g[u].size() == 1 && fa) {
		res += b[u];
		return;
	}
	res += b[u];
	vector <int> V;
	for (int v : g[u]) {
		if (v == fa) continue;
		dfs(v, u);
		V.push_back(b[v]);
	}
	sort(V.begin(), V.end());
	if (V.size() == 1) {
		for (int x : V) res -= min(x, b[u]);
		return;
	}
	int X = max(b[u], V[(int)V.size() - 2]);
	res += (X - b[u]) * 2;
	for (int x : V) res -= min(x, X);
	b[u] = X;
	return;
}

signed main() {
	ios :: sync_with_stdio(0), cin.tie(0), cout.tie(0);
	
    cin >> T;
    while (T -- ) {
    	cin >> n;
		for (int i = 1; i <= n; ++ i ) cin >> a[i], g[i].clear();
		for (int i = 1, u, v; i < n; ++ i ) {
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (n == 1) {
			cout << abs(a[1]) << '\n';
			continue;
		} 
		res = 0;
		for (int i = 1; i <= n; ++ i ) b[i] = abs(max(0ll, a[i]));//, cout << b[i] << ' ';cout << endl;
		dfs(1, 0);//cout << res << endl; 
		for (int i = 1; i <= n; ++ i ) b[i] = abs(min(0ll, a[i]));
		dfs(1, 0);
		cout << res << '\n';
	}
    
	return 0;
} 