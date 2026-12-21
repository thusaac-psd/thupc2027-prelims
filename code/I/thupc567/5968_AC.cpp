#include <bits/stdc++.h>
using namespace std;
#define _rep(i_,a_,b_) for(int i_ = (a_); i_ <= (b_); ++i_)
#define mid ((L+R) >> 1)
#define multiCase() int testCnt = in(); _rep(curCase,1,testCnt)
#ifdef ONLINE_JUDGE
#define debug(...) 0
#else
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
#endif
using ll = long long;
using pii = pair<int,int>;
using ull = unsigned long long;
const int inf = 0x3f3f3f3f;
const ll inf64 = 0x3f3f3f3f3f3f3f3fll;
int in(void) { int x; scanf("%d", &x); return x; } ll inl(void) { ll x; scanf("%lld", &x); return x; }
void out(int x) { printf("%d ", x); } void outln(int x) { printf("%d\n", x); }
void out(unsigned x) { printf("%u ", x); } void outln(unsigned x) { printf("%u\n", x); }
void out(ll x) { printf("%lld ", x); } void outln(ll x) { printf("%lld\n", x); }
void out(ull x) { printf("%llu ", x); } void outln(ull x) { printf("%llu\n", x); }
template<typename T, typename U> void chkmax(T &a, const U &b) { if(b > a) a = b; } 
template<typename T, typename U> void chkmin(T &a, const U &b) { if(b < a) a = b; } 

struct Point { ll x, y; };
Point operator - (Point a, Point b) { return Point{a.x - b.x, a.y - b.y}; }
Point operator + (Point a, Point b) { return Point{a.x + b.x, a.y + b.y}; }
Point operator * (Point a, ll b) { return Point{a.x * b, a.y * b}; } 
tuple<bool, ll, ll> judge(Point p1, Point p2, Point p3, Point q1, Point q2, Point q3) {
	ll a0 = p2.x - p1.x, b0 = p3.x - p1.x, c0 = q1.x - p1.x;
	ll a1 = p2.y - p1.y, b1 = p3.y - p1.y, c1 = q1.y - p1.y;
	if((c0 * b1 - c1 * b0) % (a0 * b1 - a1 * b0)) return make_tuple(0, 0, 0);
	ll x = (c0 * b1 - c1 * b0) / (a0 * b1 - a1 * b0);
	if((c0 * a1 - c1 * a0) % (b0 * a1 - b1 * a0)) return make_tuple(0, 0, 0);
	ll y = (c0 * a1 - c1 * a0) / (b0 * a1 - b1 * a0);
	if(p1.x + a0 * x + b0 * y != q1.x) return make_tuple(0, 0, 0);
	if(p1.y + a1 * x + b1 * y != q1.y) return make_tuple(0, 0, 0);
	if(p2.x + a0 * x + b0 * y != q2.x) return make_tuple(0, 0, 0);
	if(p2.y + a1 * x + b1 * y != q2.y) return make_tuple(0, 0, 0);
	if(p3.x + a0 * x + b0 * y != q3.x) return make_tuple(0, 0, 0);
	if(p3.y + a1 * x + b1 * y != q3.y) return make_tuple(0, 0, 0);
	return make_tuple(1, x, y);
}
bool jud(Point p1, Point p2, Point p3, Point q1, Point q2, Point q3) {
	auto [a0, b0, c0] = judge(p1, p2, p3, q1, q2, q3);
	if(a0 && (b0 % 3 - c0 % 3 + 6) % 3 == 0) return 1;
	auto [a1, b1, c1] = judge(p1, p2, p3, q2, q3, q1);
	if(a1 && (b1 % 3 - c1 % 3 + 6) % 3 == 1) return 1;
	auto [a2, b2, c2] = judge(p1, p2, p3, q3, q1, q2);
	if(a2 && (b2 % 3 - c2 % 3 + 6) % 3 == 2) return 1;
	return 0;
}
int main() { 
	multiCase() {
		Point a, b, c;
		Point x, y, z;
		a.x = in(), a.y = in(), b.x = in(), b.y = in(), c.x = in(), c.y = in();
		x.x = in(), x.y = in(), y.x = in(), y.y = in(), z.x = in(), z.y = in();
		// _rep(i,1,100) {
		// 	switch(rand() % 3) {
		// 		case 0: a = Point{b.x + c.x - a.x, b.y + c.y - a.y}; break;
		// 		case 1: b = Point{a.x + c.x - b.x, a.y + c.y - b.y}; break;
		// 		case 2: c = Point{a.x + b.x - c.x, a.y + b.y - c.y}; break;
		// 	} 
		// }
		// debug("%d %d %d %d %d %d\n", a.x, a.y, b.x,	b.y, c.x, c.y);
		// debug("%d %d %d %d %d %d\n", x.x, x.y, y.x,	y.y, z.x, z.y);
		if(jud(a, b, c, x, y, z)) {
			puts("Yes");
			continue;
		}
		a = Point{b.x + c.x - a.x, b.y + c.y - a.y};
		if(jud(a, b, c, x, y, z)) puts("Yes"); else puts("No");
	}
	return 0;
}
