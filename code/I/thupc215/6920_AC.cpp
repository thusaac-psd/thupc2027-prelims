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
LI d, rx, ry, sx, sy;

int way[6][4] = {
      {-1,-1, 1, 0}, { 0, 1, -1,-1}, { 1, 1, 0,-1},
      { 1, 0, 0, 1}, { 0,-1, -1, 0}, {-1, 0, 1, 1}
};

/*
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
	LI k1 = 0;
	if (dx) {
		if (s % dx)
			return 0;
		k1 = s / dx;
	} else {
		if (s)
			return 0;
	}
	return dx * k + dx1 * k1 == x && dy * k + dy1 * k1 == y;
}
*/

LI croPro(LI x, LI y, LI x1, LI y1) {
	LI s = x * y1 - y * x1;
	return s;
//	return s < 0 ? -s : s;
}

bool coef(LI vx, LI vy, LI &a, LI &b) {
    LI an = croPro(vx, vy, sx, sy), bn = croPro(rx, ry, vx, vy);
    if (an % d || bn % d)
		return 0;
    a = an / d;
	b = bn / d;
    return 1;
}

bool chkl(LI vx, LI vy) {
    LI a, b;
    return coef(vx, vy, a, b) && (a - b) % 3 == 0;
}

bool chkw(LI a1, LI a2, LI b1, LI b2) {
    for (auto &w : way)
        if (a1 == w[0] && a2 == w[1] && b1 == w[2] && b2 == w[3])
			return 1;
    return 0;
}

bool solve() {
	LL x1, y1, x2, y2, x3, y3;
	LL u1, v1, u2, v2, u3, v3;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	/*
	dx = x2 + x3 - x1 * 2, dy = y2 + y3 - y1 * 2;
	dx1 = x1 + x3 - x2 * 2, dy1 = y1 + y3 - y2 * 2;
	if (croPro(x2 - x1, y2 - y1, x3 - x1, y3 - y1) != croPro(u2 - u1, v2 - v1, u3 - u1, v3 - v1))
		return 0;
//	return check(u1 - x1, v1 - y1) && check(u2 - x2, v2 - y2) && check(u3 - x3, v3 - y3);
	*/
    rx = x2 - x1;
	ry = y2 - y1;
    sx = x3 - x1;
	sy = y3 - y1;
    d  = croPro(rx, ry, sx, sy);
    if (!chkl(u1 - x1, v1 - y1) || !chkl(u2 - x2, v2 - y2) || !chkl(u3 - x3, v3 - y3))
		return 0;
    LI a1, b1, a2, b2;
    if (!coef(u2 - u1, v2 - v1, a1, b1) || !coef(u3 - u1, v3 - v1, a2, b2))
		return 0;
    return chkw(a1, a2, b1, b2);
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


