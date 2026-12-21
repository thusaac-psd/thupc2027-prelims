#include<bits/stdc++.h>
#define db long double
#define ll long long
using namespace std;
ll px,py,qx,qy,a,b,aa,bb,aaa,bbb,c,d,cc,dd,ccc,ddd,tx,ty;
bool flag;
void cng(ll &x,ll &y)
{
	tx=x-a,ty=y-b;
//	cout<<x<<' '<<y<<' '<<px<<' '<<py<<endl;
	if((x*qy-y*qx)%(px*qy-qx*py)!=0)flag=false;
	if((px*y-py*x)%(px*qy-qx*py)!=0)flag=false;
	x=(x*qy-y*qx)/(px*qy-qx*py);
	y=(px*y-py*x)/(px*qy-qx*py);
	return;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t;
	cin>>t;
	while(t--)
	{
		flag=true;
		cin>>a>>b>>aa>>bb>>aaa>>bbb;
		cin>>c>>d>>cc>>dd>>ccc>>ddd;
		px=aa-a,py=bb-b;
		qx=aaa-aa,qy=bbb-bb;
//		cng(a,b),cng(aa,bb),cng(aaa,bbb);
		cng(c,d),cng(cc,dd),cng(ccc,ddd);
//		cout<<a<<' '<<b<<' '<<aa<<' '<<bb<<' '<<aaa<<' '<<bbb<<endl;
//		cout<<c<<' '<<d<<' '<<cc<<' '<<dd<<' '<<ccc<<' '<<ddd<<endl;
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		flag=false;
		if(cc-c==1&&dd-d==0&&ccc-c==1&&ddd-d==1)flag=true;
		if(cc-c==-1&&dd-d==-1&&ccc-c==-1&&ddd-d==0)flag=true;
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		if((c+d)%3!=0)flag=false;
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
	}
	return 0;
}
/*1
0 0 2 0 1 1
6 2
5 1
4 2*/