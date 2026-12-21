#include <bits/stdc++.h>

using namespace std;
using ll = long long;

constexpr int N = 2e6;
mt19937_64 mrand(random_device{}());

int test, n, a[N + 1], u, v, id[N + 1];
int ce, head[N + 1], nxt[N * 2 - 1], to[N * 2 - 1];

inline void add_edge(int u, int v) {
	nxt[++ce] = head[u];
	head[u] = ce;
	to[ce] = v;
}

ll pos[N + 1], neg[N + 1], ans;

inline void dfs(int node, int fa) {
	ll posmax1 = 0, posmax2 = 0, negmax1 = 0, negmax2 = 0, total = 0;
	for (int eid = head[node]; eid; eid = nxt[eid]) {
		int i = to[eid];
		if (i == fa)
			continue;
		dfs(i, node);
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
		ans += max(0LL, delta - (negmax1 - negmax2));
		neg[node] += delta;
	} else {
		ans += max(0LL, -delta - (posmax1 - posmax2));
		pos[node] -= delta;
	}
	ll minv = min(posmax1 - pos[node], negmax1 - neg[node]);
	if (minv < 0)
		return;
	pos[node] += minv;
	neg[node] += minv;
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
			id[i] = i;
		}
		shuffle(id + 1, id + 1 + n, mrand);
		for (int i = 1; i < n; i++) {
			cin >> u >> v;
			add_edge(u, v);
			add_edge(v, u);
		}
		ll out = LLONG_MAX;
		for (int i = 1; i <= 50 && i <= n; i++) {
			ans = 0;
			dfs(id[i], -1);
			out = min(out, ans);
		}
		cout << out << '\n';
	}
	return 0;
}