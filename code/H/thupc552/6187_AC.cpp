#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstring>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>
#define eb emplace_back
using namespace std;
using LL = long long;
using LDB = long double;
constexpr int N = 2000005;
constexpr LL NINFLL = 0xc0c0c0c0c0c0c0c0LL;

int n, a[N], fa[N];
vector<int> e[N];
LL f[N], p[N], q[N];

void dfs1(int x) {
	f[x] = p[x] = q[x] = 0;
	LL s1 = 0, s2 = 0, s3 = 0;
	auto upd = [&](LL t) {
		if (t > s1) {
			s3 = s2, s2 = s1, s1 = t;
		} else if (t > s2) {
			s3 = s2, s2 = t;
		} else if (t > s3) {
			s3 = t;
		}
	};
	for (int y : e[x]) {
		e[y].erase(find(e[y].begin(), e[y].end(), x));
		fa[y] = x;
		dfs1(y);
		// a[y] -= a[x];
		f[x] += f[y];
		upd(p[y]), upd(q[y]);
	}
	f[x] += 4LL * (1 - e[x].size()) * s3;
	for (int y : e[x]) {
		f[x] += 2 * (max(0LL, s3 - p[y]) + max(0LL, s3 - q[y]));
	}
	p[x] = s2;
	q[x] = s1;
	if (x != 1) {
		LL v1 = max(0, -a[x]) - max(0, -a[fa[x]]);
		LL v2 = max(0, a[x]) - max(0, a[fa[x]]);
		if (v1 > v2) swap(v1, v2);
		p[x] += v1, q[x] += v2;
		f[x] += v1 + v2;
	}
}

void Main() {
	cin >> n;
	LL res = 0;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i], e[i].clear();
		res += 2 * abs(a[i]);
	}
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y, e[x].eb(y), e[y].eb(x);
		res -= abs(a[x]) + abs(a[y]);
	}
	dfs1(1);
	cout << (res + f[1]) / 2 << "\n";
}

int main() {
	cin.tie(0)->sync_with_stdio(false);
	cout << setprecision(12) << fixed;
	int t = 1;
	cin >> t;
	while (t--) Main();
	return 0;
}