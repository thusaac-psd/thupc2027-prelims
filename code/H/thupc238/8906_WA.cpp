#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,n,ans,flg,a[2000010],x[2000010],x2[2000010],ti[2000010];
vector<int> g[2000010];
int calc(int u)
{
	int tmp=max(0ll,-a[u]),tmp2=max(0ll,a[u]),tmp3=0;
	vector<int> b;
	for(int i:g[u])
	{
		if(x[i]>tmp)
		{
			b.push_back(x[i]-tmp);
		}
		if(x2[i]>tmp2)
		{
			b.push_back(x2[i]-tmp2);
		}
	}
	sort(b.begin(),b.end());
	tmp2=0;
	int sz=b.size();
	while(tmp3<sz)
	{
		while(tmp3<sz&&b[tmp3]<=tmp2)
		{
			tmp3++;
		}
		if(sz-tmp3<=2)
		{
			break;
		}
		tmp=b[sz-3];
		if(tmp<=tmp2)
		{
			break;
		}
		tmp2=tmp;
	}
	return tmp2;
}
void dfs(int u,int fa)
{
	for(int i:g[u])
	{
		if(i==fa)
		{
			continue;
		}
		dfs(i,u);
	}
	int tmp=calc(u);
	if(tmp>ti[u])
	{
		ti[u]=tmp;
		x[u]=max(0ll,-a[u])+ti[u];
		x2[u]=max(0ll,a[u])+ti[u];
	}
}
signed main() 
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
	cin>>t;
    while(t--) 
	{
        cin>>n;
        for(int i=1;i<=n;i++) 
		{
            cin>>a[i];
            g[i].clear();
            ti[i]=0;
            x[i]=max(0ll,-a[i]);
            x2[i]=max(0ll,a[i]);
        }
        for(int i=1;i<=n-1;i++)
		{
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        flg=1;
        while(flg)
		{
            flg=0;
            for(int i=1;i<=n;i++)
			{
                int tmp=calc(i);
                if(tmp>ti[i])
				{
                    ti[i]=tmp;
                    x[i]=max(0ll,-a[i])+ti[i];
                    x2[i]=max(0ll,a[i])+ti[i];
                    flg=1;
                }
            }
        }
        ans=0;
        for(int i=1;i<=n;i++)
		{
            ans+=llabs(a[i])+2*ti[i];
        }
        for(int i=1;i<=n;i++)
		{
            for(int j:g[i])
			{
                if(i<j)
				{
                    ans-=min(x[i],x[j])+min(x2[i],x2[j]);
                }
            }
        }
		cout<<ans<<"\n";
    }
    return 0;
}