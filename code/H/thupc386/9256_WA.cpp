#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e6+10;
int n,a[N],ans,t,maxn[N];
vector<int> e[N];
void dfs(int x,int fa){
	maxn[x]=max(0ll,a[x]);
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y==fa)continue;
		dfs(y,x);
		maxn[x]=max(maxn[y],maxn[x]);
	}
	a[x]-=maxn[x];
}
void dfs2(int x,int fa){
	ans+=max((-a[x])+a[fa],0ll);
	//cout<<a[x]<<a[fa]<<endl;
	for(int i=0;i<e[x].size();i++){
		int y=e[x][i];
		if(y==fa)continue;
		dfs2(y,x);
	}
}
void solve(){
	scanf("%lld",&n);
	int pos=0;
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
		if(a[i]>a[pos])pos=i;
	}
	ans=0;
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%lld %lld",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans=a[pos];
	if(pos){
		dfs(pos,0);	
	}
	//for(int i=1;i<=n;i++)cout<<a[i]<<endl;
	dfs2(1,0);
	printf("%lld\n",ans);
}
signed main(){
	scanf("%lld",&t);
	while(t--){
		solve();
	}
	return 0;
}/*
1
3
2 -1 2
1 2
2 3
*/