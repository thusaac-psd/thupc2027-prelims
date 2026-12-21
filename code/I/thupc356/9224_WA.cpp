#include<bits/stdc++.h>
using namespace std;

using ll = __int128;

ll px[5], py[5];
ll qx[5], qy[5];

int d;
int f(int x) {
	return (x - 1 + 6 - d) % 3 + 1;
}

int g(int x) {
	if (x == 1) x = 2;
	else if (x == 2) x = 1;
	return (x - 1 + d + 3) % 3 + 1;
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
		ll dx1 = px[f(2)] - px[f(1)], dy1 = py[f(2)] - py[f(1)];
		ll tmp = dx1 * dx + dy1 * dy;

		ll t1 = 0, t2 = 0;

		if(tmp % (dx1 * dx1 + dy1 * dy1)) {
			flag = 0;
		}
		
		t1 = tmp / (dx1 * dx1 + dy1 * dy1);

		dx1 = px[f(3)] - px[f(1)], dy1 = py[f(3)] - py[f(1)];
		tmp = dx1 * dx + dy1 * dy;
		if(tmp % (dx1 * dx1 + dy1 * dy1)) {
			flag = 0;
		}

		t2 = tmp / (dx1 * dx1 + dy1 * dy1);
		
		if(flag) {
			ll d1 = (t1 + 2 * t2) % 3;
			if(d == (d1 + 3) % 3) {
				return true;
			}
		}

	}

	return false;
}

int check2() {
	for(d = 0; d < 3; d++) {
		int flag = 1;
		for(int i = 1; i <= 3; i++) {
			for(int j = 1; j <= 3; j++) {
				if(px[g(i)] - px[g(j)] != qx[i] - qx[j]) flag = 0;
				if(py[g(i)] - py[g(j)] != qy[i] - qy[j]) flag = 0;
			}
		}

		ll dx = qx[1] - px[g(1)], dy = qy[1] - py[g(1)];
		ll dx1 = px[g(2)] - px[g(1)], dy1 = py[g(2)] - py[g(1)];
		ll tmp = dx1 * dx + dy1 * dy;

		ll t1 = 0, t2 = 0;

		if(tmp % (dx1 * dx1 + dy1 * dy1)) {
			flag = 0;
		}
		
		t1 = tmp / (dx1 * dx1 + dy1 * dy1);

		dx1 = px[g(3)] - px[g(1)], dy1 = py[g(3)] - py[g(1)];
		tmp = dx1 * dx + dy1 * dy;
		if(tmp % (dx1 * dx1 + dy1 * dy1)) {
			flag = 0;
		}

		t2 = tmp / (dx1 * dx1 + dy1 * dy1);
		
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

	if(check() || check2()) {
		cout << "Yes\n";
		return ;
	}

	px[1] = (px[2] + px[3] - px[1]);
	py[1] = (py[2] + py[3] - py[1]);
	
	if(check() || check2()) {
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