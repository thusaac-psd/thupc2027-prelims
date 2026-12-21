#include<bits/stdc++.h>
#define int long long
using namespace std;
const int inf=0x3f3f3f3f3f3f3f3f;
int n;
int mod3(int x) {
	return (x%3+3)%3;
}
struct node{
	int x,y;
	node operator +(const node &t) {
		return node{t.x+x, t.y+y};
	}
	node operator -(const node &t) {
		return node{x-t.x, y-t.y};
	}
	node operator %(const node &t) {
		return node{x%t.x, y%t.y};
	}
	node operator /(const node &t) {
		return node{x/t.x, y/t.y};
	}
	node operator *(const int &t) {
		return node{x*t, y*t};
	}
	bool operator ==(const node &t) {
		return (t.x == x && t.y == y);
	}
	bool operator ==(const int &t) {
		return (t == x && t == y);
	}
}a1,a2,a3,b1,b2,b3;
node cal(node t, node d1, node d2) {
	int c1,c2,div;
	div = (d1.x * d2.y) - (d1.y *d2.x);
	c1 = (d2.y * t.x) - (d2.x * t.y);
	c2 = (d1.x * t.y) - (d1.y * t.x);
	if(div == 0) {
		return node{inf, inf};
	}
	if(c1 % div == 0 && c2 % div == 0) {
		return node{c1/div, c2/div};
	}
	return node{inf, inf};
}
bool check(node t1, node t2) {
	if(t1 == node{1, 0} && t2 == node{0, 1}) {
		return 1;
	}
	if(t1 == node{1, 0} && t2 == node{1, -1}) {
		return 1;
	}
	if(t1 == node{0, -1} && t2 == node{1, -1}) {
		return 1;
	}
	if(t1 == node{0, -1} && t2 == node{-1, 0}) {
		return 1;
	}
	if(t1 == node{-1, 1} && t2 == node{-1, 0}) {
		return 1;
	}
	if(t1 == node{-1, 1} && t2 == node{0, 1}) {
		return 1;
	}
	return 0;
}
void solve() {
	scanf("%lld%lld%lld%lld%lld%lld", &a1.x, &a1.y, &a2.x, &a2.y, &a3.x, &a3.y);
	scanf("%lld%lld%lld%lld%lld%lld", &b1.x, &b1.y, &b2.x, &b2.y, &b3.x, &b3.y);
	node d1, d2;
	d1 = a2 - a1;
	d2 = a3 - a1;
	node p1, p2, p3;
	p1 = cal(b1-a1, d1, d2);
	p2 = cal(b2-a1, d1, d2);
	p3 = cal(b3-a1, d1, d2);
	if(p1 == inf || p2 == inf || p3 == inf) {
		printf("No\n");
		return;
	}
	if(mod3(p1.x - p1.y)!=0) {
		printf("No\n");
		return;
	}
	if(mod3(p2.x - p2.y)!=1) {
		printf("No\n");
		return;
	}
	if(mod3(p3.x - p3.y)!=2) {
		printf("No\n");
		return;
	}
	node cnt;
	cnt.x = mod3(p1.x) - p1.x;
	cnt.y = mod3(p1.y) - p1.y;
	p1 = p1 + cnt;
	p2 = p2 + cnt;
	p3 = p3 + cnt;
	if(check(p2-p1, p3-p1)) {
		printf("Yes\n");
	}
	else {
		printf("No\n");
	}
}
signed main() {
	int T;
	scanf("%lld",&T);
	while(T--) solve();
	return 0;
}
/*

*/