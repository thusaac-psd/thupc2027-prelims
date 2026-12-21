#include <bits/stdc++.h>
using namespace std;
#define int long long
int T;
int px[4], py[4], qx[4], qy[4];
pair<int, int> e[4], f[4];
__int128 det(int ax, int ay, int bx, int by) {
	return (__int128)ax * by - (__int128)ay * bx;
}
signed main() {
	cin >> T;
	while (T--) {
		for (int i = 1; i <= 3; ++i) cin >> px[i] >> py[i];
		for (int i = 1; i <= 3; ++i) cin >> qx[i] >> qy[i];
		for (int i = 1; i <= 3; ++i) {
			int j = i % 3 + 1;
			e[i] = {px[j] - px[i], py[j] - py[i]};
			f[i] = {qx[j] - qx[i], qy[j] - qy[i]};
		}
		sort(e + 1, e + 4), sort(f + 1, f + 4);
		bool ok = (e[1] == f[1] && e[2] == f[2] && e[3] == f[3]);
		int ux = px[2] - px[1], uy = py[2] - py[1];
		int vx = px[3] - px[1], vy = py[3] - py[1];
		int ax = 2 * ux - vx, ay = 2 * uy - vy;
		int bx = 2 * vx - ux, by = 2 * vy - uy;
		__int128 D = det(ax, ay, bx, by);
		int tx = qx[1] - px[1], ty = qy[1] - py[1];
		if (ok && det(tx, ty, bx, by) % D == 0 && det(ax, ay, tx, ty) % D == 0) cout << "Yes\n";
		else cout << "No\n";
	}
	return 0;
}