#include <bits/stdc++.h>
using namespace std;
typedef pair<long long, long long> point;
point rd() {pair<long long, long long> _; scanf("%lld %lld", &_.first, &_.second); return _;}
point operator - (const point &x, const point &y) {return {x.first - y.first, x.second - y.second};}
double di(const point &x) {return sqrt(x.first * x.first + x.second * x.second);}
int main() {
	int t; scanf("%d", &t); while (t--) {
		point x = rd(), y = rd(), z = rd(), u = rd(), v = rd(), w = rd();
		point e1 = y - x, e2 = z - x;
		// printf("! %d %d %d %d\n", e1.first, e1.second, e2.first, e2.second);
		pair<long long, long long> nu, nv, nw;
		nu.first = u.first * e1.first + u.second * e1.second;
		if (nu.first % (e1.first * e1.first + e1.second * e1.second)) {puts("No"); continue;}
		nu.first /= (e1.first * e1.first + e1.second * e1.second);
		nu.second = u.first * e2.first + u.second * e2.second;
		if (nu.second % (e2.first * e2.first + e2.second * e2.second)) {puts("No"); continue;}
		nu.second /= (e2.first * e2.first + e2.second * e2.second);
		nv.first = v.first * e1.first + v.second * e1.second;
		if (nv.first % (e1.first * e1.first + e1.second * e1.second)) {puts("No"); continue;}
		nv.first /= (e1.first * e1.first + e1.second * e1.second);
		nv.second = v.first * e2.first + v.second * e2.second;
		if (nv.second % (e2.first * e2.first + e2.second * e2.second)) {puts("No"); continue;}
		nv.second /= (e2.first * e2.first + e2.second * e2.second);
		nw.first = w.first * e1.first + w.second * e1.second;
		if (nw.first % (e1.first * e1.first + e1.second * e1.second)) {puts("No"); continue;}
		nw.first /= (e1.first * e1.first + e1.second * e1.second);
		nw.second = w.first * e2.first + w.second * e2.second;
		if (nw.second % (e2.first * e2.first + e2.second * e2.second)) {puts("No"); continue;}
		nw.second /= (e2.first * e2.first + e2.second * e2.second);

		// printf("%lld %lld %lld %lld %lld %lld\n", nu.first, nu.second, nv.first, nv.second, nw.first, nw.second);
		double C = 0;
		point X, Y, Z;
		X = nu - nv, Y = nv - nw, Z = nw - nu;
		// printf("%lld %lld\n", X.first, X.second);
		double d = di(X) + di(Y) + di(Z);
		// printf("d %lf %lf %lf %lf\n", d, di(X), di(Y), di(Z));
		if (d <= 2 + sqrt(2) + 0.01 && d >= 2 + sqrt(2) - 0.01 && (nu.first - nu.second) % 3 == 0 && (nv.first - nv.second - 1) % 3 == 0 && (nw.first - nw.second + 1) % 3 == 0) {
			puts("Yes");
		} else puts("No");
	}
}