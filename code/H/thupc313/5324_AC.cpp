#include<bits/stdc++.h>
using namespace std;
#define int long long
#define il inline
#define rg register
#define vi std::vector<int> 
#define pb push_back
#define us(n) (1LL << n)
#define L(i, a, b) for (rg int i = (a); i <= (b); i++)
#define R(i, a, b) for (rg int i = (a); i >= (b); i--)
#define rep(i, a) for (rg auto &i : (a))
const int N = 2e6 + 5, M = 21, p = 1e9 + 7, inf = 8e18;
namespace xyx{
	int n, a[N], z[N]; vi g[N];
	il void dfs(int u, int c){
		rep(v, g[u]){
			if (v == c) continue;
			z[v] = abs(a[v] - a[u]), dfs(v, u);
		}
	}
	int rt = 1, w[N];
	il void dfs2(int u, int c){
		if (u == rt) w[u] = abs(a[u]);
		if ((int)g[u].size() == 1 && g[u][0] == c){
			w[u] += abs(a[u]);
			return ;
		}
		rep(v, g[u]){
			if (v == c) continue;
			w[v] = w[u] + z[v], dfs2(v, u);
		}
	}
	il void main(){ int t = 1; std::cin >> t; while(t--){
		std::cin >> n; L(i, 1, n) std::cin >> a[i], g[i].clear(), w[i] = z[i] = 0; rt = 1;
		if (n == 1){
			std::cout << abs(a[1]) << "\n";
			continue;
		}
		L(i, 1, n - 1){
			int u, v; std::cin >> u >> v;
			g[u].pb(v), g[v].pb(u);
		}
		dfs(rt, 0), dfs2(rt, 0);
		int mx = -inf / 2, pos = 0; L(i, 1, n) if (i != rt && w[i] > mx) mx = w[i], pos = i;
		L(i, 1, n) w[i] = 0; rt = pos, dfs(rt, 0), dfs2(rt, 0);
		mx = -inf / 2; L(i, 1, n) if (i != rt) mx = std::max(mx, w[i]);
		std::cout << (mx + 1) / 2 << "\n";
	}
	}
} signed main(){
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	return xyx::main(), 0;
}