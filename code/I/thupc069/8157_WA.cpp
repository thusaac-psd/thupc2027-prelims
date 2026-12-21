#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
int t;
int x[3], y[3], u[3], v[3];
inline bool cmp(int p, int q, int r, int s) {
	return (LL)p * s == (LL)r * q;
}
__int128 mygcd(__int128 a, __int128 b) {
	return b ? mygcd(b, a % b) : a;
}
void solve() {
	cin >> x[0] >> y[0] >> x[1] >> y[1] >> x[2] >> y[2];
	cin >> u[0] >> v[0] >> u[1] >> v[1] >> u[2] >> v[2];
	__int128 d = gcd(gcd(x[0], x[1]), x[2]);
	if (!d && (u[0] || u[1] || u[2])) {
		cout << "No\n";
		return;
	}
	if (d && (u[0] % d || u[1] % d || u[2] % d)) {
		cout << "No\n";
		return;
	}
	if (d) x[0] /= d, x[1] /= d, x[2] /= d, u[0] /= d, u[1] /= d, u[2] /= d;
	d = gcd(gcd(y[0], y[1]), y[2]);
	if (!d && (v[0] || v[1] || v[2])) {
		cout << "No\n";
		return;
	}
	if (d && (v[0] % d || v[1] % d || v[2] % d)) {
		cout << "No\n";
		return;
	}
	if (d) y[0] /= d, y[1] /= d, y[2] /= d, v[0] /= d, v[1] /= d, v[2] /= d;
	int a[3] = {x[1] - x[0], x[2] - x[1], x[0] - x[2]},
	b[3] = {y[1] - y[0], y[2] - y[1], y[0] - y[2]};
	bool flag = false;
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++) {
			if (i != j && u[1] - u[0] == a[i] && v[1] - v[0] == b[i] &&
			u[2] - u[1] == a[j] && v[2] - v[1] == b[j]) {
				flag = true;
				break;
			}
		}
	if (!flag) {
		cout << "No\n";
		return;
	}
	u[0] -= x[0], v[0] -= y[0];
	LL p[3] = {(LL)x[0] + x[1] - (x[2] << 1), (LL)x[0] + x[2] - (x[1] << 1), (LL)x[1] + x[2] - (x[0] << 1)},
	q[3] = {(LL)y[0] + y[1] - (y[2] << 1), (LL)y[0] + y[2] - (y[1] << 1), (LL)y[1] + y[2] - (y[0] << 1)};
	d = gcd(gcd(p[0], p[1]), p[2]);
	if (!d && u[0] || d && u[0] % d) {
		cout << "No\n";
		return;
	}
	d = gcd(gcd(q[0], q[1]), q[2]);
	if (!d && v[0] || d && v[0] % d) {
		cout << "No\n";
		return;
	}
	__int128 f = (__int128)p[1] * q[0] - (__int128)q[1] * p[0], g = (__int128)p[2] * q[0] - (__int128)q[2] * p[0],
	h = (__int128)u[0] * q[0] - (__int128)v[0] * p[0];
	d = mygcd(f, g);
	if (!d && h || d && h % d) {
		cout << "No\n";
		return;
	}
	cout << "Yes\n";
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> t;
	while (t--) solve();
	return 0;
}
