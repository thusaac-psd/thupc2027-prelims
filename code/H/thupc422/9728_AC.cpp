#include<bits/stdc++.h>
using namespace std;
const int N = 2e6 + 10,M = 4e6 + 10;
#define int long long
int dp[N][2];
int n,ans,a[N];
int head[N],nex[M],to[M],tot,val[M];
void add(int x,int y,int z)
{
	to[++tot] = y,nex[tot] = head[x],head[x] = tot,val[tot] = z;
}
//1.该节点为新的结尾点
//2.该节点为两端点的lca
void dfs(int x,int fa)
{
	int mx1 = 0,mx2 = 0;
	for(int i = head[x];i;i = nex[i])
	{
		int y = to[i],z = val[i];
		if(y == fa) continue;
		dfs(y,x);
		if(dp[y][0] + z > mx1) mx2 = mx1,mx1 = dp[y][0] + z;
		else if(dp[y][0] + z > mx2) mx2 = dp[y][0] + z;
	}
	if(abs(a[x]) > mx1) dp[x][0] = abs(a[x]),dp[x][1] = mx1;
	else dp[x][0] = mx1,dp[x][1] = max(mx2,abs(a[x]));
	ans = max(ans,dp[x][0] + dp[x][1]);
}
void solve()
{
	ans = tot = 0;
	cin >> n;
	for(int i = 1;i <= n;++i) cin >> a[i],head[i] = 0;
	for(int i = 1;i < n;++i)
	{
		int x,y;
		cin >> x >> y;
		add(x,y,abs(a[x] - a[y]));
		add(y,x,abs(a[x] - a[y]));
	}
	dfs(1,0);
	if(n == 1) ans = 2 * abs(a[1]);
	cout << (ans / 2) << '\n';
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}