#include <bits/stdc++.h>
#define int long long
#define FAST ios::sync_with_stdio(false);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz

Let's look for a sparkling daydream...
*/
int n;
int a[4000010];
vector<int>v[4000010];
int ans;

void dfs(int d,int fa){
	for(auto i : v[d]){
		if(i!=fa){
			ans+=max(0ll,a[i]-a[d]);
			dfs(i,d);
		}
	}
}

void solve(){
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i],v[i].clear();
	for(int i=1;i<=n;i++)v[n+i].clear(),a[n+i]=0,v[i].push_back(n+i),v[n+i].push_back(i);
	for(int i=1;i<=n-1;i++){
		int x,y;
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	ans=0;
	dfs(2*n,0);
	cout<<ans<<"\n";
}

signed main()
{
	FAST;
	int t;
	cin>>t;
	while(t--)solve();
	return 0;
}

