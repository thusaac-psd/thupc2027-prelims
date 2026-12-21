#include<bits/stdc++.h>
using namespace std;
#define int __int128
#define ft first
#define sc second
#define fr(i,l,r,a...) for(int i=l,##a;i<=r;i++)
#define gr(i,r,l,a...) for(int i=r,##a;i>=l;i--)
#define pb push_back
const int N=4e6+10;
pair<int,int> f[N];
long long T,n,a[N],ans;
vector<int> g[N];
void wrk(pair<int,int> &x,pair<int,int> y,pair<int,int> z,int v){
	v+=y.sc,x.ft=y.sc,v-=z.sc,x.sc=z.sc;
	int va=y.ft-y.sc,vb=z.ft-z.sc,vp;
	if(v>0) vp=min(v,vb),x.sc+=vp,v-=vp,vb-=vp;
	else vp=min(-v,va),x.ft+=vp,v+=vp,va-=vp;
	vp=min(va,vb),va-=vp,vb-=vp;
	x.ft+=vp,x.sc+=vp,ans+=va+vb;
	if(v>=0) x.sc+=v; else x.ft-=v; 
}
void cal(pair<int,int> &x,int v){
	if(x.ft<v) x.sc=x.ft,x.ft=v;
	else if(x.sc<v) x.sc=v;
}
void dp(int x,int fa){
	pair<int,int> xa={0,0},xb={0,0};
	for(int v:g[x]) if(v!=fa)
		dp(v,x),cal(xa,f[v].ft),cal(xb,f[v].sc);
	wrk(f[x],xa,xb,a[x]);
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		fr(i,1,n) cin>>a[i];
		fr(i,2,n){
			long long x,y;cin>>x>>y;
			g[x].pb(y),g[y].pb(x);
		}
		dp(1,0),ans+=f[1].ft+f[1].sc;
		if(T)
		cout<<ans<<'\n',ans=0;
		else
		cout<<ans,ans=0;
		fr(i,1,n) g[i].clear(),f[i]={0,0};
	}
	return 0;
}