#include<bits/stdc++.h>
using namespace std;
long long hx[2000011],fx[2000011];
long long a[2000011];
long long ans=0;
vector<int> edges[2000011];
bool b[2000011];
void dfs(int k)
{
	bool c=false;
	vector<pair<long long,long long> > vhx;
	vector<pair<long long,long long> > vfx;
	if(a[k]>0)vhx.push_back({a[k],1}),vfx.push_back({0,1});
	else vfx.push_back({-a[k],1}),vhx.push_back({0,1});
	ans+=max(a[k],-a[k]);
	b[k]=true;
	for(auto x:edges[k])
	{
		if(b[x]==false)
		{
			dfs(x);
			c=true;
			vhx.push_back({hx[x],0});
			vfx.push_back({fx[x],0});
		}
	}
	if(c==false)
	{
		if(a[k]>0)hx[k]=a[k];
		else fx[k]=-a[k];
		return ;
	}
	sort(vhx.begin(),vhx.end());
	sort(vfx.begin(),vfx.end());
	long long x=vhx.size();
	long long y=vfx.size();/*
	x=(x+1)/2;
	y=(y+1)/2;*/
	if(vhx.back().second!=1)x--;
	if(vfx.back().second!=1)y--;
	long long temp1=vhx[x-1].first;
	long long temp2=vfx[y-1].first;
	ans+=temp1,ans+=temp2;
	for(auto z:vhx)
	{
		ans-=z.first;
		if(z.second==0)ans+=max(z.first-temp1,0LL);
	}
	for(auto z:vfx)
	{
		ans-=z.first;
		if(z.second==0)ans+=max(z.first-temp2,0LL);
	}
	hx[k]=temp1,fx[k]=temp2;
	long long z=temp1-temp2;
	if(z>a[k])fx[k]+=z-a[k],ans+=z-a[k];
	else hx[k]+=a[k]-z,ans+=a[k]-z;
}
int main()
{
	int t;
	scanf("%d",&t);
	for(int i=1;i<=t;i++)
	{
		ans=0;
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n;i++)scanf("%lld",&a[i]);
		for(int i=1;i<=n;i++)hx[i]=fx[i]=0;
		for(int i=1;i<=n;i++)edges[i].clear(),b[i]=false;
		for(int i=1;i<=n-1;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			edges[u].push_back(v);
			edges[v].push_back(u);
		}
		dfs(1);
		printf("%lld\n",ans);
	}
}