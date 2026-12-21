#include<bits/stdc++.h>
using namespace std;
#define int long long
#define i128 __int128
struct Point{
	int x,y;
	Point operator-(const Point& o) const{
		return {x-o.x,y-o.y};
	}
	Point operator+(const Point& o) const{
		return {x+o.x,y+o.y};
	}
	bool operator<(const Point& o) const{
		if(x != o.x) return x < o.x;
		return y < o.y;
	}
	bool operator==(const Point& o) const{
		return x == o.x && y == o.y;
	}
};
int cross(Point a,Point b){return a.x*b.y-a.y*b.x;}
int T,x,y,x2,y2,x3,y3,u,v,u2,v2,u3,v3;
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> T;
    while(T--)
    {
		Point x,y,z,u,v,w;
		cin >> x.x >> x.y >> y.x >> y.y >> z.x >> z.y;
		cin >> u.x >> u.y >> v.x >> v.y >> w.x >> w.y;
		Point d1 = y-x,d2 = z-y,d3 = x-z,e1 = v-u,e2 = w-v,e3 = u-w;
		vector<Point> d = {d1,d2,d3},e = {e1,e2,e3};
		sort(d.begin(),d.end());
		sort(e.begin(),e.end());
		if(!(d == e))
		{
			cout << "No\n";
			continue;
		}
		Point t = u-x,a = {d1.x+2*d2.x,d1.y+2*d2.y},b = d2-d1;
		i128 na = (i128)t.x*a.y-(i128)t.y*a.x,nb = (i128)t.x*b.y-(i128)t.y*b.x,D = (i128)3*cross(d1,d2);
		if(na%D == 0 && nb%D == 0) cout << "Yes\n";
		else cout << "No\n";
    }
    return 0;
}