#include<bits/stdc++.h>
#define pow power
#define ll long long
#define ull unsigned long long
using namespace std;
namespace FASTIO
{
	template<typename T>inline void read(T &x)
	{
		x=0;int f=1;
		char c=getchar();
		for(;!isdigit(c)&&c!=EOF;c=getchar()) if(c=='-') f=-1;
		for(;isdigit(c)&&c!=EOF;c=getchar()) x=(x<<3)+(x<<1)+(c^48);
		x=x*f;
	}
	inline void read(char &x){while(isspace(x=getchar()));}
	inline void read(string &x)
	{
		x.clear();
		char c=getchar();
		for(;isspace(c)&&c!=EOF;c=getchar());
		for(;!isspace(c)&&c!=EOF;c=getchar()) x.push_back(c);
	}
	inline void write(char x){putchar(x);}
	inline void writeln(string x){puts(x.data());}
	inline void writeln(const char x[]){puts(x);}
	inline void write(string x){for(int i=0;i<x.size();i++) putchar(x[i]);}
	template<typename T>inline void write(T x)
	{
		if(x==0)
		{
			putchar('0');
			return;
		}
		int len=0;
		int c[55];
		if(x<0) x=-x,putchar('-');
		while(x) c[len++]=x%10+'0',x/=10;
		while(len--) putchar(c[len]);
	}
	template<typename T>inline void writeln(T x)
	{
		write(x);
		putchar('\n');
	}
	template<typename T>inline void writesp(T x)
	{
		write(x);
		putchar(' ');
	}
}
using namespace FASTIO;
const int N=2e5+5,M=65;
int len;
ll a[N];
ll pw2[M],pw3[M];
int n,m;
int calc2(ll val){int c=0;while(val%2==0) val/=2,c++;return c;}
int calc3(ll val){int c=0;while(val%3==0) val/=3,c++;return c;}
vector<vector<int>> ans;
vector<int> pid[M][M];
void solve()
{
	read(len);
	for(int i=1;i<=len;i++) read(a[i]);
	ans.clear();
	ll mn=LONG_LONG_MAX;
	for(int i=1;i<=len;i++) mn=min(mn,a[i]/pw2[calc2(a[i])]/pw3[calc3(a[i])]);
	for(int i=1;i<=len;i++)
		if(a[i]%mn!=0){writeln("No");return ;}
		else a[i]/=mn;
	ll s=0;
	for(int i=1;i<=len;i++) s+=a[i];
	n=calc2(s);m=calc3(s);
	if(s!=pw2[n]*pw3[m]){writeln("No");return ;}
	for(int i=0;i<=n;i++)
		for(int j=0;j<=m;j++)
			pid[i][j].clear();
	for(int i=1;i<=len;i++)
	{
		int x=calc2(a[i]),y=calc3(a[i]);
		if(a[i]!=pw2[x]*pw3[y]){writeln("No");return ;}
		if(x>n||y>m){writeln("No");return ;}
		pid[x][y].push_back(i);
	}
	pid[n][m].push_back(0);
	// for(int i=0;i<=n;i++)
	// 	for(int j=0;j<=m;j++)
	// 		cout<<i<<" "<<j<<" "<<pid[i][j].size()<<endl;
	for(int i=0;i<=n;i++)
	{
		while(1)
		{
			int x=-1;
			int zd=-1;
			for(int j=m;j>=0;j--)
				if(!pid[i][j].empty()){zd=j;x=pid[i][j].back();pid[i][j].pop_back();break;}
			if(x==-1) break;
			ll nd=pw3[zd];
			set<pair<int,int>> usd;
			for(int j=m;j>=0;j--)
				while(!pid[i][j].empty()&&nd>=pw3[j])
				{
					nd-=pw3[j];
					usd.insert(make_pair(j,pid[i][j].back()));
					pid[i][j].pop_back();
				}
			if(nd){writeln("No");return ;}
			while(usd.size()!=1)
			{
				int k=usd.begin()->first;
				assert(usd.begin()->first==k);
				int u=usd.begin()->second;
				usd.erase(usd.begin());
				
				assert(usd.begin()->first==k);
				int v=usd.begin()->second;
				usd.erase(usd.begin());
				
				assert(usd.begin()->first==k);
				int w=usd.begin()->second;
				usd.erase(usd.begin());

				ans.push_back(vector<int>{3,u,v,w});
				usd.insert(make_pair(k+1,min({u,v,w})));
			}
			assert(usd.begin()->first==zd);
			if(x!=0&&usd.begin()->second!=0) ans.push_back(vector<int>{2,usd.begin()->second,x});
			pid[i+1][usd.begin()->first].push_back(min(usd.begin()->second,x));
		}
	}
	writeln("Yes");
	writeln(ans.size());
	for(auto v:ans)
	{
		for(int z:v) writesp(z);putchar('\n');
	}
}
int main()
{
	// freopen("tmp.in","r",stdin);
	// freopen("tmp.out","w",stdout);
	pw2[0]=1;
	for(int i=1;i<=60;i++) pw2[i]=pw2[i-1]*2;
	pw3[0]=1;
	for(int i=1;i<=60;i++) pw3[i]=pw3[i-1]*3;
	int T;
	read(T);
	while(T--) solve();
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
	return 0;
}