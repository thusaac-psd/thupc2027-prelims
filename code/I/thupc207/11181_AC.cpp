#include <bits/stdc++.h>
#define ll long long
#define int long long
#define double long double
#define mid ((l + r) >> 1)
#define lowbit(x) ((x) & -(x))

using namespace std;

constexpr int N = 105;
constexpr double eps = 1e-8;

int T, n = 3;
int ord[N];
struct Node {
	int x, y, id;
} p[N], q[N], a[N];

bool FLAG;
bool check() {
	/*
	qwq = true:
	目前，我们已经有了一个 a 的位置，它的形态与 p 完全一样，a[i] 在 q 中的实际编号是 ord[i]
	
	那就是，我要看，a 和 p 的距离，然后要求，q 的点位转到 p 的时候，每个点都一一对应
	
	如何看 a 和 p 的距离？
	
	原来，本质是
	
	我们需要让 a[1] 变成 p[1]，求出 a[1] 与 p[1] 的距离，假设是 (x, y)
	
	设向量 a[2] -> a[1] 为 (xf, yf)
	  向量 a[3] -> a[1] 为 (xs, ys)
	
	首先要解方程：
	- a * xf + b * xs = x
	- a * yf + b * ys = y
	
	=>
	
	- a = (xs * y - x * ys) / (xs * yf - xf * ys)
	- b = (x - a * xf) / xs
	
	首先这俩都要是整数 
	
	其次，a 为正的，就表示，a[1] 要向 a[2] 转
	*/
	int x = p[1].x - a[1].x;
	int y = p[1].y - a[1].y;
	
	int xf = a[1].x - a[2].x;
	int yf = a[1].y - a[2].y;
	
	int xs = a[1].x - a[3].x;
	int ys = a[1].y - a[3].y;
	
	double a_, b_;
	if (xf == 0 && yf == 0) {
		a_ = 0;
		if (xs != 0) {
			b_ = (double)x / xs;
		} else {
			b_ = (double)y / ys;
		}
	} else if (xs == 0 && ys == 0) {
		if (xf != 0) {
			a_ = (double)x / xf;
		} else {
			a_ = (double)y / yf;
		}
		b_ = 0;
	} else {
		assert(xs * yf - xf * ys != 0);
		a_ = (double)(xs * y - x * ys) / (xs * yf - xf * ys);
		if (xs != 0) {
			b_ = (double)(x - a_ * xf) / xs;
		} else {
			b_ = (double)(y - a_ * yf) / ys;
		}
	}
	
	int vala = round(a_), valb = round(b_);
	
	if (a[1].x + vala * xf + valb * xs != p[1].x || a[1].y + vala * yf + valb * ys != p[1].y) {
		return false;
	}
	
	for (int i = 4; i <= 10; ++i) {
		a[i] = a[(i - 1) % 3 + 1];
	}
	vala %= 3;
	valb %= 3;
	int k = (30 + valb - vala) % 3 + 3;
	for (int i = 1; i <= 3; ++i) {
		a[i] = a[i + k];
	}
	
	if (a[1].id == 1 && a[2].id == 2 && a[3].id == 3) {
		return true;
	} else {
		return false;
	}
}

void Solve() {
	for (int i = 1; i <= 3; ++i) {
		cin >> p[i].x >> p[i].y;
	}
	for (int i = 1; i <= 3; ++i) {
		cin >> q[i].x >> q[i].y;
	}
	
	for (int _ = 0; _ < 2; ++_) {
		q[1].x = q[2].x + q[3].x - q[1].x;
		q[1].y = q[2].y + q[3].y - q[1].y;
		iota(ord + 1, ord + 4, 1);
		do {
			for (int i = 1; i <= n; ++i) {
				a[i] = q[ord[i]];
				a[i].id = ord[i];
			}
			bool flag = true;
			a[n + 1] = a[1];
			p[n + 1] = p[1];
			for (int i = 1; i <= n; ++i) {
				flag &= (a[i].x - a[i + 1].x == p[i].x - p[i + 1].x);
				flag &= (a[i].y - a[i + 1].y == p[i].y - p[i + 1].y);
			}
			if (_ == 0 && ord[1] == 3 && ord[2] == 1) {
				FLAG = true;
			} else {
				FLAG = false;
			}
			if (flag && ((ord[1] == 1 && ord[2] == 2) || (ord[1] == 2 && ord[2] == 3) || (ord[1] == 3 && ord[2] == 1))) {
				if (check()) {
					cout << "YES\n";
					return;
				}
			}
		} while (next_permutation(ord + 1, ord + 4));
	}
	
	cout << "NO\n";
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
//	double val = 0;
//	if (val == 0) {
//		cerr << "yes\n";
//	}
	
	cin >> T;
	while (T--) {
		Solve();
	}
	
	return 0;
}