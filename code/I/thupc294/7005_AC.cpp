#include <bits/stdc++.h>
using namespace std;

namespace SOL {

using i64 = long long;
void debug(const char *msg, ...) {
#ifdef CLESIP
    va_list arg;
    static char pbString[512];
    va_start(arg,msg);
    vsprintf(pbString,msg,arg);
    cerr << "[DEBUG] " << pbString << "\n";
    va_end(arg);
#endif    
}
template<typename T, typename L>
bool chkmax(T &x, L y) { if (x < y) return x = y, true; return false; }
template<typename T, typename L>
bool chkmin(T &x, L y) { if (y < x) return x = y, true; return false; }

using i64 = long long;

struct Point {
	i64 x, y;

	void read() {
		cin >> x >> y;
	}

};

bool operator < (const Point &lhs, const Point &rhs) {
	return lhs.x == rhs.x ? lhs.y < rhs.y : lhs.x < rhs.x;
}


Point operator + (const Point &l, const Point &r) {
	return { l.x + r.x, l.y + r.y };
}

Point operator - (const Point &l, const Point &r) {
	return { l.x - r.x, l.y - r.y };
}

i64 cross(const Point &p, const Point &q) {
	return p.x * q.y - q.x * p.y;
}

void solve() {
	vector<Point> v1(3);
	for (int i = 0; i < 3; i ++)
		v1[i].read();

	vector<Point> v2(3);
	for (int i = 0; i < 3; i ++)
		v2[i].read();	

	vector<Point> vec1(3), vec2(3);
	for (int i = 0; i < 3; i ++)
		vec1[i] = v1[(i + 1) % 3] - v1[i];

	for (int i = 0; i < 3; i ++)
		vec2[i] = v2[(i + 1) % 3] - v2[i];



	sort(vec1.begin(), vec1.end());
	sort(vec2.begin(), vec2.end());

	for (int i = 0; i < 3; i ++) {
		if (vec1[i].x != vec2[i].x || vec1[i].y != vec2[i].y) {
			cout << "No\n";
			return;
		}
	}


	Point vv1 = vec1[2] - vec1[1], vv2 = vec1[2] - vec1[0];
	Point d = v2[0] - v1[0];

	i64 D = cross(vv1, vv2);
	i64 Dx = cross(d, vv2);
	i64 Dy = cross(vv1, d);


	if (Dx % D == 0 && Dy % D == 0) {
		cout << "Yes\n";
	} else {
		cout << "No\n";
	}
}

}
int main() {
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int tt; cin >> tt;
	while (tt --)
		SOL::solve();
	return 0;
}