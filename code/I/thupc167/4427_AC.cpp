#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();bool o=0;
	for(;ch<'0'||ch>'9';ch=gc())
		if(ch=='-')o=1;
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
	if(o)x=-x;
}
namespace ANON{
	long long x1,y1,x2,y2,x3,y3,x4,y4;
	long long u1,v1,u2,v2,u3,v3;
	void Diving1(){
		rd(x1),rd(y1),rd(x2),rd(y2),rd(x3),rd(y3);
		rd(u1),rd(v1),rd(u2),rd(v2),rd(u3),rd(v3);
		long long u=u1-x1,v=v1-y1;
		long long X1=x2+x3-x1-x1,Y1=y2+y3-y1-y1;
		x4=x1+x2-x3,y4=y1+y2-y3;
		long long X2=x2+x4-x1-x1,Y2=y2+y4-y1-y1;
		long long a,b;
		if((u*Y2-v*X2)%(X1*Y2-X2*Y1)==0)a=(u*Y2-v*X2)/(X1*Y2-X2*Y1);
		else return printf("No\n"),void();
		if((u*Y1-v*X1)%(X2*Y1-X1*Y2)==0)b=(u*Y1-v*X1)/(X2*Y1-X1*Y2);
		else return printf("No\n"),void();
		long long dx=X1*a+X2*b,dy=Y1*a+Y2*b;
		x1+=dx;y1+=dy;x2+=dx;y2+=dy;x3+=dx;y3+=dy;
		for(int i=0;i<6;++i){
			if(x2==u2&&y2==v2&&x3==u3&&y3==v3)return printf("Yes\n"),void();
			if(i&1)x2=x1+x3-x2,y2=y1+y3-y2;
			else x3=x1+x2-x3,y3=y1+y2-y3;
		}
		printf("No\n");
	}
}
int main(){
	int T;rd(T);
	for(;T;--T)ANON::Diving1();
}