#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace fastIO
{
    int in()
    {
        int k=0,f=1;
        char c=getchar();
        while(c<'0'||c>'9')
        {
            if(c=='-')f=-1;
            c=getchar();
        }
        while(c>='0'&&c<='9')k=k*10+c-'0',c=getchar();
        return k*f;
    }
    void out(int x)
    {
        if(x<0)putchar('-'),x=-x;
        if(x<10)putchar(x+'0');
        else out(x/10),putchar(x%10+'0');
    }
    void fast()
    {
	    ios::sync_with_stdio(false);
	    cin.tie(0);
	    cout.tie(0);
    }
    void input()
    {
	    freopen(".in","r",stdin);
	    freopen(".out","w",stdout);
    }
};
vector<int> g[2008617];
int a[2008617];
int fa[2008617];
vector<int> ord;
void solve()
{
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		g[i].clear();
	}
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	ord.clear();
	ord.push_back(1);
	fa[1]=0;
	for(int i=0;i<n;i++)
	{
		int u=ord[i];
		for(int v:g[u])
		{
			if(v==fa[u])continue;
			fa[v]=u;
			ord.push_back(v);
		}
	}
	int ans=0;
	for(int i=n-1;i>=0;i--)
	{
		int u=ord[i];
		int mpos=0,mneg=0;
		for(int v:g[u])
		{
			if(v!=fa[u])
			{
				if(a[v]>0)mpos=max(mpos,a[v]);
				else if(a[v]<0)mneg=max(mneg,-a[v]);
			}
		}
		if(a[u]>0)
		{
			ans+=max(0ll,a[u]-mpos);
			a[u]=max(a[u],mpos);
		}
		else if(a[u]<0)
		{
			ans+=max(0ll,-a[u]-mneg);
			a[u]=-max(-a[u],mneg);
		}
		else
		{
			if(mpos>=mneg)a[u]=mpos;
			else a[u]=-mneg;
		}
	}
	ans+=abs(a[1]);
	cout<<ans<<'\n';
}
signed main()
{
	int T;
	cin>>T;
	while(T--)
	{
		solve();
	}
	return 0;
}
