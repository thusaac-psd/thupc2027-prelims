#include <bits/stdc++.h>

using namespace std;

using i64 = long long;

struct Point {
	i64 x, y;
	Point() : x(0), y(0) {}
	Point(i64 x, i64 y) : x(x), y(y) {}
	Point operator + (const Point& a) const { return Point(x + a.x, y + a.y); }
	Point operator - (const Point& a) const { return Point(x - a.x, y - a.y); }
	Point operator * (i64 k) const { return Point(x * k, y * k); }
	friend i64 dot(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
	friend i64 cross(const Point& a, const Point& b) { return a.x * b.y - a.y * b.x; }
	bool operator == (const Point& a) const { return x == a.x && y == a.y; } 
	friend istream& operator >> (istream& is, Point& a) { return is >> a.x >> a.y; }
	friend ostream& operator << (ostream& os, const Point& a) { return os << "(" << a.x << "," << a.y << ")"; }
};

bool solve(Point p1, Point p2, Point p3, Point q1, Point q2, Point q3) {
	for (int b1 : {0, 1}) {
		for (int b2 : {0, 1}) {
			for (int b3 : {0, 1}) {
				for (auto v : {p2 + p3 - p1, p3 + p1 - p2, p1 + p2 - p3}) {
					if (v.x ? ((q1 - p1).x % v.x != 0) : ((q1 - p1).x != 0)) {
						continue;
					}
					i64 k = v.x ? (q1 - p1).x / v.x : 0;
					if (q1 - p1 == v * k && q2 - p2 == v * k && q3 - p3 == v * k) {
//						cerr << p1 << ' ' << p2 << ' ' << p3 << ' ' << q1 << ' ' << q2 << ' ' << q3 << ' ' << v << ' ' << k << '\n';
						return true;
					}
				}
				p3 = p1 + p2 - p3;
			}
			p2 = p3 + p1 - p2;
		}
		p1 = p2 + p3 - p1;
	}
	return false;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int T;
	cin >> T;
	while (T--) {
		Point p1, p2, p3, q1, q2, q3;
		cin >> p1 >> p2 >> p3 >> q1 >> q2 >> q3;
		cout << (solve(p1, p2, p3, q1, q2, q3) ? "Yes\n" : "No\n");
	}
	return 0;
}