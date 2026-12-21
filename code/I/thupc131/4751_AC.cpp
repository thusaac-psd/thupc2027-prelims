#include<bits/stdc++.h>
using namespace std;
long long labs(long long x)
{
	return x < 0 ? - x : x;
}
void solve()
{
	long long x1, y1, x2, y2, x3, y3;
	long long u1, v1, u2, v2, u3, v3;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
	cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
	long long ax = x3 - x1 + x2 - x1, ay = y3 - y1 + y2 - y1;
	long long bx = x3 - x1 + x3 - x2, by = y3 - y1 + y3 - y2;
	long long dx = u1 - x1, dy = v1 - y1;
	if (((x2 - x1 == u2 - u1) && (y2 - y1 == v2 - v1) && (x3 - x1 == u3 - u1) && (y3 - y1 == v3 - v1)) // 1
	    || ((x2 - x1 == u3 - u2) && (y2 - y1 == v3 - v2) && (x3 - x1 == u3 - u1) && (y3 - y1 == v3 - v1)) // 2
	    || ((x2 - x1 == u1 - u3) && (y2 - y1 == v1 - v3) && (x3 - x1 == u2 - u3) && (y3 - y1 == v2 - v3)) // 3
	    || ((x2 - x1 == u1 - u3) && (y2 - y1 == v1 - v3) && (x3 - x1 == u1 - u2) && (y3 - y1 == v1 - v2)) // 4
	    || ((x2 - x1 == u3 - u2) && (y2 - y1 == v3 - v2) && (x3 - x1 == u1 - u2) && (y3 - y1 == v1 - v2)) // 5
	    || ((x2 - x1 == u2 - u1) && (y2 - y1 == v2 - v1) && (x3 - x1 == u2 - u3) && (y3 - y1 == v2 - v3))) // 6
	{
		if (labs(by * dx - bx * dy) % labs(ax * by - ay * bx) == 0 && labs(-dx * ay + dy * ax)  % labs(ax * by - ay * bx) == 0 )
		{
			cout << "Yes" << endl;
			return;
		}
	}
	cout << "No" << endl;
}
int main()
{
	int n;
	cin >> n;
	while (n--) solve();
	return 0;
}