#include <bits/stdc++.h>
using namespace std;
#define int long long
#define check(A,B,C,D,E,F) ok(A,B,C,D,E,F,a,b,aa,bb,aaa,bbb)
int x,y,xx,yy,xxx,yyy,a,b,aa,bb,aaa,bbb,secx,secy,thix,thiy;
bool ok(int x,int y,int xx,int yy,int xxx,int yyy,int a,int b,int aa,int bb,int aaa,int bbb)
{
	if(xx-x!=aa-a||yy-y!=bb-b||xxx-x!=aaa-a||yyy-y!=bbb-b)
	{
		return 0;
	}
	int det=secx*thiy-thix*secy;
	int Acol=(a-x)*thiy-thix*(b-y),Bcol=secx*(b-y)-(a-x)*secy;
	if(Acol%det!=0||Bcol%det!=0)
	{
		return 0;
	}
	else
	{
		return 1;
	}
}
void solve()
{
	cin>>x>>y>>xx>>yy>>xxx>>yyy>>a>>b>>aa>>bb>>aaa>>bbb;
	xx-=x;
	yy-=y;
	xxx-=x;
	yyy-=y;
	a-=x;
	b-=y;
	aa-=x;
	bb-=y;
	aaa-=x;
	bbb-=y;
	x=y=0;
	secx=xx*3;
	secy=yy*3;
	thix=xxx*3;
	thiy=yyy*3;
	if(check(0,0,xx,yy,xxx,yyy)||check(xx+xxx,yy+yyy,xx,yy,xxx,yyy)
		||check(xx+xxx,yy+yyy,xx,yy,xx+xx,yy+yy)||check(xx+xxx,yy+yyy,xx+xx+xxx,yy+yy+yyy,xx+xx,yy+yy)
		||check(xx+xx+xx,yy+yy+yy,xx+xx+xxx,yy+yy+yyy,xx+xx,yy+yy)
		||check(xx+xx+xx,yy+yy+yy,xx+xx+xxx,yy+yy+yyy,xx+xx+xx+xxx,yy+yy+yy+yyy)
		||check(xx+xxx,yy+yyy,xxx+xxx,yyy+yyy,xxx,yyy)||check(xx+xxx,yy+yyy,xxx+xxx,yyy+yyy,xx+xxx+xxx,yy+yyy+yyy)
		||check(xx+xxx,yy+yyy,xx+xx+xxx,yy+yy+yyy,xx+xxx+xxx,yy+yyy+yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+xx+xxx,yy+yy+yyy,xx+xxx+xxx,yy+yyy+yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+xx+xxx,yy+yy+yyy,xx+xx+xx+xxx,yy+yy+yy+yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+xx+xx+xxx+xxx,yy+yy+yy+yyy+yyy,xx+xx+xx+xxx,yy+yy+yy+yyy)
		||check(3*xxx,3*yyy,xxx+xxx,yyy+yyy,xx+xxx+xxx,yy+yyy+yyy)||check(3*xxx,3*yyy,xx+3*xxx,yy+3*yyy,xx+xxx+xxx,yy+yyy+yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+3*xxx,yy+3*yyy,xx+xxx+xxx,yy+yyy+yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+3*xxx,yy+3*yyy,xx+xx+3*xxx,yy+yy+3*yyy)
		||check(xx+xx+xxx+xxx,yy+yy+yyy+yyy,xx+xx+xx+xxx+xxx,yy+yy+yy+yyy+yyy,xx+xx+3*xxx,yy+yy+3*yyy)
		||check(3*xx+3*xxx,3*yy+3*yyy,xx+xx+xx+xxx+xxx,yy+yy+yy+yyy+yyy,xx+xx+3*xxx,yy+yy+3*yyy))
		{
		cout<<"Yes\n";
	}
	else
	{
		cout<<"No\n";
	}
}
signed main()
{
	int T;
	cin>>T;
	while(T--)
	{
		solve();
	}
	return 0;
}