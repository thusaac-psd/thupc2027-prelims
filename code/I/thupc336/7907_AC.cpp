#include <iostream>
#include <map>

using namespace std;
typedef long long ll;
struct node {
	ll x1, y1, x2, y2, x3, y3;
	void trans(int o) {
		if (o == 1) x1 = x2 + x3 - x1, y1 = y2 + y3 - y1;
		if (o == 2) x2 = x1 + x3 - x2, y2 = y1 + y3 - y2;
		if (o == 3) x3 = x1 + x2 - x3, y3 = y1 + y2 - y3;
		return;
	}
	void trans2() {
		x2 -= x1, y2 -= y1;
		x3 -= x1, y3 -= y1;
		x1 -= x1, y1 -= y1;
		return;
	}
} val[10];
bool operator == (const node &u, const node &v) {
	return (u.x1 == v.x1 && u.x2 == v.x2 && u.x3 == v.x3 && u.y1 == v.y1 && u.y2 == v.y2 && u.y3 == v.y3);
}
void work() {
	node a, b, t, c;
	cin >> a.x1 >> a.y1 >> a.x2 >> a.y2 >> a.x3 >> a.y3; 
	b = a; t = b; t.trans2(); val[2] = t;
	b.trans(1); t = b; t.trans2(); val[5] = t;
//	cout << t.x1 << " " << t.x2 << " " << t.y1 << " " << t.y2 << " " << t.x3 << " " << t.y3 << '\n'; 
	b.trans(3); t = b; t.trans2(); val[3] = t;
	b.trans(2); t = b; t.trans2(); val[6] = t;
	b = a; b.trans(2); t = b; t.trans2(); val[4] = t;
	b.trans(3); t = b; t.trans2(); val[1] = t;
	cin >> b.x1 >> b.y1 >> b.x2 >> b.y2 >> b.x3 >> b.y3; 
	t = b; t.trans2(); __int128 u = -1, v = -1;
	for (int i = 1; i <= 6; i++) {
		if (t == val[i]) u = i;
	}
	if (u != -1) {
//		cout << "hhh" << '\n';
		c = a;
		if (u == 1) c.trans(2), c.trans(3);
		if (u == 2) ;
		if (u == 3) c.trans(1), c.trans(3);
		if (u == 4) c.trans(2);
		if (u == 5) c.trans(1);
		if (u == 6) c.trans(1), c.trans(3), c.trans(2);
//		cout << u << '\n';
		if (b == c) {
			cout << "Yes" << '\n';
		} else {
			__int128 X1 = a.x2 - a.x1, Y1 = a.y2 - a.y1;
			__int128 X2 = a.x3 - a.x1, Y2 = a.y3 - a.y1;
			__int128 dX = b.x1 - c.x1, dY = b.y1 - c.y1;
			if (X1 == 0) {
				if (dX % X2 == 0) {
					v = dX / X2;
					if ((dY - v * Y2) % Y1 == 0) {
						u = (dY - v * Y2) / Y1 - v;
						if (u % 3 == 0) { 
							cout << "Yes" << '\n';
						} else {
							cout << "No" << '\n';
						}
					} else {
						cout << "No" << '\n';
					}
				} else {
					cout << "No" << '\n';
				}
			} else {
				if ((dX * Y1 - dY * X1) % (Y1 * X2 - Y2 * X1) == 0) {
					v = (dX * Y1 - dY * X1) / (Y1 * X2 - Y2 * X1);
					if ((dX - v * X2) % X1 == 0) {
						u = (dX - v * X2) / X1 - v;
						if (u % 3 == 0) { 
							cout << "Yes" << '\n';
						} else {
							cout << "No" << '\n';
						}
					} else {
						cout << "No" << '\n';
					}
				} else {
					cout << "No" << '\n';
				}
			}
			
		}
	} else {
		cout << "No" << '\n';
	}
	return;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T;
	cin >> T;
	while (T--) work();
	return 0;
}