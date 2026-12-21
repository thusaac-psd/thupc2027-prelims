#include <iostream>
#include <algorithm>
using namespace std;

#define int long long

int T, x1, x2, x3, y1, y2, y3;
int X1, X2, X3, Y1, Y2, Y3;

const int NOSL = 1e18;
pair<int, int> work(int ux, int uy, int vx, int vy, int wx, int wy) {
	// 解二元一次方程组
	// ux * u + vx * v = wx
	// uy * u + vy * v = wy
	int a = ux, b = vx, c = -wx;
	int m = uy, n = vy, o = -wy;
	int U1 = c * n - b * o, U2 = b * m - a * n;
	int V1 = a * o - c * m, V2 = b * m - a * n;
	if (U1 % U2) return {NOSL, NOSL};
	if (V1 % V2) return {NOSL, NOSL};
	return {U1 / U2, V1 / V2};
}

signed main() {
	ios :: sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	for (cin >> T; T --; ) {
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
		cin >> X1 >> Y1 >> X2 >> Y2 >> X3 >> Y3;
		// 平移
		x2 -= x1, x3 -= x1;
		X1 -= x1, X2 -= x1, X3 -= x1;
		y2 -= y1, y3 -= y1;
		Y1 -= y1, Y2 -= y1, Y3 -= y1;
		x1 = 0, y1 = 0;
		// 分解向量
		auto [s1, t1] = work(x2, y2, x3, y3, X1, Y1);
		if (s1 == NOSL || t1 == NOSL) { cout << "No\n"; continue; }
		auto [s2, t2] = work(x2, y2, x3, y3, X2, Y2);
		if (s2 == NOSL || t2 == NOSL) { cout << "No\n"; continue; }
		auto [s3, t3] = work(x2, y2, x3, y3, X3, Y3);
		if (s3 == NOSL || t3 == NOSL) { cout << "No\n"; continue; }
		// 首先要相邻
		int sl = min(min(s1, s2), s3), sr = max(max(s1, s2), s3);
		int tl = min(min(t1, t2), t3), tr = max(max(t1, t2), t3);
		if (sr - sl != 1 || tr - tl != 1) cout << "No\n";
		// 然后等和线
		else if (((t1 - s1) % 3 + 3) % 3 != 0) cout << "No\n";
		else if (((t2 - s2) % 3 + 3) % 3 != 2) cout << "No\n";
		else if (((t3 - s3) % 3 + 3) % 3 != 1) cout << "No\n";
		else cout << "Yes\n";
	} return 0;
}