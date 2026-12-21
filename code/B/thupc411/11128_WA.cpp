#pragma GCC optimize(3)
#pragma GCC target("avx")
#pragma GCC optimize("Ofast")
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#pragma GCC optimize("-fipa-sra")
#pragma GCC optimize("-ftree-pre")
#pragma GCC optimize("-ftree-vrp")
#pragma GCC optimize("-fpeephole2")
#pragma GCC optimize("-ffast-math")
#pragma GCC optimize("-fsched-spec")
#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("-falign-jumps")
#pragma GCC optimize("-falign-loops")
#pragma GCC optimize("-falign-labels")
#pragma GCC optimize("-fdevirtualize")
#pragma GCC optimize("-fcaller-saves")
#pragma GCC optimize("-fcrossjumping")
#pragma GCC optimize("-fthread-jumps")
#pragma GCC optimize("-funroll-loops")
#pragma GCC optimize("-fwhole-program")
#pragma GCC optimize("-freorder-blocks")
#pragma GCC optimize("-fschedule-insns")
#pragma GCC optimize("inline-functions")
#pragma GCC optimize("-ftree-tail-merge")
#pragma GCC optimize("-fschedule-insns2")
#pragma GCC optimize("-fstrict-aliasing")
#pragma GCC optimize("-fstrict-overflow")
#pragma GCC optimize("-falign-functions")
#pragma GCC optimize("-fcse-skip-blocks")
#pragma GCC optimize("-fcse-follow-jumps")
#pragma GCC optimize("-fsched-interblock")
#pragma GCC optimize("-fpartial-inlining")
#pragma GCC optimize("no-stack-protector")
#pragma GCC optimize("-freorder-functions")
#pragma GCC optimize("-findirect-inlining")
#pragma GCC optimize("-fhoist-adjacent-loads")
#pragma GCC optimize("-frerun-cse-after-loop")
#pragma GCC optimize("inline-small-functions")
#pragma GCC optimize("-finline-small-functions")
#pragma GCC optimize("-ftree-switch-conversion")
#pragma GCC optimize("-foptimize-sibling-calls")
#pragma GCC optimize("-fexpensive-optimizations")
#pragma GCC optimize("-funsafe-loop-optimizations")
#pragma GCC optimize("inline-functions-called-once")
#pragma GCC optimize("-fdelete-null-pointer-checks")
#pragma GCC optimize(2)

#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define mod 1000000007ll
#define N 2009
int n,m,k,ans,timer,rt,cp,cn,buc[N],ord[N],L[N],R[N],p[N],pw[N],a[N],A[N],b[N],dep[N];
vector<int> to[N];
inline void add(int &x,int y){
	x += y; if(x >= mod) x -= mod;
}
inline void dfs(int u,int fa){
	// cout<<"! "<<rt<<" "<<u<<" / "<<k<<" "<<cp<<" "<<cn<<" "<<ans<<endl;
	for(int v : to[u]){
		if(v == fa) continue;
		dep[v] = dep[u] + 1;
		if(a[v] - a[rt] == dep[v] + k && dep[v] + k >= 0){
			add(ans,k ? 1 : pw[cp]);
			cp++;
			dfs(v,u); 
			cp--;
		}else if(a[rt] - a[v] == dep[v] + k && dep[v] + k >= 0){
			add(ans,k ? 1 : pw[cn]);
			cn++;
			dfs(v,u);
			cn--;
		}else{
			dfs(v,u);
		}
	}
}
inline void solve(int u,int fa){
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
signed main(){
	// freopen("qwq.in","r",stdin);
	cin.tie(0); cout.tie(0);
	ios::sync_with_stdio(0);
	int T;
	cin>>T;
	while(T--){
		cin>>n>>k;
		pw[0] = 1;
		for(int i = 1;i <= n;i++){
			pw[i] = pw[i - 1] * 2 % mod;
			to[i].clear();
		}
		for(int i = 1;i < n;i++){
			int u,v;
			cin>>u>>v;
			to[u].push_back(v);
			to[v].push_back(u);
		}
		for(int i = 1;i <= n;i++) cin>>a[i],A[i] = a[i];
		sort(A + 1,A + n + 1);
		m = unique(A + 1,A + n + 1) - A - 1;
		for(int i = 1;i <= n;i++) b[i] = lower_bound(A + 1,A + m + 1,a[i]) - A;
		ans = timer = 0;
		for(int i = 1;i <= n;i++){
			rt = i; cp = cn = 0;
			dep[i] = 0; dfs(i,0);
		}
		// cout<<"Ans "<<ans<<endl;
		ans = ans * (mod + 1) / 2 % mod; 
		// cout<<"Ans "<<ans<<endl;
		if(k < 0 && k % 2 == 0) solve(1,0);
		ans = (ans + n) % mod;
		cout<<ans<<endl;
	}
}