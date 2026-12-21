#include <bits/stdc++.h>
#define int long long
#define mod 1000000007
using namespace std;
bitset<2005> S[2005];
vector<int> e[2005];
int a[2005];
int dis[2005][2005],bel[2005][2005];
void getd(int u,int f,int r,int B)
{
	if(f==r) B=u;
	bel[r][u]=B;
	for(auto v:e[u])
	{
		if(v==f) continue;
		dis[v][r]=dis[u][r]+1;
		getd(v,u,r,B);
	}
}
int sum;
int pw[2005];
void dfs(int u,int f,int r,int cnt)
{
	if(a[u]-dis[r][u]==a[r]&&u!=r)
	{
		sum+=pw[cnt-2]-1-(cnt-2);
	}
	for(auto v:e[u])
	{
		if(v==f) continue;
		dfs(v,u,r,(a[v]-dis[r][v]==a[r])+cnt);
	}
}
int n,k;
int bf(int nw,vector<int> s)
{
	if(nw==n+1)
	{
		//for(auto t:s) cout << t << "?";
		//cout << "\n";
		return 1;
	}
	int flag=1;
	for(auto t:s) if(!S[t][nw]) flag=0;
	int ans=bf(nw+1,s);
	if(flag)
	{
		s.push_back(nw);
		ans+=bf(nw+1,s);
	}
	return ans;
}
void solve()
{
	sum=0;
	cin >> n >> k;
	for(int i=1;i<=n;i++)
	{
		S[i].reset();
		e[i].clear();
	}
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
		cin >> a[i];
	for(int i=1;i<=n;i++)
		getd(i,0,i,i);
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{
			if(i!=j) if(max(a[i],a[j])-min(a[i],a[j])==dis[i][j]+k)
				S[i][j]=1;
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=i+1;j<=n;j++)
		{
			if(S[i][j])
				ans+=(S[i]&S[j]).count();
		}
	}
	ans/=3;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++) ans+=S[i][j];
	ans+=n;
	if(k>0)
	{
		cout << (ans%mod+mod)%mod << "\n";
		return ;
	}
	if(k<0)
	{
		int D=-k/2;
		for(int i=1;i<=n;i++)
		{
			map<int,vector<int> > mp;
			for(int j=1;j<=n;j++)
			{
				if(dis[i][j]>=D)
				{
					int d=dis[i][j]-D;
					mp[a[j]+d].push_back(j);
					if(d) mp[a[j]-d].push_back(j);
				}
			}
			for(auto t:mp)
			{
				vector<int> s=t.second;
				int qwq=t.first;
				map<int,int> mp;
				int dp[2][2][5]={};
				int nx[2][2][5]={};
				for(auto t:s)
				{
					if(dis[i][t]==D) mp[bel[i][t]]++;
					else if(a[t]>qwq) mp[bel[i][t]]+=4096;
					else mp[bel[i][t]]+=(1<<24);
				}
				dp[0][0][0]=1;
				for(auto t:mp)
				{
					int a=(t.second&(4095));
					int b=((t.second/4096)&(4095));
					int c=((t.second/4096)/(4096));
					for(int i=0;i<2;i++)
						for(int j=0;j<2;j++)
							for(int k=0;k<5;k++)
							{
								if(i==0)
								{
									nx[i+1][j][k]+=dp[i][j][k]*b;
								}
								if(j==0)
								{
									nx[i][j+1][k]+=dp[i][j][k]*c;
								}
								nx[i][j][min(k+1,4ll)]+=dp[i][j][k]*a;
							}
					for(int i=0;i<2;i++)
						for(int j=0;j<2;j++)
							for(int k=0;k<5;k++)
								dp[i][j][k]=(dp[i][j][k]+nx[i][j][k])%mod,nx[i][j][k]=0;
				}
				int sum=0;
					for(int x=0;x<2;x++)
						for(int y=0;y<2;y++)
							for(int z=0;z<5;z++)
								if(x+y+z>3)
								{
									sum+=dp[x][y][z];
								}
				ans=(ans+sum)%mod;
			}
		}
		cout << (ans%mod+mod)%mod << "\n";
		return ;
	}
	if(k==0)
	{
		sum=0;
		for(int i=1;i<=n;i++) dfs(i,0,i,1);
		ans=(ans+sum)%mod;
		cout << (ans%mod+mod)%mod << "\n";
	}
}
signed main()
{
	pw[0]=1;
	for(int i=1;i<=2000;i++) pw[i]=(pw[i-1]*2)%mod;
	ios::sync_with_stdio(false);
	cin.tie(0);
	int T;
	cin >> T;
	while(T--) solve();
	return 0;
}
/*
1
13 0
1 2
1 4
1 6
1 8
1 11
2 3
4 5
6 7
8 9
11 12
9 10
12 13
0 0 0 0 0 0 0 0 0 1 0 0 -1

1
8 0
1 2
2 3
3 4
4 5
5 6
6 7
7 8
1 2 3 4 5 6 7 8
*/