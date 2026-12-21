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
	for(int i:e[x])
	{
		if(i==fa[x]) continue;
		fa[i]=x;
		dfs(i);
	}
	ans=ans+abs(a[x]);
	int xl=2;
	upd.clear();
	for(int i:e[x])
	{
		if(i==fa[x]) continue;
		if(a[x]<0) swap(ad[i],dl[i]);
		ans=ans-min(abs(a[x]),dl[i]);
//		cerr<<a[x]<<"  "<<ad[i]<<" "<<dl[i]<<"\n";
		if(dl[i]>a[x])
		{
			xl--;
			upd.push_back(dl[i]);
		}
		//del -> 和ax同向，至少ax个
		xl--;
		upd.push_back(ad[i]);
		//add -> 不同向 
	}
	sort(upd.begin(),upd.end());
	int pr=0;
	if(xl<0)
	{
		for(int i:upd)
		{
			int cur=i;
			ans+=xl*(cur-pr);
//			cerr<<xl<<"    "<<cur-pr<<"\n";
			pr=cur;
			xl++;
			if(xl>0) break;
		}
	}
	ad[x]=dl[x]=pr;
	if(a[x]<0) ad[x]+=abs(a[x]);
	else dl[x]+=abs(a[x]);
//	cerr<<x<<" "<<pr<<" "<<a[x]<<" "<<ad[x]<<" "<<dl[x]<<"\n";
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
		ans=0;
		dfs(1);
		cout<<ans<<"\n";
	}
}
/*
思路：
设最优状态是 x 个加，y个减。
然后维护斜率，取斜率=0的位置。 
*/