#include <bits/stdc++.h>
using namespace std;

int T;

struct point {
	int x, y;
	point operator + (point a) {
		return {x + a.x, y + a.y};
	}
	point operator - (point a) {
		return {x - a.x, y - a.y};
	}
	point operator * (int k) {
		return {x * k, y * k};
	}
	bool operator == (point a) {
		return x == a.x && y == a.y;
	}
};

array<point, 3> a[6];

int main() {
	scanf("%d", &T);
	while (T--) {
		point x, y, z, p, q, r;
		scanf("%d%d", &x.x, &x.y);
		scanf("%d%d", &y.x, &y.y);
		scanf("%d%d", &z.x, &z.y);
		scanf("%d%d", &p.x, &p.y);
		scanf("%d%d", &q.x, &q.y);
		scanf("%d%d", &r.x, &r.y);
		a[0] = {x, y, z};
		a[1] = a[0];
		a[1][0] = a[1][1] + a[1][2] - a[1][0];
		a[2] = a[0];
		a[2][1] = a[2][0] + a[2][2] - a[2][1];
		a[3] = a[1];
		a[3][1] = a[3][0] + a[3][2] - a[3][1];
		a[4] = a[2];
		a[4][0] = a[4][1] + a[4][2] - a[4][0];
		a[5] = a[3];
		a[5][0] = a[5][1] + a[5][2] - a[5][0];
		bool flag = false;
		for (int i = 0; i < 6; i++) {
			point u = p - a[i][0], v = q - a[i][1], w = r - a[i][2];
			if (u == v && v == w) {
				point b = a[i][0] + a[i][1] - a[i][2] * 2, c = a[i][1] + a[i][2] - a[i][0] * 2;
				long long t = 1LL * b.x * c.y - 1LL * b.y * c.x;
				long long t2 = 1LL * u.x * c.y - 1LL * u.y * c.x;
				long long t3 = 1LL * b.x * u.y - 1LL * b.y * u.x;
				if (t && t2 % t == 0 && t3 % t == 0) {
					printf("Yes\n");
					flag = true;
					break;
				} else if (!t2 && !t3) {
					int d = __gcd(b.x, c.x);
					if ((d && u.x % d == 0) || (!d && !u.x && !u.y)) {
						printf("Yes\n");
						flag = true;
					}
				}
			}
		}
		if (!flag)
			printf("No\n");
	}
}