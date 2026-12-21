#include<bits/stdc++.h>
#define N 2005
#define mod 1000000007
#define mymod(x) x = (x >= mod) ? (x - mod) : x;
using namespace std;
int Q,n,k,dat[N],id[N],ans,cnt[N];
bitset<N> vis[N],now;
vector<int> g[N];
void dfs(int rt,int u,int lst,int dep){
	if(dep + k == abs(dat[rt] - dat[u])){
		vis[rt][u] = true;
	}
	for(int v : g[u]){
		if(v == lst){
			continue;
		}
		dfs(rt,v,u,dep + 1);
	}
}
void solve(int &ans,int l){
	if(l == n + 1){
		ans ++;
		mymod(ans);
		return;
	}
	int k = id[l];
	if(!now[k]){
		solve(ans,l + 1);
		return;
	}
	bitset<N> tmp = now;
	now &= vis[k];
	if(now == tmp){
		int res = 0;
		solve(res,l + 1);
		res <<= 1;
		mymod(res);
		ans += res;
		mymod(ans);
		return;
	}
	solve(ans,l + 1);
	now = tmp;
	solve(ans,l + 1);
}
bool cmp(int x,int y){
	return cnt[x] > cnt[y];
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> Q;
	while(Q --){
		cin >> n >> k;
		for(int i = 1;i <= n;i ++){
			g[i].clear();
			vis[i].reset();
		}
		now.set();
		for(int i = 1;i < n;i ++){
			int u,v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i = 1;i <= n;i ++){
			cin >> dat[i];
		}
		for(int i = 1;i <= n;i ++){
			id[i] = i;
			dfs(i,i,0,0);
			cnt[i] = vis[i].count();
		}
		sort(id + 1,id + n + 1,cmp);
		ans = mod - 1;
		solve(ans,1);
		cout << ans << "\n";
	}
	return 0;
}