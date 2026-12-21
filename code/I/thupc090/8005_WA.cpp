#include<bits/stdc++.h>
#define int long long
using namespace std ;

struct Point {
	int x , y ;
};

void Init(Point& a , Point& b , Point& c) {
	if (a.x > b.x) {
		swap(a , b) ;
	}
	if (b.x > c.x) {
		swap(b , c) ;
	}
	if (a.x > b.x) {
		swap(a , b) ;
	}
}

bool check(Point a , Point b , Point c , Point d , Point e , Point f) {
	Init(a , b , c) ;
	Init(d , e , f) ;
	
	int dx1 = a.x - d.x , dx2 = b.x - e.x , dx3 = c.x - f.x ;
	int dy1 = a.y - d.y , dy2 = b.y - e.y , dy3 = c.y - f.y ;
	
	bool flag1 = (a.x == b.x ? dx1 == 0 : dx1 % abs(a.x - b.x) == 0) ;
	bool flag2 = (a.y == b.y ? dy1 == 0 : dy1 % abs(a.y - b.y) == 0) ;
	
	bool flag3 = (a.x == c.x ? dx1 == 0 : dx1 % abs(a.x - c.x) == 0) ;
	bool flag4 = (a.y == c.y ? dy1 == 0 : dy1 % abs(a.y - c.y) == 0) ;
	
	bool flag5 = (b.x == c.x ? dx1 == 0 : dx1 % abs(b.x - c.x) == 0) ;
	bool flag6 = (b.y == c.y ? dy1 == 0 : dy1 % abs(b.y - c.y) == 0) ;
	
	bool flag = (dx1 == dx2 and dx2 == dx3) and (dy1 == dy2 and dy2 == dy3) and
	((flag1 and flag2) or (flag3 and flag4) or (flag5 and flag6)) ;
	
	return flag ;
}

Point reverse(Point a , Point b , Point c) {
	return {b.x + c.x - a.x , b.y + c.y - a.y} ;
}

bool check3(long double num) {
	if (fabs(round(num) - num) <= 1e-15) {
		return 1 ;
	}
	return 0 ;
}

bool check2(Point a , Point b , Point c , Point d , Point e , Point f) {
	Point ra = reverse(a , b , c) ;
	Point rb = reverse(b , ra , c) ;
	Point ea = reverse(ra , rb , c) ;
	int dx = a.x - ra.x ;
	int dy = a.y - ra.y ;
	
	if (dx == 0) {
		ra.x += dx ;
		ra.y += dy ;
		
		int gx = ra.x - ea.x ;
		
		if (d.x % gx != ra.x % gx) {
			return 0 ;
		}
		
		int b = ra.y - (ra.x / gx - d.x / gx) * (ra.y - ea.y) ;
		
		if ((d.y - b) % dy != 0) {
			return 0 ;
		}
	}
	else {
		long double k = 1.0 * dy / dx ;
		long double b1 = a.y - k * a.x ;
		long double b2 = ea.y - k * ea.x ;
		
		long double g = b1 - b2 ;
		
		long double b3 = d.y - k * d.x ;
		
		if (!check3((b3 - b1) / g)) {
			return 0 ;
		}
	}
	
	swap(a , b) ;
	swap(d , e) ;
	
	ra = reverse(a , b , c) ;
	rb = reverse(b , ra , c) ;
	ea = reverse(ra , rb , c) ;
	dx = a.x - ra.x ;
	dy = a.y - ra.y ;
	
	if (dx == 0) {
		ra.x += dx ;
		ra.y += dy ;
		
		int gx = ra.x - ea.x ;
		
		if (d.x % gx != ra.x % gx) {
			return 0 ;
		}
		
		int b = ra.y - (ra.x / gx - d.x / gx) * (ra.y - ea.y) ;
		
		if ((d.y - b) % dy != 0) {
			return 0 ;
		}
	}
	else {
		long double k = 1.0 * dy / dx ;
		long double b1 = a.y - k * a.x ;
		long double b2 = ea.y - k * ea.x ;
		
		long double g = b1 - b2 ;
		
		long double b3 = d.y - k * d.x ;
		
		if (!check3((b3 - b1) / g)) {
			return 0 ;
		}
	}
	
	swap(a , c) ;
	swap(d , f) ;
	
	ra = reverse(a , b , c) ;
	rb = reverse(b , ra , c) ;
	ea = reverse(ra , rb , c) ;
	dx = a.x - ra.x ;
	dy = a.y - ra.y ;
	
	if (dx == 0) {
		ra.x += dx ;
		ra.y += dy ;
		
		int gx = ra.x - ea.x ;
		
		if (d.x % gx != ra.x % gx) {
			return 0 ;
		}
		
		int b = ra.y - (ra.x / gx - d.x / gx) * (ra.y - ea.y) ;
		
		if ((d.y - b) % dy != 0) {
			return 0 ;
		}
	}
	else {
		long double k = 1.0 * dy / dx ;
		long double b1 = a.y - k * a.x ;
		long double b2 = ea.y - k * ea.x ;
		
		long double g = b1 - b2 ;
		
		long double b3 = d.y - k * d.x ;
		
		if (!check3((b3 - b1) / g)) {
			return 0 ;
		}
	}
	
	return 1 ;
}

void solve() {
	Point a , b , c , d , e , f ;
	cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y ;
	cin >> d.x >> d.y >> e.x >> e.y >> f.x >> f.y ;
	
	if (check(a , b , c , d , e , f) and check2(a , b , c , d , e , f)) {
		cout << "Yes\n" ;
		return ;
	}
	
	a.x = b.x + c.x - a.x ;
	a.y = b.y + c.y - a.y ;
	
	if (check(a , b , c , d , e , f) and check2(a , b , c , d , e , f)) {
		cout << "Yes\n" ;
		return ;
	}
	
	cout << "No\n" ;
	return ;
}

signed main()
{
//	freopen("" , "r" , stdin) ;
//	freopen("" , "w" , stdout) ;

	ios::sync_with_stdio(0) ;
	cin.tie(0) ;
	cout.tie(0) ;
	
	int t ;
	cin >> t ;
	while (t--) {
		solve() ;
	}
	
	return 0 ;
}
