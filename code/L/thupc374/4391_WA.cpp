#include<bits/stdc++.h>
#define int long long
#define ffor(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int MAXN=2e3+10,MOD=1e9+7;
int T,n,k,a[MAXN],dep[MAXN],fa[MAXN],st[MAXN],pre1[MAXN],pre2[MAXN],dp[MAXN];
vector<int> G[MAXN];
int lgg(int x,int y) { //x > y
	return a[x]>a[y]||a[x]==a[y]&&x>y;
}
int rt,res;
void dfs(int u,int f) {
	fa[u]=f,dep[u]=dep[f]+1,st[dep[u]]=u;
	for(auto v:G[u]) if(v!=f) dfs(v,u),dp[u]=(dp[u]+dp[v])%MOD;
	if(lgg(u,rt)&&a[u]==a[rt]+dep[u]+k&&dep[u]+k>=0) {
		res++;
		dp[u]=(dp[u]*2+1)%MOD;
		if(k<0&&k%2==0) {
			int len=(-k)/2;
			if(dep[u]>=len+1) pre1[st[dep[u]-len]]++;
			if(dep[u]>=len) pre2[st[dep[u]-len+1]]++;
		}
	}
	return ;
}
void dfs2(int u,int f) {
	for(auto v:G[u]) if(v!=f) dfs2(v,u),pre1[u]+=pre1[v],pre2[u]+=pre2[v];
	return ;	
}
int solve(int u) {
	ffor(i,1,n) dp[i]=pre1[i]=pre2[i]=0;
	rt=u,res=0;
	dfs(u,0),dfs2(u,0);
	if(k==0) {res=0;for(auto v:G[u]) res+=dp[v];}
	ffor(i,1,n) {
		//全选 = k/2 的 和 选至少一个 >k/2 的 
		int cnt1=1,cnt2=0;
		for(auto v:G[i]) if(v!=fa[i]) {
			cnt2=(cnt2*(pre2[v]+1)%MOD+cnt1*pre1[v])%MOD;
			cnt1=cnt1*(pre2[v]+1)%MOD;
			res=(res-pre1[v]-pre2[v])%MOD; //防止重复算 
		}
		res=(res+cnt2+cnt1-1)%MOD;
	}
	return res+1;	
}
signed main() {
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>T,dep[0]=-1;
	while(T--) {
		cin>>n>>k;
		ffor(i,1,n) G[i].clear();
		ffor(i,1,n-1) {
			int u,v;
			cin>>u>>v,G[u].push_back(v),G[v].push_back(u);	
		}
		ffor(i,1,n) cin>>a[i];
		int ans=0;
		ffor(i,1,n) ans+=solve(i);
		cout<<(ans%MOD+MOD)%MOD<<'\n';
	}
	return 0;
}
