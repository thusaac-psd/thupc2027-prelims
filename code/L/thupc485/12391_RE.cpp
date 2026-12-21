#include<bits/stdc++.h>
using namespace std;
const int MOD=1e9+7;
int main()
{
	ios_base::sync_with_stdio(false);
	int T;
	cin>>T;
	while(T--)
	{
		int n,k;
		cin>>n>>k;
		vector<int> pw2(n+5);
		pw2[0]=1;
		for(int i=1;i<=n;i++)
			pw2[i]=pw2[i-1]*2%MOD;
		vector<vector<int>> G(n+5);
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		vector<int> a(n+5);
		for(int i=1;i<=n;i++)
			cin>>a[i];
		long long ans=0;
		int good=(k<=0 and k%2==0),h=-(k/2);
		vector<pair<long long,int>> ord(n+5);
		for(int i=1;i<=n;i++)ord[i]=make_pair(a[i],i);
		sort(ord.begin()+1,ord.begin()+n+1);
		for(int idx=1;idx<=n;idx++)
		{
			int r=ord[idx].second;
			vector<int> st,dep(n+5);
			vector<long long> sum(n+5),subs(n+5);
			function<void(int,int)> dfs0=[&](int u,int p)
			{
				if(u!=r and dep[u]+k==a[u]-a[r])
				{
					ans++;
				}
				for(auto v:G[u])
				{
					if(v!=p)
					{
						dep[v]=dep[u]+1;
						dfs0(v,u);
					}
				}
			};
			function<void(int,int)> dfs1=[&](int u,int p)
			{
				st.push_back(u);
				if(dep[u]>=2*h and a[u]-a[r]==dep[u]-2*h)
				{
					if(h==0)sum[u]++;
					else
					{
						subs[st[dep[u]-h+1]]++;
						sum[st[dep[u]-h]]++;
					}
				}
				vector<long long> arr;
				for(auto v:G[u])
				{
					if(v!=p)
					{
						dfs1(v,u);
					}
				}
				st.pop_back();
			};
			function<void(int,int,long long)> dfs2=[&](int u,int p,int prod)
			{
				//cerr<<"dfs2 "<<u<<' '<<p<<endl;
				vector<long long> arr;
				for(auto v:G[u])
				{
					if(v!=p)
					{
						arr.push_back(subs[v]+1);
					}
				}
				int sz=(int)arr.size();
				vector<long long> pre(sz),suf(sz);
				pre[0]=arr[0];
				for(int i=1;i<sz;i++)pre[i]=pre[i-1]*arr[i]%MOD;
				for(int i=sz-2;i>=0;i--)suf[i]=suf[i+1]*arr[i]%MOD;

				if(dep[u]>=h)
				{
					//contrib
					//prod * suf[0]
					if(h==0) ans=(ans+prod*pw2[sum[u]]%MOD)%MOD;
					else ans=(ans+prod*suf[0]%MOD)%MOD;
				}
				int ii=0;
				for(auto v:G[u])
				{
					if(v!=p)
					{
						if(dep[u]>=h)dfs2(v,u,prod*(ii==0?1:pre[ii-1])%MOD*(ii==sz-1?1:suf[ii+1])%MOD);
						else dfs2(v,u,prod);
						ii++;
					}
				}
				//cerr<<"! "<<u<<' '<<p<<endl;
			};
			//root=r
			if(good)
			{
				dfs1(r,0);
				dfs2(r,0,1);
			}
			else
			{
				dfs0(r,0);
			}
			a[r]=-2e9-1;
		}
		if(not good)ans=(ans+n)%MOD;
		cout<<(ans)%MOD<<endl;
	}
	return 0;
}