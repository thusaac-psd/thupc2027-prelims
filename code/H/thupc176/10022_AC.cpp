#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;
typedef long long ll;
const int N=2e6+5;
int n;
ll b[N],dp[N][6];
vector<int> a[N];
stack<int> q;
int fa[N];
void solve(){
	cin>>n;
	for (int i=1;i<=n;++i)cin>>b[i],a[i].clear();
	for (int i=1;i<=n;++i){
		fa[i]=0;
		for (int j=0;j<6;++j)dp[i][j]=-(1ll<<59);
	}
	while (q.size())q.pop();
	for (int i=1;i<n;++i){
		int x,y;cin>>x>>y;
		a[x].push_back(y);a[y].push_back(x);
	}
	q.push(n+1);q.push(1);
	while (q.size()){
		int u=q.top();q.pop();
		if (u<=n){
			for (auto v:a[u]){
				if (fa[u]==v)continue;
				fa[v]=u;
				q.push(v+n);q.push(v);
			}
			continue;
		}
		u-=n;
		
		ll sum=0;
		ll mx1=-(1ll<<59),mx2=-(1ll<<59);int p1=0;
		ll se1=-(1ll<<59),se2=-(1ll<<59);int p2=0;
		ll mx3=-(1ll<<59);
		//ll mx3=-(1<<59),mx4=-(1<<59);
		for (auto v:a[u]){
			if (fa[u]==v)continue;
			sum+=dp[v][3];
			ll t=max(dp[v][5]-dp[v][3],dp[v][4]-dp[v][3]);
			if (mx1<t)se1=mx1,mx1=t,p1=v;
			else if (se1<t)se1=t;
			t=max(dp[v][0]-dp[v][3],dp[v][1]-dp[v][3]);
			if (mx2<t)se2=mx2,mx2=t,p2=v;
			else if (se2<t)se2=t;
			mx3=max(mx3,dp[v][2]-dp[v][3]);
		} 
		dp[u][0]=sum-b[u];dp[u][3]=sum;dp[u][5]=sum+b[u];
		dp[u][1]=max({sum-b[u],sum-b[u]+mx1,sum+mx2});
		dp[u][4]=max({sum+b[u],sum+b[u]+mx2,sum+mx1});
		dp[u][2]=max({sum-b[u]+mx1+se1,sum+b[u]+mx2+se2,sum+mx3});
		if (p1!=p2)dp[u][2]=max(dp[u][2],sum+mx1+mx2);
		else dp[u][2]=max({dp[u][2],sum+mx1+se2,sum+mx2+se1});
	}
	ll ans=dp[1][0];for (int i=1;i<6;++i)ans=max(ans,dp[1][i]);
	cout<<ans<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int T;cin>>T;while (T--)solve();
	return 0;
}