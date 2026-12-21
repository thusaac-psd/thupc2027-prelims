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
const int N = 6e5 + 5, M = 21, p = 1e9 + 7, inf = 8e18;
namespace xyx{
	int n, m; std::vector<std::pair<int, int> > g[N], fg[N];
	struct Edge{
		int u, v, w;
		il bool operator < (Edge x) const{
			return w > x.w;
		}
	}E[N];
	int s, K, Q[N], d[N], vis[N], fa[N]; bool f[N], F[N];
	il int get(int x){ return x == fa[x] ? x : fa[x] = get(fa[x]); }
	il void main(){
		std::cin >> n >> m;
		L(i, 1, m){
			int u, v, w; std::cin >> u >> v >> w;
			g[u].pb({v, w}), fg[v].pb({u, w}), E[i] = {u, v, w}, d[u]++;
		}
		std::cin >> s >> K; L(i, 1, K) std::cin >> Q[i], f[Q[i]] = 1; F[s] = 1;
		std::queue<int> q; L(i, 1, K) q.push(Q[i]); L(i, 1, n) vis[i] = 0;
		while(!q.empty()){
			int u = q.front(); q.pop();
			rep(i, fg[u]){
				int v = i.first, w = i.second;
				if (!vis[v]) f[v] = vis[v] = 1, q.push(v);
			}
		} q.push(s); L(i, 1, n) vis[i] = 0;
		while(!q.empty()){
			int u = q.front(); q.pop();
			rep(i, g[u]){
				int v = i.first, w = i.second;
				if (!vis[v]) F[v] = vis[v] = 1, q.push(v);
			}
		}
		L(i, 1, n) fa[i] = i; sort(E + 1, E + m + 1); int ans = 0; L(i, 1, K) fa[Q[i]] = 0;
		L(i, 1, m){
			int u = E[i].u, v = E[i].v, w = E[i].w;
			if (!F[u] || !f[v]) continue;
			if (get(u) != get(v)){
				fa[u] = v, ans += w;
			}
		}
		int sum = 0; L(i, 1, m) sum += E[i].w;
		std::cout << sum - ans << "\n";
	}
} signed main(){
	ios::sync_with_stdio(false); cin.tie(0), cout.tie(0);
	return xyx::main(), 0;
}