#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned int
#define intt __int128
#define pbds __gnu_pbds
#define mpr make_pair
#define endl '\n'

inline int read()
{
	int x = 0,f = 1;
	char ch = getchar();
	while('0'>ch||ch>'9')
	{
		if(ch=='-')
		{
			f = -1;
		}
		ch = getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x = (x<<3) + (x<<1) + (ch ^ 48);
		ch = getchar();
	}
	return x * f;
}

const int inf = 1e18,N = 2e6 + 10;

int n,a[N];
vector<int> g[N];

inline void merge(pair<int,int> &vul,int x)
{
	auto &[u,v] = vul;
	if(x>u)
	{
		v = u,u = x;
	}
	else if(x>v)
	{
		v = x;
	}
}

inline pair<int,int> dfs(int u,int fa)
{
	pair<int,int> tmp = {max(0ll,-a[u]),max(0ll,-a[u])};
	for(auto v : g[u])
	{
		if(v==fa)
		{
			continue;
		}
		auto [x,y] = dfs(v,u);
		merge(tmp,x+max(0ll,a[v]-a[u])),merge(tmp,y+min(0ll,a[v]-a[u]));
	}
	return tmp;
}

signed main()
{
	cerr<<fixed<<setprecision(6);
	auto START = chrono::high_resolution_clock::now();
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int T = read();T;T--)
	{
		n = read();
		for(int i = 1;i<=n;i++)
		{
			a[i] = read();
		}
		for(int i = 1,u,v;i<n;i++)
		{
			u = read(),v = read();
			g[u].push_back(v),g[v].push_back(u);
		}
		auto [x,y] = dfs(1,0);
		cout<<a[1]+x+y<<endl;
		for(int i = 1;i<=n;i++)
		{
			g[i].clear();
		}
	}
	auto END = chrono::high_resolution_clock::now();
	chrono::duration<double> ELAPSED = END - START;
	cerr<<"Use Time: "<<ELAPSED.count()<<" seconds."<<endl;
	return 0;
}

