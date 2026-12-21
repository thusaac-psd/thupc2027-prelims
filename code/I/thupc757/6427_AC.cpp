#include <bits/stdc++.h>

using namespace std;

typedef __int128 ll;

ll xa,ya,xb,yb,xc,yc;
ll xu,yu,xv,yv,xt,yt;
bool check(ll cc)
{
	if(xu - xa != xv - xb || xu - xa != xt - xc)
		return false;
	if(yu - ya != yv - yb || yu - ya != yt - yc)
		return false;
	ll x1 = xc - xa,y1 = yc - ya;
	ll x2 = xb - xa,y2 = yb - ya;
	ll x3 = xu - xa,y3 = yu - ya;
	if((x3 * y1 - x1 * y3) % (x2 * y1 - x1 * y2))
		return false;
	ll numda = (x3 * y1 - x1 * y3) / (x2 * y1 - x1 * y2);
	ll miu;
	if(x1 == 0)
	{
		if((y3 - numda * y2) % y1)
			return false;
		miu = (y3 - numda * y2) / y1;
	}
	else
	{
		if((x3 - x2 * numda) % x1)
			return false;
		miu = (x3 - numda * x2) / x1;
	}
	ll cw = ((numda - miu) % 3 + 3) % 3;
	return cw == cc;
}
void read(ll& x)
{
	long long a;
	scanf("%lld",&a);
	x = a;
	return;
}
bool splaycheck(ll w)
{
	bool res = check(w);
	int dx = xc,dy = yc;
	xc = xb,yc = yb;
	xb = xa,yb = ya;
	xa = dx,ya = dy;
	return res;
}
int func(void)
{
	read(xa),read(ya),read(xb),read(yb),read(xc),read(yc);
	read(xu),read(yu),read(xv),read(yv),read(xt),read(yt);
	for(int w = 0;w < 3;w++)
	{
		if(splaycheck(w))
		{
			printf("Yes\n");
			return 0;
		}
	}
	xu = xt + xv - xu;
	yu = yt + yv - yu;
	for(int w = 0;w < 3;w++)
	{
		if(splaycheck(w))
		{
			printf("Yes\n");
			return 0;
		}
	}
	printf("No\n");
	return 0;
}
int main(void)
{
	ll T;
	read(T);
	while(T--)
		func();
	return 0;
}