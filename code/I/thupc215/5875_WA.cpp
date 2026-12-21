//#include <cstdio>
//#include <iostream>
#include <bits/stdc++.h>

namespace Main {

using namespace std;

typedef long long LL;
typedef unsigned int UI;
typedef unsigned long long UL;
typedef __int128_t LI;

LL read() {
	static LL res, f, ch;
	f = 1;
	for (ch = getchar(); (ch < '0' || ch > '9') && ch != EOF; ch = getchar())
		if (ch == '-')
			f = -1;
	for (res = 0; ch >= '0' && ch <= '9'; ch = getchar())
		res = (res << 3) + (res << 1) + (ch & 15);
	return res * f;
}

constexpr bool T = 1;
constexpr int N = 0;

LL dx, dy, dx1, dy1;

bool check(LL x, LL y) {
//	(LI)x * dx + (LI)y * dy;
	LI s = (LI)y * dx - (LI)dy * x;
	LI t = (LI)dx * dy1 - (LI)dy * dx1;
	LI k = 0;
	if (t) {
		if (s % t)
			return 0;
		k = s / t;
	} else {
		if (s)
			return 0;
	}
	s = x - k * dx1;
	if (dx) {
		if (s % dx)
			return 0;
	} else {
		if (s)
			return 0;
	}

	return 1;
}

bool solve() {
	LL x1, y1, x2, y2, x3, y3;
	LL u1, v1, u2, v2, u3, v3;
//	cin >> n;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	dx = x2 + x3 - x1 * 2, dy = y2 + y3 - y1 * 2;
	dx1 = x1 + x3 - x2 * 2, dy1 = y1 + y3 - y2 * 2;
	return check(u1 - x1, v1 - y1) && check(u2 - x2, v2 - y2) && check(u3 - x3, v3 - y3);
}

void main() {
//	freopen("t.in", "r", stdin);
//	freopen("t.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int t(1);
	if (T)
		cin >> t;
	while (t--)
		cout << (solve() ? "Yes\n" : "No\n");
	return;
}

} // namespace Main

int main() {
	Main::main();
	return 0;
}


