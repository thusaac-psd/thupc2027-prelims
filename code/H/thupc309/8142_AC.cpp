#include <bits/stdc++.h>
using namespace std;

const int N=2e6+5;

long long a[N], val[N], L[N], R[N], ans;
vector<int> g[N];
int fa[N], rt;

void dfs1(int x)
{
	for(auto to:g[x])
		if(to!=fa[x])
		{
			fa[to]=x;
			dfs1(to);
		}
}

void dfs2(int x)
{
	long long Max1=max(a[x],0ll), Max2=Max1;
	for(auto to:g[x])
		if(to!=fa[x])
		{
			fa[to]=x;
			dfs2(to);
			if(L[to]>Max1)
				Max2=Max1, Max1=L[to];
			else
				Max2=max(Max2,L[to]);

			if(R[to]>Max1)
				Max2=Max1, Max1=R[to];
			else
				Max2=max(Max2,R[to]);
		}

	L[x]=Max2-max(val[x],0ll);
	R[x]=Max1-min(val[x],0ll);

	if(x==1)
		ans=Max1+Max2-a[1];
}

void work(int test)
{
	int n;
	scanf("%d",&n);
	for(int i=0;i<=n+1;i++)
		a[i]=0, g[i].clear();

	for(int i=1;i<=n;i++)
		scanf("%lld",&a[i]);

	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d %d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}

	dfs1(1);
	for(int i=2;i<=n;i++)
		val[i]=a[i]-a[fa[i]];
	dfs2(1);
	printf("%lld\n",ans);
}

signed main()
{
	int T;
	cin >> T;
	for(int i=1;i<=T;i++)
		work(i);
	return 0;
}