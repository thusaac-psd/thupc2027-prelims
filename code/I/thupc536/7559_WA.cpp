#include<bits/stdc++.h>
#define int long long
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
				//A1+T1*yy=A2+T2*nyy
				//B1-T1*xx=B2+T2*nxx
				//T1*yy-T2nyy=A2-A1
				//(B1-B2+T2*nxx)/xx=T1
				//T2=(A2-A1-(B1-B2)/xx*yy)/(nxx/xx*yy-nyy)
				int A,B;
				if(xx!=0)
				{
					int T2=(A2*xx-A1*xx-(B1-B2)*yy)/(nxx*yy-nyy*xx);
					int T1=(B1-B2+T2*nxx)/xx;
					A=A1+(B1*yy-B2*yy+T2*nxx*yy)/xx;
					B=B1-(B1-B2+T2*nxx);
				}
				else
				{
					//T1*yy=A2+(B1-B2)/nxx*nyy-A1
					//B1=B2+T2*nxx
					int T2=(B1-B2)/nxx;
					int T1=(A2*nxx+(B1-B2)*nyy-A1*nxx)/(yy*nxx);
					A=A1+(A2*nxx+(B1-B2)*nyy-A1*nxx)/nxx;
					B=B1-(A2*nxx*xx+(B1-B2)*nyy*xx-A1*nxx*xx)/(yy*nxx);
				}
				if(abs(A-B)%3==0)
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
inline void solve()
{
	ok=0;
	cin>>s1.x>>s1.y>>s2.x>>s2.y>>s3.x>>s3.y;
	cin>>t1.x>>t1.y>>t2.x>>t2.y>>t3.x>>t3.y;
	tuple<vec,vec,vec>A={s1,s2,s3};
	check(t1,t2,t3);
	
	tie(s1,s2,s3)=A;
	s1=s2+s3-s1;
	
	check(t1,t2,t3);
	
	tie(s1,s2,s3)=A;
	s2=s1+s3-s2;
	
	check(t1,t2,t3);
	
	tie(s1,s2,s3)=A;
	s3=s1+s2-s3;
	
	check(t1,t2,t3);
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
	int T;cin>>T;
	while(T--)solve();
}