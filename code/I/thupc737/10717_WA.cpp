#include <bits/stdc++.h>
using namespace std;

#define EOL '\n'
#define int long long
#define double long double
#define sqrt sqrtl

struct Point
{
	int x, y;
	Point(int X = 0, int Y = 0): x(X), y(Y) {}
	Point mv(int dx, int dy)
	{
		return Point(x + dx, y + dy);
	}
	bool operator != (const Point pn) const
	{
		return x != pn.x || y != pn.y;
	}
};

Point p[5], q[5];

int dis(Point *a, int s, int t)
{
	return (a[s].x - a[t].x) * (a[s].x - a[t].x) + (a[s].y - a[t].y) * (a[s].y - a[t].y);
}

bool mov()
{
	if (dis(p, 1, 2) != dis(q, 1, 2) || dis(p, 1, 3) != dis(q, 1, 3) || dis(p, 2, 3) != dis(q, 2, 3))
	{
		return false;
	}
	int d2 = (q[1].x - p[1].x) * (p[2].y - p[1].y) - (q[1].y - p[1].y) * (p[2].x - p[1].x);
	int d3 = (q[1].x - p[1].x) * (p[3].y - p[1].y) - (q[1].y - p[1].y) * (p[3].x - p[1].x);
	int d23 = (p[2].x - p[1].x) * (p[3].y - p[1].y) - (p[2].y - p[1].y) * (p[3].x - p[1].x);
	int d32 = (p[3].x - p[1].x) * (p[2].y - p[1].y) - (p[3].y - p[1].y) * (p[2].x - p[1].x);
	if (d3 % d23 || d2 % d32)
	{
		return false;
	}
	if (((d3 / d23) - (d2 / d32)) % 3)
	{
		return false;
	}
	int cax = (d3 / d23) * (p[2].x - p[1].x), cay = (d3 / d23) * (p[2].y - p[1].y);
	int cbx = (d2 / d32) * (p[3].x - p[1].x), cby = (d2 / d32) * (p[3].y - p[1].y);
	if (p[1].mv(cax + cbx, cay + cby) != q[1] || p[2].mv(cax + cbx, cay + cby) != q[2] || p[3].mv(cax + cbx, cay + cby) != q[3])
	{
		return false;
	}
	return true;
}

void solve()
{
	for (int i = 1; i <= 3; ++i)
	{
		cin >> p[i].x >> p[i].y;
	}
	for (int i = 1; i <= 3; ++i)
	{
		cin >> q[i].x >> q[i].y;
	}
	if (mov())
	{
		cout << "Yes" << EOL;
		return;
	}
	p[1].x = p[2].x + p[3].x - p[1].x;
	p[1].y = p[2].y + p[3].y - p[1].y;
	if (mov())
	{
		cout << "Yes" << EOL;
		return;
	}
	cout << "No" << EOL;
}

signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int T;
	cin >> T;
	while (T--)
	{
		solve();
	}
	return 0;
}