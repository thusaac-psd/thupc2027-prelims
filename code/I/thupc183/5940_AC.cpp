#include <bits/stdc++.h>
using namespace std;

#define int long long

int t, x[3], y[3], u[3], v[3];

signed main() {
	scanf("%lld", &t);
	while (t--) {
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", &x[i], &y[i]);
		}
		for (int i = 0; i < 3; i++) {
			scanf("%lld%lld", &u[i], &v[i]);
		}
		vector<pair<int, int>> xx, uu, yy, vv;
		for (int i = 0; i < 3; i++) {
			xx.emplace_back(x[(i + 1) % 3] - x[i], y[(i + 1) % 3] - y[i]);
			uu.emplace_back(u[(i + 1) % 3] - u[i], v[(i + 1) % 3] - v[i]);
		}
		yy = xx;
		vv = uu;
		sort(yy.begin(), yy.end());
		sort(vv.begin(), vv.end());
		if (yy != vv) {
			puts("NO");
			continue;
		}
		if (xx[0] == uu[0] && xx[1] == uu[1] && xx[2] == uu[2]) {
			;
		} else if (xx[0] == uu[1] && xx[1] == uu[0] && xx[2] == uu[2]) {
			x[1] = x[0] + x[2] - x[1];
			y[1] = y[0] + y[2] - y[1];
		} else if (xx[0] == uu[0] && xx[1] == uu[2] && xx[2] == uu[1]) {
			x[2] = x[0] + x[1] - x[2];
			y[2] = y[0] + y[1] - y[2];
		} else if (xx[0] == uu[2] && xx[1] == uu[1] && xx[2] == uu[0]) {
			x[0] = x[1] + x[2] - x[0];
			y[0] = y[1] + y[2] - y[0];
		} else if (xx[0] == uu[1] && xx[1] == uu[2] && xx[2] == uu[0]) {
			x[1] = x[0] + x[2] - x[1];
			y[1] = y[0] + y[2] - y[1];
			x[0] = x[1] + x[2] - x[0];
			y[0] = y[1] + y[2] - y[0];
		} else if (xx[0] == uu[2] && xx[1] == uu[0] && xx[2] == uu[1]) {
			x[2] = x[0] + x[1] - x[2];
			y[2] = y[0] + y[1] - y[2];
			x[0] = x[1] + x[2] - x[0];
			y[0] = y[1] + y[2] - y[0];
		}
		// printf("%lld %lld %lld %lld %lld %lld\n", x[0], y[0], x[1], y[1], x[2], y[2]);
		pair<int, int> p = {x[1] - x[0], y[1] - y[0]}, q = {x[2] - x[1], y[2] - y[1]}, r = {u[0] - x[0], v[0] - y[0]};
		pair<int, int> pp = {3 * p.first, 3 * p.second}, qq = {p.first - q.first, p.second - q.second};
		// printf("%lld %lld %lld %lld %lld %lld\n", pp.first, pp.second, qq.first, qq.second, r.first, r.second);
		if ((__int128)qq.first * pp.second - (__int128)pp.first * qq.second == 0) {
			if ((__int128)r.first * pp.second - (__int128)pp.first * r.second == 0) {
				if (pp.first == 0 && pp.second == 0 && qq.first == 0 && qq.second == 0) {
					puts(r.first == 0 && r.second == 0 ? "YES" : "NO");
				} else if (pp.first == 0 && pp.second == 0) {
					puts((qq.first == 0 ? r.second % qq.second == 0 : r.first % qq.first == 0) ? "YES" : "NO");
				} else if (qq.first == 0 && qq.second == 0) {
					puts((pp.first == 0 ? r.second % pp.second == 0 : r.first % pp.first == 0) ? "YES" : "NO");
				} else {
					int ppp = pp.first, qqq = qq.first, rrr = r.first;
					if (ppp == 0) {
						ppp = pp.second;
						qqq = qq.second;
						rrr = r.second;
					}
					puts(rrr % __gcd(ppp, qqq) == 0 ? "YES" : "NO");
				}
			} else {
				puts("NO");
			}
		} else {
			// printf("%lld %lld %lld\n", (int)((__int128)r.first * pp.second - (__int128)r.second * pp.first), (int)((__int128)r.first * qq.second - (__int128)r.second * qq.first), (int)((__int128)qq.first * pp.second - (__int128)pp.first * qq.second));
			if (((__int128)r.first * pp.second - (__int128)r.second * pp.first) % ((__int128)qq.first * pp.second - (__int128)pp.first * qq.second) == 0 && ((__int128)r.first * qq.second - (__int128)r.second * qq.first) % ((__int128)qq.first * pp.second - (__int128)pp.first * qq.second) == 0) {
				puts("YES");
			} else {
				puts("NO");
			}
		}
	}
}
