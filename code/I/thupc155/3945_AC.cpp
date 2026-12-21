#include <bits/stdc++.h>
#define rep(i,n) for(int i=0,del##i##verme=int(n);i<del##i##verme;++i)
#define rep1(i,n) for(int i=1,parano##i##a=int(n);i<=parano##i##a;++i)
#define per(i,n) for(int i=int(n)-1;i>=0;--i)
#define per1(i,n) for(int i=int(n);i>=1;--i)
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define y0 LingLuo
#define y1 VividCycle
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
using namespace std;
const ll mod1=998244353;
const ll mod2=1000000007;
unsigned time_related_rand()
{
	return unsigned(std::chrono::steady_clock::now().time_since_epoch().count());
}
int t;
ll x1,y1,x2,y2,x3,y3;
ll u1,v1,u2,v2,u3,v3;
ll p1,q1,p2,q2,p3,q3;
bool solve(ll u,ll v,ll&p,ll&q)
{
	ll z=x3*y2-x2*y3;
	ll P=x3*v-y3*u,Q=u*y2-v*x2;
	if(P%z!=0||Q%z!=0) return false;
	p=P/z;q=Q/z;
	return true;
}
void Q()
{
	cin>>x1>>y1>>x2>>y2>>x3>>y3;cin>>u1>>v1>>u2>>v2>>u3>>v3;
	x2-=x1;y2-=y1;x3-=x1;y3-=y1;
	u1-=x1;v1-=y1;u2-=x1;v2-=y1;u3-=x1;v3-=y1;
	if(!solve(u1,v1,p1,q1)||!solve(u2,v2,p2,q2)||!solve(u3,v3,p3,q3))
	{
		cout<<"No\n";return ;
	}
	if((p1+q1*2)%3==0&&(p2+q2*2-1)%3==0&&(p3+q3*2-2)%3==0)
	{
		if(max(p1,max(p2,p3))-min(p1,min(p2,p3))==1&&max(q1,max(q2,q3))-min(q1,min(q2,q3))==1)
		{
			cout<<"Yes\n";return ;
		}
		else
		{
			cout<<"No\n";return ;
		}
	}
	else
	{
		cout<<"No\n";return ;
	}
}
int main()
{
	ios_base::sync_with_stdio(false);cin.tie(0);
	cin>>t;while(t--)Q();
	return 0;
}
/* things to check
1.  int overflow or long long memory need
2.  recursion/array/binary search/dp/loop bounds
3.  precision
4.  special cases(n=1,bounds)
5.  delete debug statements
6.  initialize(especially multi-tests)
7.  = or == , n or m ,++ or -- , i or j , > or >= , < or <=
8.  keep it simple and stupid
9.  do not delete, use // instead
10. operator priority
11. is there anything extra to output?
12. ...
*/

/* something to think about
1. greedy? dp? searching? dp with matrix/ segment tree? binary search?
2. If contains "not", why not ?????? or few affect?
*/
