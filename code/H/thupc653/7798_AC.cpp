#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e6+10;
int h[N],f[N],a[N],i,T,n,x,y;
vector<int>g[N];
void add(int x,int k)
{
	if(k>f[x])swap(k,f[x]);
	h[x]=max(h[x],k);
}
void dfs(int x,int fx)
{
	f[x]=h[x]=abs(a[x]);
	for(auto sx:g[x])
	{
		if(sx==fx)continue;
		dfs(sx,x);
		int w=abs(a[sx]-a[x]);
		add(x,f[sx]+w);
		add(x,h[sx]-w);
		//cout<<h[sx]<<" ";
	}
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		cin>>n;
		for(i=1;i<=n;i++)
		{
			cin>>a[i];
			g[i].clear();
		}
		for(i=1;i<n;i++)
		{
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		dfs(1,0);
		cout<<(f[1]+h[1])/2<<"\n";
	}
}