#include<bits/stdc++.h>
#define int long long
using namespace std;
void ts(){cout<<"IAKIOI"<<endl;}
const int N=2e6+5;
int T, n, a[N], dp[N], f1[N], f2[N];
vector <int> g[N];
void dfs(int x, int fa){
	for(auto y:g[x])if(y!=fa){
		dfs(y,x);
		dp[x]+=dp[y]-f2[y]+f1[y];
	}
	int mx=max(0ll,a[x]), sx=max(0ll,a[x]), mxx=sx;
	for(auto y:g[x])if(y!=fa){
		int t1=max(f1[y],f1[y]-a[y]+a[x]);
//		if(t1>mxx)sx=mxx,mxx=t1;
//		else if(t1>sx)sx=t1;
//		if(t2>mxx)sx=mxx,mxx=t2;
//		else if(t2>sx)sx=t2;
		t1=max(f2[y],f2[y]-a[y]+a[x]);
//		t1=f2[y], t2=f2[y]-a[y]+a[x];
		if(t1>mx)sx=mx,mx=t1;
		else if(t1>sx)sx=t1;
//		if(t2>mx)sx=mx,mx=t2;
//		else if(t2>sx)sx=t2;
//		mx=max(mx,max(t1,t2));
	}
	dp[x]+=mx-sx;
	f1[x]=sx;f2[x]=mx;
//	cout<<x<<' '<<f1[x]<<' '<<f2[x]<<' '<<dp[x]<<'\n';
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	while(T--){
		cin>>n;
		for(int i=1; i<=n; i++)cin>>a[i];
		for(int i=0; i<=n+2; i++)g[i].clear(),dp[i]=f1[i]=f2[i]=0;
		for(int i=1; i<n; i++){
			int u, v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cout<<dp[1]+f1[1]+(f1[1]-a[1])<<'\n';
	}
	return 0;
}
