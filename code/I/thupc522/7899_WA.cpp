#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
const int N = 130;
using db = long double;
using ll = long long; 
const db eps = 1e-8;
db a[N][N];
int res[N][N]; 
#define int ll
inline bool Gauss(int n) {
	for (int i = 1; i <= n; i++) {
		int res = i;
		for (int j = i + 1; j <= n; j++) if (fabs(a[res][i]) < fabs(a[j][i])) res = j;
		swap(a[res], a[i]);
		if (fabs(a[i][i]) < eps) return false;
		for (int j = n + 1; j >= i; j--) a[i][j] /= a[i][i];
		for (int j = 1; j <= n; j++) {
			if (i == j) continue;
			for (int k = n + 1; k >= i; k--) {
				a[j][k] -= a[j][i] * a[i][k];
			}
		}
	}
	return true;
}
inline bool ii(db x) {
	return fabs(x - int(x)) < eps;
}
signed main() {
	int n;
	cin >> n;
	while (n--) {
		int x1, y1, x2, y2, x3, y3, x4, y4, x5, y5, x6, y6;
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4 >> x5 >> y5 >> x6 >> y6;
		bool flag = 1;
		auto init = [&](int x, int y) {
			a[1][1] = x1, a[1][2] = x2, a[1][3] = x3, a[1][4] = x;
			a[2][1] = y1, a[2][2] = y2, a[2][3] = y3, a[2][4] = y;
			a[3][1] = 1, a[3][2] = 1, a[3][3] = 1, a[3][4] = 1;
		};
		auto find_eq = [&](int r) {
			int eq = 0;
			if (res[1][r] == res[2][r] && res[1][r] != res[3][r]) eq = 3;
			if (res[1][r] == res[3][r] && res[1][r] != res[2][r]) eq = 2;
			if (res[2][r] == res[3][r] && res[1][r] != res[2][r]) eq = 1;
			return eq;
		};
		init(x4, y4);
		Gauss(3);
		if (!ii(a[1][4]) || !ii(a[2][4]) || !ii(a[3][4])) flag = 0;
		res[1][1] = a[1][4], res[1][2] = a[2][4], res[1][3] = a[3][4];
		init(x5, y5);
		Gauss(3);
		if (!ii(a[1][4]) || !ii(a[2][4]) || !ii(a[3][4])) flag = 0;
		res[2][1] = a[1][4], res[2][2] = a[2][4], res[2][3] = a[3][4];
		init(x6, y6);
		Gauss(3);
		if (!ii(a[1][4]) || !ii(a[2][4]) || !ii(a[3][4])) flag = 0;
		res[3][1] = a[1][4], res[3][2] = a[2][4], res[3][3] = a[3][4];
		int eq1 = find_eq(1), eq2 = find_eq(2), eq3 = find_eq(3);
//		for (int i = 1; i <= 3; i++) {
//			for (int j = 1; j <= 3; j++) cout << res[i][j] << " ";
//			cout << endl;
//		}
//		cout << eq1 << " " << eq2 << " " << eq3 << endl;
		if (!eq1 || !eq2 || !eq3) flag = 0; 
		if (eq1 == eq2 || eq2 == eq3 || eq3 == eq1) flag = 0;
		int cs = res[eq1][1] + res[eq2][2] + res[eq3][3], f = -1;
		if (cs == 3) f = 1;
		if (cs != 3 && cs != -1) flag = 0;
		int ct1 = res[1][1] + res[2][1] + res[3][1] - res[eq1][1];
		int ct2 = res[1][2] + res[2][2] + res[3][2] - res[eq2][2];
		int ct3 = res[1][3] + res[2][3] + res[3][3] - res[eq3][3];
		ct1 /= 2, ct2 /= 2, ct3 /= 2;
		if (ct1 + f != res[eq1][1] || ct2 + f != res[eq2][2] || ct3 + f != res[eq3][3]) flag = 0;
		int m1 = (res[eq1][1] % 3 + 3) % 3;
		int m2 = (res[eq2][2] % 3 + 3) % 3;
		int m3 = (res[eq3][3] % 3 + 3) % 3;
		if (eq1 == 1 && eq2 == 2 && eq3 == 3) flag &= (m1 == m2 && m2 == m3);
		if (eq1 == 2 && eq2 == 3 && eq3 == 1) 
            flag &= ((m1 == 2 && m2 == 1 && m3 == 0) || m1 == 0 && m2 == 2 && m3 == 1 || m1 == 1 && m2 == 0 && m3 == 2);
		if (eq1 == 3 && eq2 == 1 && eq3 == 2) 
            flag &= ((m1 == 2 && m2 == 1 && m3 == 1) || m1 == 0 && m2 == 1 && m3 == 2 || m1 == 1 && m2 == 2 && m3 == 0);
		if (eq1 == 1 && eq2 == 3 && eq3 == 2) flag &= (m1 == 0 && m2 == 1 && m3 == 1 || m1 == 1 && m2 == 2 && m3 == 2 || m1 == 2 && m2 == 0 && m3 == 0);
		if (eq1 == 2 && eq2 == 1 && eq3 == 3) flag &= (m1 == 0 && m2 == 0 && m3 == 2 || m1 == 1 && m2 == 1 && m3 == 0 || m1 == 2 && m2 == 2 && m3 == 1);
		if (eq1 == 3 && eq2 == 2 && eq3 == 1) flag &= (m1 == 0 && m2 == 2 && m3 == 0 || m1 == 1 && m2 == 0 && m3 == 1 || m1 == 2 && m2 == 1 && m3 == 2);
		if (flag) cout << "Yes\n";
		else cout << "No\n";
	}
}
