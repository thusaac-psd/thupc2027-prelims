#include<bits/stdc++.h>
using namespace std;
int n, m, s, l, u[314159], v[314159], w[314159], tn, xtm, tl;
bool ie[314519], vis[314159], eok[314159]; int tw[314159];
vector<int> e[314159], ne[314159];
void dfs1(int xu){
	if(vis[xu]) return;
	vis[xu] = 1;
	for(auto id: e[xu]) eok[id] = 1, dfs1(v[id]);
}
void dfs2(int xv){
	if(!vis[xv]) return;
	vis[xv] = 0; tn++;
	for(auto id: ne[xv]) if(eok[id])
		tw[++xtm] = w[id], dfs2(u[id]);
}
int main(){
	scanf("%d%d", &n, &m);
	for(int i = 1; i <= m; i++) scanf("%d%d%d", &u[i], &v[i], &w[i]), e[u[i]].push_back(i), ne[v[i]].push_back(i);
	scanf("%d%d", &s, &l);
	for(int i = 1, q; i <= l; i++) scanf("%d", &q), ie[q] = 1;
	dfs1(s); for(int i = 1; i <= n; i++) if(ie[i] && vis[i]) tl++, dfs2(i);
	sort(tw + 1, tw + xtm + 1); int k = xtm - tn + tl;
	long long sum = 0;
	for(int i = 1; i <= k; i++) sum += tw[i];
	printf("%lld\n", sum);
	return 0;
}