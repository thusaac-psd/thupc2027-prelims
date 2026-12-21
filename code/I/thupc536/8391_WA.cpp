#include<bits/stdc++.h>
#define int __int128
using namespace std;
const int N=1e6+7;
struct vec
{
	int x,y;
	inline friend vec operator + (const vec&A,const vec&B){return {A.x+B.x,A.y+B.y};}
	inline friend vec operator - (const vec&A,const vec&B){return {A.x-B.x,A.y-B.y};}
	inline friend vec operator * (const vec&A,const int&x){return {A.x*x,A.y*x};}
	inline friend vec operator * (const vec&A,const vec&B){return {A.x*B.x,A.y*B.y};}
	inline friend int operator ^ (const vec&A,const vec&B){return A.x*B.y-B.x*A.y;}
	inline vec& operator += (const vec&B){x+=B.x,y+=B.y;return *this;}
	inline vec& operator -= (const vec&B){x-=B.x,y-=B.y;return *this;}
	inline vec& operator *= (const int&k){x*=k,y*=k;return *this;}
	inline vec& operator *= (const vec&B){x*=B.x,y*=B.y;return *this;}
	inline friend bool operator == (const vec&A,const vec&B){return A.x==B.x&&A.y==B.y;}
}s1,s2,s3,t1,t2,t3;
inline int getlen(vec A)
{
	return A.x*A.x+A.y*A.y;
}
bool ok;
inline void exgcd(int&x,int&y,int a,int b)
{
	if(!a)
	{
		y=1,x=0;
		return;
	}
	if(!b)
	{
		x=1,y=0;
		return;
	}
	exgcd(x,y,b,a%b);
	int t=x;
	x=y;
	y=t-a/b*y;
}
inline int ABS(int x)
{
	if(x>0)return x;
	return -x;
}
inline void check(vec p1,vec p2,vec p3)
{
	if(getlen(s1-s2)!=getlen(p1-p2))return;
	if(getlen(s2-s3)!=getlen(p2-p3))return;
	if(getlen(s3-s1)!=getlen(p3-p1))return;
	p1-=s1;
	p2-=s2;
	p3-=s3;
	vec a1=s2-s1,a2=s3-s1;
	if(p1==p2&&p2==p3)
	{
		p1+=s1;
		p2+=s2;
		p3+=s3;
		vec b=p1-s1;
		int xx=a1.x,yy=a2.x;
		int z=b.x;
		int g=__gcd(xx,yy);
		if(z%g==0)
		{
			int A1,B1;
			exgcd(A1,B1,xx,yy);
			A1*=(z/g),B1*=(z/g);
			int A2,B2;
			int nxx=a1.y,nyy=a2.y;
			g=__gcd(nxx,nyy);
			z=b.y;
			if(z%g==0)
			{
				exgcd(A2,B2,nxx,nyy);
				A2*=(z/g),B2*=(z/g);
				int A,B;
				if(xx!=0)
				{
					//A1+T1*yy=A2+T2*nyy
					//B1-T1*xx=B2+T2*nxx
					//T1*yy-T2nyy=A2-A1
					//(B1-B2-T2*nxx)/xx=T1
					//(B1-B2-T2*nxx)/xx*yy-T2nyy=A2-A1
					//-T2(nxx/xx*yy+nyy)=A2-A1-(B1-B2)/xx*yy
//					int T2=-(A2*xx-A1*xx-(B1-B2)*yy)/(nxx*yy+nyy*xx);
//					int T1=(B1-B2+T2*nxx)/xx;
					if((A2*xx*nxx-A1*xx*nxx-(B1-B2)*yy*nxx)%(nxx*yy+nyy*xx)!=0)return;
					int u=-(A2*xx*nxx-A1*xx*nxx-(B1-B2)*yy*nxx)/(nxx*yy+nyy*xx);
					if((B1*yy-B2*yy+u*yy)%xx!=0)return;
//					assert((B1*yy-B2*yy+u*yy)%xx==0);
					A=A1+(B1*yy-B2*yy+u*yy)/xx;
					B=B1-(B1-B2+u);
				}
				else
				{
					//A1+T1*yy=A2+T2*nyy
					//B1=B2+T2*nxx
					//T1*yy=A2+(B1-B2)/nxx*nyy-A1
					//B1=B2+T2*nxx
//					int T2=(B1-B2)/nxx;
//					int T1=(A2*nxx+(B1-B2)*nyy-A1*nxx)/(yy*nxx);
					if((A2*nxx+(B1-B2)*nyy-A1*nxx)%nxx!=0)return;
//					assert((A2*nxx+(B1-B2)*nyy-A1*nxx)%nxx==0);
					A=A1+(A2*nxx+(B1-B2)*nyy-A1*nxx)/nxx;
					B=B1;
				}
				if(ABS(A-B)%3==0)
				{
					if(!ok)
					{
						ok=1;
						cout<<"Yes\n";
					}
				}
			}
			
		}
	}
	return;
}
inline void C1()
{
	s1=s2+s3-s1;
}
inline void C2()
{
	s2=s1+s3-s2;
}
inline void C3()
{
	s3=s1+s2-s3;
}

inline void solve()
{
	ok=0;
	long long a1,a2,a3,a4,a5,a6;
	cin>>a1>>a2>>a3>>a4>>a5>>a6;
	s1.x=a1;
	s1.y=a2;
	s2.x=a3;
	s2.y=a4;
	s3.x=a5;
	s3.y=a6;
	
	cin>>a1>>a2>>a3>>a4>>a5>>a6;
	
	t1.x=a1;
	t1.y=a2;
	t2.x=a3;
	t2.y=a4;
	t3.x=a5;
	t3.y=a6;
	
	tuple<vec,vec,vec>A={s1,s2,s3};
	check(t1,t2,t3);
	
	
	
	tie(s1,s2,s3)=A;
	C1();
	check(t1,t2,t3);
	
	tie(s1,s2,s3)=A;
	C2();
	check(t1,t2,t3);
	
	tie(s1,s2,s3)=A;
	C3();
	check(t1,t2,t3);
	
	for(int i=1;i<=3;i++)
	{
		for(int j=1;j<=3;j++)
		{
			tie(s1,s2,s3)=A;
			if(i==1)C1();
			if(i==2)C2();
			if(i==3)C3();
			
			if(j==1)C1();
			if(j==2)C2();
			if(j==3)C3();
			
			check(t1,t2,t3);
		}
	}
	for(int i=1;i<=3;i++)
	{
		for(int j=1;j<=3;j++)
		{
			for(int t=1;t<=3;t++)
			{
				tie(s1,s2,s3)=A;
				if(i==1)C1();
				if(i==2)C2();
				if(i==3)C3();
				
				if(j==1)C1();
				if(j==2)C2();
				if(j==3)C3();
				
				if(t==1)C1();
				if(t==2)C2();
				if(t==3)C3();
				
				check(t1,t2,t3);
			}
		}
	}
	if(!ok)
	{
		cout<<"No\n";
		return;
	}
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	long long T;cin>>T;
	while(T--)solve();
}