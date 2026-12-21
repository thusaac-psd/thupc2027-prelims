#include <bits/stdc++.h>

using namespace std;
using ll = long long;

constexpr int N = 2e6;

int test, n, a[N + 1], u, v;
int ce, head[N + 1], nxt[N * 2 - 1], to[N * 2 - 1];

inline void add_edge(int u, int v) {
	nxt[++ce] = head[u];
	head[u] = ce;
	to[ce] = v;
}

ll pos[N + 1], neg[N + 1], tmp[N + 1], ans;

inline void dfs(int node, int fa) {
	ll posmax = 0, negmax = 0;
	for (int eid = head[node]; eid; eid = nxt[eid]) {
		int i = to[eid];
		if (i == fa)
			continue;
		dfs(i, node);
		posmax = max(posmax, pos[i]);
		negmax = max(negmax, neg[i]);
	}
	ll add = 0;
	ll posmax1 = 0, posmax2 = 0, negmax1 = 0, negmax2 = 0, total = 0;
	for (int eid = head[node]; eid; eid = nxt[eid]) {
		int i = to[eid];
		if (i == fa)
			continue;
		ll need = min({posmax - pos[i], negmax - neg[i], tmp[i]});
		add += tmp[i] - need;
		pos[i] += need;
		neg[i] += need;
		ans += need;
		if (pos[i] >= posmax1) {
			posmax2 = posmax1;
			posmax1 = pos[i];
		} else
			posmax2 = max(posmax2, pos[i]);
		if (neg[i] >= negmax1) {
			negmax2 = negmax1;
			negmax1 = neg[i];
		} else
			negmax2 = max(negmax2, neg[i]);
		total += pos[i] + neg[i];
	}
	pos[node] = posmax2;
	neg[node] = negmax2;
	ans -= total - posmax1 - negmax1;
	ll val = pos[node] - neg[node];
	ll delta = a[node] + val;
	if (delta > 0) {
		ans += max(ll(0), delta - (negmax1 - negmax2));
		neg[node] += delta;
	} else {
		ans += max(ll(0), -delta - (posmax1 - posmax2));
		pos[node] -= delta;
	}
	ll minv = min(posmax1 - pos[node], negmax1 - neg[node]);
	if (minv < 0)
		return;
	pos[node] += minv;
	neg[node] += minv;
	tmp[node] = max({ll(0), posmax1 - pos[node], negmax1 - neg[node]}) + add;
	// cerr << node << ": " << tmp[node] << ' ' << pos[node] << ' ' << neg[node] << '\n';
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> test;
	while (test--) {
		cin >> n;
		ce = 0;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			head[i] = 0;
		}
		for (int i = 1; i < n; i++) {
			cin >> u >> v;
			add_edge(u, v);
			add_edge(v, u);
		}
		ans = 0;
		dfs(1, -1);
		cout << ans << '\n';
	}
	return 0;
}