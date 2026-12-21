#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const int MAXN = 2005;
int n;
ll kk, a[MAXN];
vector<int> adj[MAXN];
ll invv[MAXN], pw2[MAXN];
int t;
int par[MAXN], dep[MAXN], pathstk[MAXN], dirn[MAXN];
ll lab[MAXN];
static const int HB = 1 << 12;
ll hkey[HB];
int hval[HB], hstamp[HB], stamp_;
inline uint64_t hsh(ll k) {
	uint64_t x = (uint64_t)k;
	x ^= x >> 33, x *= 0xff51afd7ed558ccdULL, x ^= x >> 33;
	return x;
}
inline int hfind(ll key) {
	int p = hsh(key) & (HB - 1);
	while(hstamp[p] == stamp_) {
		if(hkey[p] == key) return hval[p];
		p = (p + 1) & (HB - 1);
	}
	return -1;
}
inline void hinsert(ll key, int v) {
	int p = hsh(key) & (HB - 1);
	while(hstamp[p] == stamp_) {
		if(hkey[p] == key) return;
		p = (p + 1) & (HB - 1);
	}
	hstamp[p] = stamp_, hkey[p] = key, hval[p] = v;
}
int evHead[MAXN], evNext[MAXN], evLid[MAXN], evCnt;
int daHead[MAXN], daNext[MAXN], daLid[MAXN], daH[MAXN], daCnt;
int aaHead[MAXN], aaNext[MAXN], aaLid[MAXN], aaCnt;
ll aaF[MAXN], aaG[MAXN];
ll Fr[MAXN], Aa[MAXN], sumh[MAXN], Pi[MAXN], Cc[MAXN], Faccv[MAXN];
int shAcc[MAXN], tmpCnt[MAXN], touched[MAXN], tcnt;
int svLid[8 * MAXN];
ll svVal[8 * MAXN];
int svTop;
int scLid[8 * MAXN];
ll scVal[8 * MAXN];
int scTop;
ll ans;
void dfs1(int u, int p, int d) {
	par[u] = p, dep[u] = d, pathstk[d] = u;
	if(d >= t) dirn[u] = pathstk[d - t + 1], lab[u] = a[u] - d;
	for(int v : adj[u]) if(v != p) dfs1(v, u, d + 1);
}
void dfs2(int u, int r) {
	bool rc = (par[u] == r), nr = (u != r);
	int ds = 0, as = 0, cs = 0;
	if(nr && !rc) for(int e = daHead[u]; e != -1; e = daNext[e]) {
		int lid = daLid[e];
		ll h = daH[e];
		svLid[svTop] = lid, svVal[svTop] = Pi[lid], ++svTop, ++ds;
		Pi[lid] = Pi[lid] * invv[1 + h] % MOD;
	}
	if(rc) for(int e = daHead[u]; e != -1; e = daNext[e]) {
		int lid = daLid[e];
		ll h = daH[e];
		scLid[scTop] = lid, scVal[scTop] = Cc[lid], ++scTop, ++cs;
		Cc[lid] = Fr[lid] * ((invv[1 + h] - 1 + MOD) % MOD) % MOD;
	}
	if(nr) {
		for(int e = aaHead[u]; e != -1; e = aaNext[e]) {
			int lid = aaLid[e];
			ll ac = (Aa[lid] + Cc[lid]) % MOD;
			ans = (ans + aaG[e] * Pi[lid] % MOD * ac) % MOD;
		}
		for(int e = aaHead[u]; e != -1; e = aaNext[e]) {
			int lid = aaLid[e];
			svLid[svTop] = lid, svVal[svTop] = Pi[lid], ++svTop, ++as;
			Pi[lid] = Pi[lid] * aaF[e] % MOD;
		}
	}
	for(int v : adj[u]) if(v != par[u]) dfs2(v, r);
	while(as--) --svTop, Pi[svLid[svTop]] = svVal[svTop];
	while(cs--) --scTop, Cc[scLid[scTop]] = scVal[scTop];
	while(ds--) --svTop, Pi[svLid[svTop]] = svVal[svTop];
}
ll solveFramework() {
	ans = n;
	for(int r = 0; r < n; ++r) {
		dfs1(r, -1, 0), ++stamp_;
		int K = 0;
		for(int u = 0; u < n; ++u) if(dep[u] == t && hfind(lab[u]) == -1) hinsert(lab[u], K++);
		if(K == 0) continue;
		evCnt = 0;
		for(int u = 0; u < n; ++u) evHead[u] = -1;
		for(int u = 0; u < n; ++u) if(dep[u] >= t) {
			int lid = hfind(lab[u]);
			if(lid >= 0) evLid[evCnt] = lid, evNext[evCnt] = evHead[dirn[u]], evHead[dirn[u]] = evCnt++;
		}
		daCnt = 0;
		for(int u = 0; u < n; ++u) daHead[u] = -1;
		for(int d = 0; d < n; ++d) if(evHead[d] != -1) {
			tcnt = 0;
			for(int e = evHead[d]; e != -1; e = evNext[e]) {
				int lid = evLid[e];
				if(tmpCnt[lid] == 0) touched[tcnt++] = lid;
				++tmpCnt[lid];
			}
			for(int i = 0; i < tcnt; ++i) {
				int lid = touched[i], h = tmpCnt[lid];
				tmpCnt[lid] = 0;
				daLid[daCnt] = lid, daH[daCnt] = h, daNext[daCnt] = daHead[d], daHead[d] = daCnt++;
			}
		}
		aaCnt = 0;
		for(int u = 0; u < n; ++u) aaHead[u] = -1;
		for(int c = 0; c < n; ++c) {
			tcnt = 0;
			for(int d : adj[c]) if(d != par[c]) for(int e = daHead[d]; e != -1; e = daNext[e]) {
				int lid = daLid[e];
				ll h = daH[e];
				if(Faccv[lid] == 0) Faccv[lid] = 1, shAcc[lid] = 0, touched[tcnt++] = lid;
				Faccv[lid] = Faccv[lid] * (1 + h) % MOD, shAcc[lid] += h;
			}
			for(int i = 0; i < tcnt; ++i) {
				int lid = touched[i];
				ll F = Faccv[lid];
				Faccv[lid] = 0;
				aaLid[aaCnt] = lid, aaF[aaCnt] = F, aaG[aaCnt] = (F - 1 + MOD) % MOD, aaNext[aaCnt] = aaHead[c], aaHead[c] = aaCnt++;
				if(c == r) Fr[lid] = F, Aa[lid] = (F - 1 + MOD) % MOD, sumh[lid] = shAcc[lid];
			}
		}
		for(int lid = 0; lid < K; ++lid) ans = (ans + Fr[lid] - 1 - sumh[lid] + 2 * MOD) % MOD, Pi[lid] = 1, Cc[lid] = 0;
		svTop = scTop = 0, dfs2(r, r);
	}
	return ans % MOD;
}
int cnt0;
ll al;
void dfs0(int u, int p, int d) {
	bool good = (a[u] == al + d);
	if(good) ++cnt0;
	if(d > 0 && good) ans = (ans + pw2[cnt0 - 2]) % MOD;
	for(int v : adj[u]) if(v != p) dfs0(v, u, d + 1);
	if(good) --cnt0;
}
ll solveT0() {
	ans = n;
	for(int l = 0; l < n; ++l) al = a[l], cnt0 = 0, dfs0(l, -1, 0);
	return ans % MOD;
}
ll solvePairs() {
	ll res = n;
	static int dis[MAXN], q[MAXN];
	for(int s = 0; s < n; ++s) {
		for(int i = 0; i < n; ++i) dis[i] = -1;
		int qh = 0, qt = 0;
		q[qt++] = s, dis[s] = 0;
		while(qh < qt) {
			int u = q[qh++];
			for(int v : adj[u]) if(dis[v] < 0) dis[v] = dis[u] + 1, q[qt++] = v;
		}
		for(int u = s + 1; u < n; ++u) {
			ll df = a[s] - a[u];
			if(df < 0) df = -df;
			if(df == (ll)dis[u] + kk) ++res;
		}
	}
	return res % MOD;
}
signed main() {
	cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
	invv[1] = 1;
	for(int i = 2; i < MAXN; ++i) invv[i] = MOD - (MOD / i) * invv[MOD % i] % MOD;
	pw2[0] = 1;
	for(int i = 1; i < MAXN; ++i) pw2[i] = pw2[i - 1] * 2 % MOD;
	int T; cin >> T;
	while(T--) {
		cin >> n >> kk;
		for(int i = 0; i < n; ++i) adj[i].clear();
		for(int i = 0; i < n - 1; ++i) {
			int u, v;
			cin >> u >> v;
			--u, --v, adj[u].push_back(v), adj[v].push_back(u);
		}
		for(int i = 0; i < n; ++i) cin >> a[i];
		ll res;
		if(kk > 0 || kk % 2 != 0) res = solvePairs();
		else {
			ll tt = -kk / 2;
			if(2 * tt > n - 1) res = n;
			else {
				t = (int)tt;
				res = (t == 0) ? solveT0() : solveFramework();
			}
		}
		cout << res % MOD << '\n';
	}
	return 0;
}