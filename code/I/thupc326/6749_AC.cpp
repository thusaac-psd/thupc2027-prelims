#include <bits/stdc++.h>
using namespace std;
#define il inline
#define int long long
struct vec { int x, y; vec(int x = 0, int y = 0): x(x), y(y) {} } o;
il bool operator==(const vec &a, const vec &b) { return a.x == b.x && a.y == b.y; }
il vec operator*(int n, const vec &a) { return {n * a.x, n * a.y}; }
il vec operator+(const vec &a, const vec &b) { return {a.x + b.x, a.y + b.y}; }
il vec operator-(const vec &a, const vec &b) { return {a.x - b.x, a.y - b.y}; }
il int operator*(const vec &a, const vec &b) { return a.x * b.y - a.y * b.x; }
void solve() {
	vec a, b, c, d, e, f;
	cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y >> e.x >> e.y >> f.x >> f.y;
	vec u = b - a, v = c - a;
	pair<vec, vec> h[] = {{u, v}, {o-v, u-v}, {u, u-v}, {o-v, o-u}, {v-u, o-u}, {v-u, v}};
	for (int i = 0; i < 6; i++) if (make_pair(e - d, f - d) == h[i]) goto ok;
	return void(cout << "No\n");
	ok: vec p = u + v, q = 3 * u, r = d - a;
	int det = p * q;
	if ((r * p) % det || (r * q) % det) cout << "No\n";
	else cout << "Yes\n";
}
signed main() {
	ios::sync_with_stdio(0), cin.tie(0);
	int T; cin >> T; while (T--) solve();
}