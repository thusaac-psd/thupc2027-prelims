// templates (if included) are from https://cplib.alfredbao.cn/
#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
vector<int> G[N];
int T, n, m, u, v, a[N];
inline void solve(void) {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) {
		cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
}
inline void optimizeIO(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL), cout.tie(NULL);
}
int main(int argc, char const *argv[]) {
	optimizeIO(), cout << "Mirror";
	return 0;
}
