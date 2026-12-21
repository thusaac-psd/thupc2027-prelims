#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define int long long

typedef long long ll;
typedef pair<int, int> pii;
#define fi first
#define se second
#define sizf(x) ((int)(x).size())
#define printe(...) fprintf(stderr, __VA_ARGS__)

bool Mst;

inline ll read(void)
{
	ll x=0,f=1; int ch;
	while (!isdigit(ch=getchar())) if (ch=='-') f=-1;
	for (;isdigit(ch);ch=getchar()) x=(x<<1)+(x<<3)+ch-'0';
	return x*f;
}

const int N = 2e4+5, M = 1e9 + 7, inv2 = (M + 1) / 2;
int n, k, disto, a[N];
ll pw[N];
vector<int> t[N];

void clearup(void) {
	for (int i = 1; i <= n; i++) t[i].clear();
}
inline int &add(int &a, ll b) { a += b; if (a >= M) a -= M; if (a < 0) a += M; return a; }
inline ll qpow(ll a, ll b) {
	ll ret = 1;
	for (a %= M; b; b >>= 1, a = a * a % M) if (b & 1) ret = ret * a % M;
	return ret;
}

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
		printf("%lld\n", ans);
	}
};

bool cmpgt(int i, int j) { return (pii){a[i], i} > (pii){a[j], j}; }
bool cmple(int i, int j) { return (pii){a[i], i} < (pii){a[j], j}; }
int id[N];

int dep[N], fa[N];
int dfn[N], siz[N], tim;
int dth[N];
int stk[N], top;
void dfs(int u, int p) {
	stk[++top] = u;
	fa[u] = p;
	dfn[u] = ++tim;
	siz[u] = 1;
	
	if (disto && dep[u] >= disto - 1) dth[u] = stk[top - disto + 1];
	else dth[u] = 0;

	for (auto v : t[u]) {
		if (v == p) continue;
		dep[v] = dep[u] + 1;
		dfs(v, u);
		siz[u] += siz[v];
	}
	top--;
}

struct BIT {
	ll c[N];
	void add(int x, int k) { for (; x <= n; x += x & -x) c[x] = 1ll * c[x] * k % M; }
	ll ask(int x) { ll ret = 1; for (; x; x -= x & -x) (ret *= c[x]) %= M; return ret; }
	// int ask(int l, int r) { return ask(r)ask(l - 1); }
	void clear(void) { for (int i = 1; i <= n; i++) c[i] = 1; }
} C;

ll hasfa[N];
ll cnt[N];

bool Med;

signed main(void)
{
	// fprintf(stderr, "Mem : %lf MB\n", abs(&Med - &Mst) / 1024.0 / 1024.0);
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
		for (int i = 0; i < sizf(vec); i++) {
			id[vec[i]] = i + 1;
		}

		// for (auto v : vec) printf("%d ", v);
		// puts("");

		disto = -k / 2;
		int ans = 0;
		for (int i = 1; i <= n; i++) {
			int u = vec[i - 1];

			tim = 0;
			for (int j = 1; j <= n; j++) {
				cnt[j] = 1; hasfa[j] = 0;
				siz[j] = fa[j] = dfn[j] = 0;
				dep[j] = 0;
				dth[j] = 0;
			}
			dfs(u, 0);
			C.clear();

			// for (int i = 1; i <= n; i++) printf("%d ", C.ask(1));
			// puts("");

			auto need = [&] (int x) { return a[u] + disto - dep[x]; };
			auto Qry = [&] (int x) { return C.ask(dfn[x]); };
			auto Add = [&] (int x, int k) {
				C.add(dfn[x], k);
				C.add(dfn[x] + siz[x], qpow(k, M - 2));
			};
			for (int j = i - 1; j >= 1; j--) {
				int v = vec[j - 1];

				if (dep[v] + k != abs(a[u] - a[v])) continue;

				// printf("u=%d v=%d Q=%d\n", u, v, Qry(v));
				add(ans, Qry(v));
				if (disto == 0) {
					if (a[v] == need(v)) {
						cnt[v] = 1;
						Add(v, 2);
					}
				} else {
					int anc = dth[v];
					// printf("v=%d anc=%d\n", v, anc);
					if (fa[anc] && a[v] == need(fa[anc])) {
						// puts("HERE");
						// printf("v=%d a[v]=%d need=%d\n", v, a[v], need(fa[anc]));
						// ll delt = 1ll * hasfa[anc] * qpow(hasfa[anc] + 1, M - 2) % M;
						ll delt;
						delt = 1ll * qpow(hasfa[anc] + 1, M - 2) * (hasfa[anc] + 2) % M;
						Add(anc, qpow(delt, M - 2));
						cnt[fa[anc]] = cnt[fa[anc]] * delt % M;
						hasfa[anc]++;
						Add(fa[anc], delt);
					}
				}
				// for (int b = 1; b <= n; b++) {
				// 	printf("(%d %d) ", cnt[b], hasfa[b]);
				// }
				// puts("");
			}
		}

		add(ans, n);
		printf("%lld\n", ans);
	}

	return 0;
}