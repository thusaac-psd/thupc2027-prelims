#include<bits/stdc++.h>
using namespace std;
#define se second
#define fi first
#define eb emplace_back
#define pb push_back
#define lowbit(x) (x&(-x))
#define popcount(x) __builtin_popcount(x)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
#define clr(a,n) memset(a,0,(n)<<2)
typedef long long ll;
constexpr int N=200005;
ll a[N],w,s;
set<int>f[55][67];
vector<vector<int> >ans;
int g[55][67],p[55][67],n,fl,m,k;
pair<int,int> calc(ll u)
{
	int c[2]={};
	while(u%2==0)
		u/=2,++c[0];
	while(u%3==0)
		u/=3,++c[1];
	if(u>1)
		fl=0;
	return {c[0],c[1]};
}
void op(const int i,const int j,const int op,int d)
{
	vector<int>c;
	while(d--)
	{
		c.clear();
		if(op==1)
		{
			for(int l=0;l<3;++l)
				c.pb(*f[i][j].begin()),f[i][j].erase(f[i][j].begin());
			ans.pb(c),f[i+1][j].insert(c.front());
		}
		else
		{
			for(int l=0;l<2;++l)
				c.pb(*f[i][j].begin()),f[i][j].erase(f[i][j].begin());
			ans.pb(c),f[i][j+1].insert(c.front());
		}
	}
}
void solve()
{
	ans.clear();
	cin>>n,w=s=0,fl=1;
	for(int i=1;i<=n;++i)
		cin>>a[i],w=__gcd(a[i],w),s+=a[i];
	s/=w;
	tie(k,m)=calc(s);
	for(int i=0;i<=m;clr(g[i],k+1),++i)
		for(int j=0;j<=k;++j)
			f[i][j].clear();
	for(int i=1;i<=n;++i)
	{
		a[i]/=w,s+=a[i];
		auto [u,v]=calc(a[i]);
		if(v>m||u>k)
			fl=0;
		++g[v][u],f[v][u].insert(i);
	}
	if(!fl)
	{
		cout<<"No\n";
		return;
	}
	ll u;
	for(int i=0;i<m;++i)
	{
		u=0;
		for(int j=k;j>=0;--j)
		{
			u<<=1;
			if(u>g[i][j])
				u-=g[i][j],g[i][j]=p[i][j]=0;
			else
			{
				g[i][j]-=u,g[i+1][j]+=(g[i][j]+2)/3;//,op(i,j,1,(g[i][j]+2)/3);
				p[i][j]=(g[i][j]+2)/3;
				u=(3-g[i][j]%3)%3;
			}
		}
		if(u)
		{
			cout<<"No\n";
			return;
		}
		for(int j=0;j<=k;++j)
			op(i,j,1,p[i][j]),op(i,j,0,f[i][j].size()>>1);
	}
	for(int j=0;j<k;++j)
		op(m,j,0,f[m][j].size()>>1);
	cout<<"Yes\n"<<ans.size()<<'\n';
	for(auto &p:ans)
	{
		cout<<p.size()<<' ';
		for(int i:p)
			cout<<i<<' ';
		cout<<'\n';
	}
}
int main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T;
	cin>>T;
	while(T--)
		solve();
	return 0;
}