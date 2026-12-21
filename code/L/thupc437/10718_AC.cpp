#include<bits/stdc++.h>
#define ll long long
using namespace std;

const ll mod = 1e9 + 7;

int n; ll k,D,ta[2005],a[2005],inv[2005],ans;
int idt[2005];
vector <int> e[2005];
int br[2005],bcnt[2005],tou[2005];

int root;
void dfs_calc(int now,int fa,int d){
	if (now > root && abs(ta[now] - ta[root]) == d + k)
		(ans += 1) %= mod;
	for (auto v :e[now]) if (v != fa) dfs_calc(v,now,d + 1);
}

void dfsL(int now,int fa,int d,int bel){
	if (d == D) return br[now] = bel, void();
	for (auto v : e[now]) if (v != fa)
		dfsL(v,now,d + 1,!d ? v : bel);
}

ll dp[2005];
int DFN,stk[2005],dep[2005],fa[2005],pdf[2005],cnt[2005];
void dfs(int now,int d){
	pdf[++DFN] = now;
	dep[now] = d;
	stk[d] = now;
	if (D > 0){
		if (d == 2 * D && ta[now] == ta[root] && now > root)
			++cnt[stk[D + 1]];
		else if (d > 2 * D && ta[now] == ta[root] + d - 2 * D)
			cnt[stk[d - D + 1]]++;
	} for (auto v : e[now]) if (v != fa[now])
		fa[v] = now, dfs(v,d + 1);
}

void solve(){
	cin >> n >> k;
	for (int i = 1;i <= n;++i) e[i].clear();
	for (int i = 1;i < n;++i){
		int u,v; cin >> u>> v;
		e[u].emplace_back(v);
		e[v].emplace_back(u); 
	}
	for(int i = 1;i <= n;++i) cin >> ta[i];
	ans = n;
	if (k > 0 || ((-k) & 1)){
		for (int i = 1;i <= n;++i){
			root = i;
			dfs_calc(i,0,0);
		}
		cout << ans << '\n';
		return ;
	}
	D = (-k) >> 1;
	if (D >= n) return cout << ans << '\n', void();
	if (D > 0){
		iota(idt,idt + n + 1,0);
		sort(idt + 1,idt + n + 1,[](int x,int y){
			return ta[x] < ta[y];
		});
		for (int i = 1;i <= n;++i) a[i] = ta[idt[i]];
		for (int i = 1;i <= n;++i){
			memset(br,0,sizeof(int) * (n + 1));
			dfsL(i,0,0,0);
//			cout << i << " : ";
//			for (int j = 1;j <= n;++j) cout << br[j] << ' ';
//			cout << '\n';
//			cout << "    ";
//			for (int j = 1;j <= n;++j) cout << bcnt[j] << ' ';
//			cout << '\n';
			int l = 1;
			while (l <= n){
				int r = l;
				while (r <= n && a[r] == a[l]) ++ r;
//				cout << l << ' ' << r<< '\n';
				int tcnt = 0;
				for (int j = l;j < r;++j){
					int b = br[idt[j]];
					if (b){
						if (!bcnt[b]) tou[tcnt++] = b;
						++bcnt[b];
					}
				}
				if (tcnt >= 2){
					ll res = 1,sum = 0;
					for (int t = 0;t < tcnt;++t){
						res = res * (1 + bcnt[tou[t]]) % mod;
						sum += bcnt[tou[t]];
						bcnt[tou[t]] = 0;
					}
					ans = (ans + res + mod - (1 + sum) %  mod) % mod;
				} else if (tcnt == 1) bcnt[tou[0]] = 0;
//				cout <<"  by the ans " << ans << '\n';
				l = r;
			}
		}
	}
//	cout << ans << '\n';
	for (int i = 1;i <= n;++i){
		root = i;
		fa[root] = 0;
		DFN = 0;
		memset(cnt,0,sizeof(int) * (n + 1));
		dfs(i,0);
		for (int j = 1;j <= DFN;++j){
			int v = pdf[j]; if (dep[v] < D) continue;
			if (D == 0){
				if (!dep[v]) for (auto w : e[v]) dp[w] = 1;
				else{
					bool flag = (ta[v] == ta[i] + dep[v]);
					if (flag) (ans += dp[v]) %= mod;
					for (auto w : e[v]) if (w != fa[v]) dp[w] = (flag ? dp[v] * 2ll % mod : dp[v]);
				}
			} else{
				ll res = 1;
				for (auto w : e[v]) if (w != fa[v]) res = res * (cnt[w] + 1) % mod;
				if (dep[v] == D){
					for (auto w : e[v]) if (w != fa[v]) dp[w] = res * inv[1 + cnt[w]] % mod;
				} else{
					(ans += dp[v] * (res - 1 +mod) % mod) %= mod;
					for (auto w : e[v]) if (w != fa[v]) dp[w] = dp[v] * res % mod * inv[1 + cnt[w]] % mod;
				}
			}
		}
	}
	cout << ans << '\n';
}

signed main(){
	cin.tie(0) -> ios::sync_with_stdio(0);
	inv[1] = 1;
	for (int i = 2;i <= 2000;++i) inv[i] = (mod - mod / i) *inv[mod % i] % mod;
	int T; cin >>T; while (T--) solve();
}
// 调你老木

/*
3
3 0
1 2
2 3
1 2 3
3 1
1 2
2 3
-1 1 2
4 -2
1 2
2 3
2 4
0 1 0 0

1
4 -2
1 2
2 3
2 4
0 1 0 0
*/