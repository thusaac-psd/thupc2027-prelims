#include <bits/stdc++.h>
using namespace std;
using ll = __int128;
#define L(i, l, r) for (ll i = (l); i <= (r); i ++)
#define R(i, r, l) for (ll i = (r); i >= (l); i --)
namespace Sednorote {
	long long x1, y1, x2, y2, x3, y3;
	long long u1, v1, u2, v2, u3, v3;
	bool py(ll a, ll b, ll c, ll d, ll e, ll f, ll A, ll B, ll C, ll D, ll E, ll F, ll id1, ll id2, ll id3) {
		if (A - a != C - c || A - a != E - e || B - b != D - d || B - b != F - f) return 0;
		ll delx = A - a, dely = B - b;
		ll u = c - a, v = d - b, x = e - a, y = f - b;
		if (v * x == u * y) {
			if (delx * v == dely * u) return 1;
			return 0;
		}
		ll t1 = v * delx - u * dely, t2 = v * x - u * y;
		if (t1 % t2 != 0) return 0;
		ll m2 = t1 / t2;
		ll m1;
		if (u != 0) {
			ll t3 = delx - m2 * x, t4 = u;
			if (t3 % t4 != 0) return 0;
			m1 = t3 / t4;
		} else {
			ll t3 = dely - m2 * y, t4 = v;
			if (t3 % t4 != 0) return 0;
			m1 = t3 / t4;
		}
		// if (id1 == 2 && id2 == 3 && id3 == 1) {
		// 	cout << a << ' ' << b << ' ' << c << ' ' << d << ' ' << e << ' ' << f << ' ' << A << ' ' << B << "***\n";
		// 	cout << u << ' ' << v << ' ' << x << ' ' << y << ' ' << delx << ' ' << dely << ' ' << m1 << ' ' << m2 << "&&&\n";
		// }
		// swap(m1, m2);
		ll h = (m1 - m2) % 3;
		h = (h + 3) % 3;
		if (h == 0) {
			if (id1 != 1 || id2 != 2 || id3 != 3) return 0;
		} else if (h == 1) {
			if (id1 != 3 || id2 != 1 || id3 != 2) return 0;
		} else if (h == 2) {
			if (id1 != 2 || id2 != 3 || id3 != 1) return 0;
		}
		// cout << m1 << ' ' << m2 << "***\n";
		return 1;
	}
	void sol() {
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
		cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
		bool ans = (py(x1, y1, x2, y2, x3, y3, u1, v1, u2, v2, u3, v3, 1, 2, 3) || py(x2, y2, x3, y3, x1, y1, u1, v1, u2, v2, u3, v3, 2, 3, 1) || py(x3, y3, x1, y1, x2, y2, u1, v1, u2, v2, u3, v3, 3, 1, 2));
		ans |= (py(x1, y1, x2, y2, x1 + x2 - x3, y1 + y2 - y3, u1, v1, u2, v2, u3, v3, 1, 2, 3) || py(x2, y2, x1 + x2 - x3, y1 + y2 - y3, x1, y1, u1, v1, u2, v2, u3, v3, 2, 3, 1) || py(x1 + x2 - x3, y1 + y2 - y3, x1, y1, x2, y2, u1, v1, u2, v2, u3, v3, 3, 1, 2));
		if (ans) cout << "Yes\n";
		else cout << "No\n";
	}
	void main() {
		long long t;
		cin >> t;
		while (t--) {
			sol();
		}
	}
} 
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	Sednorote::main();
	return 0;
}
