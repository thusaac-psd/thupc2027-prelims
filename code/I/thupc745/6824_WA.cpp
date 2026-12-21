#include<bits/stdc++.h>
using namespace std;
struct YHY {
	long long x, y;
	bool shifou(YHY a) {
		if (x == a.x && y == a.y) {
			return 1;
		} else {
			return 0;
		}
	}
};
struct YHY1 {
	YHY a, b, c;
	bool shifou1(YHY1 d) {
		bool f1 = a.shifou(d.a);
		bool f2 = b.shifou(d.b);
		bool f3 = c.shifou(d.c);
		bool r;
		if (f1 == 1 && f2 == 1 && f3 == 1) {
			r = 1;
		} else {
			r = 0;
		}
		return r;
	}
};

set<tuple<long long, long long, long long>> get(long long s1, long long s2, long long s3) {
	long long r1 = s2 - s3;
	long long r2 = s3 - s1;
	long long r3 = s1 - s2;
	set<tuple<long long, long long, long long>> vis;
	queue<tuple<long long, long long, long long>> q;
	auto st = make_tuple(r1, r2, r3);
	q.push(st);
	vis.insert(st);
	while (!q.empty()) {
		auto [x, y, z] = q.front();
		q.pop();
		auto t1 = make_tuple(x, z, y);
		auto t2 = make_tuple(z, y, x);
		auto t3 = make_tuple(y, x, z);
		if (!vis.count(t1)) {
			vis.insert(t1);
			q.push(t1);
		}
		if (!vis.count(t2)) {
			vis.insert(t2);
			q.push(t2);
		}
		if (!vis.count(t3)) {
			vis.insert(t3);
			q.push(t3);
		}
	}
	return vis;
}

bool one(long long s1, long long s2, long long s3, long long t1, long long t2, long long t3) {
	auto se = get(s1, s2, s3);
	long long rr1 = t2 - t3;
	long long rr2 = t3 - t1;
	long long rr3 = t1 - t2;
	return se.count(make_tuple(rr1, rr2, rr3));
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t;
	cin >> t;
	for (int i = 1; i <= t; i++) {
		long long x1, y1, x2, y2, x3, y3;
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
		long long u1, v1, u2, v2, u3, v3;
		cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
		bool okx = one(x1, x2, x3, u1, u2, u3);
		bool oky = one(y1, y2, y3, v1, v2, v3);
		bool fl = (okx && oky);
		if (fl == 1) {
			cout << "Yes" << endl;
		} else {
			cout << "No" << endl;
		}
	}
	return 0;
}
