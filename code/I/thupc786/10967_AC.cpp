#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 10;
int T, x[maxn], y[maxn], u[maxn], v[maxn];
int ax, ay, bx, by, cx, cy, dx, dy;
int det(int px, int py, int qx, int qy) {
	return px * qy - py * qx;
}
bool eq(int px, int py, int qx, int qy) {
	return px == qx && py == qy;
}
bool shape() {
	if (eq(ax, ay, cx, cy) && eq(bx, by, dx, dy)) return 1;
	if (eq(-bx, -by, cx, cy) && eq(-ax, -ay, dx, dy)) return 1;
	if (eq(bx - ax, by - ay, cx, cy) && eq(bx, by, dx, dy)) return 1;
	if (eq(ax, ay, cx, cy) && eq(ax - bx, ay - by, dx, dy)) return 1;
	if (eq(-bx, -by, cx, cy) && eq(ax - bx, ay - by, dx, dy)) return 1;
	if (eq(bx - ax, by - ay, cx, cy) && eq(-ax, -ay, dx, dy)) return 1;
	return 0;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> T;
	while (T--) {
		for (int i = 1; i <= 3; i++) cin >> x[i] >> y[i];
		for (int i = 1; i <= 3; i++) cin >> u[i] >> v[i];
		ax = x[2] - x[1], ay = y[2] - y[1];
		bx = x[3] - x[1], by = y[3] - y[1];
		cx = u[2] - u[1], cy = v[2] - v[1];
		dx = u[3] - u[1], dy = v[3] - v[1];
		bool ok = shape();
		if (ok) {
			int wx = u[1] - x[1], wy = v[1] - y[1];
			int D = det(ax, ay, bx, by), nu = det(wx, wy, bx, by), nv = det(ax, ay, wx, wy);
			if (nu % D || nv % D) ok = 0;
			else if (((nu / D) - (nv / D)) % 3) ok = 0;
		}
		cout << (ok ? "Yes\n" : "No\n");
	}
	return 0;
}