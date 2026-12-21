#include<bits/stdc++.h>
#define db long double
#define ll long long
using namespace std;
ll ox,oy,px,py,qx,qy,a,b,aa,bb,aaa,bbb,c,d,cc,dd,ccc,ddd,tx,ty;
bool flag;
void cng(ll &x,ll &y)
{
	tx=x-ox,ty=y-oy;
//	cout<<tx<<' '<<ty<<' ';
//	cout<<x<<' '<<y<<' '<<px<<' '<<py<<endl;
	if((tx*qy-ty*qx)%(px*qy-qx*py)!=0)flag=false;
	if((px*ty-py*tx)%(px*qy-qx*py)!=0)flag=false;
	x=(tx*qy-ty*qx)/(px*qy-qx*py);
	y=(px*ty-py*tx)/(px*qy-qx*py);
//	cout<<x<<' '<<y<<endl; 
	return;
}
ll e,f,g,h;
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
		ox=a,oy=b;
//		cout<<px<<' '<<py<<' '<<qx<<' '<<qy<<endl;
		cng(a,b),cng(aa,bb),cng(aaa,bbb);
		cng(c,d),cng(cc,dd),cng(ccc,ddd);
//		cout<<a<<' '<<b<<' '<<aa<<' '<<bb<<' '<<aaa<<' '<<bbb<<endl;
//		cout<<c<<' '<<d<<' '<<cc<<' '<<dd<<' '<<ccc<<' '<<ddd<<endl;
		if(!flag)
		{
			cout<<"No\n";
			continue;
		}
		flag=false;
		e=cc-c,f=dd-d,g=ccc-c,h=ddd-d;
		if(e==1&&f==0&&g==1&&h==1)flag=true;
		if(e==0&&f==1&&g==1&&h==1)flag=true;
		if(e==0&&f==1&&g==-1&&h==0)flag=true;
		if(e==-1&&f==-1&&g==-1&&h==0)flag=true;
		if(e==-1&&f==-1&&g==0&&h==-1)flag=true;
		if(e==1&&f==0&&g==0&&h==-1)flag=true;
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
1 1 3 1 2 2
7 3 6 2 5 3
0 0 2 0 1 1

4 2 5 1 7 1
6 2 5 1 4 2*/
/*1
0 0 2 0 1 1
6 2 5 1 7 1*/