#include <bits/stdc++.h>
#define int long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++ i)
#define per(i, l, r) for (int i = (l); i >= (r); -- i)
using namespace std;
int T;

struct vect {
	int x, y;

	explicit vect() = default;

	explicit vect(const int x, const int y) : x(x), y(y) {
	}

	vect operator +(const vect &v) const { return vect(x + v.x, y + v.y); }
	vect operator -(const vect &v) const { return vect(x - v.x, y - v.y); }
	bool operator ==(const vect &v) const { return x == v.x && y == v.y; }
} p[8], q[4], mv[3];

vect mirror(const vect &a, const vect &b, const vect &c) {
	return b + c - a;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> T;
	while (T--) {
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
		const vect dis = q[3] - p[3];
		auto [x1, y1] = mv[1];
		auto [x2, y2] = mv[2];
		/*
		 * p * mv[1] + q * mv[2] = dis
		 *
		 * p * x1 + q * x2 = dis.x
		 * p * y1 + q * y2 = dis.y
		 *
		 * p * x1 * y1 + q * x2 * y1 = dis.x * y1
		 * p * x1 * y1 + q * x1 * y2 = dis.y * x1
		 * q * (x1 * y2 - x2 * y1) = dis.y * x1 - dis.x * y1
		 *
		 * p * x1 * y2 + q * x2 * y2 = dis.x * y2
		 * p * x2 * y1 + q * x2 * y2 = dis.y * x2
		 * p * (x1 * y2 - x2 * y1) = dis.x * y2 - dis.y * x2
		 */
		const int Kq = x1 * y2 - x2 * y1, Bq = dis.y * x1 - dis.x * y1;
		if (Bq % Kq != 0) {
			cout << "No\n";
			continue;
		}
		const int Kp = x1 * y2 - x2 * y1, Bp = dis.x * y2 - dis.y * x2;
		if (Bp % Kp != 0) {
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
