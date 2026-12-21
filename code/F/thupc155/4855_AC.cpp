#include<set>
#include<map>
#include<queue>
#include<vector>
#include<algorithm>
#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define ll long long
#define mp make_pair
#define pll pr<ll,ll>
#define pii pr<int,int>
#define piii pr<int,pii>
using namespace std;
ll gcd(ll a,ll b)
{
	return b?gcd(b,a%b):a;
}
ll a[300005];
ll p2[62],p3[40];
int c[62][40];
int lc[40];
vector<int> ah[62][40];
void sl()
{
	int n;
	cin>>n;
	for(int i=0;i<n;i++) cin>>a[i];
	ll gd=a[0];
	for(int i=1;i<n;i++) gd=gcd(gd,a[i]);
	ll s=0;
	for(int i=0;i<n;i++) a[i]/=gd,s+=a[i];
	int x=0,y=0;
	while(s%2==0) s/=2,x++;
	while(s%3==0) s/=3,y++;
	map<ll,pii> p;
	if(s>1)
	{
		cout<<"No\n";
		return;
	}
	vector<piii> ans;
	for(int i=0;i<=x;i++) for(int j=0;j<=y;j++) p[p2[i]*p3[j]]=mp(i,j),c[i][j]=0,ah[i][j].clear();
	for(int i=0;i<n;i++) if(p.find(a[i])==p.end())
	{
		cout<<"NO\n";
		return;
	}
	else
	{
		pii g=p[a[i]];
		c[g.f][g.s]++;
		ah[g.f][g.s].push_back(i+1);
	}
	int cd;
	for(int i=0;i<x;i++)
	{
		cd=0;
		for(int j=y;j>=0;j--)
		{
			lc[j]=cd;
			int g=min(cd,c[i][j]);
			cd-=g;
			c[i][j]-=g;
			c[i+1][j]+=c[i][j]/2;
			c[i][j]%=2;
			if(c[i][j]) cd++,c[i+1][j]++;
			cd*=3;
			if(cd>1e7)
			{
				cout<<"no\n";
				return;
			}
		}
		if(cd)
		{
			cout<<"nO\n";
			return;
		}
		for(int j=0;j<=y;j++)
		{
			for(int k=0;k<lc[j]/3;k++)
			{
				int u=ah[i][j].back();
				ah[i][j].pop_back();
				int v=ah[i][j].back();
				ah[i][j].pop_back();
				int w=ah[i][j].back();
				ah[i][j].pop_back();
				if(u>v) swap(u,v);
				if(v>w) swap(v,w);
				if(u>v) swap(u,v);
				ans.push_back(mp(u,mp(v,w)));
				ah[i][j+1].push_back(u);
			}
			assert(ah[i][j].size()%2==0);
			while(ah[i][j].size())
			{
				int u=ah[i][j].back();
				ah[i][j].pop_back();
				int v=ah[i][j].back();
				ah[i][j].pop_back();
				if(u>v) swap(u,v);
				ans.push_back(mp(u,mp(v,-1)));
				ah[i+1][j].push_back(u);
			}
		}
	}
		for(int j=0;j<y;j++)
		{
			while(ah[x][j].size())
			{
				int u=ah[x][j].back();
				ah[x][j].pop_back();
				int v=ah[x][j].back();
				ah[x][j].pop_back();
				int w=ah[x][j].back();
				ah[x][j].pop_back();
				if(u>v) swap(u,v);
				if(v>w) swap(v,w);
				if(u>v) swap(u,v);
				ans.push_back(mp(u,mp(v,w)));
				ah[x][j+1].push_back(u);
			}
		}
	cout<<"Yes\n";
	cout<<ans.size()<<'\n';
	for(piii i:ans) if(i.s.s==-1) cout<<"2 "<<i.f<<' '<<i.s.f<<'\n';
	else cout<<"3 "<<i.f<<' '<<i.s.f<<' '<<i.s.s<<'\n';
}
int main()
{
	p2[0]=1;
	p3[0]=1;
	for(int i=1;i<=60;i++) p2[i]=p2[i-1]*2;
	for(int i=1;i<=38;i++) p3[i]=p3[i-1]*3;
	ios_base::sync_with_stdio(0);
	int t;
	cin>>t;
	while(t--) sl();
	return 0;
}