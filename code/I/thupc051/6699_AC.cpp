#include <bits/stdc++.h>

using namespace std;
using ll = long long;

ll test, x_1, y_1, x_2, y_2, x_3, y_3, u_1, v_1, u_2, v_2, u_3, v_3;

__int128 my_abs(__int128 x) {
	return x < 0 ? -x : x;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> test;
	while (test--) {
		cin >> x_1 >> y_1 >> x_2 >> y_2 >> x_3 >> y_3;
		cin >> u_1 >> v_1 >> u_2 >> v_2 >> u_3 >> v_3;
		__int128 dx12 = x_2 - x_1, dy12 = y_2 - y_1;
		__int128 dx23 = x_3 - x_2, dy23 = y_3 - y_2;
		// Y = (dy12 / dx12)(X - x_1) + y_1
		// Y * dx12 = X * dy12 - x_1 * dy12 + y_1 * dx12
		__int128 A1 = dy12, B1 = -dx12, C1 = x_1 * dy12 - y_1 * dx12;
		bool flag = true;
		auto solve = [&](__int128 x, __int128 y) -> pair<__int128, __int128> {
			// Y = (dy23 / dx23)(X - x) + y
			// dx23 * Y = dy23 * X - dy23 * x + dx23 * y
			// dy23 * X - dx23 * Y - dy23 * x + dx23 * y = 0
			__int128 A2 = dy23, B2 = -dx23, C2 = dy23 * x - dx23 * y;
			__int128 fm = A1 * B2 - A2 * B1;
			__int128 xfz = __int128(C1) * B2 - __int128(C2) * B1;
			__int128 yfz = __int128(A1) * C2 - __int128(A2) * C1;
			if (xfz % fm != 0 || yfz % fm != 0) {
				flag = false;
				return make_pair(0, 0);
			}
			__int128 uuu;
			if (dx12 == 0)
				uuu = (yfz / fm - y_1) / dy12;
			else
				uuu = (xfz / fm - x_1) / dx12;
			__int128 x_ = x_1 + uuu * dx12, y_ = y_1 + uuu * dy12;
			__int128 dx = x - x_, dy = y - y_;
			if (__int128(dx) * dy23 != __int128(dy) * dx23) {
				flag = false;
				return make_pair(0, 0);
			} else {
				if (dx23 == 0) {
					if (dy % dy23 == 0)
						return make_pair(uuu, dy / dy23);
					else {
						flag = false;
						return make_pair(0, 0);
					}
				} else {
					if (dx % dx23 == 0)
						return make_pair(uuu, dx / dx23);
					else {
						flag = false;
						return make_pair(0, 0);
					}
				}
			}
		};
		auto [s_1, t_1] = solve(u_1, v_1);
		auto [s_2, t_2] = solve(u_2, v_2);
		auto [s_3, t_3] = solve(u_3, v_3);
		if (flag == false)
			cout << "No\n";
		else {
			int id1 = ((s_1 + t_1) % 3 + 3) % 3;
			int id2 = ((s_2 + t_2) % 3 + 3) % 3;
			int id3 = ((s_3 + t_3) % 3 + 3) % 3;
			if (id1 != 0 || id2 != 1 || id3 != 2)
				cout << "nO\n";
			else {
				if (max(my_abs(s_1 - s_2), my_abs(t_1 - t_2)) >= 2)
					cout << "NO\n";
				else if (max(my_abs(s_1 - s_3), my_abs(t_1 - t_3)) >= 2)
					cout << "NO\n";
				else if (max(my_abs(s_2 - s_3), my_abs(t_2 - t_3)) >= 2)
					cout << "NO\n";
				else
					cout << "YES\n";
			}
		}
	}
	return 0;
}