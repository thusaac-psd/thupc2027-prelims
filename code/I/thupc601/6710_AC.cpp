#include <bits/stdc++.h>

#define int long long

struct Vector {
	int x, y;
	
	Vector operator + (const Vector &rhs) const {
		return {x + rhs.x, y + rhs.y};
	}
	
	Vector operator - (const Vector &rhs) const {
		return {x - rhs.x, y - rhs.y};
	}
	
	int operator * (const Vector &rhs) const {
		return x * rhs.x + y * rhs.y;
	}
	
	bool operator == (const Vector &rhs) const {
		return x == rhs.x && y == rhs.y;
	}
};

#define Point Vector

int square(int x) {
	return x * x;
}

int dis(Point a, Point b) {
	return square(a.x - b.x) + square(a.y - b.y);
}

int cross(Vector a, Vector b) {
	return a.x * b.y - a.y * b.x;
}

std::vector<Point> get(std::vector<Point> p, int i) {
	int sumx = p[0].x + p[1].x + p[2].x;
	int sumy = p[0].y + p[1].y + p[2].y;
	p[i].x = sumx - p[i].x * 2;
	p[i].y = sumy - p[i].y * 2;
	return p;
}

void print(std::vector<Point> p) {
	for (int i = 0; i < 3; i++) {
		std::cout << "  " << p[i].x << " " << p[i].y;
	}
	std::cout << '\n';
}

bool get(Point a, Point b, Point c) {
	int det = a.x * b.y - b.x * a.y;
	int X = c.x * b.y - b.x * c.y;
	int Y = a.x * c.y - c.x * a.y;
//	std::cout << "      " << X << " " << Y << " " << det << '\n';
	return X % det == 0 && Y % det == 0;
}

void solve() {
	std::vector<Point> p(3), q(3);
	
	for (int i = 0; i < 3; i++) {
		std::cin >> p[i].x >> p[i].y;
	}
	
	for (int i = 0; i < 3; i++) {
		std::cin >> q[i].x >> q[i].y;
	}
	
	std::vector<int> dp, dq;
	for (int i = 0; i < 3; i++) {
		for (int j = i + 1; j < 3; j++) {
			dp.push_back(dis(p[i], p[j]));
			dq.push_back(dis(q[i], q[j]));
		}
	}
	std::sort(dp.begin(), dp.end());
	std::sort(dq.begin(), dq.end());
	if (dp != dq) {
		std::cout << "No\n";
		return ;
	}
	
	std::vector<std::array<int, 3>> c(3);
	
	for (int k = 0; k <= 2; k++) {
		std::swap(p[k], p[0]);
		
		std::vector<std::vector<Point>> pp(1);
		pp[0] = p;
		for (int i = 1; ; i ^= 3) {
			auto tmp = get(pp.back(), i);
			if (tmp == p) break;
			pp.push_back(tmp);
		}
		
		std::vector<std::vector<Point>> ppp;
		for (auto t : pp) {
			ppp.push_back(get(t, 0));
		}
		
		std::vector<Point> v;
		
		for (int i = 0; i <= 1; i++) {
			auto tmp = ppp[i][0] - pp[i][0];
//			std::cout << "  " << tmp.x << " " << tmp.y << "\n";
			v.push_back(tmp);
		}
		
		for (int i = 0; i < 3; i++) {
			if (get(v[0], v[1], q[i] - p[0])) {
				c[k][i] = 1;
			}
		}
	}
	
	int ok = 1;
	for (int i = 0; i < 3; i++) {
		if (!c[i][i]) {
			ok = 0;
			break;
		}
	}
	if (ok) {
		std::cout << "Yes\n";
		return ;
	}
	
	std::cout << "No\n";
}

signed main() {
	#ifdef LOCAL
		freopen("data.in", "r", stdin);
//		freopen("data.out", "w", stdout);
	#endif
	
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	int t = 1;
	
	std::cin >> t;
	
	while (t--) {
		solve();
	}
	
	return 0;
}
