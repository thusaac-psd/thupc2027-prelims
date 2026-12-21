#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n,a[2000005],cnt,ord[2000005],fa[2000005],dp[2000005][3];
vector<int>vec[2000005];
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=n;i++) vec[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;cin>>u>>v;
			vec[u].push_back(v),vec[v].push_back(u);
		}
		fa[1]=0,cnt=1,ord[1]=1;
		for(int i=1;i<=cnt;i++)
		{
			int u=ord[i];
			for(auto it:vec[u])
			{
				if(it==fa[u]) continue;
				fa[it]=u,ord[++cnt]=it;
			}
		}
		for(int i=n;i>=1;i--)
		{
			int u=ord[i],f[3]={0,0,0};
			for(auto it:vec[u])
			{
				if(it==fa[u]) continue;
				int nf[3]={0,0,0};
				for(int k=0;k<=2;k++)
				{
					for(int t=0;t<=k;t++)
					{
						nf[k]=max(nf[k],f[k-t]+dp[it][t]);
					}
				}
				for(int k=0;k<=2;k++) f[k]=nf[k];
			}
			int x=max(0ll,a[u])-max(0ll,a[fa[u]]);
			int y=max(0ll,-a[u])-max(0ll,-a[fa[u]]);
			dp[u][0]=f[0],dp[u][1]=f[1]+max(x,y),dp[u][2]=f[2]+x+y;
		}
		cout<<max(dp[1][0],max(dp[1][1],dp[1][2]))<<"\n";
	}
	return 0;
}