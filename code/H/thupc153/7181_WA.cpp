#include<bits/stdc++.h>
#define int long long
using namespace std;
void ts(){cout<<"IAKIOI"<<endl;}
const int N=2e6+5;
int T, n, a[N], dp[N], f[N];
vector <int> g[N];
void dfs(int x, int fa){
	for(auto y:g[x])if(y!=fa){
		dfs(y,x);
		dp[x]+=dp[y];
	}
	int mx=max(0ll,a[x]), sx=max(0ll,a[x]);
	for(auto y:g[x])if(y!=fa){
		int t1=f[y], t2=f[y]-a[y]+a[x];
		if(t1>mx)sx=mx, mx=t1;
		else if(t1>sx)sx=t1;
		if(t2>mx)sx=mx,mx=t2;
		else if(t2>sx)sx=t2;
	}
	dp[x]+=mx-sx;
	f[x]=sx;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1; i<=n; i++)cin>>a[i];
		for(int i=0; i<=n+2; i++)g[i].clear(),dp[i]=f[i]=0;
		for(int i=1; i<n; i++){
			int u, v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<dp[1]+f[1]+(f[1]-a[1])<<'\n';
	}
	return 0;
}
