#include <bits/stdc++.h>
using ll = long long;

ll ab(ll x) {
	return x < 0 ? -x : x;
}
ll m3(ll x) {
	return (x % 3 + 3) % 3;
}

int main() {
	int T; scanf("%d", &T);
	while (T--) {
		ll x0, y0, x1, y1, x2, y2;
		ll u0, v0, u1, v1, u2, v2;
		scanf("%lld%lld%lld%lld%lld%lld", &x0, &y0, &x1, &y1, &x2, &y2);
		scanf("%lld%lld%lld%lld%lld%lld", &u0, &v0, &u1, &v1, &u2, &v2);
		x1 -= x0; y1 -= y0; x2 -= x0; y2 -= y0; u0 -= x0; v0 -= y0; u1 -= x0; v1 -= y0; u2 -= x0; v2 -= y0;
		ll fac = x1 * y2 - x2 * y1;
		auto process = [=](ll x, ll y, ll &u, ll &v) -> bool {
			ll a = x1 * y - x * y1;
			if (a % fac) return false;
			u = a / fac;
			a = x * y2 - x2 * y;
			if (a % fac) return false;
			v = a / fac; return true;
		};
		
		bool ok = false;
		if (process(u0, v0, u0, v0) && process(u1, v1, u1, v1) && process(u2, v2, u2, v2)) {
			if (m3(u0 - v0) == 0 && m3(u1 - v1) == 2 && m3(u2 - v2) == 1) {
				u1 -= u0; v1 -= v0; u2 -= u0; v2 -= v0;
				ok = ab(u1) <= 1 && ab(v1) <= 1 && ab(u2) <= 1 && ab(v2) <= 1 && ab(u1 - u2) <= 1 && ab(v1 - v2) <= 1;
			}
		}
		printf(ok ? "Yes\n" : "No\n");
	}
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 0 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/