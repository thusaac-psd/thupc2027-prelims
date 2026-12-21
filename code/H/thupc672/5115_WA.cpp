#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
#define ll long long
ll s[N];
vector<int> v[N];
ll a[N],b[N];
ll ans[N];
void dfs(int x,int fa)
{
	ll ma=0,mma=0;
	ll son=0;
	for(int y:v[x]) if(y!=fa)
	{
		son++;
		dfs(y,x);
		if(a[y]>ma) mma=ma,ma=a[y];
		else if(a[y]>mma) mma=a[y];
		if(b[y]-s[x]>ma) mma=ma,ma=b[y]-s[x];
		else if(b[y]-s[x]>mma) mma=b[y]-s[x];
	}
	a[x]=max(mma,-s[x]);
	b[x]=a[x]+s[x];
	ans[x]=a[x]+b[x];
	for(int y:v[x]) if(y!=fa) ans[x]-=min(a[x],a[y])+min(b[x],b[y]);
}
int main()
{
	int T;
	scanf("%d",&T);
	while(T--)
	{
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n;i++) v[i].clear();
		for(int i=1;i<=n;i++) scanf("%lld",&s[i]);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x); 
		}
		dfs(1,0);
		ll out=0;
		for(int i=1;i<=n;i++) out+=ans[i];
		printf("%lld\n",out);
	}
}