#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mod 1000000007
#define N 2009
int n,m,k,ans,timer,buc[N],ord[N],L[N],R[N],p[N],a[N],b[N],dep[N];
vector<int> to[N];
void add(int &x,int y){
	x += y; if(x >= mod) x -= mod;
}
void dfs(int u,int fa,int rt,int cp,int cn){
	// cout<<"! "<<rt<<" "<<u<<" / "<<k<<" "<<cp<<" "<<cn<<" "<<ans<<endl;
	for(int v : to[u]){
		if(v == fa) continue;
		dep[v] = dep[u] + 1;
		if(a[v] - a[rt] == dep[v] + k && dep[v] + k >= 0){
			if(k) ans++;
			else add(ans,p[cp]);
			dfs(v,u,rt,cp + 1,cn); 
		}else if(a[rt] - a[v] == dep[v] + k && dep[v] + k >= 0){
			if(k) ans++;
			else add(ans,p[cn]);
			dfs(v,u,rt,cp,cn + 1);
		}else{
			dfs(v,u,rt,cp,cn);
		}
	}
}
void solve(int u,int fa){
	dep[u] = dep[fa] + 1;
	p[u] = fa;
	ord[++timer] = u;
	L[u] = timer;
	for(int v : to[u]){
		if(v == fa) continue;
		solve(v,u);
	}
	R[u] = timer;
	for(int i = 1;i <= m;i++) buc[i] = 0;
	int w = -k / 2,t = u;
	while(w--) t = p[t];
	if(t) buc[b[t]]++; 
	for(int v : to[u]){
		if(v == fa) continue;
		for(int i = L[v];i <= R[v];i++){
			int x = ord[i];
			if(dep[x] - dep[u] == -k / 2)
				add(ans,buc[b[x]] * (buc[b[x]] - 1) / 2);
		}
		for(int i = L[v];i <= R[v];i++){
			int x = ord[i];
			if(dep[x] - dep[u] == -k / 2)
				buc[b[x]]++;
		}
	}
}
map<int,int> mp;
signed main(){
	// freopen("qwq.in","r",stdin);
	cin.tie(0); cout.tie(0);
	ios::sync_with_stdio(0);
	int T;
	cin>>T;
	while(T--){
		cin>>n>>k;
		p[0] = 1;
		for(int i = 1;i <= n;i++){
			p[i] = p[i - 1] * 2 % mod;
			to[i].clear();
		}
		for(int i = 1;i < n;i++){
			int u,v;
			cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		for(int i = 1;i <= n;i++) cin>>a[i];
		ans = m = timer = 0;
		mp.clear();
		for(int i = 1;i <= n;i++){
			if(!mp[a[i]]) mp[a[i]] = ++m;
			b[i] = mp[a[i]];
		}
		for(int i = 1;i <= n;i++){
			dep[i] = 0; dfs(i,0,i,0,0);
		}
		ans = ans * (mod + 1) / 2 % mod; 
		// cout<<"Ans "<<ans<<endl;
		if(k <= 0 && k % 2 == 0) solve(1,0);
		ans = (ans + n) % mod;
		cout<<ans<<'\n';
	}
}
