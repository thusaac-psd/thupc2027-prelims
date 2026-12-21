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

int n, m, s, l, q[N];
bool was[N], rwas[N];
vector<int> e[N], re[N];
struct Edge {
	int x, y, c;
	bool operator < (const Edge &t) const {
		return c > t.c;
	}
} edges[N];

void fil(int x, const vector<int>* e, bool *was) {
	if (was[x]) return;
	was[x] = true;
	for (int y : e[x]) fil(y, e, was);
}

int p[N];
int fd(int x) {
	return x != p[x] ? p[x] = fd(p[x]) : x;
}
void mg(int x, int y) {
	x = fd(x), y = fd(y);
	if (x != y) p[x] = y;
}

void Main() {
	cin >> n >> m;
	for (int x = 1; x <= n; ++x) p[x] = x;
	for (int i = 0; i < m; ++i) {
		auto &[x, y, c] = edges[i];
		cin >> x >> y >> c;
		e[x].eb(y), re[y].eb(x);
	}
	cin >> s >> l;
	fil(s, e, was);
	for (int i = 0; i < l; ++i) {
		cin >> q[i];
		fil(q[i], re, rwas);
		mg(q[i], q[0]);
	}
	LL res = 0;
	sort(edges, edges + m);
	for (int i = 0; i < m; ++i) {
		auto [x, y, c] = edges[i];
		if (!was[x] || !rwas[y]) {
			continue;
		}
		x = fd(x), y = fd(y);
		if (x == y) {
			res += c;
		} else {
			p[x] = y;
		}
	}
	cout << res << "\n";
}

int main() {
	cin.tie(0)->sync_with_stdio(false);
	cout << setprecision(12) << fixed;
	int t = 1;
	// cin >> t;
	while (t--) Main();
	return 0;
}