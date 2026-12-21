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
		vector<point>v1,v2;
		v1.push_back((a-b).len());
		v1.push_back((b-c).len());
		v1.push_back((c-a).len());
		v2.push_back((u-v).len());
		v2.push_back((v-w).len());
		v2.push_back((w-u).len());
		sort(v1.begin(),v1.end());
		sort(v2.begin(),v2.end());
		bool flg=v1==v2;
		// A+xB+yC
		point B=b+c-a*2,C=b*2-c-a;
		flg&=solve(a,B,C,u);
		flg&=solve(b,B,C,v);
		flg&=solve(c,B,C,w);
		puts(flg?"Yes":"No");
	}
}