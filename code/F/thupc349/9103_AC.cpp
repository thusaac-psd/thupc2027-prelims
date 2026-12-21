#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5+5;
int c[105][105],a[N];
struct P{int t,d,x,y;}stk[1000005];
vector<int>g[105][105];
bool operator<(P a,P b)
{
	if(a.x!=b.x)return a.x<b.x;
	return a.y<b.y;
}
void solve()
{
	int n;cin>>n;
	int s=0;
	for(int i=1;i<=n;i++)cin>>a[i],s+=a[i];
	memset(c,0,sizeof(c));
	for(int i=0;i<=100;i++)for(int j=0;j<=100;j++)g[i][j].clear();
	for(int i=1;i<=n;i++)
	{
		int t=s/a[i];
		int x=0,y=0;
		while(t%2==0)x++,t/=2;
		while(t%3==0)y++,t/=3;
		if(t>1)
		{
			puts("No");
			return;
		}
		c[x][y]++;
		g[x][y].push_back(i);
	}
	int cnt=0;
	c[0][0]=-1;
	for(int i=0,pw=1;i<=100,pw<=1e18;i++,pw*=2)
	{
		int j=0;
		while(pw*3<=1e18)pw*=3,j++;
		for(;~j;j--)
		{
			if(c[i][j]<0)
			{
				c[i+1][j]+=2*c[i][j];
				stk[++cnt]={2,-c[i][j],i+1,j};
				c[i][j]=0;
			}
			int x=(3-c[i][j]%3)%3;
			if(x)
			{
				c[i+1][j]-=2*x;
				c[i][j]+=x;
				stk[++cnt]={2,x,i+1,j};
			}
			if(j)pw/=3;
			if(!j&&c[i][j])
			{
				puts("No");
				return;
			}
			if(!c[i][j])continue;
			c[i][j-1]+=c[i][j]/3;
			stk[++cnt]={3,c[i][j]/3,i,j};
			c[i][j]=0;
		}
	}
	for(int i=0;i<=100;i++)for(int j=0;j<=100;j++)
	{
		if(c[i][j])
		{
			puts("No");
			return;
		}
	}
	puts("Yes");
	sort(stk+1,stk+cnt+1);
	s=0;
	for(int i=1;i<=cnt;i++)s+=stk[i].d;
	printf("%lld\n",s);
	for(int i=cnt;i;i--)
	{
		int x=stk[i].x,y=stk[i].y;
		for(int j=0;j<stk[i].d;j++)
		{
			printf("%lld ",stk[i].t);
			vector<int>vec;
			for(int k=0;k<stk[i].t;k++)
			{
				int id=g[x][y].back();
				g[x][y].pop_back();
				vec.push_back(id);
			}
			sort(vec.begin(),vec.end());
			for(int id:vec)printf("%lld ",id);
			puts("");
			if(stk[i].t==2)g[x-1][y].push_back(vec[0]);
			else g[x][y-1].push_back(vec[0]);
		}
	}
}
signed main()
{
	cin.tie(0)->sync_with_stdio(0);
	int T;cin>>T;
	while(T--)solve();
}
