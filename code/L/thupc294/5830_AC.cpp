#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2005;
const int mod=1000000007;
inline void add(int &x,int y){ if((x+=y)>=mod) x-=mod; }
inline void dec(int &x,int y){ if((x-=y)<0) x+=mod; }
int n,k,s,a[N],d[N][N],top,stk[N],vs[N],c[N],f[N],ans,inv[N];vector<int>e[N];pair<int,int>b[N];
inline int qpow(int x,int y=mod-2){
	int r=1; while(y){
		if(y&1) r=1ll*r*x%mod;
		x=1ll*x*x%mod; y>>=1;
	}	return r;
}
inline void dfs1(int anc,int u,int fa,int nw){
	d[anc][u]=nw;
	for(int v:e[u])if(v^fa)dfs1(anc,v,u,nw+1);
}
inline void dfs2(int u,int fa){
	stk[++top]=u;
	if(k&&!vs[u]&&a[u]-a[s]==d[s][u]-2*k){
		// cerr<<"s="<<s<<" u="<<u<<'\n';
		if(d[s][u]>=k){
			// cerr<<"t="<<stk[top-k+1]<<'\n';
			c[stk[top-k+1]]++;
		}
	}
	for(int v:e[u])if(v^fa)dfs2(v,u);
	f[u]=0;
	int tmp=1;
	for(int v:e[u])if(v^fa)tmp=1ll*tmp*(1+c[v])%mod;
	add(f[u],tmp);
	for(int v:e[u])if(v^fa)add(f[u],1ll*(f[v]+mod-1)*tmp%mod*inv[1+c[v]]%mod);
	top--;
	if(!k&&!vs[u]&&a[u]-a[s]==d[u][s]-2*k)f[u]=f[u]*2%mod;
	// cerr<<"u="<<u<<" f="<<f[u]<<'\n';
}
inline void Solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v; cin>>u>>v;
		e[u].emplace_back(v),e[v].emplace_back(u);
	}
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=n;i++) dfs1(i,i,-1,0);
	if((k%2)||k>0){
		ans=n;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(abs(a[i]-a[j])==d[i][j]+k)
					ans++;
		cout<<ans<<'\n'; return;
	}
	k=-k/2;
	for(int i=1;i<=n;i++)b[i]={a[i],i},vs[i]=0;
	sort(b+1,b+n+1);
	ans=0;
	for(int i=1;i<=n;i++){
		s=b[i].second; vs[s]=1;
		for(int j=1;j<=n;j++)c[j]=0;
		dfs2(s,-1);
		// cerr<<"s="<<s<<" res="<<f[s]<<'\n';
		add(ans,f[s]);
	}
	cout<<ans<<'\n';
}
int main(){
	// freopen("test.in","r",stdin),freopen("test.out","w",stdout);
	for(int i=1;i<N;i++) inv[i]=qpow(i);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int T; cin>>T; while(T--) Solve();
	return 0;
}