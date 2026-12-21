#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll xx[3],yy[3];
bool chu(ll a,ll b)
{
	if(a%b==0)return 1;
	else return 0;
}
bool mve(ll a,ll b,ll k1,ll c,ll d,ll k2)
{
	if(a<0)a=-a,b=-b,k1=-k1;
	if(c<0)c=-c,d=-d,k2=-k2;
	if(a!=0 and b!=0 and c!=0 and d!=0)
	{
		ll ba=__gcd(a,c);
		ll ba1=c/ba,ba2=a/ba;
		b*=ba1;k1*=ba1;
		d*=ba2;k2*=ba2;
		b-=d;k1-=k2;
		if(b==0)
		{
			if(k1==0)return 1;
			else return 0;
		}
		if(abs(k1)%abs(b)==0)return 1;
		else return 0;
	}
	if(b==0 and d==0)swap(a,b),swap(c,d);
	if(a==0 and c==0)
	{
		if(b==0)
		{
			if(k1==0)return chu(k2,d);
			else return 0;
		}
		if(d==0)
		{
			if(k2==0)return chu(k1,b);
			else return 0;
		}
		if(k1%b!=0)return 0;
		if(k2%d!=0)return 0;
		if(k1*d!=k2*b)return 0;
		return 1;
	}
	if(c==0 and d==0)swap(a,c),swap(b,d),swap(k1,k2);
	if(a==0 and b==0)
	{
		if(k1!=0)return 0;
		c=abs(c);d=abs(d);k2=abs(k2);
		ll kk=__gcd(c,d);
		if(k2%kk!=0)return 0;
		return 1;
	}
	if(a!=0 and c!=0)swap(a,b),swap(c,d);
	if(a==0)swap(a,c),swap(b,d),swap(k1,k2);
	if(k2%d!=0)return 0;
	ll kk=k2/d;
	k1=k1-kk*b;
	if(k1%a!=0)return 0;
	return 1;
}
ll dx1,dx2,dy1,dy2; 
bool check(ll xa,ll ya,ll xb,ll yb,ll xc,ll yc)
{
//	cout<<xa<<" "<<ya<<" "<<xb<<" "<<yb<<" "<<xc<<" "<<yc<<"!!!"<<endl; 
	if(xx[0]-xa!=xx[1]-xb)return 0;
	if(xx[2]-xc!=xx[1]-xb)return 0;
	if(yy[0]-ya!=yy[1]-yb)return 0;
	if(yy[2]-yc!=yy[1]-yb)return 0;
	bool pd=0;
//	cout<<(xa-xb)<<" "<<(xb-xc)<<"->"<<xx[0]-xa<<"||"<<(ya-yb)<<" "<<(yb-yc)<<"->"<<yy[0]-ya<<"======"<<mve((xa-xb),(xb-xc),xx[0]-xa,(ya-yb),(yb-yc),yy[0]-ya)<<endl;
	if(mve(3ll*(dx1),3ll*(dx2),xx[0]-xa,3ll*(dy1),3ll*(dy2),yy[0]-ya))pd=1;
	if(mve(3ll*(dx1),3ll*(dx2),xx[0]-(xa+2ll*(dx1)+1ll*(dx2)),3ll*(dy1),3ll*(dy2),yy[0]-(ya+2ll*(dy1)+1ll*(dy2))))pd=1;
	if(mve(3ll*(dx1),3ll*(dx2),xx[0]-(xa-1ll*(dx1)+1ll*(dx2)),3ll*(dy1),3ll*(dy2),yy[0]-(ya-1ll*(dy1)+1ll*(dy2))))pd=1;
	if(mve(3ll*(dx1),3ll*(dx2),xx[0]-(xa+1ll*(dx1)+2ll*(dx2)),3ll*(dy1),3ll*(dy2),yy[0]-(ya+1ll*(dy1)+2ll*(dy2))))pd=1;
//	cout<<xa<<" "<<ya<<" "<<xb<<" "<<yb<<" "<<xc<<" "<<yc<<"->"<<pd<<"!!!"<<endl; 
	return pd; 
}
bool check2(ll x[],ll y[])
{
	bool pd=0;
	if(check(x[0],y[0],x[1],y[1],x[2],y[2]))pd=1;
	if(check(x[0],y[0],2ll*x[0]-x[2],2ll*y[0]-y[2],2ll*x[0]-x[1],2ll*y[0]-y[1]))pd=1;
//	if(check(x[0],y[0],x[2],y[2],x[1],y[1]))pd=1;
//	if(check(x[1],y[1],x[0],y[0],x[2],y[2]))pd=1;
//	if(check(x[1],y[1],x[2],y[2],x[0],y[0]))pd=1;
//	if(check(x[2],y[2],x[0],y[0],x[1],y[1]))pd=1;
//	if(check(x[2],y[2],x[1],y[1],x[0],y[0]))pd=1;
	return pd;
}
ll x[4][3],y[4][3];
bool bbb;
int T;
int main()
{
	cin.tie(0)->sync_with_stdio(0);
	cin>>T;
	while(T--)
	{
		bbb=0;
		cin>>x[0][0]>>y[0][0]>>x[0][1]>>y[0][1]>>x[0][2]>>y[0][2];
		dx1=x[0][0]-x[0][1];dx2=x[0][1]-x[0][2];
		dy1=y[0][0]-y[0][1];dy2=y[0][1]-y[0][2];
		//1
		x[1][0]=x[0][1]+x[0][2]-x[0][0];y[1][0]=y[0][1]+y[0][2]-y[0][0];
		x[1][1]=x[0][1];x[1][2]=x[0][2];y[1][1]=y[0][1];y[1][2]=y[0][2];
		//2
		x[2][1]=x[0][0]+x[0][2]-x[0][1];y[2][1]=y[0][0]+y[0][2]-y[0][1];
		x[2][0]=x[0][0];x[2][2]=x[0][2];y[2][0]=y[0][0];y[2][2]=y[0][2];
		//3
		x[3][2]=x[0][1]+x[0][0]-x[0][2];y[3][2]=y[0][1]+y[0][0]-y[0][2];
		x[3][1]=x[0][1];x[3][0]=x[0][0];y[3][1]=y[0][1];y[3][0]=y[0][0];
		
		cin>>xx[0]>>yy[0]>>xx[1]>>yy[1]>>xx[2]>>yy[2];
		if(check2(x[0],y[0]))bbb=1;
		if(check2(x[1],y[1]))bbb=1;
		if(check2(x[2],y[2]))bbb=1;
		if(check2(x[3],y[3]))bbb=1;
		if(bbb)cout<<"Yes"<<endl;
		else cout<<"No"<<endl;
	}
	return 0;
}