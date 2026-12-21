#include <bits/stdc++.h>
#include <cassert>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;
#define fi first
#define se second
#define sizf(x) ((int)(x).size())
#define printe(...) fprintf(stderr, __VA_ARGS__)

inline ll read(void)
{
	ll x=0,f=1; int ch;
	while (!isdigit(ch=getchar())) if (ch=='-') f=-1;
	for (;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-'0';
	return x*f;
}

const int N = 2e3+5, M = 1e9 + 7, inv2 = (M + 1) / 2;
int n, k, disto, a[N];
ll pw[N];
vector<int> t[N];

void clearup(void) {
	for (int i = 1; i <= n; i++) t[i].clear();
}
inline int &add(int &a, ll b) { a += b; if (a >= M) a -= M; if (a < 0) a += M; return a; }

namespace pt2 {
	int dep[N];
	void dfs(int u, int p) {
		for (auto v : t[u]) if (v != p) dep[v] = dep[u] + 1, dfs(v, u);
	}
	void solve(void) {
		ll ans = 0;
		for (int i = 1; i <= n; i++) {
			dep[i] = 0;
			dfs(i, 0);
			for (int j = 1; j <= n; j++) {
				if (i == j) continue;
				if (dep[j] + k == abs(a[i] - a[j])) ans++;
			}
		}
		ans /= 2;
		ans += n;
		printf("%d\n", ans);
	}
};

bool cmpgt(int i, int j) { return (pii){a[i], i} > (pii){a[j], j}; }
bool cmple(int i, int j) { return (pii){a[i], i} < (pii){a[j], j}; }
int id[N];

int dep[N], fa[N];
void dfs(int u, int p) {
	fa[u] = p;
	for (auto v : t[u]) {
		if (v == p) continue;
		dep[v] = dep[u] + 1;
		dfs(v, u);
	}
}

namespace bf {
	bool vis[N];
	int dist[N];
	int glbval;
	bool dfs2(int u, int p, int val) {
		dist[u] = dist[p] + 1;
		// printf("u=%d val=%d\n", u, val);
		if (dist[u] == disto && a[u] == val) return 1;
		for (auto v : t[u]) {
			if (v == p || vis[v]) continue;
			if (dfs2(v, u, val)) return 1;
		}
		return 0;
	}
}

bool hasfa[N];
int cnt[N];

int main(void)
{
	int test = read();
	pw[0] = 1;
	for (int i = 1; i < N; i++) pw[i] = pw[i - 1] * 2 % M;
	
	while (test--) {
		clearup();
		n = read(); k = read();
		for (int i = 1; i < n; i++) {
			int u = read(); int v = read();
			t[u].emplace_back(v);
			t[v].emplace_back(u);
		}
		for (int i = 1; i <= n; i++) a[i] = read();

		if (k > 0 || (k % 2) != 0) {
			pt2::solve();
			continue;
		}

		vector<int> vec(n);
		iota(vec.begin(), vec.end(), 1);
		sort(vec.begin(), vec.end(), cmple);
		for (int i = 0; i < vec.size(); i++) {
			id[vec[i]] = i + 1;
		}

		disto = -k / 2;
		int ans = 0;
		for (int i = 1; i <= n; i++) {
			dep[i] = 0;
			dfs(i, 0);

			// auto qry = [&] (int j) {};
			// for (int j = 1; j <= n; j++) {
			// 	if (!cmpgt(i, j) || dep[j] + k != abs(a[i] - a[j])) continue;
			// 	add(ans, pw[qry(j)]);
			// }

			// for (int j = 1; j <= n; j++) {
			// 	if (id[i] < id[j] || dep[j] + k != abs(a[i] - a[j])) continue;
			// 	for (int u = j; u; u = fa[u]) {
			// 		bf::vis[u] = 1;
			// 	}
			// 	bf::glbval = 0;
			// 	for (int u = j; fa[u]; u = fa[u]) {
			// 		if (disto <= dep[u] && dep[u] <= dep[j] - disto) {
			// 			bf::dist[u] = 0;

			// 			for (auto v : t[u]) {
			// 				if (!bf::vis[v]) {
			// 					bf::glbval += bf::dfs2(v, 0, a[i] + disto - dep[u]);
			// 				}
			// 			}
			// 			if (disto == 0 && a[u] == a[i] + disto - dep[u] && u != i && u != j) bf::glbval++;
			// 			// bf::dfs2(u, 0, a[i] - disto - k - dep[u]);
			// 		}
			// 	}
			// 	for (int u = j; fa[u]; u = fa[u]) bf::vis[u] = 0;
			// 	printf("i=%d j=%d glbval=%d disto=%d\n", i, j, bf::glbval, disto);
			// 	add(ans, pw[bf::glbval]);
			// }
		}

		for (int i = 1; i <= n; i++) {
			int u = vec[i - 1];
			dep[u] = 0;
			dfs(u, 0);

			for (int j = 1; j <= n; j++) cnt[j] = hasfa[j] = 0;

			auto need = [&] (int x) { return a[u] + disto - dep[x]; };
			for (int j = i - 1; j >= 1; j--) {
				int v = vec[j - 1];
				int tmp = 0;

				if (dep[v] + k != abs(a[u] - a[v])) continue;

				for (int x = v; x; x = fa[x]) {
					// add(ans, pw[cnt[x] - hasfa[x]]);
					tmp += cnt[x] - hasfa[x];
					// printf("x=%d {%d %d}\n", x, cnt[x], hasfa[x]);
				}
				// printf("u=%d v=%d tmp=%d\n", u, v, tmp);
				add(ans, pw[tmp]);
				if (disto == 0) {
					cnt[v] = a[v] == need(v);
					// printf("v=%d cnt=%d\n", v, cnt[v]);
				} else {
					int anc = v;
					for (int k = 1; k < disto; k++) anc = fa[anc];
					if (!hasfa[anc] && a[v] == need(fa[anc])) {
						// printf("v=%d anc=%d\n", v, anc);
						hasfa[anc] = 1;
						cnt[fa[anc]]++;
					}
				}
			}
		}

		add(ans, n);
		printf("%d\n", ans);
	}
	return 0;
}