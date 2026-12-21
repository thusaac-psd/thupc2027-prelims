#include <bits/stdc++.h>
#define int __int128
using namespace std;
const int inf = 2e36;
int a[10],b[10];
inline int read()
{
	long long x;cin>>x;return x;
}
inline void solve()
{
	for(int i = 1;i<=6;i++) a[i] = read(),b[i] = read();
	int dx1 = a[2]-a[1],dx2 = a[3]-a[1];
	int dy1 = b[2]-b[1],dy2 = b[3]-b[1];
	bool fl = 1;
	for(int i = 4;i<=6;i++)
	{
		int x = a[i]-a[1],y = b[i]-b[1];
		int n = x*dy2-y*dx2,m = y*dx1-x*dy1;
		if(n%(dx1*dy2-dy1*dx2)) return cout<<"No\n",void();
		if(m%(dx1*dy2-dy1*dx2)) return cout<<"No\n",void();
		a[i] = n/(dx1*dy2-dy1*dx2);
		b[i] = m/(dx1*dy2-dy1*dx2);
		if(((a[i]-b[i])%3+3)%3!=i-4) return cout<<"No\n",void();
	}
	int mn,mx;
	mn = inf,mx = -inf;
	for(int i = 4;i<=6;i++)
	{
		int v = a[i];
		mn = min(mn,v),mx = max(mx,v);
	}
	if(mx!=mn+1) return cout<<"No\n",void();
	mn = inf,mx = -inf;
	for(int i = 4;i<=6;i++)
	{
		int v = b[i];
		mn = min(mn,v),mx = max(mx,v);
	}
	if(mx!=mn+1) return cout<<"No\n",void();
	mn = inf,mx = -inf;
	for(int i = 4;i<=6;i++)
	{
		int v = a[i]+b[i];
		mn = min(mn,v),mx = max(mx,v);
	}
	if(mx!=mn+1) return cout<<"No\n",void();
	cout<<"Yes\n";
}
signed main()
{
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int T;T = read();
	while(T--) solve();
	return 0;
}
