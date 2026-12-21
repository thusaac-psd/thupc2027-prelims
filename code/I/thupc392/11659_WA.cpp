#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define int long long
int T;
int x[3], y[3], u[3], v[3];
bool operator < (const array<int, 2> &a, const array<int, 2> &b) {
	if (a[0] == b[0]) return a[1] < b[1];
	return a[0] < b[0];
}
vector<array<int, 2> > A, B;
signed main() {
	ios::sync_with_stdio(false);
	cin >> T;
	while (T--) {
		A.clear();
		B.clear();
		cin >> x[0] >> y[0] >> x[1] >> y[1] >> x[2] >> y[2];
		cin >> u[0] >> v[0] >> u[1] >> v[1] >> u[2] >> v[2];
		for (int i = 0; i < 3; i++) {
			A.push_back({x[i] - x[(i + 1) % 3], y[i] - y[(i + 1) % 3]});
			B.push_back({u[i] - u[(i + 1) % 3], v[i] - v[(i + 1) % 3]});
		}
		sort(A.begin(), A.end());
		sort(B.begin(), B.end());
		if (A != B) {
			cout << "No\n";
			continue ;
		}
		int x20 = x[2] - x[0], y20 = y[2] - y[0], x10 = x[1] - x[0], y10 = y[1] - y[0];
		int ux0 = u[0] - x[0], vy0 = v[0] - y[0];
		int D = x10 * y20 - x20 * y10;
		bool Noo = 0;
		for (int i = 0; i < 3; i++) {
			if (((x[i] & 1) ^ (y[i] & 1)) != ((u[i] & 1) ^ (v[i] & 1))) Noo = 1;
		}
		if ((ux0 * y20 - vy0 * x20) % D != 0 || (x10 * vy0 - y10 * ux0) % D != 0 || Noo) {
			cout << "No\n";
		} else {
			cout << "Yes\n";
		}
	}
	return 0;
}
//What the HELL