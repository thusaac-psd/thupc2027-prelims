#include <bits/stdc++.h>
#define rep(i, l, r) for(int i=l, _=r; i<=_; ++i)
using namespace std;
typedef long long ll;
const int mN = 2e3+9, mod = 1e9+7;
inline int qpow(int x, int y) {
	int res = 1;
	for(; y; y>>=1, x = (ll) x * x % mod) if(y&1) res = (ll) res * x % mod;
	return res;
}
int inv[mN];
int n, k, a[mN];
vector<int> ver[mN];

int dep[mN], fa[mN];
int sta[mN], top;
int cnt[mN];
void dfsDep(int x) {
	sta[++top] = x;
	dep[x] = top;
	if(k < 0 && k%2 == 0) {
		int rt = sta[0];
		// 规定 rt 是集合中的最大节点，且一定选 rt。
		if((a[x] < a[rt] || (a[x] == a[rt] && x < rt))
		&& dep[x] == a[rt] - a[x] - k) {
			int jmp = sta[top - (-k/2) + 1];
			++cnt[jmp];
		}
	}
	for(int y: ver[x]) if(y != fa[x]) {
		fa[y] = x;
		dfsDep(y);
	}
	--top;
}

int dfsK0(int x, int prod) {
	sta[++top] = x;
	dep[x] = top;
	int rt = sta[0];
	int c = (a[x] < a[rt] || (a[x] == a[rt] && x < rt)) && a[rt] - a[x] == dep[x];
	int res = (ll) c * prod % mod;
	// printf("%d: dfs %d %d\n", rt, x, prod);
	// if(res == 1) {
	// 	printf(" %d %d\n", rt, x);
	// }
	prod = (ll) prod * (1 + c) % mod; // 可不选
	for(int y: ver[x]) if(y!=fa[x]) {
		fa[y] = x;
		int dres = dfsK0(y, prod);
		res = (res + dres) % mod;
	}
	--top;
	return res;
}

int dfsAns(int x, int prod) {
	int sum = 1;
	for(int y: ver[x]) if(y != fa[x]) {
		sum = (ll) sum * (1 + cnt[y]) % mod;
	}
	// sum: 可以不选的所有 jmp +1 = x 的点的方案数。
	int res = (ll) (sum - 1) * prod % mod;
	for(int y: ver[x]) if(y != fa[x]) {
		int ysum = (ll) sum * inv[1 + cnt[y]] % mod;
		int dres = dfsAns(y, (ll) prod * ysum % mod);
		res = (res + dres) % mod;
	}
	return res;
}

int solve() {
	if(k>0 || (k&1) == 1) {
		int ans = n;
		rep(i, 1, n) {
			fa[i] = 0, top = -1;
			dfsDep(i);
			rep(j, i+1, n) {
				if(abs(a[i] - a[j]) == dep[j] + k) {
					++ans;
				} 
			}
		}
		return ans % mod;
	} else if(k == 0) {
		int ans = n;
		rep(i, 1, n) {
			// puts("???");
			fa[i] = 0, top = -1;
			int dans = dfsK0(i, 1);
			ans = (ans + dans) % mod;
		}
		return ans;
	} else {
		int ans = n;
		rep(rt, 1, n) {
			memset(cnt, 0, sizeof cnt);
			fa[rt] = 0, top = -1;
			dfsDep(rt);
			int dans = dfsAns(rt, 1);
			ans = (ans + dans) % mod;
		}
		return ans;
	}
}

int main() {
	rep(i, 1, mN-1) {
		inv[i] = qpow(i, mod-2);
	}
	int T_T;
	scanf("%d", &T_T);
	while(T_T--) {
		rep(i, 1, n) {
			ver[i].clear();
		}

		scanf("%d%d", &n, &k);
		rep(__, 2, n) {
			int u, v;
			scanf("%d%d", &u, &v);
			ver[u].push_back(v);
			ver[v].push_back(u);
		}
		rep(i, 1, n) {
			scanf("%d", a+i);
		}
		int ans = solve();
		printf("%d\n", ans);
	}
}
/*
k>0 时不能有超过两个点的团
k=0 时只能在一条链上
k<0
*/