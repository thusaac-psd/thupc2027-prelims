#include <bits/stdc++.h>
using i32 = int; using i64 = long long;
using namespace std;
#define For(i, l, r) for (i32 i = (l); i <= (r); i++)
#define Fep(i, l, r) for (i32 i = (l); i >= (r); i--)

const i32 N = 2e6 + 5;
i32 n;
i64 a[N];
i64 ans, c, cnt;
basic_string < i32 > e[N];

struct Node {
	i32 x; i64 y;
	bool operator < (const Node& s) const {
		return s.y > y;
	}
};
priority_queue < Node > q;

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

	while (!q.empty()) q.pop();
	ans = c, cc = n;

	// cout << ans << '\n';
	// For (i, 1, n) cout << a[i] << " \n"[i == n];

	For (i, 1, n) a[i] = -a[i], in[i] = fa[i] = 0; c = 0;
	For (u, 1, n) for (i32 v : e[u]) if (u < v) in[u]++, in[v]++;
	
	For (i, 1, n) if (in[i] <= 1) q.push({ i, a[i] });

	cnt = 1;
	For (i, 1, n) {
		cnt += a[i] == 0;
		for (i32 j : e[i]) if (i < j && a[j] == 0 && a[i] == 0) cnt--;
	}
	// cout << cnt << '\n';

	while (!q.empty()) {
		i32 u = q.top().x; q.pop();
		// cout << u << ' ' << a[u] << ' ' << c << '\n';
		a[u] += c, cc--;
		if (a[u] < 0) {
			a[u] = -a[u];
			ans += cnt * a[u];
			c += a[u];
		}

		for (i32 v : e[u]) if (fa[v] != u) {
			if (a[v] + c < 0) cnt--;
		}

		if (cc <= 1) continue;

		for (i32 v : e[u]) if (fa[v] != u) {
			fa[u] = v, in[v]--;
			if (in[v] <= 1) q.push({ v, a[v] });
		}
	}

	cout << ans << '\n';

	For (i, 1, n) e[i].clear();
}

int main() {
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	i32 T; cin >> T;
	while (T--) solve();
	return 0;
}