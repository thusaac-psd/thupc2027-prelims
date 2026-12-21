#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb emplace_back
#define reset(a,x) memset(a,x,sizeof(a))
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
const string file_name="";
void fileIO()
{
	freopen((file_name+".in").c_str(),"r",stdin);
	freopen((file_name+".out").c_str(),"w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
}
const int N=2e6+10,P=998244353,inf=1e18;
vector<int>G[N];int a[N];
int dp[N][2],g[N][2],ans;
void dfs(int x,int f)
{
	int sum=0,mxl=0,mxl2=0,mxr=0,mxr2=0;
	for(int y:G[x])if(y!=f)
	{
		dfs(y,x);
		sum+=dp[y][0],sum+=dp[y][1];
		if(mxl<dp[y][0])mxl2=mxl,mxl=dp[y][0];
		else if(mxl2<dp[y][0])mxl2=dp[y][0];
		if(mxr<dp[y][1])mxr2=mxr,mxr=dp[y][1];
		else if(mxr2<dp[y][1])mxr2=dp[y][1];
	}
	int xl=mxl2,xr=mxr2;
	if(xr-xl!=a[x])
	{
		if(xr-xl<a[x])xr+=a[x]-xr+xl;
		else xl+=xr-xl-a[x];
	}
	int p1=max(0ll,mxl-xl),p2=max(0ll,mxr-xr);
	xl+=min(p1,p2),xr+=min(p1,p2);
	ans-=sum-max(0ll,mxl-xl)-max(0ll,mxr-xr);
	ans+=xl+xr;
	for(int y:G[x])if(y!=f)
	{
		int p=min(max(0ll,xl-dp[y][0]),max(0ll,xr-dp[y][1]));
		ans-=min(p,g[y][1]),ans-=min(p,g[y][0]);
	}
	dp[x][0]=xl,dp[x][1]=xr;
	g[x][0]=max(0ll,mxl-xl),g[x][1]=max(0ll,mxr-xr);
}
void init()
{
}
void solve()
{
	int n;cin>>n;ans=0;
	rep(i,1,n)cin>>a[i],a[i]=-a[i];
	rep(i,1,n)G[i].clear(),dp[i][0]=dp[i][1]=0,g[i][0]=g[i][1]=0;
	rep(i,1,n-1)
	{
		int x,y;cin>>x>>y;
		G[x].pb(y);
		G[y].pb(x);
	}
	dfs(1,0);
//	rep(i,1,n)cout<<dp[i][0]<<' '<<dp[i][1]<<'\n';
//	rep(i,1,n)cout<<g[i][0]<<' '<<g[i][1]<<'\n';
	cout<<ans<<'\n';
}
signed main()
{
//	fileIO();
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	init();
	int id=0,t=1;cin>>t;
	while(t--)solve();
	return 0;
}
/*
1
5
-2 -1 2 0 2 
4 2
1 4
5 1
3 4
*/