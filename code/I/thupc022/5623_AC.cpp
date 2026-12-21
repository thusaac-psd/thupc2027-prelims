#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

int T;

inline void solve() {
	ll x1, y1, x2, y2, x3, y3;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	ll u1, v1, u2, v2, u3, v3;
	cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	auto check = [&]() -> bool {
		if (x2 - x1 != u2 - u1) {
			return 0;
		}
		if (y2 - y1 != v2 - v1) {
			return 0;
		}
		if (x3 - x1 != u3 - u1) {
			return 0;
		}
		if (y3 - y1 != v3 - v1) {
			return 0;
		}
		ll dx1 = x2 - x1, dy1 = y2 - y1;
		ll dx2 = x3 - x1, dy2 = y3 - y1;
		ll x = u1 - x1, y = v1 - y1;
		ll a = (x * dy2 - y * dx2) / (dx1 * dy2 - dy1 * dx2);
		ll b = (x * dy1 - y * dx1) / (dx2 * dy1 - dy2 * dx1);
		if (a * dx1 + b * dx2 != x || a * dy1 + b * dy2 != y) {
			return 0;
		}
		return (a - b) % 3 == 0;
	};
	auto op = [&](int o) {
		if (o == 1) {
			x1 = x2 + x3 - x1;
			y1 = y2 + y3 - y1;
		} else if (o == 2) {
			x2 = x1 + x3 - x2;
			y2 = y1 + y3 - y2;
		} else {
			x3 = x1 + x2 - x3;
			y3 = y1 + y2 - y3;
		}
	};
	if (check()) {
		cout << "Yes\n";
		return;
	}
	for (int i = 1; i <= 3; ++i) {
		op(i);
		if (check()) {
			cout << "Yes\n";
			return;
		}
		op(i);
	}
	for (int i = 1; i <= 3; ++i) {
		for (int j = 1; j <= 3; ++j) {
			op(i);
			op(j);
			if (check()) {
				cout << "Yes\n";
				return;
			}
			op(j);
			op(i);
		}
	}
	cout << "No\n";
}

int main() {
#ifdef LOCAL
	assert(freopen("test.in", "r", stdin));
	assert(freopen("test.out", "w", stdout));
#endif
	cin.tie(nullptr) -> sync_with_stdio(false);
	cin >> T;
	while (T--) {
		solve();
	}
	return 0;
}
