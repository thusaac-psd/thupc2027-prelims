#include <bits/stdc++.h>
using i32 = long long; using i64 = long long;
using namespace std;
#define For(i, l, r) for (i32 i = (l); i <= (r); i++)
#define Fep(i, l, r) for (i32 i = (l); i >= (r); i--)

const i32 N =4e6 + 5;
i32 n;
i64 a[N];
i64 ans, c, cnt;
basic_string < i32 > e[N];
bool vis[N], visvis[N];

struct Node {
	i32 x; i64 y;
	bool operator < (const Node& s) const {
		return s.y > y;
	}
};
priority_queue < Node > q;
queue < pair < i32, i64 > > qq;
i32 id[N];

i32 in[N], fa[N];

inline void solve() {
	cin >> n;
	For (i, 1, n) cin >> a[i], fa[i] = in[i] = 0;
	For (i, 1, n - 1) {
		i32 u, v;
		cin >> u >> v;
		e[u] += {v}, e[v] += {u};
		in[u]++, in[v]++;
	}

	while (!q.empty()) q.pop();

	For (i, 1, n) if (in[i] <= 1) q.push({ i, a[i] });

	i32 cc = n; c = ans = 0;

	while (!q.empty()) {
		i32 u = q.top().x; q.pop();
		cc--;
		// cout << u << ' ' << a[u] << ' ' << cc << '\n';
		a[u] += c;
		if (a[u] < 0) c -= a[u], a[u] = 0;

		if (cc <= 1) continue;

		for (i32 v : e[u]) if (fa[v] != u) {
			fa[u] = v, in[v]--;
			if (in[v] <= 1) q.push({ v, a[v] });
		}
	}

	ans = c, cc = n;

	// cout << ans << '\n';
	// For (i, 1, n) cout << a[i] << " \n"[i == n];
	// cout << endl;

	For (i, 1, n) a[i] = -a[i], in[i] = fa[i] = 0; c = 0;
	For (u, 1, n) for (i32 v : e[u]) if (u < v) in[u]++, in[v]++;

	iota(id + 1, id + 1 + n, 1);
	sort(id + 1, id + 1 + n, [&](i32 x, i32 y) { return a[x] > a[y]; });
	cnt = 1;

	For (i, 1, n) {
		i32 u = id[i];
		a[u] += c;
		visvis[u] = 1;
		// cout << u << ' ' << a[u] << ' ' << cnt << ' ' << ans << '\n';
		if (a[u] < 0) {
			a[u] = -a[u];
			ans += cnt * a[u];
			c += a[u];
			a[u] = 0;
		}
		cnt++;
		for (i32 v : e[u]) if (a[u] == 0 && a[v] == 0 && !vis[v] && visvis[v]) cnt--;
		// cout << cnt << endl;
		if (in[u] <= 1) qq.push({ u, a[u] });

		while (!qq.empty()) {
			i32 u = qq.front().first; qq.pop();
			vis[u] = 1;
			for (i32 v : e[u]) if (fa[v] != u) {
				in[v]--, fa[u] = v;
				if (a[v] < 0) cnt--;
				else if (in[v] <= 1 && !vis[v]) qq.push({ v, a[v] });
			}
		}
	}

	cout << ans << '\n';

	For (i, 1, n) e[i].clear(), vis[i] = visvis[i] = 0;
}

int main() {
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	i32 T; cin >> T;
	while (T--) solve();
	return 0;
}
/*
2
10
1 2 3 4 5 6 0 -1 1 -1
1 7
2 7
3 7
7 9
9 8
9 10
4 8
5 8
6 8

10
1 2 3 4 5 6 0 -1 1 -1
1 7
2 7
3 7
7 9
9 8
9 10
4 8
5 8
6 8
*/