#include <bits/stdc++.h>
#define int long long
using namespace std;
int px1 , px2 , px3 , py1 , py2 , py3;
int qx1 , qx2 , qx3 , qy1 , qy2 , qy3;
void turn (int &x , int &y , int X1 , int Y1 , int X2 , int Y2)
{
	x = X1 + X2 - x;
	y = Y1 + Y2 - y;
}
bool check (int a1 , int b1 , int a2 , int b2)
{
	a2 = -a2 , b2 = -b2;
	int c1 = qx1 - px1;
	int c2 = qy1 - py1;
	// cout << a1 << ' ' << a2 << ' ' << c1 << '\n';
	// cout << b1 << ' ' << b2 << ' ' << c2 << '\n';
	if (!a1) swap (a1 , b1) , swap (a2 , b2) , swap (c1 , c2);
	int t1 = a1 * c2 - b1 * c1;
	int t2 = a1 * b2 - b1 * a2;
	if (t2)
	{
		if (t1 % t2) return 0;
		int k2 = t1 / t2;
		if ((c1 - a2 * k2) % a1) return 0;
		return 1;
	}
	return 0;
}
bool check ()
{
	return px2 == qx2 && px3 == qx3 && py2 == qy2 && py3 == qy3;
}
void sol ()
{
	cin >> px1 >> py1 >> px2 >> py2 >> px3 >> py3;
	cin >> qx1 >> qy1 >> qx2 >> qy2 >> qx3 >> qy3;
	int X1 = px1 , Y1 = py1;
	int X2 = px1 , Y2 = py1;
	turn (X1 , Y1 , px2 , py2 , px3 , py3);
	int tx = px3 , ty = py3;
	turn (tx , ty , px1 , py1 , px2 , py2);
	turn (X2 , Y2 , tx , ty , px2 , py2);
	X1 -= px1 , Y1 -= py1;
	X2 -= px1 , Y2 -= py1;
	// cout << X1 << ' ' << Y1 << ' ' << X2 << ' ' << Y2 << '\n';
	if (check (X1 , Y1 , X2 , Y2))
	{
		int dx = qx1 - px1 , dy = qy1 - py1;
		px1 += dx , py1 += dy;
		px2 += dx , py2 += dy;
		px3 += dx , py3 += dy;
		for (int i = 0;i <= 6;i ++)
		{
			if (check ())
			{
				cout << "Yes\n";
				return ;
			}
			if (i & 1) turn (px2 , py2 , px1 , py1 , px3 , py3);
			else turn (px3 , py3 , px1 , py1 , px2 , py2);
		}
		cout << "No\n";
	}
	else cout << "No\n";
}
signed main ()
{
	ios::sync_with_stdio (0);
	cin.tie (0) , cout.tie (0);
	int T;
	cin >> T;
	while (T --) sol ();
	return 0;
}