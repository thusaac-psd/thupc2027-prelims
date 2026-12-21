#include<bits/stdc++.h>
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define R(i,a,b) for(int i=(a);i>=(b);i--)
#define int long long
using namespace std;
const int N=2e6+5;
vector<int> p[N];
int T,n,a[N],ans,det[N];
void dfs(int u,int fa){
	ans+=max(0ll,det[u]-det[fa]);
	for(int v:p[u])if(v!=fa) dfs(v,u);
}void solve(){
    cin>>n,ans=0;F(i,1,n) cin>>a[i],p[i].clear(),det[i]=0;
    F(i,2,n){int u,v;cin>>u>>v,p[u].push_back(v),p[v].push_back(u);}
    F(i,1,n)if(a[i]<0) det[i]=-a[i];
    F(i,1,n){
    	int mx=0,cmx=0;
    	if(p[i].size()<2) continue;
		for(int v:p[i]){if(a[v]>mx) cmx=mx,mx=a[v];else if(a[v]>cmx) cmx=a[v];}
		det[i]=max(det[i],cmx-(a[i]+det[i]));
	}//F(i,1,n) cout<<det[i]<<' ';cout<<'\n';
	dfs(1,0);F(i,1,n) det[i]+=a[i];dfs(1,0);
	cout<<ans<<'\n';
}signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>T;while(T--) solve();
    return 0;
}/*
1
4
-1 -1 -1 -1
1 2
1 3
1 4

*/