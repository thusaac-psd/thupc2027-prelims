#include<bits/stdc++.h> 
using namespace std;
namespace MYQ{
	int t;
	struct ac{
		__int128 x,y;
		inline void rd(){
			int xx,yy;
			scanf("%d%d",&xx,&yy);
			x=xx,y=yy;
		}
		inline ac(__int128 _x=0,__int128 _y=0){
			x=_x,y=_y;
		}
		inline ac operator -(const ac&z){
			return ac(x-z.x,y-z.y);
		}
		inline ac operator +(const ac&z){
			return ac(x+z.x,y+z.y);
		}
		inline bool operator ==(const ac&z)const{
			return (x==z.x&&y==z.y);
		}
	};
	struct at{
		long long a,b;
		long long c;
		inline at(ac x=ac(0,0),ac y=ac(0,1)){
			a=x.y-y.y;
			b=y.x-x.x;
			c=1ll*x.x*(y.y-x.y)-1ll*x.y*(y.x-x.x);
			long long xx=__gcd(a,b);
			xx=__gcd(xx,c);
			a/=xx,b/=xx,c/=xx;
		}
	};
	inline bool ck(ac x,ac a,ac b,ac c){
//		if(b.x==c.x){
//			if((a.x-x.x)%(abs(b.x-a.x))==0)
//				return 1;
//			return 0;
//		}
		ac y=(a-b)+x;
//		printf("%d %d\n",(a-b).x,())
		at xx=at(a,c);
		at yy=at(x,y);
		__int128 x_,y_;
		if(yy.a==0){
			if(-yy.c%yy.b!=0)
				return 0;
			y_=-yy.c/yy.b;
			__int128 zz=(__int128)((-xx.c)-(__int128)xx.b*y_);
//				printf("Qreg %d  %d %d  %d %d  %d %d   %d %d %d %d\n",xx.a,a.x,a.y,b.x,b.y,c.x,c.y,x.x,x.y,y.x,y.y);
			if(zz%xx.a!=0)
				return 0;
			x_=zz/xx.a;
		}
		else{
			__int128 zz=(__int128)(-xx.c)*yy.a-(__int128)(-yy.c)*xx.a;
			long long w=1ll*xx.b*yy.a-1ll*yy.b*xx.a;
			if(zz%w!=0)
				return 0;
			y_=zz/w;
			zz=(-yy.c)-(__int128)(y_)*yy.b;
			if(zz%yy.a!=0)
				return 0;
			x_=zz/yy.a;
		}
		ac xt=ac(x_,y_)-a,yt=a-c;
		if(yt.x==0){
			if(xt.x!=0)
				return 0;
			if(xt.y%yt.y!=0)
				return 0;
			return 1;
		}
		if(xt.x%yt.x!=0)
			return 0;
		if(yt.y==0){
			if(xt.y!=0)
				return 0;
			return 1;
		}
		if(xt.y%yt.y!=0)
			return 0;
		if(xt.x/yt.x==xt.y/yt.y)
			return 1;
		return 0;
	}
	ac a,b,c,d,e,f; 
	inline bool ck1(ac x,ac y,ac z){
		if((a-b)==(x-y)&&(a-c)==(x-z))
			return 1;
		if((a-b)==(y-x)&&(a-c)==(z-x))
			return 1;
		return 0;
	}
	int main(){
		scanf("%d",&t);
		while(t--) {
			a.rd();
			b.rd();
			c.rd();
			d.rd();
			e.rd();
			f.rd();
			if(ck(d,a,b+c-a,c+c-b)&&ck(e,b,a+c-b,a+a-c)&&ck(f,c,a+b-c,b+b-a)){
				if(ck1(d,e,f)||ck1(d,f,e)||ck1(e,d,f)||ck1(e,f,d)||ck1(f,e,d)||ck1(f,d,e)){
					printf("Yes\n");
					continue;
				}
			}
			printf("No\n");
		}
		return 0;
	}
}
int main(){
	MYQ::main();
	return 0;
}