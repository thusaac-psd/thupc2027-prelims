#include<bits/stdc++.h>
#define int long long
using namespace std;
int T,i,x[4],y[4],a[4],b[4],x1,x2,y_1,y_2,d;
bool find(int x,int y)
{
	int i;
	for(i=1;i<=3;i++)
		if(a[i]==x&&b[i]==y)return 1;
	return 0;
}
bool check()
{
	int i,u,v,xx,yy;
	for(i=1;i<=3;i++)
	{
		xx=a[i]-x[1];yy=b[i]-y[1];
		u=xx*y_2-yy*x2;v=x1*yy-y_1*xx;
		if(u%d||v%d)return 0;
		u/=d;v/=d;
		if((u%3-v%3+6)%3!=i-1)return 0;
	}
	for(i=1;i<=3;i++)
	{
		if(find(a[i]+x1,b[i]+y_1)&&find(a[i]+x2,b[i]+y_2))return 1;
		if(find(a[i]-x1,b[i]-y_1)&&find(a[i]-x2,b[i]-y_2))return 1;
	}
	return 0;
}
signed main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>T;
	while(T--)
	{
		for(i=1;i<=3;i++)cin>>x[i]>>y[i];
		for(i=1;i<=3;i++)cin>>a[i]>>b[i];
		x1=x[2]-x[1];y_1=y[2]-y[1];
		x2=x[3]-x[1];y_2=y[3]-y[1];
		d=x1*y_2-y_1*x2;
		if(check())cout<<"YES\n";
		else cout<<"NO\n";
	}
} 