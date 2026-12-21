#include <bits/stdc++.h>

using namespace std;
using ll = long long;
//#define int ll
#define y1 YYY

ll t, x1, x2, y1, y2, x3, y3, x4, y4, x5, y5, x6, y6;

//pair<int, int> exgcd(int a, int b) {
//	if (b == 0) return {1, 0};
//	pair<int, int> res = exgcd(b, a % b);
//	return {res.second, res.first - a / b * res.second};
//}
//int lcm(int x, int y) {
//	return x * y / __gcd(x, y);
//}
//bool check(int x1, int y1, int x2, int y2, int dx1, int dy1, int dx2, int dy2) {
//	if (abs(dx1) == abs(dy2) && abs(dx2) == abs(dy1)) return 0;
//	cout << dx1 << " " << dy1 << " " << dx2 << " " << dy2 << "\n";
//	int needx = x2 - x1, needy = y2 - y1;
//	if (dx1 == 0 && dx2 == 0 && dy1 == 0 && dy2 == 0) return (needx == 0 && needy == 0);
//	if (dx1 * dy2 - dx2 * dy1 != 0) {
//		return ((needx * dy2 - needy * dx2) % (dx1 * dy2 - dx2 * dy1) == 0 && (needy * dx1 - needx * dy1) % (dx1 * dy2 - dx2 * dy1) == 0);
//	}
//	if (dx1 == 0 && dx2 == 0) {
//		if (needx != 0) return 0;
//		return (needy % __gcd(dy1, dy2) == 0);
//	}
//	else if (needx % __gcd(dx1, dx2)) return 0;
//	if (dy1 == 0 && dy2 == 0) {
//		if (needy != 0) return 0;
//		return (needx % __gcd(dx1, dx2) == 0);
//	}
//	else if (needy % __gcd(dy1, dy2)) return 0;
//	if (dx1 * needy - dy1 * needx != 0) return 0;
//	int need_move_x_1 = exgcd(dx1, dx2).first * (needx / __gcd(dx1, dx2));
//	int can_more_move_x_1 = (dx1 == 0 ? 1 : lcm(dx1, dx2) / dx1);
//	int need_move_x_2 = exgcd(dx1, dx2).second * (needx / __gcd(dx1, dx2));
//	int can_more_move_x_2 = (dx2 == 0 ? 1 : lcm(dx1, dx2) / dx2);
//	int need_move_y_1 = exgcd(dy1, dy2).first * (needy / __gcd(dy1, dy2));
//	int can_more_move_y_1 = (dy1 == 0 ? 1 : lcm(dy1, dy2) / dy1);
//	int need_move_y_2 = exgcd(dy1, dy2).second * (needy / __gcd(dy1, dy2));
//	int can_more_move_y_2 = (dy2 == 0 ? 1 : lcm(dy1, dy2) / dy2);
//	// 1 的操作次数 - need_move_x_1 是 can_more_move_x_1 的倍数
//	// 1 的操作次数 - need_move_y_1 是 can_more_move_y_1 的倍数
//	// 2 的操作次数 - need_move_x_2 是 can_more_move_x_2 的倍数
//	// 2 的操作次数 - need_move_y_2 是 can_more_move_y_2 的倍数
//	// now_move_1 + k * can_more_move_x_1 - need_move_y_1 是 can_more_move_y_1 的倍数
//	// now_move_2 + k * can_more_move_x_2 - need_move_y_2 是 can_more_move_y_2 的倍数
//	int now_move_1 = need_move_x_1, now_move_2 = need_move_x_2;
//	int now_1 = now_move_1 - need_move_y_1, now_2 = now_move_2 - need_move_y_2;
//	if (-now_1 % __gcd(can_more_move_x_1, can_more_move_y_1) || -now_2 % __gcd(can_more_move_x_2, can_more_move_y_2)) return 0;
//	int need_1 = exgcd(can_more_move_x_1, can_more_move_y_1).first * (-now_1 / __gcd(can_more_move_x_1, can_more_move_y_1));
//	int more_1 = lcm(can_more_move_x_1, can_more_move_y_1) / can_more_move_x_1;
//	int need_2 = exgcd(can_more_move_x_2, can_more_move_y_2).first * (now_2 / __gcd(can_more_move_x_2, can_more_move_y_2));
//	int more_2 = lcm(can_more_move_x_2, can_more_move_y_2) / can_more_move_x_2;
//	return ((need_1 - need_2) % __gcd(more_1, more_2) == 0);
//}
bool chk(ll a1, ll b1, ll a2, ll b2, ll a3, ll b3) {
	if (a1 - a2 == x4 - x5 && a2 - a3 == x5 - x6 && b1 - b2 == y4 - y5 && b2 - b3 == y5 - y6) {
//        long double x0 = ((a3 - a2) * (a3 - a2) * a1 - (b2 - b3) * (a3 - a2) * b1 - (b2 - b3) * (a2 * b3 - a3 * b2)) * 1. / ((b2 - b3) * (b2 - b3) + (a3  - a2) * (a3 - a2));
//		ll dx1 = x4 - x5, dy1 = y4 - y5,
//		dx2 = x4 - x6, dy2 = y4 - y6,
//		dx3 = x5 - x6, dy3 = y5 - y6;
//		cout << x4 << " " << y4 << " " << a1 << " " << b1 << " " << dx1 << " " << dy1 << " " << dx2 << " " << dy2 << " " << dx3 << " " << dy3 << "\n";
//		return check(x4, y4, a1, b1, dx1, dy1, dx2, dy2) ||
//		check(x4, y4, a1, b1, dx3, dy3, dx2, dy2) ||
//		check(x4, y4, a1, b1, dx1, dy1, dx3, dy3);
		ll x0 = x5 + x6 - x4, y0 = y5 + y6 - y4, dx = x4 - x0, dy = y5 - y0, nx = x4 - a1, ny = y4 - b1;
		if (dx == 0 && dy == 0) {
			if (a1 == x4 && b1 == y4) return 1;
			return 0;
		} else if (dx == 0) {
			if (ny % dy) return 0;
			if (abs(ny / dy) & 1) return 0;
			return 1;
		} else if (dy == 0) {
			if (nx % dx) return 0;
			if (abs(nx / dx) & 1) return 0;
			return 1;
		}
		if (ny % dy || nx % dx) return 0;
		ll wx = abs(nx / dx), wy = abs(ny / dy);
		if (abs(wx - wy) & 1) return 0;
//		cerr <<
		return 1;
	}
	return 0;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
		cout << (chk(x1, y1, x2, y2, x3, y3) || chk(x2 + x3 - x1, y2 + y3 - y1, x2, y2, x3, y3) || chk(x1, y1, x1 + x3 - x2, y1 + y3 - y2, x3, y3) || chk(x1, y1, x2, y2, x1 + x2 - x3, y1 + y2 - y3) ? "Yes\n" : "No\n");
//		ll x0 = x2 + x3 - x1,y0 = y2 + y3 - y1,dx = x1 - x0,dy = y1 - y0;

	}
}