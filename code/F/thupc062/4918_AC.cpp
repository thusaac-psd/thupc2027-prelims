#include <bits/stdc++.h>
using namespace std;

#define int long long

#define file(name) assert(freopen(#name".in", "r", stdin)), assert(freopen(#name".out", "w", stdout))
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 2e5 + 5;

int tt;
int n, a[N], s;
int x[N], y[N], f[100][100], p[100], b[100];

vector<vector<int>> vec;
vector<int> id[105][105];

void op(vector<int> &x, vector<int> &y, int c) {
	vector<int> ret(0, 0);
	_f(i, 0, c - 1) ret.emplace_back(x.back()), x.pop_back();
	sort(all(ret));
	vec.emplace_back(ret);
	y.emplace_back(*ret.begin());
}

void solve() {
	cin >> n, s = 0;
	memset(f, 0, sizeof f);
	memset(b, 0, sizeof b);
	vec.clear();
	_f(i, 0, 80) _f(j, 0, 80) id[i][j].clear();
	memset(p, 0, sizeof p);
	_f(i, 1, n) cin >> a[i], s += a[i], x[i] = y[i] = 0;
	_f(i, 1, n) {
		while(a[i] % 2 == 0) x[i]++, a[i] /= 2;
		while(a[i] % 3 == 0) y[i]++, a[i] /= 3;
		f[x[i]][y[i]]++;
		id[x[i]][y[i]].emplace_back(i);
	}
	_f(i, 2, n) if(a[i] != a[1]) return cout << "No\n", void();
	int t = s, sx = 0, sy = 0;
	while(t % 2 == 0) t /= 2, sx++;
	while(t % 3 == 0) t /= 3, sy++;
	if(t != a[1]) return cout << "No\n", void();
	_f(i, 0, sx - 1) {
		int s = 0;
		_f(j, 0, sy) s ^= f[i][j] & 1, p[j] = s;
		if(p[sy]) return cout << "No\n", void();
		b[sy] = 0;
		_d(j, sy, 1) {
			b[j - 1] = max(0ll, 3ll * b[j] - f[i][j]);
			if((b[j - 1] & 1) != p[j - 1]) b[j - 1]++;
			if(b[j - 1] > n) return cout << "No\n", void();
		}
		if(3 * b[0] > f[i][0]) return cout << "No\n", void();
		_f(j, 0, sy) {
			f[i][j] -= 3 * b[j];
			_f(k, 1, b[j]) op(id[i][j], id[i][j + 1], 3);
			if(j < sy) f[i][j + 1] += b[j];
			_f(k, 1, f[i][j] / 2) op(id[i][j], id[i + 1][j], 2);
			f[i + 1][j] += f[i][j] / 2;
			f[i][j] = 0;
		}
	}
	_f(j, 0, sy - 1) {
		if(f[sx][j] % 3) return cout << "No\n", void();
		_f(i, 1, f[sx][j] / 3) op(id[sx][j], id[sx][j + 1], 3);
		f[sx][j + 1] += f[sx][j] / 3;
	}
	if(f[sx][sy] == 0) return cout << "No\n", void();
	cout << "Yes\n";
	cout << vec.size() << '\n';
	for(auto it : vec) {
		cout << it.size() << ' ';
		for(auto itt : it) cout << itt << ' ';
		cout << '\n';
	}
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
	cin >> tt;
	while(tt--)
    solve();
    return 0;
}