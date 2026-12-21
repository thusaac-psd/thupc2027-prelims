#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

#define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

int x[3], y[3], u[3], v[3], c0, c1, c2, d0, d1, d2;
long double a0, b0, a1, b1, a2, b2;

bool chk() {
	// rep(i, 0, 2) cout << x[i] << ' ' << y[i] << '\n';
	// cout << '\n';
	rep(i, 0, 2) {
		fep(j, 0, i) {
			if(x[i] - x[j] != u[i] - u[j]) {
				return 0;
			}
		}
	}
	rep(i, 0, 2) {
		fep(j, 0, i) {
			if(y[i] - y[j] != v[i] - v[j]) {
				return 0;
			}
		}
	}
	// cout << "ok\n";
	return 1;
}

void op(int i) {
	x[i] = x[0] + x[1] + x[2] - x[i] - x[i];
	y[i] = y[0] + y[1] + y[2] - y[i] - y[i];
}

void solve() {
	rep(i, 0, 2) cin >> x[i] >> y[i];
	rep(i, 0, 2) cin >> u[i] >> v[i];
	op(0); if(chk()) goto tag; op(0);
	op(1); if(chk()) goto tag; op(1);
	op(2); if(chk()) goto tag; op(2);
	op(0);
	op(0); if(chk()) goto tag; op(0);
	op(1); if(chk()) goto tag; op(1);
	op(2); if(chk()) goto tag; op(2);
	op(0);
	op(1);
	op(0); if(chk()) goto tag; op(0);
	op(1); if(chk()) goto tag; op(1);
	op(2); if(chk()) goto tag; op(2);
	op(1);
	op(2);
	op(0); if(chk()) goto tag; op(0);
	op(1); if(chk()) goto tag; op(1);
	op(2); if(chk()) goto tag; op(2);
	op(2);
	puts("No"); return;
	tag:
	a0 = c0 = x[1] + x[2] - x[0] - x[0];
	b0 = d0 = y[1] + y[2] - y[0] - y[0];
	a1 = c1 = x[0] + x[2] - x[1] - x[1];
	b1 = d1 = y[0] + y[2] - y[1] - y[1];
	a2 = c2 = u[0] - x[0];
	b2 = d2 = v[0] - y[0];
	// (x[0], y[0]) + (a0, b0) * p + (a1, b1) * q = (u[0], v[0])
	// a0 * p + a1 * q = a2
	// b0 * p + b1 * q = b2
	// assert(a0 or b0);
	// assert(a1 or b1);
	// assert(a0 or a1);
	// assert(b0 or b1);
	if(not a0) {
		swap(a0, a1), swap(b0, b1);
		swap(c0, c1), swap(d0, d1);
	}
	// assert(a0 and b1);
	a1 /= a0, a2 /= a0, a0 = 1;
	b1 -= b0 * a1, b2 -= b0 * a2, b0 = 0;
	b2 /= b1, b1 = 1;
	a2 -= a1 * b2, a1 = 0;
	rep(i, a2 - 3, a2 + 3) {
		rep(j, b2 - 5, b2 + 5) {
			if((__int128)c0 * i + (__int128)c1 * j == (__int128)c2 and (__int128)d0 * i + (__int128)d1 * j == (__int128)d2) {
				puts("Yes"); return;
			}
		}
	}
	puts("No");
	return;
}

signed main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int T = 1; cin >> T;
	while(T--) solve();
	return 0;
}