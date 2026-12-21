#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
const int N = 2e6 + 5;
const ll inf = 4e18;
char buf[N], *p1, *p2;
#define gc (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, N, stdin)\
	, p1 == p2) ? EOF : *p1++)
template <typename T> void rd(T &x) {
	x = 0; char c = 0, f = 0; while (c < '0' || c > '9') f |= (c = gc) == '-';
	while (c >= '0' && c <= '9') x = x * 10 - '0' + c, c = gc; if (f) x = -x;
}
int T, n, a[N];
basic_string<int> G[N];
il void upd(ll &p1, ll &p2, ll v) {
	if (v > p1) p2 = p1, p1 = v;
	else if (v > p2) p2 = v;
}
pair<ll, ll> dfs(int u, int fa) {
	ll p1 = -inf, p2 = -inf;
	for (int v : G[u]) if (v ^ fa) {
		auto [q1, q2] = dfs(v, u);
		upd(p1, p2, q1), upd(p1, p2, q2);
	}
	ll m = max(0, a[u]), d = a[u] - a[fa];
	return {max(m, p1) - min(0ll, d), max(m, p2) - max(0ll, d)};
}
void solve() {
	rd(n);
	for (int i = 1; i <= n; i++) rd(a[i]), G[i].clear();
	for (int i = 1, u, v; i < n; i++)
		rd(u), rd(v), G[u] += v, G[v] += u;
	auto [A, B] = dfs(1, 0);
	cout << max(0ll, A) + max(0ll, B) << '\n';
}
int main() { rd(T); while (T--) solve(); }