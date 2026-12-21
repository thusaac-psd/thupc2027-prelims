#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2000005;
#define pb emplace_back
int n,a[N],ans,now[N][2],mx[N][2][3];
vector<int> e[N];
inline void dfs(int u,int fa){
	for(int v:e[u])if(v!=fa){
		dfs(v,u);
		for(int i=0;i<=1;i++){
			if(now[v][i]>mx[u][i][1])mx[u][i][2]=mx[u][i][1],mx[u][i][1]=now[v][i];
			else if(now[v][i]>mx[u][i][2])mx[u][i][2]=now[v][i];
		}
	}
	int wei=(now[u][0]?1:0);
	now[u][wei]=mx[u][wei][2];now[u][!wei]+=mx[u][wei][2];ans+=mx[u][wei][2]*2;
	if(now[u][!wei]<mx[u][!wei][2]){
		ans+=(mx[u][!wei][2]-now[u][!wei])*2;
		now[u][wei]+=(mx[u][!wei][2]-now[u][!wei]);
		now[u][!wei]=mx[u][!wei][2];
	}
	for(int v:e[u])if(v!=fa){
		ans-=min(now[u][1],now[v][1])+min(now[u][0],now[v][0]);
	}
}
inline void Main(){
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		e[x].pb(y);e[y].pb(x);
	}
	ans=0;
	for(int i=1;i<=n;i++)ans+=abs(a[i]);
	for(int i=1;i<=n;i++){
		if(a[i]<0)now[i][1]=-a[i];
		else now[i][0]=a[i];
	}
	dfs(1,0);
	cout<<ans<<"\n";
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<=n;i++)now[i][0]=now[i][1]=0;
	for(int i=1;i<=n;i++)mx[i][0][1]=mx[i][0][2]=mx[i][1][1]=mx[i][1][2]=0;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T;cin>>T;
	while(T--)Main();
	return 0;
}