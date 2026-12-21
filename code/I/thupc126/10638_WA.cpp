#include <bits/stdc++.h>
using namespace std;
#define int long long
using ll = long long;

struct point {
	int x, y;
	point(int a = 0, int b = 0) {
		x = a, y = b;
	}
};

point operator +(point a, point b) {
	return point(a.x + b.x, a.y + b.y);
}
point operator -(point a, point b) {
	return point(a.x - b.x, a.y - b.y);
}
point operator *(point a, int b) {
	return point(a.x * b, a.y * b);
}
bool operator ==(point a, point b) {
	return (a.x == b.x) && (a.y == b.y);
}

ll operator *(point a, point b) {
	return 1ll * a.x * b.y - 1ll * a.y * b.x;
}

ll myabs(ll x) { return x < 0 ? -x : x;}
ll area(point a, point b, point c) {
	ll x = a * b + b * c + c * a;
	return abs(x);
}

int ans = 1;

point trans(point a, point b, point p) {
	ll detA = a * b;
	ll detB = a * p;
	ll detC = b * p;
//	cerr << p.x << ' ' << p.y << endl;
//	cerr << detA << ' ' << detB << ' ' << detC << endl;
	if (detB % myabs(detA) != 0 || detC % myabs(detA) != 0) ans = 0;
	ll alpha = -detC / detA, beta = detB / detA;
	if (ans) assert(a * alpha + b * beta == p);
	return point(-detC / detA, detB / detA);
}

ll dis(point a, point b) {
	return max(myabs(a.x - b.x), myabs(a.y - b.y));
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;	
	cin >> T;
	while (T--) {
		point p1, p2, p3;
		point q1, q2, q3;
		cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
		cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
		
		ans = 1;
		if (area(p1, p2, p3) != area(q1, q2, q3)) ans = 0;
	
		point a = p2 - p1;
		point b = p3 - p1;
		//cerr << a.x << ' ' << a.y << endl;
		//cerr << b.x << ' ' << b.y << endl;
		q1 = trans(a, b, q1);
		q2 = trans(a, b, q2);
		q3 = trans(a, b, q3);
		
		//cerr << ans << endl;
		//cerr << q1.x << ' ' << q1.y << endl;
		//cerr << q2.x << ' ' << q2.y << endl;
		//cerr << q3.x << ' ' << q3.y << endl;
		
		if ((q1.x - q1.y) % 3 != 0) ans = 0;
		if (((q2.x - q2.y) % 3 + 3) % 3 != 1) ans = 0;
		if (((q3.x - q3.y) % 3 + 3) % 3 != 2) ans = 0;
		if (dis(q1, q2) != 1 || dis(q2, q3) != 1 || dis(q1, q3) != 1) ans = 0;
		
		if (ans) cout << "Yes" << endl;
		else cout << "No" << endl; 
	}

	return 0;
}
