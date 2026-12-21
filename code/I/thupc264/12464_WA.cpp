#include<iostream>
#include<assert.h>
#include<cmath>
#define double long double
#define int long long
#define ll long long
using namespace std;
namespace shik{
	const double eps=1e-1;
	inline char gc()
	{
		static char buf[1<<16],*S,*T;
		if(S==T)
		{
			T=(S=buf)+fread(buf,1,1<<16,stdin);
			if(S==T)return EOF;
		}
		return *(S++);
	}
//	#define getchar gc
	inline int read()
	{
		int y=0,q=1;
		char h=getchar();
		while(h<'0'||h>'9'){if(h=='-')q=-1;h=getchar();}
		while(h>='0'&&h<='9')y=y*10+h-'0',h=getchar();
		return y*q;
	}
	double aabs(double x)
	{
		return x<0?-x:x;
	}
	void trans(double &x1,double &y1,double &x2,double &y2,double &x3,double &y3,double a1,double b1,double a2,double b2,double a3,double b3)
	{
		x1-=a1;
		x2-=a1;
		x3-=a1;
		y1-=b1;
		y2-=b1;
		y3-=b1;
		double a=a2-a1,b=b2-b1,c=a3-a1,d=b3-b1;
		double m=x1,n=y1;
		double x;
		if(aabs(c)>eps)x=(1.0*m*d/c-n)/(1.0*a*d/c-b);
		else x=(1.0*n*c/d-m)/(1.0*b*c/d-a);
		double y;
		if(aabs(c)>eps)y=(m-x*a)/c;
	 	else y=(n-x*b)/d;
		double orx1=x1,ory1=y1;
		x1=x;
	 	y1=y;
		m=x2-orx1,n=y2-ory1;
		if(aabs(c)>eps)x=(1.0*m*d/c-n)/(1.0*a*d/c-b);
		else x=(1.0*n*c/d-m)/(1.0*b*c/d-a);
		if(aabs(c)>eps)y=(m-x*a)/c;
	 	else y=(n-x*b)/d;
//	 	cout<<a<<" "<<b<<" "<<c<<" "<<d<<" "<<m<<" "<<n<<" "<<x<<" "<<y<<"!!\n";
	 	x2=x1+x;
	 	y2=y1+y;
		m=x3-orx1,n=y3-ory1;
		if(aabs(c)>eps)x=(1.0*m*d/c-n)/(1.0*a*d/c-b);
		else x=(1.0*n*c/d-m)/(1.0*b*c/d-a);
		if(aabs(c)>eps)y=(m-x*a)/c;
	 	else y=(n-x*b)/d;
	 	x3=x1+x;
	 	y3=y1+y;
	}
	int abbs(int x)
	{
		return x<0?-x:x;
	}
	inline bool check(int a,int b,int c,int d,int e,int f)
	{
		if(abbs(a-c)+abbs(d-b)==1&&abbs(e-a)+abbs(f-b)==1&&(abbs(a-c)!=abbs(e-a)))return 1;
		return 0;
	}
	int main()
	{
//		cerr<<"!!\n";
//		freopen("l.in","r",stdin);
//		freopen("l.out","w",stdout);
		int t=read();
		while(t--)
		{
			double a1=read(),b1=read(),a2=read(),b2=read(),a3=read(),b3=read();
			double x1=read(),y1=read(),x2=read(),y2=read(),x3=read(),y3=read();
			trans(x1,y1,x2,y2,x3,y3,a1,b1,a2,b2,a3,b3);	
			trans(a1,b1,a2,b2,a3,b3,a1,b1,a2,b2,a3,b3);	
			assert(aabs(a1)+aabs(b1)+aabs(a2-1)+aabs(b2)+aabs(a3)+aabs(b3-1)<0.1);
//			cout<<a1<<" "<<b1<<" "<<a2<<' '<<b2<<" "<<a3<<" "<<b3<<"!!\n";
//			cout<<x1<<" "<<y1<<" "<<x2<<' '<<y2<<" "<<x3<<" "<<y3<<"!!\n";
			int a=round(x1),b=round(y1),c=round(x2),d=round(y2),e=round(x3),f=round(y3);
			if(aabs(a-x1)>eps||aabs(b-y1)>eps||aabs(c-x2)>eps||aabs(d-y2)>eps||aabs(e-x3)>eps||aabs(f-y3)>eps)
			{
				cout<<"No\n";
				continue;
			}
			if(!check(a,b,c,d,e,f)&&!check(c,d,a,b,e,f)&&!check(e,f,a,b,c,d))
			{
				cout<<"No\n";
				continue;
			}
//			cout<<"!\n";
			bool fl=0;
			if((a%3+3)%3==(b%3+3)%3&&((a-b)%3+3)%3==0) 
			{
				if((c%3+3)%3==((d+1)%3+3)%3&&((c-d)%3+3)%3==1)
				{
					
					if((f%3+3)%3==((e+1)%3+3)%3&&((f-e)%3+3)%3==1)fl=1;
				}
			}
			if(fl)cout<<"Yes\n";
			else cout<<"No\n";
		}
		return 0;
	}
}
signed main()
{
	return shik::main();
}
/*
1
1 1
4 2
6 0


9 1
4 2
7 3
*/