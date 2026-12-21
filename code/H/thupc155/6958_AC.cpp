#include<set>
#include<map>
#include<queue>
#include<vector>
#include<algorithm>
#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pll pr<ll,ll>
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
int a[2000006];
vector<int> e[2000006];
ll s[3][3];
ll dp[2000006][4];
void dfs(int x,int p=-1)
{
	for(int t:e[x]) if(t!=p) dfs(t,x);
	for(int i=2;i>=0;i--) for(int j=2-i;j>=0;j--) s[i][j]=0;
	for(int t:e[x]) if(t!=p)
	{
		for(int i=2;i>=0;i--) for(int j=2-i;j>=0;j--)
		{
			ll mx=s[i][j]+dp[t][0];
			if(j) mx=max(mx,s[i][j-1]+dp[t][1]);
			if(i) mx=max(mx,s[i-1][j]+dp[t][2]);
			if(i&&j) mx=max(mx,s[i-1][j-1]+dp[t][3]);
			s[i][j]=mx;
		}
	}
	for(int i=0;i<4;i++) dp[x][i]=0;
//	for(int i=2;i>=0;i--) for(int j=2-i;j>=0;j--) cout<<"H "<<i<<' '<<j<<"  "<<s[i][j]<<endl;
	for(int i=2;i>=0;i--) for(int j=2-i;j>=0;j--) for(int k=-1;k<=1;k++) if(k+1>=i&&1-k>=j)
	{
		int ti=k+1-i,tj=1-k-j,g=(!ti)*2+!tj;
//		cout<<"HH "<<i<<' '<<j<<' '<<k<<"  "<<ti<<' '<<tj<<' '<<g<<"  "<<s[i][j]+k*a[i]<<endl;
		dp[x][g]=max(dp[x][g],s[i][j]+k*a[x]);
	}
//	cout<<"R "<<x<<"  "<<dp[x][0]<<' '<<dp[x][1]<<' '<<dp[x][2]<<' '<<dp[x][3]<<endl;
}
void sl()
{
	int n;
	cin>>n;
	for(int i=0;i<n;i++) cin>>a[i],e[i].clear();
	int u,v;
	for(int i=1;i<n;i++)
	{
		cin>>u>>v;
		u--;
		v--;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(0);
	cout<<dp[0][3]<<endl;
}
int main()
{
	ios_base::sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--) sl();
	return 0;
}/*1
3
2 -1 2
1 2
2 3
*/