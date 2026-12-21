#include <bits/stdc++.h>
#define cerr cout << "in " << __LINE__ << "\t: "
using namespace std;

const int N=2e6+5;

long long a[N], ans[N], add[N], del[N];
vector<int> g[N];

void dfs(int x,int fa)
{
	long long Maxadd1=0, Maxdel1=0, Maxadd2=0, Maxdel2=0, sumadd=0, sumdel=0;
	for(auto to:g[x])
		if(to!=fa)
		{
			dfs(to,x);
			ans[x] += ans[to]-add[to]-del[to];
			sumadd += add[to], sumdel += del[to];
			if(add[to]>Maxadd1)
				Maxadd2=Maxadd1, Maxadd1=add[to];
			else
				Maxadd2=max(Maxadd2,add[to]);

			if(del[to]>Maxdel1)
				Maxdel2=Maxdel1, Maxdel1=del[to];
			else
				Maxdel2=max(Maxdel2,del[to]);
		}

	ans[x] += Maxadd1+Maxdel1;
	add[x] = Maxadd2;
	del[x] = Maxdel2;
	a[x] += add[x]-del[x];
	Maxadd1 -= Maxadd2, Maxdel1 -= Maxdel2;

	if(a[x]>0)
	{
		if(Maxdel1>a[x])
			del[x] += a[x], Maxdel1 -= a[x];
		else
		{
			del[x] += a[x], ans[x] += a[x]-Maxdel1;
			return;
		}
	}
	else
	{
		a[x]=-a[x];
		if(Maxadd1>a[x])
			add[x] += a[x], Maxadd1 -= a[x];
		else
		{
			add[x] += a[x], ans[x] += a[x]-Maxadd1;
			return;
		}
	}

	int cnt=min(Maxadd1,Maxdel1);
	add[x] += cnt, del[x] += cnt;
}

void work(int test)
{
	int n;
	scanf("%d",&n);
	for(int i=0;i<=n+1;i++)
	{
		a[i]=ans[i]=add[i]=del[i]=0;
		g[i].clear();
	}

	for(int i=1;i<=n;i++)
		scanf("%lld",&a[i]);

	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d %d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}

	dfs(1,-1);
	printf("%lld\n",ans[1]);
}

signed main()
{
	int T;
	cin >> T;
	for(int i=1;i<=T;i++)
		work(i);
	return 0;
}