#include <bits/stdc++.h>
using namespace std; 

template<typename T>
T exgcd (T &x, T &y, T a, T b) {
	if (!b) return x = 1, y = 0, a; 
	long long val = exgcd(y, x, b, a % b); 
	y -= a / b * x; 
	return val; 
}

int ds[9][2] = {{0, 0}, {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}}; 

bool calc (long long *x, long long *y, long long *tx, long long *ty) {
	long long rdx = x[2] - x[0], rdy = y[2] - y[0], 
			udx = x[1] - x[0], udy = y[1] - y[0]; 
	long long gx = gcd(rdx, udx), gy = gcd(rdy, udy); 
	for (int i = 0; i < 3; i++) {
		long long dx = tx[i] - x[0], dy = ty[i] - y[0]; 
		if (dx % gx || dy % gy) return false; 
	}
	long long rx, ux, ry, uy; 
	gx = exgcd(rx, ux, rdx, udx); 
	gy = exgcd(ry, uy, rdy, udy); 
	rdx /= gx; udx /= gx; rdy /= gy; udy /= gy; 
	long long tmpx = (tx[0] - x[0]) / gx, tmpy = (ty[0] - y[0]) / gy; 
	rx *= tmpx; ux *= tmpx; ry *= tmpy; uy *= tmpy; 
	__int128_t tmp0 = (__int128_t) rx * rdx + (__int128_t) ux * udx - 
			(__int128_t) ry * rdx - (__int128_t) uy * udx, 
			tmp1 = ((__int128_t) udy * rdx - (__int128_t) udx * rdy) * tmpy; 
	__int128_t ky; 
	if (tmp1) {
		if (tmp0 % tmp1) return false; 
		ky = tmp0 / tmp1; 
	} else ky = 0; 
	tmp0 = ry + (__int128_t) udy * tmpy * ky + ry - rx; 
	tmp1 = (__int128_t) udx * tmpx; 
	__int128_t kx; 
	if (tmp1) {
		if (tmp0 % tmp1) return false; 
		kx = tmp0 / tmp1; 
	} else kx = 0; 
	(kx *= udx * tmpx) += rx; ky = uy - rdy * tmpy * ky; // kx: 往右; ky: 往上
	rdx = x[2] - x[0]; rdy = y[2] - y[0]; 
	udx = x[1] - x[0]; udy = y[1] - y[0]; 
	for (int i = 0; i < 3; i++) {
		x[i] += kx * rdx + ky * udx; 
		y[i] += kx * rdy + ky * udy; 
	}
	long long times = kx - ky; // 逆时针次数
	for (int i = 0; i < 9; i++) {
		int dx = ds[i][0], dy = ds[i][1], 
			ntimes = ((times + dx - dy) % 3 + 3) % 3; 
		bool flag = true; long long nx[3], ny[3]; 
		for (int j = 0; j < 3; j++) {
			nx[j] = x[j] + dx * rdx + dy * udx; 
			ny[j] = y[j] + dx * rdy + dy * udy; 
		}
		for (int i = 0; i < 3; i++) {
			flag &= nx[(i + ntimes) % 3] == tx[i] && 
					ny[(i + ntimes) % 3] == ty[i]; 
		}
		if (flag) return true; 
	}
	return false; 
}

int main () {
	
	// freopen("std.in", "r", stdin); 
	// freopen("std.out", "w", stdout); 
	
	ios::sync_with_stdio(false); 
	cin.tie(nullptr); 
	
	int t; 
	cin >> t; 
	while (t--) {
		long long x[3], y[3], tx[3], ty[3], tmpx[3], tmpy[3]; 
		cin >> x[0] >> y[0] >> x[1] >> y[1] >> x[2] >> y[2] >> 
				tx[0] >> ty[0] >> tx[1] >> ty[1] >> tx[2] >> ty[2]; 
		tmpx[0] = x[0]; tmpx[1] = x[1]; tmpx[2] = x[2]; 
		tmpy[0] = y[0]; tmpy[1] = y[1]; tmpy[2] = y[2]; 
		if (calc(x, y, tx, ty)) {
			cout << "Yes\n"; 
			continue; 
		}
		x[0] = tmpx[1] + tmpx[2] - tmpx[0]; 
		y[0] = tmpy[1] + tmpy[2] - tmpy[0]; 
		x[1] = tmpx[1]; x[2] = tmpx[2]; 
		y[1] = tmpy[1]; y[2] = tmpy[2]; 
		if (calc(x, y, tx, ty)) {
			cout << "Yes\n"; 
		} else cout << "No\n"; 
	}
	return 0; 
}
