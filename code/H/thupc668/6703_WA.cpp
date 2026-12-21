#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 10;
int T, n, u, v;
int a[N];
bool z[N];
vector<int> g[N];
void dfs(int u, int f) {
    for (int v : g[u]) {
		if (v == f)	continue;
		dfs(v, u);
	}
    if (!a[u]) {
        int best = 0;
        for (int v : g[u]) {
			if (v == f)	continue;
            if (abs(a[v]) > abs(best)) best = a[v];
		}
        a[u] = best;
    }
}
signed main() {
	cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            z[i] = (!a[i]);
            g[i].clear();
        }
        for (int i = 1; i < n; ++i) {
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1, 0);
        int s = 0;
        for (int i = 1; i <= n; ++i) s += abs(a[i]);
        int sub = 0;
        for (int u = 1; u <= n; ++u) {
            for (int v : g[u]) {
				if (u >= v)	continue; 
				if ((a[u] > 0 && a[v] > 0) || (a[u] < 0 && a[v] < 0))	sub += min(abs(a[u]), abs(a[v]));
			}
		}
        int add = 0;
        for (int i = 1; i <= n; ++i)	if (z[i]) add += abs(a[i]);
        cout << s - sub + add << "\n";
    }
    return 0;
}