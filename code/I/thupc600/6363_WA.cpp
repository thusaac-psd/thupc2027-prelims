#include <bits/stdc++.h>
#define int long long
#define fir first
#define sec second
#define check() (a.fir-d.fir==b.fir-e.fir&&a.fir-d.fir==c.fir-f.fir)&&(a.sec-d.sec==b.sec-e.sec&&a.sec-d.sec==c.sec-f.sec)
using namespace std;
int t;
void solve(int a,int b,int c,int d,int w,int z)
{
	int x=b*w-a*z,y=b*c-a*d,xx=d*w-c*z;
	if(!y) assert(0);
	if(abs(x)%abs(y)!=0||abs(xx)%abs(y)!=0){cout<<"No\n";return;}
	x=x/y,y=xx/(-y);
	if(abs(x-y)%3==0) cout<<"Yes\n";
	else cout<<"No\n";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--)
	{
		pair<int,int>a,b,c,d,e,f;
		cin>>a.fir>>a.sec;
		cin>>b.fir>>b.sec;
		cin>>c.fir>>c.sec;
		cin>>d.fir>>d.sec;
		cin>>e.fir>>e.sec;
		cin>>f.fir>>f.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		a.fir=b.fir+c.fir-a.fir;
		a.sec=b.sec+c.sec-a.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		b.fir=a.fir+c.fir-b.fir;
		b.sec=a.sec+c.sec-b.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		c.fir=a.fir+b.fir-c.fir;
		c.sec=a.sec+b.sec-c.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		a.fir=b.fir+c.fir-a.fir;
		a.sec=b.sec+c.sec-a.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		b.fir=a.fir+c.fir-b.fir;
		b.sec=a.sec+c.sec-b.sec;
		if(check())
		{
			solve(b.fir-a.fir,b.sec-a.sec,c.fir-a.fir,c.sec-a.sec,d.fir-a.fir,d.sec-a.sec);continue;
		}
		cout<<"No\n";
	}
	return 0;
}