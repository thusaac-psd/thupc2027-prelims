#include<cstdio>
#include<array>
#include<vector>
#include<set>
#include<map>
#define F(i,l,r) for(int i=(l),i##_end=(r);i<i##_end;++i)
using namespace std;
typedef long long ll;
constexpr int N=2e5+5,M=105;
int n,m2,m3,de[M];
ll a[N],b;
int c[M][M];
set<int> e[M][M];
vector<array<int,3>> o;
map<ll,pair<int,int>> pos;
bool solve()
{
	scanf("%d",&n);
	b=0;m2=0;m3=0;
	F(i,0,n)scanf("%lld",&a[i]),b+=a[i];
	F(i,0,n-1)
	{
		if(b%2)break;
		b/=2;++m2;
	}
	F(i,0,n-1)
	{
		if(b%3)break;
		b/=3;++m3;
	}
	pos.clear();
	ll bi=b;
	F(i,0,m2+1)
	{
		ll bj=bi;
		F(j,0,m3+1)
		{
			pos[bj]={i,j};
			c[i][j]=0;
			e[i][j].clear();
			bj*=3;
		}
		bi*=2;
	}
	F(i,0,n)
	{
		if(!pos.count(a[i]))return false;
		const auto &[x,y]=pos[a[i]];
		++c[x][y];
		e[x][y].emplace(i);
	}
	o.clear();
	F(i,0,m2)
	{
		int ld=0;
		for(int j=m3;~j;--j)
		{
			de[j]=ld;
			int x=c[i][j]-3*ld;
			ld=max((x+1)&-2,0)-x;
			if(ld>n)return false;
		}
		if(ld)return false;
		F(j,0,m3+1)
		{
			while(de[j])
			{
				if(c[i][j]<3)return false;
				--de[j];
				c[i][j]-=3;
				c[i][j+1]+=1;
				int i0=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
				int i1=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
				int i2=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
				o.push_back({i0,i1,i2});
				e[i][j+1].emplace(i0);
			}
			while(c[i][j])
			{
				c[i][j]-=2;
				c[i+1][j]+=1;
				int i0=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
				int i1=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
				o.push_back({i0,i1,-1});
				e[i+1][j].emplace(i0);
			}
		}
	}
	int i=m2;
	F(j,0,m3)
	{
		if(c[i][j]%3)return false;
		while(c[i][j])
		{
			c[i][j]-=3;
			c[i][j+1]+=1;
			int i0=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
			int i1=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
			int i2=*e[i][j].begin();e[i][j].erase(e[i][j].begin());
			o.push_back({i0,i1,i2});
			e[i][j+1].emplace(i0);
		}
	}
	return true;
}
int main()
{
	int tt;
	scanf("%d",&tt);
	while(tt--)
	{
		if(solve())
		{
			puts("Yes");
			printf("%d\n",(int)o.size());
			for(array<int,3> i:o)
			{
				if(~i[2])printf("3 %d %d %d\n",i[0]+1,i[1]+1,i[2]+1);
				else printf("2 %d %d\n",i[0]+1,i[1]+1);
			}
		}
		else puts("No");
	}
	return 0;
}
