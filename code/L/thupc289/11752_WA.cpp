#include<bits/stdc++.h>
using namespace std;
long long d[2011][2011];
int q[2011];
bool b[2011];
long long f[2011];
vector<int> edges[2011];
long long hx[2011];
long long inv[2011];
long long a[2011];
long long dp[2011];
int root=0;
map<long long,long long> m;
long long ans=0;
long long sum=0;
long long g=0;
const long long N=1000000007;
void dfs1(int k)
{
	b[k]=true;
	m[a[k]-f[k]]+=dp[k];
	if(k!=root)ans+=dp[k],ans=ans%N;
	for(auto x:edges[k])
	{
		if(b[x]==false)
		{
			f[x]=f[k]+1;
			dp[x]=m[a[x]-f[x]]%N;
			dfs1(x);
		}
	}
	m[a[k]-f[k]]-=dp[k];
}
void dfs2(int k)
{
	b[k]=true;
	if(f[k]==g)m[a[k]]++;
	for(auto x:edges[k])
	{
		if(b[x]==false)
		{
			f[x]=f[k]+1;
			dfs2(x);
		}
	}
}
long long cal(long long x,long long y)
{
	if(y>x)return 0;
	else return (hx[x]*inv[y]%N)*inv[x-y]%N;
}
int main()
{
	int t;
	scanf("%d",&t);
	for(int i=1;i<=t;i++)
	{
		long long n,k;
		scanf("%lld%lld",&n,&k);
		ans=n;
		for(int i=1;i<=n;i++)edges[i].clear();
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			edges[u].push_back(v);
			edges[v].push_back(u);
		}
		for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
		if((k%2)!=0||k>0)
		{
			for(int i=1;i<=n;i++)
			{
				int front=1,rear=0;
				q[++rear]=i;
				for(int j=1;j<=n;j++)d[i][j]=-1;
				d[i][i]=0;
				while(front<=rear)
				{
					int x=q[front++];
					for(auto y:edges[x])
					{
						if(d[i][y]==-1)
						{
							d[i][y]=d[i][x]+1;
							q[++rear]=y;
						}
					}
				}
				for(int j=i+1;j<=n;j++)
				{
					if(d[i][j]+k==max(a[i],a[j])-min(a[i],a[j]))
					{
						ans++;
					}
				}
			}
			printf("%lld\n",ans);
			continue;
		}
		if(k==0)
		{
			for(int i=1;i<=n;i++)
			{
				m.clear();
				for(int j=1;j<=n;j++)b[j]=false,f[j]=0,dp[j]=0;
				dp[i]=1;
				root=i;
				dfs1(i);
			}
			printf("%lld\n",ans);
			continue;
		}
		for(int i=1;i<=n;i++)
		{
			int front=1,rear=0;
			q[++rear]=i;
			for(int j=1;j<=n;j++)d[i][j]=-1;
			d[i][i]=0;
			while(front<=rear)
			{
				int x=q[front++];
				for(auto y:edges[x])
				{
					if(d[i][y]==-1)
					{
						d[i][y]=d[i][x]+1;
						q[++rear]=y;
					}
				}
			}
			for(int j=i+1;j<=n;j++)
			{
				if(d[i][j]+k==max(a[i],a[j])-min(a[i],a[j]))
				{
					ans++;
				}
			}
		}
		g=(-k)/2;
		hx[0]=1,inv[0]=inv[1]=1;
		for(int i=2;i<=n;i++)inv[i]=(N-(N/i))*inv[N%i]%N;
		for(int i=1;i<=n;i++)hx[i]=hx[i-1]*i%N,inv[i]=inv[i-1]*inv[i]%N;
		for(int i=1;i<=n;i++)
		{
			m.clear();
			sum=0;
			for(int j=1;j<=n;j++)b[j]=false,f[j]=0;
			root=i;
			dfs2(i);
			for(auto x:m)
			{
				if(x.second<=2)continue;
				for(int j=3;j<=x.second;j++)ans+=cal(x.second,j),ans=ans%N;
			}
		}
		printf("%lld\n",ans);
	}
}