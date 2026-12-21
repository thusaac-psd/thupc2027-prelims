#include<bits/stdc++.h>
using namespace std;
int n, m, s, l, tn, xtm, tl;
bool ie[314519], vis[314159]; int tw[314159];
vector<pair<int, int> > e[314159];
void dfs(int u){
	if(vis[u]) return;
	vis[u] = 1; tn++; tl += ie[u];
	for(auto [v, w]: e[u]) tw[++xtm] = w, dfs(v);
}
int main(){
	scanf("%d%d", &n, &m);
	for(int i = 1, u, v, w; i <= m; i++) scanf("%d%d%d", &u, &v, &w), e[u].push_back({v, w});
	scanf("%d%d", &s, &l);
	for(int i = 1, q; i <= l; i++) scanf("%d", &q), ie[q] = 1;
	dfs(s); sort(tw + 1, tw + xtm + 1); int k = xtm - tn + tl;
	long long sum = 0;
	for(int i = 1; i <= k; i++) sum += tw[i];
	printf("%lld\n", sum);
	return 0;
}