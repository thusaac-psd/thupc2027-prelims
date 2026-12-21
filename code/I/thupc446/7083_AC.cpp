#include<stdio.h>
typedef long long ll;
struct vec2 {
	ll x, y;
	vec2() { x=y=0; }
	vec2(ll x, ll y): x(x), y(y) {}
	vec2 operator + (const vec2& v) const {
		return {x+v.x, y+v.y};
	}
	vec2 operator - (const vec2& v) const {
		return {x-v.x, y-v.y};
	}
	ll operator * (const vec2& v) const {
		return x*v.x+y*v.y;
	}
	vec2 operator * (ll d) const {
		return {x*d, y*d};
	}
	vec2 operator / (ll d) const {
		return {x/d, y/d};
	}
	bool operator == (const vec2& v) const {
		return x==v.x && y==v.y;
	}
};
ll det(const vec2& v1, const vec2& v2) {
	return v1.x*v2.y-v2.x*v1.y;
}
vec2 ag, bg, cg;
bool solve(const vec2& a, const vec2& b, const vec2& c) {
	vec2 mv=ag+bg+cg-a-b-c;
	if(mv.x%3 || mv.y%3)
		return false;
	mv=mv/3;
	vec2 jd1=b-a, jd2=c-a;
//	printf("\n(%d, %d), (%d, %d)\n", jd1.x, jd1.y, jd2.x, jd2.y);
	ll d=det(jd1, jd2);
	ll k1=det(mv, jd2), k2=det(jd1, mv);
//	printf("\n%d %d %d\n", d, k1, k2);
	if(k1%d || k2%d) return false;
	k1/=d, k2/=d;
	int rot=((k2-k1)%3+3)%3;
	vec2 a1, b1, c1;
	if(!rot)
		a1=a, b1=b, c1=c;
	else if(rot%3==1)
		a1=b, b1=c, c1=a;
	else a1=c, b1=a, c1=b;
//	printf("\n(%d, %d), (%d, %d), (%d, %d)\n", a1.x, a1.y, b1.x, b1.y, c1.x, c1.y);
	return a1+jd1*k1+jd2*k2 == ag &&
		b1+jd1*k1+jd2*k2 == bg &&
		c1+jd1*k1+jd2*k2 == cg;
}
int main(int argc, char** argv) {
	int T;
	scanf("%d", &T);
	vec2 a, b, c;
	while(T--) {
		scanf("%lld %lld %lld %lld %lld %lld", &a.x, &a.y, &b.x, &b.y, &c.x, &c.y);
		scanf("%lld %lld %lld %lld %lld %lld", &ag.x, &ag.y, &bg.x, &bg.y, &cg.x, &cg.y);
		if(solve(a, b, c) || solve(b+c-a, b,c))
			puts("Yes");
		else puts("No");
	}
	return 0;
}