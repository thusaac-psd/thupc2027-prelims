#include <bits/stdc++.h>
using namespace std;
using i128 = __int128;
struct Point 
{
	int x,y;
};
Point operator+(Point a, Point b) 
{ 
	return {a.x + b.x,a.y + b.y}; 
}
Point operator-(Point a,Point b) 
{ 
	return {a.x - b.x, a.y - b.y}; 
}
bool operator==(Point a, Point b) 
{ 
	return a.x == b.x && a.y == b.y; 
}
int check(Point t,Point u,Point v) 
{
    i128 a = u.x,b = u.y;
    i128 c = v.x,d = v.y;
    i128 x = t.x,y = t.y;
    i128 f = a * d - b * c;
    if (f == 0) return 0;
    i128 m = x * d - y * c,n = a * y - b * x;
    if (f < 0)
	{
		f = -f;
		m = -m;
		n = -n;
	}
    return (m % f == 0 && n % f == 0);
}
vector<vector<int>> v = {{},{2},{0},{1},{0,1},{0,2}};
void solve()
{
	array<Point,3> p, q;
	for (int i = 0;i < 3;i++) cin >> p[i].x >> p[i].y;
	for (int i = 0;i < 3;i++) cin >> q[i].x >> q[i].y;
    for (auto w : v) 
	{
        auto r = p;
        for (int id : w) 
		{
            int j = (id + 1) % 3;
            int k = (id + 2) % 3;
            r[id] = r[j] + r[k] - r[id];
        }
        Point t = q[0] - r[0];
        if (q[1] - r[1] == t && q[2] - r[2] == t) 
		{
            Point u = {2 * r[0].x - r[1].x - r[2].x,2 * r[0].y - r[1].y - r[2].y};
            Point v = {2 * r[1].x - r[0].x - r[2].x,2 * r[1].y - r[0].y - r[2].y};
			if (check(t,u,v)) 
			{
				cout << "Yes\n";
				return ;
			}
        }
    }
	cout << "No\n";
}
int main() 
{
	int T;
	cin >> T;
	while (T--) solve();
    return 0;
}