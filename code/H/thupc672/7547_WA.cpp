#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
#define ll long long
ll s[N];
vector<int> v[N];
ll a[N],b[N];
bool vis[N];
int main()
{
	int T;
	scanf("%d",&T);
	while(T--)
	{
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n;i++) v[i].clear();
		for(int i=1;i<=n;i++) vis[i]=0;
		for(int i=1;i<=n;i++) scanf("%lld",&s[i]);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			v[x].push_back(y);
			v[y].push_back(x); 
		}
		for(int i=1;i<=n;i++)
		{
			if(s[i]>0) a[i]=0,b[i]=s[i];
			else a[i]=-s[i],b[i]=0;
		}
		priority_queue<pair<ll,int> > pq;
		for(int i=1;i<=n;i++)
		{
			pq.push(make_pair(a[i]+b[i],i)); 
		}
		while(pq.size())
		{
			int x=pq.top().second;
			pq.pop();
			if(vis[x]) continue;
			vis[x]=1;
			ll ma=0,mma=0;
			for(int y:v[x])
			{
				if(a[y]>ma) mma=ma,ma=a[y];
				else if(a[y]>mma) mma=a[y];
				if(b[y]-s[x]>ma) mma=ma,ma=b[y]-s[x];
				else if(b[y]-s[x]>mma) mma=b[y]-s[x];
			}
			a[x]=max(a[x],mma);
			b[x]=a[x]+s[x];
		}
		ll out=0;
		for(int i=1;i<=n;i++) out+=a[i]+b[i];
		for(int x=1;x<=n;x++)
		{
			for(int y:v[x]) if(y>x)
			{
				out-=min(a[x],a[y]);
				out-=min(b[x],b[y]); 
			}
		}
		printf("%lld\n",out);
	}
}


/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
*/