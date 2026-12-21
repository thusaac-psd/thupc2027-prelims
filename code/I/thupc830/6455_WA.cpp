#include <bits/stdc++.h>
using namespace std;
#define int long long
struct P {
	int x, y;
};
int mo(int a, int m) {
	return (a % m + m) % m;
}
bool chk(int q, int p, int s) {
	int qm = (q % 2 + 2) % 2;
	int pm = (p % 2 + 2) % 2;
	return qm == pm || qm == s;
}
bool solve(P p1, P p2, P p3, P q1, P q2, P q3) {
	vector<int> v1, v2;
	v1.push_back((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
	v1.push_back((p1.x - p3.x) * (p1.x - p3.x) + (p1.y - p3.y) * (p1.y - p3.y));
	v1.push_back((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y));
	v2.push_back((q1.x - q2.x) * (q1.x - q2.x) + (q1.y - q2.y) * (q1.y - q2.y));
	v2.push_back((q1.x - q3.x) * (q1.x - q3.x) + (q1.y - q3.y) * (q1.y - q3.y));
	v2.push_back((q3.x - q2.x) * (q3.x - q2.x) + (q3.y - q2.y) * (q3.y - q2.y));
	sort(v1.begin(), v1.end());
	sort(v2.begin(), v2.end());
	if(v1 != v2) return 0;
	int Sx = ((p1.x + p2.x + p3.x) % 2 + 2) % 2;
	int Sy = ((p1.y + p2.y + p3.y) % 2 + 2) % 2;
	if (!chk(q1.x, p1.x, Sx) || !chk(q1.y, p1.y, Sy)) return 0;
	if (!chk(q2.x, p2.x, Sx) || !chk(q2.y, p2.y, Sy)) return 0;
	if (!chk(q3.x, p3.x, Sx) || !chk(q3.y, p3.y, Sy)) return 0;
	int px = q1.x + q2.x + q3.x;
	int py = q1.y + q2.y + q3.y;
	int a = p1.x - p3.x;
	int b = p1.y - p3.y;
	int c = p2.x - p3.x;
	int d = p2.y - p3.y;
	int up = px - 3 * p3.x;
	int vp = py - 3 * p3.y;
	int d1 = a * d - b * c;
#define il __int128
	il d2 = (il)d * up - (il)c * vp;
	il d3 = (il)a * vp - (il)b * up;
	if(d1 == 0 || d2 % d1 || d3 % d1) return 0;
	int w1 = d2 / d1;
	int w2 = d3 / d1;
	int w3 = 3 - w1 - w2;
	int cc1 = (p2.x - p1.x) * (p3.y - p1.y) - (p3.x - p1.x) * (p2.y - p1.y);
	int cc2 = (q2.x - q1.x) * (q3.y - q1.y) - (q3.x - q1.x) * (q2.y - q1.y);
	bool p = ((cc1 > 0 && cc2 < 0) || (cc1 < 0 && cc2 > 0));
	if(mo(w1 - 1 - p, 3) || mo(w2 - 1 - p, 3) || mo(w3 - 1 - p, 3)) return 0;
	return 1;
}
signed main() {
	int T;
	cin >> T;
	while (T--) {
		P p1, p2, p3, q1, q2, q3;
		cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
		cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
		if(solve(p1, p2, p3, q1, q2, q3)) cout << "Yes\n";
		else cout << "No\n";
	}
}