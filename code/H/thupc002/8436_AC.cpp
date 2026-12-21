#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
const int N=(1<<21)+100;
int t,n,a[N];
vector<int>g[N];
pair<int,int>dfs(int u,int fa){
	int maxx1=0,maxx2=0,x=max(0ll,a[u]),y=max(0ll,-a[u]);
	for(int v:g[u])if(v!=fa){
		auto num=dfs(v,u);
		int xx=max(0ll,a[v]),yy=max(0ll,-a[v]);
		if(num.fi+max(xx-x,yy-y)>maxx1)maxx2=maxx1,maxx1=num.fi+max(xx-x,yy-y);
		else if(num.fi+max(xx-x,yy-y)>maxx2)maxx2=num.fi+max(xx-x,yy-y);
		if(num.se+min(xx-x,yy-y)>maxx1)maxx2=maxx1,maxx1=num.se+min(xx-x,yy-y);
		else if(num.se+min(xx-x,yy-y)>maxx2)maxx2=num.se+min(xx-x,yy-y);
	}return {maxx1,maxx2};
}
main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>t;while(t--){
		cin>>n;for(int i=1;i<=n;i++)cin>>a[i],g[i].clear();
		for(int i=1,u,v;i<n;i++)cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
		auto num=dfs(1,0);cout<<abs(a[1])+num.fi+num.se<<"\n";
	}
}