#include <bits/stdc++.h>
using namespace std;

const int N = 3e3 + 10;
const int P = 1e9 + 7;

int T;
int n, k;
vector<int> e[N];
int a[N];

int invN[N];

int dep[N];
void dfs1(int u, int p) {
	if (u == p) dep[u] = 0;
	else dep[u] = dep[p] + 1;
	for (auto v: e[u]) if (v != p) {
		dfs1(v, u);
	}
}

int vis[N];

vector<int> stk;
int anc[N], cnt[N];

void dfs2(int u, int p) {
	stk.push_back(u);
	if (stk.size() >= k / 2) anc[u] = stk[stk.size() - k / 2];
	else anc[u] = 0;
	for (auto v: e[u]) if (v != p) {
		dfs2(v, u);
	}
	stk.pop_back();
}

int val[N];
int ans = 0;
void dfs3(int u, int p) {
	int mut = 1;
	for (auto v: e[u]) if (v != p) mut = 1ll * mut * (cnt[v] + 1) % P;
	
	if (dep[u] < k / 2) val[u] = 1;
	else ans = (ans + 1ll * (mut - 1) * val[u]) % P;
	
	for (auto v: e[u]) if (v != p) {
		val[v] = 1ll * val[u] * mut % P * invN[cnt[v] + 1] % P;
		dfs3(v, u);
	}
}

void dfs4(int u, int p) {
	for (auto v: e[u]) if (v != p) {
		val[v] = 1ll * val[u] * (vis[u] + 1) % P;
		dfs4(v, u);
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	//freopen("L.in", "r", stdin);
	
	invN[1] = 1; 
	for (int i = 2; i <= 3000; ++i) {
		invN[i] = 1ll * (P - P / i) * invN[P % i] % P;
	}
	
	cin >> T;
	while (T--) {
		cin >> n >> k;
		for (int i = 1; i <= n; ++i) e[i].clear();
		for (int i = 1; i < n; ++i) {
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for (int i = 1; i <= n; ++i) cin >> a[i];
		
		ans = n;
		
		if (k > 0 || k % 2 != 0) {
			for (int i = 1; i <= n; ++i) {
				dfs1(i, i);
				for (int j = i + 1; j <= n; ++j) {
					if (dep[j] + k == abs(a[i] - a[j])) {
						ans++;
					}
				}
			}
		} else {
			k = -k;
			for (int i = 1; i <= n; ++i) {
				dfs1(i, i);
				memset(vis, 0, sizeof vis);	
				memset(cnt, 0, sizeof cnt);
				for (int j = 1; j <= n; ++j) if (make_pair(a[j], j) > make_pair(a[i], i)) {
					if (dep[j] - k == a[j] - a[i]) vis[j] = 1;
				}
				
				if (k > 0) {
					dfs2(i, i);
					for (int j = 1; j <= n; ++j) if (vis[j]) cnt[anc[j]]++;
					dfs3(i, i);				 
				} else {
					val[i] = 1;
					dfs4(i, i);
					for (int j = 1; j <= n; ++j) if (vis[j]) ans = (ans + val[j]) % P; 
				}
			}
		}
		
		cout << ans << endl;
	}

	return 0;
}