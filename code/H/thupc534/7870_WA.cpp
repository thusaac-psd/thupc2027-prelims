#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define mpi make_pair
#define fi first
#define se second
#define lb(x) (x&-x)
using namespace std;
const double eps=1e-4;
const int maxn=2e6+10;
const int maxm=1e6+10;
const int INF=1e18;
const int mod=1e9+7;
int T,n,a[maxn],u,v,ans,f[maxn];
vector <int> g[maxn];
void dfs(int x,int fa)
{
	for (auto y:g[x]) if (y!=fa) dfs(y,x);
	a[x]-=a[fa];
}
void dfs2(int x,int fa)
{
	int mx=0,sum=0;
	for (auto y:g[x]) if (y!=fa)
	{
		dfs2(y,x);
		if ((a[x]>0)^(f[y]>0)) mx=max(mx,abs(f[y]));
		else sum+=abs(f[y]);
	}
//	cout << "------ " << x << " " << mx << " " << sum << "\n";
	ans+=min(abs(a[x]),mx);
	f[x]=(a[x]<0?-abs(mx+a[x])-sum:abs(mx-a[x])+sum);
}
void solve()
{
	cin >> n;
	for (int i=1;i<=n;i++) cin >> a[i],g[i].clear(),f[i]=0;
	ans=0;
	for (int i=1;i<n;i++) cin >> u >> v,g[u].push_back(v),g[v].push_back(u);
	dfs(1,0);
	dfs2(1,0);
//	for (int i=1;i<=n;i++) cout << f[i] << " ";
//	cout << "\n";
	cout << ans+abs(f[1])+(!a[1]&&f[1]) << "\n";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> T;
	while (T--) solve();
	return 0;
}