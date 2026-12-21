#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline bool c(ll xa,ll ya,ll xb,ll yb,
ll ua,ll va,ll ub,ll vb)
	{return xb-xa==ub-ua&&yb-ya==vb-va;}
bool chk(
	ll xa,ll ya,ll xb,ll yb,ll xc,ll yc,
	ll ua,ll va,ll ub,ll vb,ll uc,ll vc)
{
	int val;
	if(c(xa,ya,xb,yb,ua,va,ub,vb)
	&&c(xa,ya,xc,yc,ua,va,uc,vc))
		val=0;
	else if(c(xa,ya,xb,yb,ub,vb,uc,vc)
	&&c(xa,ya,xc,yc,ub,vb,ua,va))
	{
		val=1;
		swap(ua,uc);swap(va,vc);
		swap(ua,ub);swap(va,vb);
	}
	else if(c(xa,ya,xb,yb,uc,vc,ua,va)
	&&c(xa,ya,xc,yc,uc,vc,ub,vb))
	{
		val=2;
		swap(ua,ub);swap(va,vb);
		swap(ua,uc);swap(va,vc);
	}
	else return 0;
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
	if((x%3+3)%3!=((y%3+3)%3+val)%3) return 0;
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