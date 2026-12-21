#include<bits/stdc++.h>
using namespace std;
#define N 2000005
#define lxl long long
namespace lzz
{
	lxl ans;
	int T,n; lxl a[N];
	basic_string<int>q[N];
	void init(int u,int fa,lxl hv)
	{
		a[u]+=hv,hv+=-a[u];
//		cout<<"##"<<u<<" "<<a[u]<<endl;
		for(int v:q[u])if(v^fa)init(v,u,hv);
	}
	pair<lxl,lxl>dfs(int u,int fa,lxl x,lxl y)
	{
		lxl ux=0,uy=0;
		for(int v:q[u])
		{
			if(v^fa)
			{
				pair<lxl,lxl>now=dfs(v,u,x+((a[u]>0)?a[u]:0),y+((a[u]<0)?-a[u]:0));
				ux=max(ux,now.first),uy=max(uy,now.second);
			}
		}
		x-=ux,y-=uy;
		lxl now=a[u];
		if(x<0)now+=x,ux+=x; if(y<0)now-=y,uy+=y;//必须由他提供 
//		cout<<"!!"<<u<<" "<<a[u]<<" "<<x<<" "<<" "<<y<<" "<<ux<<" "<<uy<<endl;
		if(now>0)
		{
			if(y>0)
			{
				lxl c=min(now,y);
				ans-=c,uy+=c;
			}
		}
		else
		{
			if(x>0)
			{
				lxl c=min(-now,x);
				ans-=c,ux+=c;
			}
		}return {ux,uy};
	}
	void clr()
	{
		for(int i=1;i<=n;i++)q[i].clear();
	}
	lxl ask(lxl x)
	{
		ans=2*abs(x); for(int i=1;i<=n;i++)ans+=abs(a[i]); 
//		cout<<"!!"<<ans<<endl;
		dfs(1,0,x,x);
		return ans;
	}
	int main()
	{
//		freopen("1.in","r",stdin);
		cin>>T;
		while(T--)
		{
			clr(),cin>>n;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=2,x,y;i<=n;i++)cin>>x>>y,q[x].push_back(y),q[y].push_back(x);
			init(1,0,0);
			int l=0,r=1e9; lxl res=0;
			while(l<=r)
			{
				int mid=(l+r)>>1;
				if(ask(mid)<=ask(mid+1))res=mid,r=mid-1; else res=mid+1,l=mid+1;
			}cout<<ask(res)<<'\n';
		}
		
		return 0;
	}
}
signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	return lzz::main();
}
/*
1
4
0 1 1 1
1 2
1 3
1 4

1
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4

1
3
2 -1 2
1 2
2 3
*/