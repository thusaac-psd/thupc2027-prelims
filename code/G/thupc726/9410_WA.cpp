#include<bits/stdc++.h>
using namespace std;
int n,m,f[300005],s,flag[300005],vis[300005][3];
inline int find(int x){
	return (f[x] == x ? x : f[x] = find(f[x]));
}
pair<pair<int,int>,int> tmp[300005];
vector<int> b[3][300005];
inline void dfs(int x,int op){
	if(vis[x][op]){
		return;
	}
	vis[x][op] = 1;
	for(int i : b[op][x]){
		dfs(i,op);
	}
}
long long ans;
inline void merge(int u,int v,int w){
	if(find(u) == find(v)){
		ans += w;
		return;
	}
	u = find(u);
	v = find(v);
	f[u] = v;
}
inline int cmp(pair<pair<int,int>,int> x,pair<pair<int,int>,int> y){
	return x.second < y.second;
}
int main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
	cin >> n >> m;
	for(int i = 1;i <= n + 1;i++){
		f[i] = i;
	}
	for(int i = 1;i <= m;i++){
		int u,v,w;
		cin >> u >> v >> w;
		tmp[i] = {{u,v},w};
		b[1][u].push_back(v);
		b[2][v].push_back(u);
	}
	sort(tmp + 1,tmp + m + 1,cmp);
	int tmpp;
	cin >> s >> tmpp;
	while(tmpp--){
		int x;
		cin >> x;
		b[1][x].push_back(n + 1);
		b[2][n + 1].push_back(x);
		merge(x,n + 1,1e9); 
	}
	dfs(1,1);
	dfs(n + 1,2);
	for(int i = m;i > 0;i--){
		if(vis[tmp[i].first.first][1] && vis[tmp[i].first.second][2]){
			merge(tmp[i].first.first,tmp[i].first.second,tmp[i].second);
		}
	}
	cout << ans << '\n';
	return 0;
}