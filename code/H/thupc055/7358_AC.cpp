#include <bits/stdc++.h>
#define int long long
using namespace std;
array<int,2> operator +(const array<int,2>& x,const array<int,2>& y){
	return {x[0]+y[0],x[1]+y[1]};
}
array<int,2> max(const array<int,2>& x,const array<int,2>& y){
	return {max(x[0],y[0]),max(x[1],y[1])};
}
int t;
int n,a[2000005];
vector<int> g[2000005];
int fa[2000005];
array<int,2> dp[2000005],odp[2000005];
int ans;
void clear(){
	for(int i=1;i<=n;++i){
		g[i].clear();
		fa[i]=0;
		dp[i]=odp[i]={0,0};
	}
}
void dfs1(int v){
	dp[v]={max(a[v],0ll),max(-a[v],0ll)};
	for(auto to:g[v])if(to!=fa[v]){
		fa[to]=v;
		dfs1(to);
		dp[v]=max(dp[v],dp[to]+array<int,2>{max(a[v]-a[to],0ll),max(a[to]-a[v],0ll)});
	}
}
void dfs2(int v){
	array<int,2> mx=odp[v]+array<int,2>{max(a[v]-a[fa[v]],0ll),max(a[fa[v]]-a[v],0ll)};
	vector<array<int,2> > suf;
	suf.push_back(mx);
	for(int i=(int)g[v].size()-1;~i;--i)if(g[v][i]!=fa[v]){
		int to=g[v][i];
		suf.push_back(max(suf.back(),dp[to]+array<int,2>{max(a[v]-a[to],0ll),max(a[to]-a[v],0ll)}));
	}
	ans=min(ans,suf.back()[0]+suf.back()[1]);
	mx={0,0};
	for(auto to:g[v])if(to!=fa[v]){
		suf.pop_back();
		odp[to]=max(mx,suf.back());
		dfs2(to);
		mx=max(mx,dp[to]+array<int,2>{max(a[v]-a[to],0ll),max(a[to]-a[v],0ll)});
	}
}
signed main(){
	scanf("%lld",&t);
	while(t--){
		scanf("%lld",&n);
		for(int i=1;i<=n;++i) scanf("%lld",&a[i]);
		for(int i=1,x,y;i<n;++i){
			scanf("%lld%lld",&x,&y);
			g[x].push_back(y);
			g[y].push_back(x);
		}
		ans=0x3f3f3f3f3f3f3f3f;
		dfs1(1);
		dfs2(1);
		for(int i=1;i<=n;++i){
			array<int,2> cur=max(dp[i],odp[i]);
			ans=min(ans,cur[0]+cur[1]);
		}
		printf("%lld\n",ans);
		clear();
	}
	return 0;
}