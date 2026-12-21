#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
const int M = 2e5 + 5;
typedef long long ll;
const double eps = 1e-6;
typedef unsigned long long uint64;
typedef unsigned int uint32;
const ll linf = 0x3f3f3f3f3f3f3f3f;
const int inf = 0x3f3f3f3f;
const ll mod = 1e9 + 7;
#define int __int128
#define ll __int128
int t;
struct node {
	ll x, y;
	node(ll _x = 0, ll _y = 0) {
		x = _x;
		y = _y;
	}
	friend node operator - (node X, node Y) {
		return node(X.x - Y.x, X.y - Y.y);
	}
	friend node operator + (node X, node Y) {
		return node(X.x + Y.x, X.y + Y.y);
	}
	friend bool operator == (node X, node Y) {
		return (X.x == Y.x) && (X.y == Y.y);
	}
	friend bool operator != (node X, node Y) {
		if (X == Y) return 0;
		return 1;
	}
	void re() {
		x = -x;
		y = -y;
		return ;
	}
	node get_re() {
		return node(-x, -y);
	}
	void read() {
		signed long long _x, _y;
		cin >> _x >> _y;
		x = _x;
		y = _y;
		return ;
	}
	friend pair <int, bool> operator / (node X, node Y) {
		if (X.x < 0 && Y.x > 0) Y = Y.get_re();
		if (abs(X.x) < abs(Y.x) && X.x != 0) return {0, 1};
		if (abs(X.y) < abs(Y.y) && X.y != 0) return {0, 1};
		if ((Y.y == 0 && X.y != 0)) {
			return {0, 1};
		}
		if ((Y.x == 0 && X.x != 0)) {
			return {0, 1};
		}
		swap(X, Y);
		if (X.x == 0) {
			if (Y.y % X.y) {
				return {0, 1};
			}
			return {Y.y / X.y, 0};
		}
		if (X.y == 0) {
			if (Y.x % X.x) {
				return {0, 1};
			}
			return {Y.x / X.x, 0};
		}
		if (Y.y % X.y) return {0, 1};
		if (Y.x % X.x) return {0, 1};
		ll p = Y.y / X.y;
		if (p != Y.x / X.x) return {0, 1};
		return {p, 0};
	}
};
node st1, st2, st3, ed1, ed2, ed3;
struct line {
	__int128 A, B, C;
	line(node xiang_liang, node X) {
		A = xiang_liang.y;
		B = -xiang_liang.x;
		C = -(X.x * A + X.y * B);
	}
	friend line operator * (line X, ll y) {
		X.A *= y;
		X.B *= y;
		X.C *= y;
		return X;
	}
};
pair <node, bool> get_through(line X, line Y) {
	line X2 = X;
	line Y2 = Y;
	X = X * Y2.A;
	Y = Y * X2.A;
	__int128 y_xishu = X.B - Y.B;
	__int128 y_zhi = Y.C - X.C;
	if (y_xishu == 0) {
		if (y_zhi == 0) {
		} else {
			return {node(), 1};
		}
	}
	if (y_zhi % y_xishu) return {node(), 1};
	__int128 y = y_xishu == 0 ? 0 : y_zhi / y_xishu;
	X = X2 * Y2.B;
	Y = Y2 * X2.B;
	__int128 x_xishu = X.A - Y.A;
	__int128 x_zhi = Y.C - X.C;
	if (x_xishu == 0) {
		if (x_zhi == 0) {
		} else {
			return {node(), 1};
		}
	}
	if (x_zhi % x_xishu) return {node(), 1};
	__int128 x = x_xishu == 0 ? 0 : x_zhi / x_xishu;
	return {node(x, y), 0};
}
void work() {
	st1.read();
	st2.read();
	st3.read();
	ed1.read();
	ed2.read();
	ed3.read();
	node ed12 = ed1 - ed2;
	node st12 = st1 - st2;
	node ed23 = ed2 - ed3;
	node st23 = st2 - st3;
	if (ed12 == st12) {
		if (ed23 == st23) {
		} else {
			st3 = st1 + st2 - st3;
		}
	} else if (ed23 == st23) {
		st1 = st2 + st3 - st1;
	} else {
		st2 = st1 + st3 - st2;
	}
	if (st1 == ed1 && st2 == ed2 && st3 == ed3) {
		cout << "Yes\n";
		return ;
	}
	ed12 = ed1 - ed2;
	st12 = st1 - st2;
	ed23 = ed2 - ed3;
	st23 = st2 - st3;
	if (ed12 != st12 || ed23 != st23) {
		cout << "No\n";
		return ;
	}
	line A = line(st12, st1);
	line B = line(st23, ed1);
	pair <node, bool> tmp = get_through(A, B);
	if (tmp.second == 1) {
		cout << "No\n";
		return ;
	}
	pair <ll, bool> times1 = (tmp.first - st1) / st12;
	pair <ll, bool> times2 = (tmp.first - ed1) / st23;
	if (times1.second || times2.second) {
		cout << "No\n";
		return ;
	}
	if ((-times1.first + times2.first) % 3 != 0) {
		cout << "No\n";
		return ;
	}
	cout << "Yes\n";
	return ;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	signed t;
	cin >> t;
	while (t--) {
		work();
	}
	return 0;
}#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
const int M = 2e5 + 5;
typedef long long ll;
const double eps = 1e-6;
typedef unsigned long long uint64;
typedef unsigned int uint32;
const ll linf = 0x3f3f3f3f3f3f3f3f;
const int inf = 0x3f3f3f3f;
const ll mod = 1e9 + 7;
#define int __int128
#define ll __int128
int t;
struct node {
	ll x, y;
	node(ll _x = 0, ll _y = 0) {
		x = _x;
		y = _y;
	}
	friend node operator - (node X, node Y) {
		return node(X.x - Y.x, X.y - Y.y);
	}
	friend node operator + (node X, node Y) {
		return node(X.x + Y.x, X.y + Y.y);
	}
	friend bool operator == (node X, node Y) {
		return (X.x == Y.x) && (X.y == Y.y);
	}
	friend bool operator != (node X, node Y) {
		if (X == Y) return 0;
		return 1;
	}
	void re() {
		x = -x;
		y = -y;
		return ;
	}
	node get_re() {
		return node(-x, -y);
	}
	void read() {
		signed long long _x, _y;
		cin >> _x >> _y;
		x = _x;
		y = _y;
		return ;
	}
	friend pair <int, bool> operator / (node X, node Y) {
		if (X.x < 0 && Y.x > 0) Y = Y.get_re();
		if (abs(X.x) < abs(Y.x) && X.x != 0) return {0, 1};
		if (abs(X.y) < abs(Y.y) && X.y != 0) return {0, 1};
		if ((Y.y == 0 && X.y != 0)) {
			return {0, 1};
		}
		if ((Y.x == 0 && X.x != 0)) {
			return {0, 1};
		}
		swap(X, Y);
		if (X.x == 0) {
			if (Y.y % X.y) {
				return {0, 1};
			}
			return {Y.y / X.y, 0};
		}
		if (X.y == 0) {
			if (Y.x % X.x) {
				return {0, 1};
			}
			return {Y.x / X.x, 0};
		}
		if (Y.y % X.y) return {0, 1};
		if (Y.x % X.x) return {0, 1};
		ll p = Y.y / X.y;
		if (p != Y.x / X.x) return {0, 1};
		return {p, 0};
	}
};
node st1, st2, st3, ed1, ed2, ed3;
struct line {
	__int128 A, B, C;
	line(node xiang_liang, node X) {
		A = xiang_liang.y;
		B = -xiang_liang.x;
		C = -(X.x * A + X.y * B);
	}
	friend line operator * (line X, ll y) {
		X.A *= y;
		X.B *= y;
		X.C *= y;
		return X;
	}
};
pair <node, bool> get_through(line X, line Y) {
	line X2 = X;
	line Y2 = Y;
	X = X * Y2.A;
	Y = Y * X2.A;
	__int128 y_xishu = X.B - Y.B;
	__int128 y_zhi = Y.C - X.C;
	if (y_xishu == 0) {
		if (y_zhi == 0) {
		} else {
			return {node(), 1};
		}
	}
	if (y_zhi % y_xishu) return {node(), 1};
	__int128 y = y_xishu == 0 ? 0 : y_zhi / y_xishu;
	X = X2 * Y2.B;
	Y = Y2 * X2.B;
	__int128 x_xishu = X.A - Y.A;
	__int128 x_zhi = Y.C - X.C;
	if (x_xishu == 0) {
		if (x_zhi == 0) {
		} else {
			return {node(), 1};
		}
	}
	if (x_zhi % x_xishu) return {node(), 1};
	__int128 x = x_xishu == 0 ? 0 : x_zhi / x_xishu;
	return {node(x, y), 0};
}
void work() {
	st1.read();
	st2.read();
	st3.read();
	ed1.read();
	ed2.read();
	ed3.read();
	node ed12 = ed1 - ed2;
	node st12 = st1 - st2;
	node ed23 = ed2 - ed3;
	node st23 = st2 - st3;
	if (ed12 == st12) {
		if (ed23 == st23) {
		} else {
			st3 = st1 + st2 - st3;
		}
	} else if (ed23 == st23) {
		st1 = st2 + st3 - st1;
	} else {
		st2 = st1 + st3 - st2;
	}
	if (st1 == ed1 && st2 == ed2 && st3 == ed3) {
		cout << "Yes\n";
		return ;
	}
	ed12 = ed1 - ed2;
	st12 = st1 - st2;
	ed23 = ed2 - ed3;
	st23 = st2 - st3;
	if (ed12 != st12 || ed23 != st23) {
		cout << "No\n";
		return ;
	}
	line A = line(st12, st1);
	line B = line(st23, ed1);
	pair <node, bool> tmp = get_through(A, B);
	if (tmp.second == 1) {
		cout << "No\n";
		return ;
	}
	pair <ll, bool> times1 = (tmp.first - st1) / st12;
	pair <ll, bool> times2 = (tmp.first - ed1) / st23;
	if (times1.second || times2.second) {
		cout << "No\n";
		return ;
	}
	if ((-times1.first + times2.first) % 3 != 0) {
		cout << "No\n";
		return ;
	}
	cout << "Yes\n";
	return ;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	signed t;
	cin >> t;
	while (t--) {
		work();
	}
	return 0;
}