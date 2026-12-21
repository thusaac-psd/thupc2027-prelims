#include <bits/stdc++.h>
#define int long long
using namespace std;
struct Pt
{
	int x, y;
	inline Pt operator-()const { return { -x,-y }; }
	inline bool operator==(Pt b)const { return x == b.x && y == b.y; }
}p1, p2, p3, q1, q2, q3, a, b, c, d, u, v;
inline Pt operator+(Pt a, Pt b) { return { a.x + b.x,a.y + b.y }; }
inline Pt operator-(Pt a, Pt b) { return { a.x - b.x,a.y - b.y }; }
inline int operator*(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
inline istream& operator>>(istream& cin, Pt& x) { return cin >> x.x >> x.y; }
inline int gcd(int a, int b) { return b ? gcd(b, a % b) : a; }
inline bool Main()
{
	cin >> p1 >> p2 >> p3 >> q1 >> q2 >> q3;
	a = p2 - p1, b = p3 - p1, c = q2 - q1, d = q3 - q1;
	bool fg = 0;
	if (a == c && b == d) fg = 1;
	if (b - a == c && b == d) fg = 1;
	if (a == c && a - b == d) fg = 1;
	if (b - a == c && -a == d) fg = 1;
	if (-b == c && a - b == d) fg = 1;
	if (-b == c && -a == d) fg = 1;
	if (!fg) return 0;
	u = a + b, v = a + a - b, d = q1 - p1;
	int len = u * v;
	if (len) return d * v % len == 0 && u * d % len == 0;
	if (u * d || v * d) return 0;
	if (u.x || v.x) return d.x % gcd(abs(u.x), abs(v.x)) == 0;
	if (u.y || v.y) return d.y % gcd(abs(u.y), abs(v.y)) == 0;
	return d.x == 0 && d.y == 0;
}
signed main()
{
	int t;
	cin >> t;
	while (t--)
		if (Main()) puts("Yes");
		else puts("No");
	return 0;
}