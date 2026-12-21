#include<bits/stdc++.h>
using namespace std; using ll = long long;
#define For(i, j, k) for ( int i = (j) ; i <= (k) ; i++ )
#define Fol(i, j, k) for ( int i = (j) ; i >= (k) ; i-- )
struct Point
{
	ll x, y;
} p[4], q[4], d[4];
int main()
{
	// freopen("I.in", "r", stdin);
	cin.tie(nullptr) -> sync_with_stdio(false);
	int T;
	cin >> T;
	while(T--)
	{
		for(int i = 1; i <= 3; i++)
			cin >> p[i].x >> p[i].y;
		for(int i = 1; i <= 3; i++)
			cin >> q[i].x >> q[i].y, d[i].x = q[i].x - p[i].x, d[i].y = q[i].y - p[i].y;
		ll dx1 = 3 * (p[1].x - p[2].x), dy1 = 3 * (p[1].y - p[2].y);
		ll dx2 = (p[2].x + p[3].x - 2 * p[1].x), dy2 = (p[2].y + p[3].y - 2 * p[1].y);
		ll dx = d[1].x, dy = d[1].y;
		// cout << dx1 << ' ' << dy1 << ' ' << dx2 << ' ' << dy2 << ' ' << dx << ' ' << dy << endl;
		if((dx * dy2 - dy * dx2) % (dx1 * dy2 - dy1 * dx2) == 0 && (dx * dy1 - dy * dx1) % (dx1 * dy2 - dy1 * dx2) == 0)
		{
			ll d3x = dx + (p[1].x + p[2].x - 2 * p[3].x), d3y = dy + (p[1].y + p[2].y - 2 * p[3].y);
			ll d2x = dx + (p[1].x + p[3].x - 2 * p[2].x), d2y = dy + (p[1].y + p[3].y - 2 * p[2].y);
			ll Dx = dx + (2 * p[1].x - p[2].x - p[3].x), Dy = dy + (2 * p[1].y - p[2].y - p[3].y);
			if(d[2].x == dx && d[2].y == dy && d[3].x == dx && d[3].y == dy)
				cout << "Yes\n";
			else if(d[2].x == dx && d[2].y == dy && d[3].x == d3x && d[3].y == d3y)
				cout << "Yes\n";
			else if(d[2].x == Dx && d[2].y == Dy && d[3].x == d3x && d[3].y == d3y)
				cout << "Yes\n";
			else if(d[2].x == Dx && d[2].y == Dy && d[3].x == Dx && d[3].y == Dy)
				cout << "Yes\n";
			else if(d[2].x == d2x && d[2].y == d2y && d[3].x == Dx && d[3].y == Dy)
				cout << "Yes\n";
			else if(d[2].x == d2x && d[2].y == d2y && d[3].x == dx && d[3].y == dy)
				cout << "Yes\n";
			else
				cout << "No\n";
		}
		else
			cout << "No\n";
	}
	return 0;
}