#include<bits/stdc++.h>
using namespace std;
const int N=2010,mod=1e9+7,inv2=(mod+1)>>1;
int n,k,a[N];
vector<int> g[N];
int ans;
void to(int &x,int y){
	x=(x+y)%mod;
}
int pw2[N],inv[N];
namespace sub1{
	void dfs(int u,int fa,int c,int k){
		if(a[u]==k)++c;
		if(a[u]==k&&c>=2)to(ans,pw2[c-2]);
//		if(a[u]==k&&c>=2)printf("%d %d %d\n",u,c,k); 
		for(int v:g[u])if(v!=fa){
			dfs(v,u,c,k+1);
		}
	}
	void solve(){
		to(ans,n);
		for(int i=1;i<=n;i++){
//			printf("Dfs:%d\n",i); 
			dfs(i,0,0,a[i]);
		}
	}
}
namespace sub2{
	void dfs(int u,int fa,int bg,int w){
		if(abs(a[u]-bg)==w+k)to(ans,inv2);
		for(int v:g[u])if(v!=fa){
			dfs(v,u,bg,w+1);
		}
	}
	void solve(){
		to(ans,n);
		for(int i=1;i<=n;i++){
			dfs(i,0,a[i],0);
		}
	}
}
namespace sub3{
	int b[N],vis[N];
	int val[N];
	int st[N],tp;
	void dfs(int u,int fa,int rt,int d){
		st[++tp]=u;
		if(!vis[u]&&(a[u]-a[rt])==d+k){
			val[st[tp-(-k/2-1)]]++;
		}
		for(int v:g[u])if(v!=fa){
			dfs(v,u,rt,d+1);
		}
		--tp; 
	}
	void dfs2(int u,int fa,int rt,int mul){
		int res=1;
		for(int v:g[u])if(v!=fa){
			res=1ll*res*(val[v]+1)%mod;
		}
		to(ans,1ll*mul*(res-1)%mod);
		mul=1ll*mul*res%mod;
		for(int v:g[u])if(v!=fa){
			dfs2(v,u,rt,1ll*mul*inv[val[v]+1]%mod);
		}
	}
	bool cmp(int i,int j){
		return a[i]<a[j];
	}
	void solve(){
		for(int i=1;i<=n;i++)b[i]=i,vis[i]=0;
		sort(b+1,b+n+1,cmp);
		for(int I=1;I<=n;I++){
			int i=b[I]; 
			for(int j=1;j<=n;j++)val[j]=0;
			dfs(i,0,i,0);
//			printf("Finish:%d\n",i);
//			for(int j=1;j<=n;j++)printf("%d ",val[j]);puts(""); 
			dfs2(i,0,i,1); 
//			printf("%d\n",ans); 
			vis[i]=1;
		}
		to(ans,n);
	}
}
void solve(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++)g[i].clear();
	ans=0;
	for(int u,v,i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++)scanf("%d",&a[i]); 
	if(k==0)sub1::solve();
	else if(k>0||(-k)%2==1)sub2::solve();
	else sub3::solve();
	printf("%d\n",ans);
}
signed main(){
	pw2[0]=1;
	for(int i=1;i<N;i++)pw2[i]=pw2[i-1]*2%mod;
	inv[0]=inv[1]=1;
	for(int i=2;i<N;i++)inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;
	int T;
	scanf("%d",&T);
	for(;T--;)solve();
} 
/*
1
4 0
1 2 2 3 3 4
1 1 3 3
*/