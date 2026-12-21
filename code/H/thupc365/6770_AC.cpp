#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=2e6+10,mod=998244353;
int t;
int n,m,p,q;
int a[N],b[N];
int fact[N+10],ni[N+10];
char s[N];
int c[N];
vector<int> e[N];

int fa[N];
int ad[N],dl[N];
int ans=0;
vector<int> upd;
//斜率+1
void dfs(int x)
{
	ad[x]=dl[x]=0;
	for(int i:e[x])
	{
		if(i==fa[x]) continue;
		fa[i]=x;
		dfs(i);
		ad[x]=max(ad[x],ad[i]);
		dl[x]=max(dl[x],dl[i]);
	}
	if(a[x]>0)
	{
		ad[x]=max(ad[x],dl[x]+a[x]);
		dl[x]=max(dl[x],ad[x]-a[x]);
	}
	else
	{
		dl[x]=max(dl[x],ad[x]-a[x]);
		ad[x]=max(ad[x],dl[x]+a[x]);
	}
}

int ad1[N],dl1[N];
void dfs1(int x)
{
	int mxa=ad1[x],sxa=0;
	int mxd=dl1[x],sxd=0;
	for(int i:e[x])
	{
		if(i==fa[x]) continue;
		if(ad[i]>mxa) sxa=mxa,mxa=ad[i];
		else if(ad[i]>sxa) sxa=ad[i];
		if(dl[i]>mxd) sxd=mxd,mxd=dl[i];
		else if(dl[i]>sxd) sxd=dl[i];
	}
	ans=min(ans,max(ad[x],ad1[x])+max(dl[x],dl1[x]));
	int mxxa=mxa,mxxd=mxd;
//	cerr<<x<<"  "<<mxxa<<" "<<mxxd<<"\n";
	if(a[x]>0)
	{
		mxxa=max(mxxa,mxxd+a[x]);
		mxxd=max(mxxd,mxxa-a[x]);
	}
	else
	{
		mxxd=max(mxxd,mxxa-a[x]);
		mxxa=max(mxxa,mxxd+a[x]);
	}
	ans=min(ans,mxxa+mxxd);
	for(int i:e[x])
	{
		if(i==fa[x]) continue;
		int p=mxa==ad[i]?sxa:mxa,q=mxd==dl[i]?sxd:mxd;
		ad1[i]=p,dl1[i]=q;
		if(a[x]>0)
		{
			ad1[i]=max(ad1[i],dl1[i]+a[x]);
			dl1[i]=max(dl1[i],ad1[i]-a[x]);
		}
		else
		{
			dl1[i]=max(dl1[i],ad1[i]-a[x]);
			ad1[i]=max(ad1[i],dl1[i]+a[x]);
		}
		dfs1(i);
	}
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0); 
	cin>>t;
	while(t--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			cin>>a[i];
		}
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			e[x].push_back(y),e[y].push_back(x);
		}
		ans=1e18;
//		for(int i=1;i<=n;i++)
//		{
//			fa[i]=0;
//			dfs(i);
//			ans=min(ans,ad[i]+dl[i]);
//		}
		dfs(1);
		dfs1(1);
		cout<<ans<<"\n";
	}
}
/*
思路：
连通块两两有交 =>必然包含某一个点x
枚举x，从下往上做——负的，正的取最大，然后调整。
直接 O(n^2)，换根O(n)！ 
*/