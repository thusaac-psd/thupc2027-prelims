#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10;
int t,n,a[N],an1,an2,b[N],c[N];
vector<int>g[N];
int p[N],q[N];
void cal(int y,int x){
	if(x>=p[y])q[y]=p[y],p[y]=x;
	else if(x>q[y])q[y]=x;
}
void dfs(int x,int fa){
	for(int y:g[x]){
		if(y==fa)continue;
		dfs(y,x);
		int dx=b[y]-b[x];
		int dy=c[y]-c[x];
		if(dx<dy)swap(dx,dy);
		cal(x,p[y]+dx);
		cal(x,p[y]+dy);
	}
}
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear(),p[i]=q[i]=0;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=n;i++)b[i]=max(0ll,a[i]),c[i]=max(0ll,-a[i]);
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	dfs(1,0); 
	cout<<b[1]+c[1]+p[1]+q[1]<<'\n';
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--)solve();
	return 0;
}