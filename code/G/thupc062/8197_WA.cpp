#include <bits/stdc++.h>
using namespace std;

#define file(name) assert(freopen(#name".in", "r", stdin)), assert(freopen(#name".out", "w", stdout))
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 3e5 + 5;

int n, m;
ll ans;
struct edge {
	int u, v, w;
	void rd() {
		cin >> u >> v >> w;
	}
} e[N];

struct {
	int fa[N];
	void init(int n) {
		iota(fa + 1, fa + n + 1, 1);
	}
	int find(int x) {
		return fa[x] == x ? x : fa[x] = find(fa[x]);
	}
	bool merge(int x, int y) {
		int rx = find(x), ry = find(y);
		if(rx != ry) return fa[rx] = ry, true;
		return false;
	}
} d;

void solve() {
	cin >> n >> m;
	_f(i, 1, m) e[i].rd();
	int s, l; cin >> s >> l;
	d.init(n + 1);
	_f(i, 1, l) {
		int x; cin >> x;
		d.merge(x, n + 1);
	}
	sort(e + 1, e + m + 1, [&](edge x, edge y) {
		return x.w > y.w;
	}) ;
	_f(i, 1, m) {
		auto [u, v, w] = e[i];
		if(!d.merge(u, v)) ans += w;
	}
	cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    solve();
    return 0;
}