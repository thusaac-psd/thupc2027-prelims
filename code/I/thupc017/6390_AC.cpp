#include<bits/stdc++.h>
#define int long long
#define i128 __int128
#pragma GCC optimize("Ofast")
using namespace std;
int a,b,c,d,e,f,g,h,i,j,k,l;
void gao1(int &a,int &b,int &c,int &d,int &e,int &f)
{
	a=c+e-a,b=d+f-b;
}
void gao2(int &a,int &b,int &c,int &d,int &e,int &f)
{
	c=a+e-c,d=b+f-d;
}
void gao3(int &a,int &b,int &c,int &d,int &e,int &f)
{
	e=a+c-e,f=b+d-f;
}
bool check()
{
	if(g-a!=i-c||g-a!=k-e||h-b!=j-d||h-b!=l-f)
		return 0;
	int dx=g-a,dy=h-b;
	i128 pa=a+c-2*e,pb=3*(e-c),pc=-dx;
	i128 qa=b+d-2*f,qb=3*(f-d),qc=-dy;
	i128 x=(pb*qc-pc*qb)/(pa*qb-pb*qa),y=(pa*qc-pc*qa)/(pb*qa-pa*qb);
	return (pa*x+pb*y+pc==0)&&(qa*x+qb*y+qc==0);
}
void test()
{
	cin>>a>>b>>c>>d>>e>>f>>g>>h>>i>>j>>k>>l;
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	gao2(a,b,c,d,e,f);
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	gao1(a,b,c,d,e,f);
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	gao3(a,b,c,d,e,f);
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	gao1(a,b,c,d,e,f);
	gao3(a,b,c,d,e,f);
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	gao1(a,b,c,d,e,f);
	if(check())
	{
		cout<<"Yes\n";
		return;
	}
	cout<<"No\n";
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	for(int i=1;i<=t;i++)
		test();
}