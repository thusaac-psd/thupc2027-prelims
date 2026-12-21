#include <bits/stdc++.h>

typedef long long ll;

const ll MAX = 1e6 + 5;
const ll MOD = 1e9 + 7;

ll T, rt, n, u, v, tot, ans, k, d;
ll f[MAX], dep[MAX], h[MAX], a[MAX], cnt[MAX];
ll fth[MAX][25];

struct E { ll v, x; } e[MAX << 1];

void add(ll u, ll v) {
	e[++tot] = {v, h[u]}; h[u] = tot;
	e[++tot] = {u, h[v]}; h[v] = tot;
}

ll getf(ll u, ll d) {
	for (int i = 0; i <= 20; ++i) {
		if ((1ll << i) & d) { u = fth[u][i]; }
	}
	return u;
}

ll lca(ll u, ll v) {
	if (dep[u] < dep[v]) { std::swap(u, v); }
	for (int i = 20; i >= 0; --i) { if (dep[fth[u][i]] >= dep[v]) { u = fth[u][i]; } }
	if (u == v) { return u; }
	for (int i = 20; i >= 0; --i) { if (fth[u][i] != fth[v][i]) { u = fth[u][i]; v = fth[v][i]; } }
	return fth[u][0];
}

ll dis(ll u, ll v) { return dep[u] + dep[v] - 2ll * dep[lca(u, v)]; }

void dfs(ll u, ll fa) {
	dep[u] = dep[fa] + 1;
	fth[u][0] = fa;
	for (int i = 1; i <= 20; ++i) { fth[u][i] = fth[fth[u][i - 1]][i - 1]; }
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs(v, u);
	}
}

void solve1() {
	dfs(1, 0);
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
	ll sum = 0;
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs1(v, u); sum = (sum + f[v]) % MOD;
	}
	if (check(u)) { f[u] = (1 + 2ll * sum % MOD) % MOD; }
	else { f[u] = sum; }
}

void dfs2(ll u, ll fa) {
	ll sum = 0, mul = 1;
	if (check(u)) { 
		ll v = getf(u, d - 1);
		++cnt[v]; 
	}
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		dfs2(v, u); mul = mul * (1ll + cnt[v]) % MOD;
	}
	for (int i = h[u]; i; i = e[i].x) {
		ll v = e[i].v; if (v == fa) { continue; }
		sum = (sum + (f[v] * mul % MOD * inv(1ll + cnt[v]) % MOD)) % MOD;
	}
	f[u] = (mul + sum - 1 + MOD) % MOD; 
}

void solve2() {
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) { f[j] = 0; }
		rt = i; dfs(i, 0); dfs1(i, 0); ans = (ans + f[i]) % MOD;
	}
	printf("%lld\n", ans + n);
}

void solve3() {
	d = (-k) >> 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) { f[j] = 0; cnt[j] = 0; }
		rt = i; dfs(i, 0); dfs2(i, 0); ans = (ans + f[i]) % MOD;
	}
	printf("%lld\n", ans + n);
}

void solve() {
	scanf("%lld%lld", &n, &k);
	ans = 0; tot = 0;
	for (int i = 1; i <= n; ++i) { h[i] = 0; }
	for (int i = 1; i <  n; ++i) { scanf("%lld%lld", &u, &v); add(u, v); }
	for (int i = 1; i <= n; ++i) { scanf("%lld", &a[i]); }
	if (k > 0 or (-k) % 2 == 1) { solve1(); }
	else if (k == 0) { solve2(); }
	else { solve3(); }
}

int main() {
	scanf("%lld", &T); while (T--) { solve(); }
}
