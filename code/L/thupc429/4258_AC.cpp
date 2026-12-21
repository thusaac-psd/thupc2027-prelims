#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=2005;
const int MOD=1e9+7;

int n,k;
vector<int> g[N];
int a[N];

int h,r;
int cnt[N],pa[N];

int dfs(int u,int fa,int d)
{
	pa[d]=u;
	bool hou=(a[u]>a[r]||(a[u]==a[r]&&u>r))&&(a[u]-a[r]==d+k);

	if(h==-1)
	{
		int res=hou;
		for(int v:g[u])
		{
			if(v==fa)
				continue;
			res+=dfs(v,u,d+1);
		}
		return res;
	}

	if(hou&&h>0)
	{
		cnt[pa[d-h+1]]++;
	}

	int qiah=1+(h==0&&hou);
	int dah=0;
	for(int v:g[u])
	{
		if(v==fa)
			continue;
		int f=dfs(v,u,d+1);
		int c=cnt[v]+1;
		dah=(dah*c+qiah*f)%MOD;
		qiah=(qiah*c)%MOD;
	}
	return (dah+qiah-1+MOD)%MOD;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	cin>>T;
	while(T--)
	{
		for(int i=1;i<=n;i++)
		{
			g[i].clear();
		}
		cin>>n>>k;
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}

		if(k>0||k%2!=0)
			h=-1;
		else
			h=-k/2;

		int ans=0;
		for(r=1;r<=n;r++)
		{
			fill(cnt+1,cnt+1+n,0);
			ans=(ans+1+dfs(r,0,0))%MOD;
		}
		cout<<ans<<"\n";
	}



	return 0;
}