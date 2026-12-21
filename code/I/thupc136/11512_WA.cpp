#include<bits/stdc++.h>
using namespace std;
#define int long long
struct node
{
	int x,y;
}a[3],b[3];
void kk(int i)
{
	int x=0,y=0;
	for(int j=0;j<3;j++)
	if(i==j)
	{
		x-=a[j].x;
		y-=a[j].y;
	}
	else
	{
		x+=a[j].x;
		y+=a[j].y;
	}
	a[i].x=x;a[i].y=y;
}
int fun2()
{
	for(int i=1;i<3;i++)
	if(a[i].x-b[i].x!=a[i-1].x-b[i-1].x||a[i].y-b[i].y!=a[i-1].y-b[i-1].y)
	return 0;
	return 1;
}
int max1(int a,int b,int c)
{
	return max(a,max(b,c));
}
int min1(int a,int b,int c)
{
	return min(a,min(b,c));
}
int max2(int a,int b,int c)
{
	if(a>b&&a>c)
	return max(b,c);
	if(b>a&&b>c)
	return max(a,c);
	if(c>a&&c>b)
	return max(a,b);
	return min(a,min(b,c));
}
void check()
{
	int t1x=max1(a[0].x,a[1].x,a[2].x)-min1(a[0].x,a[1].x,a[2].x);
	int t1y=max2(a[0].y,a[1].y,a[2].y)-min1(a[0].y,a[1].y,a[2].y);
	int t2x=max2(a[0].x,a[1].x,a[2].x)-min1(a[0].x,a[1].x,a[2].x);
	int t2y=max1(a[0].y,a[1].y,a[2].y)-min1(a[0].y,a[1].y,a[2].y);
	int d=t1x*t2y-t1y*t2x;
	int tx=b[0].x-a[0].x,ty=b[0].y-a[0].y;
	if((tx*t2y-ty*t2x)%d||(ty*t1x-tx*t1y)%d)//执行u次t1,v次t2,t1x*u+t2x*v=tx,t1y*u+t2y*v=ty 
	{
		cout<<"NO\n";
		return;
	}
	int c1=(tx*t2y-ty*t2x)/d,c2=(ty*t1x-tx*t1y)/d;
	if((c1-c2)%3==0)
	cout<<"YES\n";
	else
	cout<<"NO\n";
}
signed main()
{
	srand(time(0));
	int t;
	cin>>t;
	while(t--)
	{
		for(int i=0;i<3;i++)
		cin>>a[i].x>>a[i].y;
		for(int i=0;i<3;i++)
		cin>>b[i].x>>b[i].y;
		int flag=0;
		for(int i=1;i<=5000;i++)
		if(fun2()==1)
		{
			check();
			flag=1;
			break;
		}
		else
		kk(rand()%3);	
		if(flag==0)
		cout<<"NO\n";		
	}
}