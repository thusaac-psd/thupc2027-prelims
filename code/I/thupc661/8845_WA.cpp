#include <bits/stdc++.h>
using namespace std;
#define int long long
int x[4],y[4],u[4],v[4];
bool check(int x,int y,int xx,int yy,int xxx,int yyy)
{
	if((x-xx==u[1]-u[2]&&y-yy==v[1]-v[2])&&(xx-xxx==u[2]-u[3]&&yy-yyy==v[2]-v[3])&&(x-xxx==u[1]-u[3]&&y-yyy==v[1]-v[3]))
	{
		int disx=u[1]-x,disy=v[1]-y;
		/*x+=disx,y+=disy,xx+=disx,yy+=disy,xxx+=disx,yyy+=disy;
		if(x==u[1]&&xx==u[2]&&xxx==u[3]&&y==v[1]&&y==v[2]&&y==v[3])
		{
			return 1;
		}*/
		if(x==u[1]&&xx==u[2]&&xxx==u[3]&&y==v[1]&&yy==v[2]&&yyy==v[3])
		{
			return 1;
		}
		if(disx/(abs(x-xx)+abs(x-xxx))%2!=0&&disy/(abs(y-yy)+abs(y-yyy))%2!=0)
		{
			return 1;
		}
	}
	return 0;
}
int T;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--)
	{
		for(int i=1;i<=3;++i)	cin>>x[i]>>y[i];
		for(int i=1;i<=3;++i)	cin>>u[i]>>v[i];
		if(check(x[1],y[1],x[2],y[2],x[3],y[3]))
		{
			cout<<"Yes\n";
			continue;
		}
		if(check(x[1],y[1],x[2],y[2],x[1]+x[2]-x[3],y[1]+y[2]-y[3]))
		{
			cout<<"Yes\n";
			continue;
		}
		if(check(x[2]+x[3]-x[1],y[2]+y[3]-y[1],x[2],y[2],x[3],y[3]))
		{
			cout<<"Yes\n";
			continue;
		}
		if(check(x[1],y[1],x[1]+x[3]-x[2],y[1]+y[3]-y[2],x[3],y[3]))
		{
			cout<<"Yes\n";
			continue;
		}
		cout<<"No\n";
	}
	return 0;
	
}