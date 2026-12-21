#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
struct point{
	int x,y;
	point(int a=0,int b=0):x(a),y(b){}
	bool operator<(const point&rhs)const{
		return x<rhs.x||(x==rhs.x&&y<rhs.y);
	}
	bool operator==(const point&rhs)const{
		return x==rhs.x&&y==rhs.y;
	}
	point operator+(const point&rhs)const{
		return point(x+rhs.x,y+rhs.y);
	}
	point operator-(const point&rhs)const{
		return point(x-rhs.x,y-rhs.y);
	}
	point operator*(int k)const{
		return point(x*k,y*k);
	}
	int operator*(const point&rhs)const{
		return x*rhs.y-y*rhs.x;
	}
	int len(){
		return x*x+y*y;
	}
};
point a,b,c,u,v,w;
bool solve(point A,point B,point C,point P){
	P=P-A;
	int xa=P*B,ya=C*P,b=B*C;
	return xa%b==0&&ya%b==0;
}
signed main(){
	scanf("%lld",&T);
	while(T--){
		scanf("%lld%lld%lld%lld%lld%lld",&a.x,&a.y,&b.x,&b.y,&c.x,&c.y);
		scanf("%lld%lld%lld%lld%lld%lld",&u.x,&u.y,&v.x,&v.y,&w.x,&w.y);
		bool flg=true;
		flg&=(a-b).len()==(u-v).len();
		flg&=(b-c).len()==(v-w).len();
		flg&=(c-a).len()==(w-u).len();
		// A+xB+yC
		point A=a,B=b+c-a*2,C=b*2-c-a;
		flg&=solve(a,B,C,u);
		flg&=solve(b,B,C,v);
		flg&=solve(c,B,C,w);
		puts(flg?"Yes":"No");
	}
}