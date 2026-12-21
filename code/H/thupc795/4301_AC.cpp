#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;
typedef long long ll;
const int N=2e6+5;
const ll INF=1e18;
vector<int>G[N];
int a[N];
ll f[N][3][3],g[3][3];
inline void chk(ll &x,ll y){if(y>x)x=y;}
void dp(int u,int v)
{
	for(int i:{0,1,2})for(int j=i;j<=2;++j)for(int k:{0,1,2})for(int l=k;l<=2;++l)
		if(i+min(k,1)-1>=0&&j+max(l,1)-1<=2)chk(g[i+min(k,1)-1][j+max(l,1)-1],f[u][i][j]+f[v][k][l]);
	for(int x:{0,1,2})for(int y=x;y<=2;++y)f[u][x][y]=g[x][y],g[x][y]=-INF;
}
void dfs(int u,int fa)
{
	if(fa)G[u].erase(find(G[u].begin(),G[u].end(),fa));
	for(int x:{0,1,2})for(int y=x;y<=2;++y)f[u][x][y]=-INF;
	f[u][0][0]=-a[u],f[u][1][1]=0,f[u][2][2]=a[u];
	for(int v:G[u])dfs(v,u),dp(u,v);
}
void ATRI()
{
	int n;cin>>n;
	for(int x:{0,1,2})for(int y=x;y<=2;++y)g[x][y]=-INF;
	for(int i=1;i<=n;++i)cin>>a[i],G[i].clear();
	for(int i=1,u,v;i<n;++i)cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	dfs(1,0);ll ans=0;
	for(int x:{0,1,2})for(int y=x;y<=2;++y)chk(ans,f[1][x][y]);
	cout<<ans<<"\n";
}
int main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>t;while(t--)ATRI();
	return 0;
}