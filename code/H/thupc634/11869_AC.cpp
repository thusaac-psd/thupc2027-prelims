#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const ll MAXN = 2e6 + 6;
ll n;
int a[MAXN];
int h[MAXN], to[MAXN * 2], nxt[MAXN * 2];
int fa[MAXN], ord[MAXN];
ll add[MAXN], mus[MAXN];
void dfs(ll u, ll f) {
	int top = 1;
	ord[1] = u;
	fa[u] = f;
	for(int i = 1; i <= top; i++) {
		int x = ord[i];
		for(int j = h[x]; j; j = nxt[j]) {
			int it = to[j];
			if(it == fa[x])
				continue;
			fa[it] = x;
			ord[++top] = it;
		}
	}
	for(int i = top; i >= 1; i--) {
		int x = ord[i];
		ll am = max(0LL, -(ll)a[x]), ac = am;
		for(int j = h[x]; j; j = nxt[j]) {
			int it = to[j];
			if(it == fa[x])
				continue;
			ll v = add[it] + max(0LL, (ll)a[it] - a[x]);
			ll w = mus[it] - max(0LL, (ll)a[x] - a[it]);
			if(v > am)
				ac = am, am = v;
			else if(v > ac)
				ac = v;
			if(w > am)
				ac = am, am = w;
			else if(w > ac)
				ac = w;
		}
		add[x] = am;
		mus[x] = ac;
	}
}
void work() {
	cin >> n;
	int tot = 0;
	for(int i = 1; i <= n; i++) {
		cin >> a[i];
		h[i] = 0;
	}
	for(int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		to[++tot] = v;
		nxt[tot] = h[u];
		h[u] = tot;
		to[++tot] = u;
		nxt[tot] = h[v];
		h[v] = tot;
	}
	dfs(1, 0);
	cout << a[1] + add[1] + mus[1] << "\n";
	return ;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);     cout.tie(0);
	ll t;
	cin >> t;
	while(t--)
		work();
	return 0;
}