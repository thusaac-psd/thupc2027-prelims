#include <bits/stdc++.h>
#define int long long 
using namespace std;
const int N = 500005;
int n, m, s, l, f[N], vis[N], del[N], p[N];
int find(int x){ return f[x] == x? x: f[x] = find(f[x]);}
struct E{ int u, v, w;} e[N];
vector <int> g[N], h[N]; 
void dfs(int x, vector <int> *h){
	vis[x] = 1;
	for(int i: h[x]) if(!vis[i]) dfs(i, h);
}
signed main(){
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for(int i = 1; i <= m; i++) cin >> e[i].u >> e[i].v >> e[i].w, g[e[i].u].push_back(e[i].v), h[e[i].v].push_back(e[i].u);
	cin >> s >> l; 
	dfs(s, g);
	for(int i = 1; i <= n; i++) if(!vis[i]) del[i] = 1;
	memset(vis, 0, sizeof vis);
	for(int i = 1; i <= l; i++) cin >> p[i], dfs(p[i], h);
	for(int i = 1; i <= n; i++) if(!vis[i]) del[i] = 1;
	int rp = 0;
	for(int i = 1; i <= l; i++) if(!del[p[i]]) rp = p[i];
	for(int i = 1; i <= n; i++) f[i] = i;
	for(int i = 1; i <= l; i++) f[p[i]] = rp;
	sort(e + 1, e + m + 1, [](E x, E y){ return x.w > y.w;});
	int ans = 0;
	for(int i = 1; i <= m; i++){
		if(del[e[i].u] || del[e[i].v]) continue;
		if(find(e[i].u) != find(e[i].v)) f[find(e[i].u)] = find(e[i].v);
		else ans += e[i].w;
	}
	cout << ans << '\n';
	return 0;
}

