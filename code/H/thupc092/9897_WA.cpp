#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pii pair<int, int>
#define pll pair<ll ,ll>
#define ft first
#define sd second
ll read() {
    ll n = 0, f = 1; char c = getchar();
    while (c < '0' || c > '9') f = (c == '-') ? -f : f, c = getchar();
    while (c >= '0' && c <= '9') n = n * 10 + c - '0', c = getchar();
    return n * f;
}
template<class T> inline void chkmn(T &x ,T y) { if (y < x) x = y; }
template<class T> inline void chkmx(T &x ,T y) { if (y > x) x = y; }

const int N = 2e6 + 10;

int n; ll ans;
vector<int> G[N];
ll a[N];
struct node { pll p ,n; };

void dfs1(int u ,int par ,ll s) {
	a[u] += s ,s += -a[u] ,a[u] = -a[u];
	for (auto v : G[u]) if (v != par) dfs1(v ,u ,s);
}
void upd(pll &x ,pll y) {
	if (y.ft > x.ft) x.sd = x.ft ,x.ft = y.ft;
	else chkmx(x.sd ,y.ft);
	if (y.sd > x.ft) x.sd = x.ft ,x.ft = y.sd;
	else chkmx(x.sd ,y.sd);
}

node dfs(int u ,int par) {
	node res = {{0 ,0} ,{0 ,0}};
	for (auto v : G[u]) if (v != par) {
		node resv = dfs(v ,u);
		upd(res.n ,resv.n);
		upd(res.p ,resv.p);
	}
	if (a[u] > 0) {
		ll k = min(a[u] ,res.n.ft);
		ans += k ,a[u] -= k;
		res.n.ft -= k ,res.n.sd = max(0ll ,res.n.sd - k);
		upd(res.p ,{a[u] ,0});
//		res.p.ft += a[u];
	} else {
		ll k = min(-a[u] ,res.p.ft);
		ans += k ,a[u] += k;
		res.p.ft -= k ,res.p.sd = max(0ll ,res.p.sd - k); 
		upd(res.n ,{-a[u] ,0});
//		res.n.ft += -a[u];
	}
//	printf("%lld %lld %lld %lld\n",res.p.ft ,res.p.sd ,res.n.ft ,res.n.sd);
	return res;
} 

void work() {
	n = read();
	for (int i = 1;i <= n;i++) a[i] = read();
	for (int i = 1 ,u ,v;i < n;i++)
		u = read() ,v = read() ,
		G[u].push_back(v) ,G[v].push_back(u);
	dfs1(1 ,0 ,0);
//	for (int i = 1;i <= n;i++) printf("%lld ",a[i]);
//	puts("");
	ans = 0;
	node res = dfs(1 ,0);
	printf("%lld\n",ans + res.n.ft + res.n.sd + res.p.ft + res.p.sd);
	for (int i = 1;i <= n;i++) G[i].clear();
}

int main() {
	int T = read();
	while (T--) work(); 
    return 0;
}
/*
1
3
2 -1 2
1 2
2 3
*/