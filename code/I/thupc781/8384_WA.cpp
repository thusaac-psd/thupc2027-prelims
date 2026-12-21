#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define per(i, l, r) for (int i = (l); i >= (r); -- i)
using namespace std;
int T;
struct vect {
	int x, y;
	explicit vect() = default;
	explicit vect(const int x, const int y) : x(x), y(y) {}
	vect operator + (const vect &v) const { return vect(x + v.x, y + v.y); }
	vect operator - (const vect &v) const { return vect(x - v.x, y - v.y); }
	bool operator == (const vect &v) const { return x == v.x && y == v.y; }
	int operator * (const vect &v) const { return x * v.y - y * v.x; }
	vect operator * (const int k) const { return vect(x * k, y * k); }
} p[8], q[4], mv[4];
vect mirror(const vect &a, const vect &b, const vect &c) {
	return b + c - a;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> T;
	while (T --) {
		rep(i, 1, 3) {
			cin >> p[i].x >> p[i].y;
		}
		rep(i, 1, 3) {
			cin >> q[i].x >> q[i].y;
		}
		p[4] = mirror(p[1], p[2], p[3]);
		p[5] = mirror(p[2], p[3], p[4]);
		p[6] = mirror(p[4], p[3], p[5]);
		p[7] = mirror(p[5], p[3], p[6]);
		mv[1] = p[6] - p[1];
		mv[2] = p[4] - p[1];
		mv[3] = p[2] - p[7];
		const vect dis = q[3] - p[3];
		// p * mv[1] + q * mv[2] + r * mv[3] = dis
		auto [x1, y1] = mv[1];
		auto [x2, y2] = mv[2];
		auto [x3, y3] = mv[3];
		/*
		 * p * x1 + q * x2 + r * x3 = dis.x
		 * r = (dis.x - p * x1 - q * x2) / x3
		 *
		 * p * y1 + q * y2 + r * y3 = dis.y
		 * p * y1 + q * y2 + (dis.x - p * x1 - q * x2) * y3 / x3 = dis.y
		 * (y1 - x1 * y3 / x3) * p + (y2 - x2 * y3 / x3) * q = dis.y - dis.x * y3 / x3
		 * (x3 * y1 - x1 * y3) * p + (x3 * y2 - x2 * y3) * q = dis.y * x3 - dis.x * y3
		 */
		const int A = x3 * y1 - x1 * y3, B = x3 * y2 - x2 * y3, C = dis.y * x3 - dis.x * y3;
		if (C % __gcd(A, B) != 0) {
			cout << "No\n";
			continue;
		}
		rep(i, 1, 7) {
			p[i] = p[i] + dis;
		}
		if ((q[1] == p[1] && q[2] == p[2])
		 || (q[1] == p[4] && q[2] == p[2])
		 || (q[1] == p[4] && q[2] == p[5])
		 || (q[1] == p[6] && q[2] == p[5])
		 || (q[1] == p[6] && q[2] == p[7])
		 || (q[1] == p[1] && q[2] == p[7])) {
			cout << "Yes\n";
		} else {
			cout << "No\n";
		}
	}
	return 0;
}