#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define mpi make_pair
#define fi first
#define se second
#define lb(x) (x&-x)
using namespace std;
const double eps=1e-4;
const int maxn=2e6+10;
const int maxm=1e6+10;
const int INF=1e18;
const int mod=1e9+7;
int T;
pii p[4],q[4];
pii dist(pii d1,pii d2){return mpi(d1.fi-d2.fi,d1.se-d2.se);}
pii add(pii d1,pii d2){return mpi(d1.fi+d2.fi,d1.se+d2.se);}
int exgcd(__int128 &x,__int128 &y,int a,int b)
{
	if (!b)
	{
		x=1,y=0;
		return a;
	}
	int g=exgcd(y,x,b,a%b);
	y-=a/b*x;
	return g;
}
void solve()
{
	cin >> p[1].fi >> p[1].se >> p[2].fi >> p[2].se >> p[3].fi >> p[3].se;
	cin >> q[1].fi >> q[1].se >> q[2].fi >> q[2].se >> q[3].fi >> q[3].se;
	pii d=dist(p[2],q[2]),d1=add(dist(p[1],p[2]),dist(p[1],p[3])),d2=add(dist(p[3],p[2]),dist(p[3],p[1]));
//	cout << "d1: " << d1.fi << " " << d1.se << "\n";
//	cout << "d2: " << d2.fi << " " << d2.se << "\n";
//	cout << "d: " << d.fi << " " << d.se << "\n";
	__int128 x,y;
	int g=abs(exgcd(x,y,abs(d1.fi),abs(d2.fi)));
	if (d1.fi<0) x=-x;
	if (d2.fi<0) y=-y;
	if (d.fi%g){cout << "No\n";return;}
	__int128 f=d.se-(d1.se*x+d2.se*y)*(d.fi/g);
	__int128 k=-d1.se*(d2.fi/g)+d2.se*(d1.fi/g);
//	cout << x << " " << y << " " << d.se << " " << k << "\n";
	if (!(!k?f==0:f%k==0)){cout << "No\n";return;}
	if (dist(p[1],p[2])==dist(q[1],q[2])&&dist(p[1],p[3])==dist(q[1],q[3])){cout << "Yes\n";return;}
	if (dist(p[1],p[2])==dist(q[2],q[3])&&dist(p[1],p[3])==dist(q[1],q[3])){cout << "Yes\n";return;}
	if (dist(p[1],p[2])==dist(q[1],q[2])&&dist(p[1],p[3])==dist(q[3],q[2])){cout << "Yes\n";return;}
	if (dist(p[1],p[2])==dist(q[2],q[3])&&dist(p[1],p[3])==dist(q[2],q[1])){cout << "Yes\n";return;}
	if (dist(p[1],p[2])==dist(q[3],q[1])&&dist(p[1],p[3])==dist(q[3],q[2])){cout << "Yes\n";return;}
	if (dist(p[1],p[2])==dist(q[3],q[1])&&dist(p[1],p[3])==dist(q[2],q[1])){cout << "Yes\n";return;}
	cout << "No\n";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> T;
	while (T--) solve();
	return 0;
}
/*

6
0 0 1 0 0 1
1 1 2 1 1 2
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 1 1 0 2 0
0 0 1 0 0 1
2 -1 1 0 2 0
0 0 1 0 0 1
0 0 1 0 1 -1
0 0 1 0 0 1
1000000000 -1000000000 1000000001 -1000000000 1000000000 -999999999
*/