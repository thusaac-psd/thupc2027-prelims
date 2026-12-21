#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;
#define int long long
#define lli long long
#define db long double
#define ull unsigned long long
#define F(i,k,n) for (int i=(k);i<=(n);i++)
#define R(i,k,n) for (int i=(k);i>=(n);i--)
#define pu push_back
#define mpr make_pair
#define ins insert
#define lowb(x) (x&(-x))
#define ls(p) (p<<1)
#define rs(p) (p<<1|1)
#define G(i,j) ((i)*(n+1)+(j))
#define mes(a,b) memset(a,b,sizeof a)
const int N=2e6+10;
const int B=24;
const int inf=2e18;
const int mod=1e9+7;
int t,n,a[N],b,c;
int dp[N];
vector<int>T[N];
int ans=0;
void dfs(int u,int p){
	int d1=llabs(a[u]),d2=0;
	F(i,0,(int)T[u].size()-1){
		int v=T[u][i];
		if (v!=p){
			dfs(v,u);
			dp[u]=max(dp[u],dp[v]+llabs(a[u]-a[v]));
			if (dp[v]+llabs(a[u]-a[v])>d1){
				d2=d1;
				d1=dp[v]+llabs(a[u]-a[v]);
			}
			else if (dp[v]+llabs(a[u]-a[v])>d2){
				d2=dp[v]+llabs(a[u]-a[v]);
			}
		}
	}
	ans=max(ans,d1+d2);
	dp[u]=max(dp[u],llabs(a[u]));
} 
signed main(){
//	freopen("P10218_1.in","r",stdin);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>t;
    while (t--){
    	cin>>n;
		ans=0;
    	F(i,1,n) cin>>a[i],T[i].clear(),dp[i]=0,ans=max(ans,2ll*llabs(a[i]));
		F(i,1,n-1) cin>>b>>c,T[b].pu(c),T[c].pu(b);
		dfs(1,0);
		cout<<ans/2<<'\n';
	}
    return 0;
}