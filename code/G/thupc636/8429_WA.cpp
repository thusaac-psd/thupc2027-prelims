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
const int N=3e5+5;
set<pair<int,int>> to[N],fr[N];
ll ans;
int s;
int len;
int t[N];
int n,m;
bool fl[N];
bool alv[N];
int mxval[N];
vector<int> zdval;
int main()
{
	// freopen("tmp.in","r",stdin);
	// freopen("tmp.out","w",stdout);
	read(n);read(m);
	for(int i=1;i<=n;i++) alv[i]=1;
	for(int i=1;i<=m;i++)
	{
		int u,v,w;
		read(u);read(v);read(w);
		ans+=w;
		to[u].insert(make_pair(v,w));
		fr[v].insert(make_pair(u,w));
	}
	read(s);read(len);
	for(int i=1;i<=len;i++) read(t[i]);
	for(int i=1;i<=len;i++) fl[t[i]]=1;
	queue<int> q;
	for(int i=1;i<=n;i++)
		if(alv[i]&&fr[i].size()==0&&i!=s)
			q.push(i);
	while(!q.empty())
	{
		int u=q.front();q.pop();
		alv[u]=0;
		for(auto v:to[u])
		{
			fr[v.first].erase(make_pair(u,v.second));
			if(fr[v.first].size()==0&&v.first!=s)
				q.push(v.first);
			ans-=v.second;
		}
		to[u].clear();
	}
	for(int i=1;i<=n;i++)
		if(alv[i]&&to[i].size()==0&&!fl[i])
			q.push(i);
	while(!q.empty())
	{
		int u=q.front();q.pop();
		alv[u]=0;
		for(auto v:fr[u])
		{
			to[v.first].erase(make_pair(u,v.second));
			if(to[v.first].size()==0&&!fl[v.first])
				q.push(v.first);
			ans-=v.second;
		}
		fr[u].clear();
	}
	for(int i=1;i<=n;i++)
		for(auto v:to[i])
			mxval[i]=max(mxval[i],v.second);
	for(int i=1;i<=n;i++)
		if(alv[i])
			ans-=mxval[i],zdval.push_back(mxval[i]);
	int cnt=0;
	for(int i=1;i<=len;i++)
		if(alv[t[i]])
			++cnt;
	sort(zdval.begin(),zdval.end());
	for(int i=0;i<cnt;i++) ans+=zdval[i];
	writeln(ans);
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
	return 0;
}