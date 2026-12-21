#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define fi first
#define se second
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--) 
#define rep(i, l, r) for (int i = l; i < (int)(r); i++)
#define per(i, r, l) for (int i = (r) - 1; i >= (int)(l); i--)
#define FileIO(name) \
	freopen(name ".in", "r", stdin); \
	freopen(name ".out", "w", stdout)

const int N = 2e5 + 5;

void solve() {
	int n;
	cin >> n;

	vector < ll > a(n);
	for (auto &x : a) {
		cin >> x;
	}

	ll s = accumulate(all(a), 0ll);
	auto decomp = [&](ll x) {
		int c2 = 0, c3 = 0;
		for (; x % 3 == 0; x /= 3, c3++);
		for (; x % 2 == 0; x /= 2, c2++);
		if (x != 1) {
			return pii(-1, -1);
		}
		return pii(c2, c3);
	};

	map < pii, vi, greater < pii > > buc;
	int c2 = 0, c3 = 0;
	rep(i, 0, n) {
		int x = a[i];
		if (s % x != 0) {
			cout << "No\n";
			return;
		} 
		auto [p, q] = decomp(s / x);
		if (p == -1) {
			cout << "No\n";
			return;
		}
		c2 += p == 0;
		c3 += q == 0;
		buc[pii(p, q)].pb(i);
	}

	vector < vi > ops;
	auto pop = [&](vi &v, int sz) {
		vi part;
		for (; sz--; part.pb(v.back()), v.pop_back());
//		cerr << "do ";
//		for (auto x : part) cerr << x << ' ';
//		cerr << '\n';
		return ops.pb(part), part.back();
	};
	for (auto [_, v] : buc) {
		auto [x, y] = _;
		sort(all(v));
		if (x == 0 && y == 0) {
			break;
		}
//		cerr << "x, y = " << x << ", " << y << '\n';
		if (x == 0) {
			for (; sz(v) >= 3; c2 -= 2) {
				buc[pii(x, y - 1)].pb(pop(v, 3));
			}
		} else if (y == 0) {
			for (; sz(v) >= 2; c3 -= 2) {
				buc[pii(x - 1, y)].pb(pop(v, 2));
			}
		} else {
			for (; sz(v) >= 2; ) {
				if (sz(v) >= 3 && (!c2 || y > 1)) {
					buc[pii(x, y - 1)].pb(pop(v, 3));
					c3 += y == 1;
				} else if (!c3 || x > 1) {
					buc[pii(x - 1, y)].pb(pop(v, 2));
					c2 += x == 1;
				} else {
					cout << "No\n";
					return;
				}
			}
		}
		if (sz(v)) {
			cout << "No\n";
			return;
		}
	}

	cout << "Yes\n";
	for (auto op : ops) {
		cout << sz(op) << ' ';
		for (auto x : op) {
			cout << x + 1 << ' ';
		}
		cout << '\n';
	}
}

int main() {
	int T;
	for (qio(), cin >> T; T--; solve());
	return 0;
}

// Before it's too late...
