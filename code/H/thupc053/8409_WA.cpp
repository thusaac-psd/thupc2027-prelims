#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e6+6;
int n;
int a[N];
int f1[N],g1[N];
int f2[N],g2[N];
vector<int>e[N];
int b[N];
int ans;
void dfs(int x,int fa){
	f1[x] = g1[x] = 0;
	for(auto i:e[x]){
		if(i != fa){
			dfs(i,x);
			f1[x] = max(f1[x],f1[i]);
			g1[x] = max(g1[x],g1[i]);
		}
	}
	if(b[x]+f1[x]-g1[x] < 0){
		f1[x] -= b[x]+f1[x]-g1[x]; 
	}
	else{
		g1[x] += b[x]+f1[x]-g1[x];
	}
}
void dfs2(int x,int fa){
	int ff=0,gg=0;
	for(auto i:e[x]){
		if(i != fa){
			ff = max(ff,f1[i]);
			gg = max(gg,g1[i]);
		}
		else{
			ff = max(ff,f2[x]);
			gg = max(gg,g2[x]);
		}
	}
	if(b[x]+ff-gg < 0){
		ff -= b[x]+ff-gg; 
	}
	else{
		gg += b[x]+ff-gg;
	}
	ans = min(ans,ff+gg);
	vector<int>son,hmf,hmg;
	son.push_back(0);
	int tot = 0;
	for(auto i:e[x]){
		if(i != fa){
			son.push_back(i);
			tot++;
		}
	}
	son.push_back(0);
	hmf.resize(tot+3),hmg.resize(tot+3);
	hmf[tot+1] = hmg[tot+1] = 0;
	for(int i = tot;i >= 1;i--){
		hmf[i] = max(hmf[i+1],f1[son[i]]);
		hmg[i] = max(hmg[i+1],g1[son[i]]);
	}
	int nw = 0;
	int pmf=0,pmg=0;
	for(auto i:e[x]){
		if(i == fa) continue;
		nw++;
		f2[i] = g2[i] = 0;
		f2[i] = max(max(hmf[nw+1],pmf),f2[x]),g2[i] = max(max(hmg[nw+1],pmg),g2[x]);
		if(b[x]+f2[i]-g2[i] < 0){
			f2[i] -= b[x]+f2[i]-g2[i]; 
		}
		else{
			g2[i] += b[x]+f2[i]-g2[i];
		}
		dfs2(i,x);
		pmf = max(pmf,f1[i]);
		pmg = max(pmg,g1[i]);
	}
}
void sol(){
	cin >> n;
	for(int i = 1;i <= n;i++){
		cin >> a[i]; 
		b[i] = (a[i]>0?a[i]:0);
		e[i].clear();
	} 
	for(int i = 1;i < n;i++){
		int u,v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans = 1e18;
	int an = 0;
	g2[1] = f2[1] = 0;  
	dfs(1,0);
	dfs2(1,0);
	an += ans;
	for(int i = 1;i <= n;i++){
		b[i] = (a[i]<0?-a[i]:0);
	}
	ans = 1e18;
	g2[1] = f2[1] = 0;  
	dfs(1,0);
	dfs2(1,0);
	an += ans;
	cout << an << '\n';
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _;
	cin >> _;
	while(_--){
		sol();
	}
}
