#include<bits/stdc++.h>
#define ll long long
#define mid ((lf+rt)>>1)
#define pii pair<int,int>
#define int ll
#define lowbit(x) ((x)&(-(x)))
using namespace std;
inline ll read()
{
    ll t=0,f=1;char h=getchar();
    while(!isdigit(h))(h=='-')&&(f=-1),h=getchar();
    while(isdigit(h))t=(t<<1)+(t<<3)+(h^48),h=getchar();
    return t*f;
}
void write(ll x)
{
    if(x<0)putchar('-'),x=-x;if(x>9)write(x/10);putchar(x%10+'0');
}
struct p{
	int x,y;
	friend bool operator<(p a,p b)
	{
		return (a.x==b.x)?(a.y<b.y):(a.x<b.x);
	}
	friend bool operator==(p a,p b)
	{
		return a.x==b.x&&a.y==b.y;
	}
};
p a[10],b[10],c[10],d[10];
p minu(p a,p b)
{
	return {a.x-b.x,a.y-b.y};
}
p plu(p a,p b)
{
	return {a.x+b.x,a.y+b.y};
}
bool check1()
{
//	cout<<"1-";
	for(int i=0;i<3;i++)c[i]=a[i],d[i]=b[i];
	sort(a,a+2);sort(b,b+2);
	p aa=minu(a[1],a[0]),bb=minu(a[2],a[1]);
	if(plu(b[0],aa)==b[1]&&plu(b[1],bb)==b[2])
	{
		for(int i=0;i<3;i++)a[i]=c[i],b[i]=d[i];
		return true;
	}
//	c[0]=swp(c[0],c[1],c[2]);
	a[0].x=a[1].x+a[2].x-a[0].x;
	a[0].y=a[1].y+a[2].y-a[0].y;
	sort(a,a+2);
	aa=minu(a[1],a[0]),bb=minu(a[2],a[1]);
	if(plu(b[0],aa)==b[1]&&plu(b[1],bb)==b[2])
	{
		for(int i=0;i<3;i++)a[i]=c[i],b[i]=d[i];
		a[0].x=a[1].x+a[2].x-a[0].x;
		a[0].y=a[1].y+a[2].y-a[0].y;
		for(int i=0;i<3;i++)c[i]=a[i],d[i]=b[i];
		return true;
	}
	return false;
}
bool flag;
p solve(int a1,int b1,int c1,int a2,int b2,int c2)
{
	if(a2==0)
	{
		swap(a1,a2);
		swap(b1,b2);
		swap(c1,c2);
	}
	if(a1==0)
	{
		int tx,ty;
		ty=c1/b1;
		tx=(c2-b2*ty)/a2;
		return {tx,ty};
	}
	b1*=a2,c1*=a2;
	b2*=a1,c2*=a1;
	int d=b1-b2,e=c1-c2;
	int tx,ty;
	if(b1==b2)
	{
//		cout<<"asdfasdfasdf";
			flag=false;return {-1,-1};
	}
	else ty=e/d;
	b1/=a2,c1/=a2;
	tx=(c1-b1*ty)/a1;
	return {tx,ty};
}
p mul(int x,p a)
{
	return {a.x*x,a.y*x};
}
p mul(p x,p a,p b)
{
	return plu(mul(x.x,a),mul(x.y,b));
}
p tmp;
p mn(p a[])
{
	p tmp=a[0];
	if(a[1]<tmp)tmp=a[1];
	if(a[2]<tmp)tmp=a[2];
	return tmp;
}
bool check2()
{
//	cout<<"2-";
//	sort(a,a+2);sort(b,b+2);
	p aa=minu(a[1],a[0]),bb=minu(a[2],a[1]);
	flag=true;
	p m1=mn(a),m2=mn(b);
	tmp=solve(aa.x,bb.x,m2.x-m1.x,aa.y,bb.y,m2.y-m1.y);
	if(!flag)return false;
	if(!(plu(m1,mul(tmp,aa,bb))==m2))return false;
	else return true;
}
bool check3()
{
//	cout<<"3-";
	int tim=tmp.x+tmp.y;tim%=3;
	if(tim<0)tim+=3;
	tim=3-tim;tim%=3;
//	cout<<tim<<endl;
	for(int i=0;i<3;i++)a[i]=c[(i+tim)%3];
//	for(int i=0;i<3;i++)cout<<a[i].x<<","<<a[i].y<<" ";puts("");
	if((!(plu(b[0],minu(a[1],a[0]))==b[1]))||!(plu(b[1],minu(a[2],a[1]))==b[2]))return false;
	else return true;
}
void solve()
{
	for(int i=0;i<3;i++)a[i].x=read(),a[i].y=read();
	for(int i=0;i<3;i++)b[i].x=read(),b[i].y=read();
	if(check1()&&check2()&&check3())puts("Yes");
	else puts("No");
}
signed main()
{
	int t=read();
	while(t--)solve();
	return 0;
}