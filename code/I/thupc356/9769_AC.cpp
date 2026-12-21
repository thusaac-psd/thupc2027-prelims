#include<bits/stdc++.h>
using namespace std;

using ll = __int128;

ll px[5], py[5];
ll qx[5], qy[5];

int d;
int f(int x) {
	return (x - 1 + 6 - d) % 3 + 1;
}

int check() {
	for(d = 0; d < 3; d++) {
		int flag = 1;
		for(int i = 1; i <= 3; i++) {
			for(int j = 1; j <= 3; j++) {
				if(px[f(i)] - px[f(j)] != qx[i] - qx[j]) flag = 0;
				if(py[f(i)] - py[f(j)] != qy[i] - qy[j]) flag = 0;
			}
		}

		ll dx = qx[1] - px[f(1)], dy = qy[1] - py[f(1)];
		ll ux = px[f(2)] - px[f(1)], uy = py[f(2)] - py[f(1)];
		ll vx = px[f(3)] - px[f(1)], vy = py[f(3)] - py[f(1)];

		ll t1 = 0, t2 = 0;
		ll x1 = dx * uy - dy * ux;
		ll x2 = dx * vy - dy * vx;
		ll x3 = ux * vy - vx * uy;

		if(x1 % x3 || x2 % x3) {
			flag = 0;
		}

		t2 = x1 / (-1 * x3);
		t1 = x2 / x3;
		
		if(flag) {
			ll d1 = (t1 + 2 * t2) % 3;
			if(d == (d1 + 3) % 3) {
				return true;
			}
		}

	}

	return false;
}

void work() {	
	for(int i = 1; i <= 3; i++) {
		long long x, y;
		cin >> x >> y;
		px[i] = x, py[i] = y;
	}

	for(int i = 1; i <= 3; i++) {
		long long x, y;
		cin >> x >> y;
		qx[i] = x, qy[i] = y;
	} 
	
	if(check()) {
		cout << "Yes\n";
		return ;
	}

	px[1] = (px[2] + px[3] - px[1]);
	py[1] = (py[2] + py[3] - py[1]);
	
	if(check()) {
		cout << "Yes\n";
		return ;
	}

	cout << "No\n";
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	int t = 1;
	cin >> t;
	while(t--) work();

	return 0;
}