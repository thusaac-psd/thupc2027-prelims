#include <bits/stdc++.h>
using namespace std;
const int N=2e5+5;
#define ll long long
#define int long long
#define lll __int128
#define For(i,a,b) for(int i=(a);i<=(b);i++)
int read() { int x=0; scanf("%lld",&x); return x; }
struct _N
{
	int x,y;
	void read()
	{
		scanf("%lld%lld",&x,&y);
	}
	bool operator <(_N t)const
	{
		if(x^t.x) return x<t.x;
		return y<t.y;
	}
	_N operator -(_N t)const
	{
		return (_N){x-t.x,y-t.y};
	}
	bool operator !=(_N t)const
	{
		return x!=t.x||y!=t.y;
	}
};
_N fan(_N x,_N y,_N z)
{
	x.x=y.x+z.x-x.x;
	x.y=y.y+z.y-x.y;
	return x;
}
struct _M
{
	_N x,y,z;
	void read()
	{
		x.read(); y.read(); z.read();
	}
	void st()
	{
		if(y<x) swap(y,x);
		if(z<y) swap(z,y);
		if(z<x) swap(z,x);
	}
};
_M fan(_M x,int y)
{
	if(y==0) return _M{fan(x.x,x.y,x.z),x.y,x.z};
	if(y==1) return (_M){x.x,fan(x.y,x.x,x.z),x.z};
	return _M{x.x,x.y,fan(x.z,x.x,x.y)};
}
#define abs_(x) max(x,-(x))
bool chk2(_N x,_N y,_N z)
{
	lll a=x.x,b=y.x,c=x.y,d=y.y;
	lll dt=(lll)a*d-(lll)b*c;
	lll e=z.x,f=z.y;
	if((e*a-f*b)%dt) return 0;
	if((f*d-e*c)%dt) return 0;
	lll t1=abs_((e*a-f*b)/dt);
	lll t2=abs_((f*d-e*c)/dt);
	return (t1-t2)%3==0;
}
bool chk(_M a,_M b)
{
//	a.st(); b.st();
	if(a.y-a.x!=b.y-b.x) return 0;
	if(a.z-a.x!=b.z-b.x) return 0;
	return chk2(a.y-a.x,a.z-a.x,b.x-a.x);
}
int ans;
void dfs(_M a,_M b,int k)
{
	if((chk(a,b))) ans=1;
	if(ans) return;
	if(k==0)
	{
		return;
	}
	dfs(fan(a,0),b,k-1);
	dfs(fan(a,1),b,k-1);
	dfs(fan(a,2),b,k-1);
}
int work()
{
	ans=0;
	_M a,b;
	a.read(); b.read();
	dfs(a,b,3);
	return ans;
}

signed main()
{
	int T=read();
	while(T--) puts(work()?"Yes":"No");
	return 0;
}