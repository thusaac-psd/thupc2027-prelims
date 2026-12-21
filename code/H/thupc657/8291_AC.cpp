#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
const int mxn=2e6+6;
vector<int>g[mxn];
int n,a[mxn];
int f[mxn];
int fs[mxn],se[mxn];
void dfs(int x,int fa=0){
	for(int y:g[x])if(y!=fa)dfs(y,x);
	f[x]=max(0ll,a[x]);
	vector<int>t;t.clear();
	for(int y:g[x])if(y!=fa){
		f[x]=max(f[x],f[y]+max(0ll,a[x]-a[y]));
		t.push_back(f[y]+max(0ll,a[x]-a[y]));
	}
	sort(t.rbegin(),t.rend());
	if(t.size()>0)fs[x]=t[0];
	if(t.size()>1)se[x]=t[1];
}
int ans=11451419198102333ll;
void go(int x,int fa=0,int fval=0){
	for(int y:g[x])if(y!=fa){
		int val=f[y]+max(0ll,a[x]-a[y]);
		int tf=max(0ll,a[x]);
		if(val==fs[x])tf=max(tf,se[x]);
		else tf=max(tf,fs[x]);
		if(fa)tf=max(tf,fval+max(0ll,a[x]-a[fa]));
		ans=min(ans,max(tf,f[y])+max(tf-a[x],f[y]-a[y]));
		go(y,x,tf);
	}
}
void solve(){
	cin>>n;ans=11451419198102333ll;
	for(int i=0;i<=n+1;i++)f[i]=0,g[i].clear(),fs[i]=se[i]=-1;
	rep(i,1,n)cin>>a[i];
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(n==1){
		cout<<abs(a[1])<<endl;
		return;
	}
	dfs(1);
	go(1);
//	cerr<<"F: ";rep(i,1,n)cerr<<f[i]<<' ';cerr<<'\n';
	cout<<ans<<endl;
}
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int T=1;
	cin>>T;
	for(;T--;)solve();
	return 0;
}