#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+4;
int n,x,a[N],cr[N],p[N],q[N];
int sm,maxp,maxq,sz=0,cnt[66][66];
vector<int>dp[66][66];
vector<int>ans[N];
int getcore(int x,int i)
{
	while(x%2==0)x/=2,p[i]++;
	while(x%3==0)x/=3,q[i]++;
	return x;
}
bool getans(int c,bool f2,bool f3,int &x,int &y)
{//求2*x+3*y=c的一组解 
	x=0,y=0;
	if(f2&&f3)
	{
		if(c&1)x=c/2-1,y=1;
		else x=c/2;
	}
	else if(f2)
	{
		if(c%2!=0)return 0;
		x=c/2;
	}
	else if(f3)
	{
		if(c%3!=0)return 0;
		y=c/3;
	}
	if(x<0||y<0)return 0;
	return (2*x+3*y==c);
}
bool pd()
{
	for(int i=1;i<=n;++i)
		if(cr[i]!=sm)return 0;
	for(int i=1;i<=n;++i)
		if(p[i]>maxp||q[i]>maxq)return 0;
	return 1;
}
bool ok()
{
	for(int i=0;i<=maxp;++i)
	{
		for(int j=0;j<=maxq;++j)
		{
			int x,y;
			if(cnt[i][j]==0||(i==maxp&&j==maxq))continue;
			if(!getans(cnt[i][j],i<maxp,j<maxq,x,y))return 0;
			cnt[i+1][j]+=x;cnt[i][j+1]+=y;cnt[i][j]=0;
		}
	}
	return (cnt[maxp][maxq]==1);
}
void sol()
{
	memset(dp,0,sizeof dp);sz=0;
	cin>>n;sm=0,maxp=0,maxq=0;
	for(int i=1;i<=n;++i)
	{
		p[i]=q[i]=cr[i]=0;ans[i].clear();
		cin>>a[i],cr[i]=getcore(a[i],i);
		sm+=a[i];
	}
	while(sm%2==0)sm/=2,maxp++;
	while(sm%3==0)sm/=3,maxq++;
	if(!pd()){puts("No");return;}
	for(int i=0;i<=maxp;++i)
		for(int j=0;j<=maxq;++j)cnt[i][j]=0;
	for(int i=1;i<=n;++i)cnt[p[i]][q[i]]++;
	if(!ok()){puts("No");return;}
	for(int i=0;i<=maxp;++i)
		for(int j=0;j<=maxq;++j)dp[i][j].clear();
	for(int i=1;i<=n;++i)dp[p[i]][q[i]].push_back(i);
	for(int i=0;i<=maxp;++i)
	{
		for(int j=0;j<=maxq;++j)
		{
			int siz=dp[i][j].size();
			if(siz==0||(i==maxp&&j==maxq))continue;
			sort(dp[i][j].begin(),dp[i][j].end());
			int ps=0,x,y;getans(siz,i<maxp,j<maxq,x,y);
			for(int k=0;k<x;++k)
			{
				ans[++sz].push_back(dp[i][j][ps]);
				ans[sz].push_back(dp[i][j][ps+1]);
				dp[i+1][j].push_back(dp[i][j][ps]);
				ps+=2;
			}
			for(int k=0;k<y;++k)
			{
				ans[++sz].push_back(dp[i][j][ps]);
				ans[sz].push_back(dp[i][j][ps+1]);
				ans[sz].push_back(dp[i][j][ps+2]);
				dp[i][j+1].push_back(dp[i][j][ps]);
				ps+=3;
			}
		}
	}
	puts("Yes");
	cout<<sz<<"\n";
	for(int i=1;i<=sz;++i)
	{
		cout<<ans[i].size()<<' ';
		for(auto x:ans[i])cout<<x<<' ';
		cout<<"\n";
	}
	return;
}
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	cin.tie(0);cout.tie(0);
	int _;cin>>_;
	while(_--)sol();
	return 0;
}

