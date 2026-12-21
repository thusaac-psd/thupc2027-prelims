#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10,mod=1e9+7,inv2=mod-mod/2;
typedef long long LL;
int n;
LL k,a[N];
vector<int> e[N];
int pw2[N],Ans=0,rt;
void dfs0(int u,int fa,int op,int dep,int c) {
	if(a[u]-a[rt]==dep*op) {
		Ans=(Ans+pw2[c])%mod;
		c++;
	}
	for(int v:e[u]) if(v!=fa) {
		dfs0(v,u,op,dep+1,c);
	}
}
void solve0() {
	for(int u=1; u<=n; u++) {
		rt=u;
		for(int v:e[u]) dfs0(v,u,1,1,0),dfs0(v,u,-1,1,0);
	}
	Ans=(1ll*Ans*inv2+n)%mod;
}
void dfs1(int u,int fa,int dep) {
	if(abs(a[u]-a[rt])==dep+k) {
		Ans++;
	}
	for(int v:e[u]) if(v!=fa) {
		dfs1(v,u,dep+1);
	}
}
void solvepos() {
	for(int u=1; u<=n; u++) {
		rt=u; dfs1(u,u,0);
	}
	Ans=(1ll*Ans*inv2+n)%mod;
}
bool bui[N];
LL tt,mxA,S,res;
map<LL,map<int,int>> info[N];
void dfs2(int u,int fa,int dep,int fir,int p) {
	if(dep==tt) {info[p][a[u]][fir]++; return; }
	for(int v:e[u]) if(v!=fa) dfs2(v,u,dep+1,dep==0?v:fir,p);
}
LL queryA(int p,LL alpha,int ex1,int ex2) {
	if(!bui[p]) bui[p]=1,dfs2(p,p,0,-1,p);
	auto it=info[p].find(alpha);
	if(it==info[p].end()) return 1;
	LL A=1;
	for(auto &cc:it->second) {
		if(cc.first!=ex1&&cc.first!=ex2) A=A*(1+cc.second)%mod;
	}
	return A;
}
void dfsS(int u,int fa,int dep,LL prod,LL tmp) {
	if(e[u].size()>=2) res=(res+1ll*tmp*(queryA(u,S+dep,fa,-1)-1)%mod*prod)%mod;
	if(S+dep>=mxA) return;
	for(int v:e[u]) if(v!=fa&&e[v].size()>=2) {
		LL Am=e[u].size()>=2?queryA(u,S+dep,fa,v):1;
		dfsS(v,u,dep+1,1ll*prod*Am%mod,tmp);
	}
}
void solveneg() {
	if(abs(k)%2==1) {
		return solvepos();
	}
	for(int i=1; i<=n; i++) info[i].clear(),bui[i]=0;
	tt=-k/2; Ans=n; res=0;
	mxA=*max_element(a+1,a+1+n);
	if(tt>n) return ;
	for(int p0=1; p0<=n; p0++) if(e[p0].size()>=2) {
		queryA(p0,0,-1,-1);
		for(auto &kv:info[p0]) {
			S=kv.first;
			LL all=1,B=0;
			for(auto &dc:kv.second) all=all*(1+dc.second)%mod,B+=dc.second;
			res=(res+all-1-B)%mod;
			if(S>=mxA) continue;
			for(int w:e[p0]) if(e[w].size()>=2) {
				LL A0=queryA(p0,S,w,-1);
				if(A0>1) dfsS(w,p0,1,1,A0-1);
			}
		}
	}
	Ans=((1ll*Ans+res)%mod+mod)%mod;
}
void solve() {
	Ans=res=0;
	scanf("%d%lld",&n,&k);
	for(int i=1; i<=n; i++) e[i].clear();
	for(int i=1; i<n; i++) {
		int u,v; scanf("%d%d",&u,&v);
		e[u].push_back(v); e[v].push_back(u);
	}
	for(int i=1; i<=n; i++) scanf("%lld",&a[i]);
	if(k==0) solve0();
	else if(k<0) solveneg();
	else if(k>0) solvepos();
	printf("%d\n",Ans);
}
int main() {
	pw2[0]=1;
	for(int i=1; i<N; i++) pw2[i]=2ll*pw2[i-1]%mod;
	int t; scanf("%d",&t);
	for(; t; t--) solve();	
	return 0;
}