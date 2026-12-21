#include <bits/stdc++.h>
#define int long long
using namespace std;

int T, x, y, xx1, yy1, xx2, yy2, xx3, yy3, u1, v1, u2, v2, u3, v3;

bool solve(int A1, int A2, int B1, int B2, int C1, int C2)
{
	if ((C2 * A1 - C1 * A2) % (B2 * A1 - B1 * A2)) return 0;
	y = (C2 * A1 - C1 * A2) / (B2 * A1 - B1 * A2);
	if (A1 == 0)
	{
		if ((C2 - B2 * y) % A2) return 0;
		x = (C2 - B2 * y) / A2;
		return 1;
	}
	if ((C1 - B1 * y) % A1) return 0;
	x = (C1 - B1 * y) / A1;
	return 1;
}

int judge(int X, int Y)
{
	int cur = 2;
	cur -= X;
	cur = (cur % 3 + 3) % 3;
	cur += Y;
	cur = (cur % 3 + 3) % 3;
	return cur;
}

bool getans()
{
	int X1 = xx1 - xx2, Y1 = yy1 - yy2, X2 = xx3 - xx2, Y2 = yy3 - yy2;
	int AREA = abs(X1 * Y2 - X2 * Y1);
	X1 = u1 - u2, Y1 = v1 - v2, X2 = u3 - u2, Y2 = v3 - v2;
	if (abs(X1 * Y2 - X2 * Y1) == AREA) return 1;
	return 0;
}

signed main()
{	
	cin >> T;
	while (T--)
	{
		cin >> xx1 >> yy1 >> xx2 >> yy2 >> xx3 >> yy3;
		cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
		int A1 = xx1 - xx2, B1 = xx3 - xx2, C1 = u1 - xx2;
		int A2 = yy1 - yy2, B2 = yy3 - yy2, C2 = v1 - yy2;
		bool b = solve(A1, A2, B1, B2, C1, C2);
		if (!b)
		{
			//cout << 111 << endl;
			cout << "No\n";
			continue;
		}
		if (judge(x, y) != 1)
		{
			//cout << 222 << endl;
			cout << "No\n";
			continue;
		}
		C1 = u2 - xx2, C2 = v2 - yy2;
		b = solve(A1, A2, B1, B2, C1, C2);
		if (!b)
		{
			//cout << 333 << endl;
			cout << "No\n";
			continue;
		}
		if (judge(x, y) != 2)
		{
			//cout << 444 << endl;
			cout << "No\n";
			continue;
		}
		C1 = u3 - xx2, C2 = v3 - yy2;
		//cout << A1 << " " << B1 << " " << C1 << endl;
		//cout << A2 << " " << B2 << " " << C2 << endl;
		b = solve(A1, A2, B1, B2, C1, C2);
		if (!b)
		{
			//cout << 555 << endl;
			cout << "No\n";
			continue;
		}
		if (judge(x, y) != 0)
		{
			//cout << x << " " << y << endl;
			//cout << 666 << endl;
			cout << "No\n";
			continue;
		}
		//cout << 777 << endl;
		if (getans()) cout << "Yes\n";
		else cout << "No\n";
	}
	return 0;
}
