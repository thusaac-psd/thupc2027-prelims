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
		__int128 a,b;
		__int128 c;
		inline at(ac x=ac(0,0),ac y=ac(0,1)){
			a=x.y-y.y;
			b=y.x-x.x;
			c=x.x*(y.y-x.y)-x.y*(y.x-x.x);
			__int128 xx=__gcd(a,b);
			xx=__gcd(xx,c);
			a/=xx,b/=xx,c/=xx;
		}
	};
	inline bool ck2(ac xt,ac yt){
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
	inline bool ck(ac x,ac a,ac b,ac c){
		ac y=(a-b)+x;
		at xx=at(a,c);
		at yy=at(x,y);
		__int128 x_,y_;
		if(yy.a==0)swap(xx,yy);
		{
			__int128 zz=(__int128)(-xx.c)*yy.a-(__int128)(-yy.c)*xx.a;
			__int128 w=xx.b*yy.a-yy.b*xx.a;
			if(zz%w!=0)
				return 0;
			y_=zz/w;
			zz=(__int128)(-yy.c)-(__int128)(y_)*yy.b;
			if(zz%yy.a!=0)
				return 0;
			x_=zz/yy.a;
		}
		ac xt=ac(x_,y_)-a,yt=a-c;
		if(ck2(xt,yt)){
			if(ck2(x-ac(x_,y_),a-b))
				return 1;
		}
		return 0;
//		printf("%d %d %d %d %d %d %d %d  %d %d\n",(int)x.x,(int)x.y,(int)a.x,(int)a.y,(int)b.x,(int)b.y,(int)c.x,(int)c.y,(int)(x_),(int)(y_));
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
			if(ck(d,a,(b+c)-a,(c+c)-b)&&ck(e,b,(a+c)-b,(a+a)-c)&&ck(f,c,(a+b)-c,(b+b)-a)){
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