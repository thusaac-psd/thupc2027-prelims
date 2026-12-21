#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#define int long long
using namespace std;
struct point
{
	int x, y;
}a[4],b[4];
int cmp(point a, point b){ return a.y < b.y; }
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int r, r1, r2;
	int t;cin >> t;
	while (t--)
	{
		for (r = 1;r <= 3;r++) cin >> a[r].x >> a[r].y;
		for (r = 1;r <= 3;r++) cin >> b[r].x >> b[r].y;
		
		int tag = 1;
		for (r = 1;r <= 3;r++)
		{
			int dx = -a[r].x,dy = -a[r].y;
			for (r1 = 1;r1 <= 3;r1++) if (r1 != r) dx += a[r1].x, dy += a[r1].y;
			dx = abs(dx), dy = abs(dy);

			if ((b[r].x - a[r].x) % dx == 0 && (b[r].y - a[r].y) % dy == 0)
			{
				int sumx = (b[r].x - a[r].x) / dx;
				int sumy = (b[r].y - a[r].y) / dy;
				if (sumx % 2 != sumy % 2) tag = 0;
			}
			else tag = 0;

			//debug
			cout << "r " << dx << ' ' << dy << '\n';
		}

		if (tag) cout << "Yes\n";
		else cout << "No\n";
	}
		
}