#include<bits/stdc++.h>
#define N 2009
#define pb push_back
#define ll long long
#define p 1000000007ll
using namespace std;
int n,k,d,a[N],dep[N];
vector<int> g[N];
ll ans=0;
void dfs1(int u,int fa){
	if(dep[u]&&dep[u]+k==abs(a[u]-dep[0]))++ans;
	for(int v:g[u])if(v^fa){
		dep[v]=dep[u]+1;
		dfs1(v,u);
	}
}
void solve1(){
	ans=0;
	for(int i=1;i<=n;i++)dep[0]=a[i],dep[i]=0,dfs1(i,i);
	cout<<(n+ans/2)%p<<"\n";
}
int mn;
ll f[N],h[N];
int sta[N],cnt[N],top;
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;cnt[u]=0;
	sta[dep[u]]=u;f[u]=0;
	if(dep[u]>=-k&&a[u]-dep[u]==a[mn]+k){
		if(a[u]>a[mn]||u>mn)cnt[sta[dep[u]-d+1]]++;
	}
	vector<int> c;
	for(int v:g[u])if(v!=fa)dfs(v,u),c.pb(v);
	if(dep[u]>=d){
		int m=c.size();
		vector<ll> pre(m+1,1),suf(m+1,1);
		for(int i=0;i<m;i++)pre[i+1]=pre[i]*(cnt[c[i]]+1)%p;
		for(int i=m-1;~i;--i)suf[i]=suf[i+1]*(cnt[c[i]]+1)%p;
		ll sum=pre[m]+p-1;
		for(int i=0;i<m;i++){
			sum+=f[c[i]]*pre[i]%p*suf[i+1]%p;
		}
		f[u]=sum%p;
		if(dep[u]==d)ans+=f[u];
	}
}
void dfs2(int u,int fa,ll c){
	dep[u]=dep[fa]+1;
	if(u!=mn&&a[u]-a[mn]==dep[u]){
		ans=ans+c;c=c*2%p;
	}
	for(int v:g[u])if(v!=fa)dfs2(v,u,c);
}
void solve2(){
	for(int i=1;i<=n;i++)mn=i,dep[0]=-1,dfs2(i,0,1);
	cout<<ans%p<<"\n";
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].pb(y),g[y].pb(x);
	for(int i=1;i<=n;i++)cin>>a[i];
	if(k%2||k>0||k<-n-n){solve1();return;}
	ans=n;
	if(!k){solve2();return;}
	d=-k/2;
	for(int i=1;i<=n;i++){
		mn=i;dep[0]=-1;
		dfs(i,0);
	}
	cout<<ans%p<<"\n";
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T;cin>>T;while(T--)solve();return 0;
}