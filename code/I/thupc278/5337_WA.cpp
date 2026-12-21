#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
bool chk(
	ll xa,ll ya,ll xb,ll yb,ll xc,ll yc,
	ll ua,ll va,ll ub,ll vb,ll uc,ll vc)
{
	if(xb-xa!=ub-ua) return 0;
	if(yb-ya!=vb-va) return 0;
	if(xc-xa!=uc-ua) return 0;
	if(yc-ya!=vc-va) return 0;
	ll u=ua-xa,v=va-ya;
	ll a=xb-xa,b=xc-xa;
	ll c=yb-ya,d=yc-ya;
	if((u*c-v*a)%(b*c-d*a)!=0) return 0;
	ll x,y=(u*c-v*a)/(b*c-d*a);
	if(a)
	{
		if((u-b*y)%a!=0) return 0;
		x=(u-b*y)/a;
	}
	else
	{
		if((v-d*y)%c!=0) return 0;
		x=(v-d*y)/c;
	}
	if((x%3+3)%3!=(y%3+3)%3) return 0;
	return 1;
}
int main()
{
	int tt;
	ll xa,ya,xb,yb,xc,yc;
	ll ua,va,ub,vb,uc,vc;
	scanf("%d",&tt);
	while(tt--)
	{
		scanf("%lld%lld%lld%lld%lld%lld",
		&xa,&ya,&xb,&yb,&xc,&yc);
		scanf("%lld%lld%lld%lld%lld%lld",
		&ua,&va,&ub,&vb,&uc,&vc);
		if(chk(xa,ya,xb,yb,xc,yc,
		ua,va,ub,vb,uc,vc))
			{puts("Yes");continue;}
		xa=xb+xc-xa;ya=yb+yc-ya;
		if(chk(xa,ya,xb,yb,xc,yc,
		ua,va,ub,vb,uc,vc))
			{puts("Yes");continue;}
		puts("No");
	}
	return 0;
}