#include <bits/stdc++.h>

typedef long long ll;

const ll MAX = 2e3 + 5;
const ll MOD = 1e9 + 7;

ll T, rt, n, u, v, tot, ans, k, d, dfc;
ll f[MAX], dfn[MAX], dep[MAX], h[MAX], a[MAX], cnt[MAX], vis[MAX], lg[MAX], _inv[MAX];
ll st[MAX][25];

struct E { ll v, x; } e[MAX << 1];

void add(ll u, ll v) {
	e[++tot] = {v, h[u]}; h[u] = tot;
	e[++tot] = {u, h[v]}; h[v] = tot;
}

void dfs(ll u, ll fa) {
	dfn[u] = ++dfc; dep[u] = dep[fa] + 1;
	st[dfn[u]][0] = fa;
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs(v, u);
	}
}

ll get(ll u, ll v) { if (dep[u] < dep[v]) { return u; } else { return v; } }

void init() {
	for (int i = 2; i <= n; ++i) { lg[i] = 1ll + lg[i >> 1]; }
	for (int j = 1; (1ll << j) <= n; ++j) {
		for (int i = 1; i + (1ll << j) - 1 <= n; ++i) {
			st[i][j] = get(st[i][j - 1], st[i + (1ll << (j - 1))][j - 1]);
		}
	}
}

ll lca(ll u, ll v) {
	if (u == v) { return u; }
	ll l = dfn[u], r = dfn[v]; if (l > r) { std::swap(l, r); }
	++l; ll len = lg[r - l + 1];
	return get(st[l][len], st[r - (1ll << len) + 1][len]);
}

ll dis(ll u, ll v) { return dep[u] + dep[v] - 2ll * dep[lca(u, v)]; }

void solve1() {
	dfs(1, 0); init();
	for (ll u = 1; u <= n; ++u) {
		for (ll v = u + 1; v <= n; ++v) {
			if (dis(u, v) + k == std::abs(a[u] - a[v])) { ++ans; }
		}
	}
	printf("%lld\n", (ans + n) % MOD);
}

ll qp(ll a, ll x) {
	ll res = 1;
	while (x) { if (x & 1) { res = res * a % MOD; } a = a * a % MOD; x >>= 1; }
	return res;
}

bool check(ll u) {
	return (a[rt] - dep[rt] + k == a[u] - dep[u]) and (a[u] > a[rt] or (a[u] == a[rt] and u > rt));
}

ll inv(ll x) { return qp(x, MOD - 2); }

void dfs1(ll u, ll fa) {
	ll sum = 0; dep[u] = dep[fa] + 1;
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs1(v, u); sum = (sum + f[v]) % MOD;
	}
	if (check(u)) { f[u] = (1 + 2ll * sum % MOD) % MOD; }
	else { f[u] = sum; }
}

void dfs2(ll u, ll fa) {
	ll sum = 0, mul = 1; dep[u] = dep[fa] + 1;
	vis[dep[u]] = u;
	if (check(u) and dep[u] - (d - 1) >= 1) { 
		ll v = vis[dep[u] - (d - 1)];
		++cnt[v]; 
	}
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs2(v, u); mul = mul * (1ll + cnt[v]) % MOD;
	}
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		sum = (sum + (f[v] * mul % MOD * _inv[1ll + cnt[v]] % MOD)) % MOD;
	}
	f[u] = (mul + sum - 1 + MOD) % MOD; 
}

void solve2() {
	for (int i = 1; i <= n; ++i) {
		rt = i; dfs1(i, 0); ans = (ans + f[i]) % MOD;
	}
	printf("%lld\n", (ans + n) % MOD);
}

void solve3() {
	d = (-k) >> 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) { cnt[j] = 0; }
		rt = i; dfs2(i, 0); ans = (ans + f[i]) % MOD;
	}
	printf("%lld\n", (ans + n) % MOD);
}

void solve() {
	scanf("%lld%lld", &n, &k);
	dfc = 0; ans = 0; tot = 0;
	for (int i = 1; i <= n; ++i) { h[i] = 0; }
	for (int i = 1; i <  n; ++i) { scanf("%lld%lld", &u, &v); add(u, v); }
	for (int i = 1; i <= n; ++i) { scanf("%lld", &a[i]); }
	if (k > 0 or (-k) % 2 == 1) { solve1(); }
	else if (k == 0) { solve2(); }
	else { solve3(); }
}

int main() {
	for (int i = 1; i <= 2e3; ++i) { _inv[i] = inv(i); }
	scanf("%lld", &T); while (T--) { solve(); }
}
