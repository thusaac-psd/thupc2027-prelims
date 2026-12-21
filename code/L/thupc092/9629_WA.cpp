#include <bits/stdc++.h>
#define int long long
#define pb emplace_back
using namespace std; 
using pii = pair<int, int>;
constexpr int N = 2e3 + 10, mod = 1e9 + 7;
constexpr int oo = 1e18;
inline int rd() {
	int x = 0, f = 1; char ch = getchar();
	while (ch < '0' || ch > '9') { if (ch == '-') f = -1; ch = getchar(); }
	while (ch >= '0' && ch <= '9') { x = (x << 3) + (x << 1) + ch - '0'; ch = getchar(); }
	return x * f;
}
int t, n, k, a[N], pw[N];
pii p[N];
int ans;
struct Tree {
  vector<int> e[N];
  int fa[N], siz[N], dep[N];
	int dfn[N], rev[N], tot, son[N], top[N];
	void dfs1(int u) {
    siz[u] = 1, dep[u] = dep[fa[u]] + 1;
    for (auto v : e[u]) {
      if (v == fa[u]) continue;
      fa[v] = u;
      dfs1(v);
      siz[u] += siz[v];
      if (siz[v] > siz[son[u]]) son[u] = v;
    }
	}	
	void dfs2(int u) {
		rev[dfn[u] = ++tot] = u; 
		if (son[u]) top[son[u]] = top[u], dfs2(son[u]);
		for (auto v : e[u]) {
			if (top[v]) continue;
			top[v] = v, dfs2(v);
		}
	}	
  inline int lca(int u, int v) {
    while (top[u] ^ top[v]) {
      if (dep[top[u]] > dep[top[v]]) u = fa[top[u]];
      else v = fa[top[v]];
    }
    return dep[u] < dep[v] ? u : v;
  }
  inline int dis(int u, int v) {
  	return dep[u] + dep[v] - (dep[lca(u, v)] << 1); 
	}
  inline int jump(int u, int k) {
    int w = dep[u] - k;
    while (dep[top[u]] > w) u = fa[top[u]];
    return rev[dfn[u] - (dep[u] - w)];
  }		
  void main() {
  	tot = 0;
  	memset(fa, 0, sizeof(fa)); 
  	memset(top, 0, sizeof(top));
  	memset(son, 0, sizeof(son));
  	for (int i = 1; i <= n; i++) e[i].clear();
  	for (int i = 2, u, v; i <= n; i++) {
  		u = rd(), v = rd();
  		e[u].pb(v), e[v].pb(u);
		}
		dfs1(1);
		top[1] = 1;
		dfs2(1);
  }
} G;
bool check(int x, int y) {
	return abs(a[x] - a[y]) == G.dis(x, y) + k;
}
bitset<N> bs[N], nw, se, tp;
signed main() {
	t = rd();
	while (t--) {
		n = rd(), k = rd(); G.main();
		for (int i = 1; i <= n; i++) a[i] = rd(), p[i] = {a[i], i};
		pw[0] = 1;
		for (int i = 1; i <= n; i++) 
			pw[i] = (pw[i - 1] * 2ll) % mod;
		for (int i = 1; i <= n; i++) {
			bs[i].reset(); 
			for (int j = 1; j <= n; j++) {
				if (check(i, j)) bs[i].set(j);
				else bs[i].reset(j);
			}
		}
		sort(p + 1, p + n + 1);
		for (int i = 1; i <= n; i++) {
			se.reset();
			for (int j = i + 1; j <= n; j++) {
				int u = p[i].second, v = p[j].second;
				if (check(u, v)) {
					tp = bs[u] & bs[v] & se;
					int x = tp.count();
					ans = (ans + pw[x]) % mod; 
				}
				se.set(v);
			}
		}
		cout << (ans + n) % mod << '\n';
		ans = 0; 
	}
}
/*
1
3
2 -1 2
1 2
2 3
*/
