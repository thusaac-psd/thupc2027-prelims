#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5 + 5;
int n; set<int> c[65][65];
void solve() {
	cin >> n; ll k = 0, s = 0;
	for (int i = 0; i < 65; i++)
		for (int j = 0; j < 65; j++) c[i][j].clear();
	for (int i = 1; i <= n; i++) {
		ll a; int x = 0, y = 0; cin >> a, s += a;
		while (!(a & 1)) x++, a >>= 1;
		while (!(a % 3)) y++, a /= 3; c[x][y].insert(i);
		if (i == 1) k = a; else if (k != a) k = -1;
	}
	if (k == -1) return void(cout << "No\n");
	s /= k; int X = 0, Y = 0;
	while (!(s & 1)) X++, s >>= 1;
	while (!(s % 3)) Y++, s /= 3;
	if (s > 1) return void(cout << "No\n");
	vector<tuple<int, int, int> > ans;
	for (int y = 0; y < Y; y++) {
		for (int x = 0; x < X; x++) {
			int t = c[x][y].size(); if (!t) continue;
			if (t == 1) return void(cout << "No\n");
			int k3 = t / 3; if ((k3 ^ t) & 1) k3--;
			for (int i = 1; i <= k3; i++) {
				auto ii = c[x][y].begin(), ij = next(ii), ik = next(ij);
				ans.emplace_back(*ii, *ij, *ik), c[x][y + 1].insert(*ii);
				for (int j = 1; j <= 3; j++) c[x][y].erase(c[x][y].begin());
			}
			assert(!((int)c[x][y].size() & 1));
			while (!c[x][y].empty()) {
				auto ii = c[x][y].begin(), ij = next(ii);
				ans.emplace_back(*ii, *ij, 0), c[x + 1][y].insert(*ii);
				for (int j = 1; j <= 2; j++) c[x][y].erase(c[x][y].begin());
			}
		}
		int t = c[X][y].size(); if (!t) continue;
		if (t % 3) return void(cout << "No\n");
		while (!c[X][y].empty()) {
			auto ii = c[X][y].begin(), ij = next(ii), ik = next(ij);
			ans.emplace_back(*ii, *ij, *ik), c[X][y + 1].insert(*ii);
			for (int j = 1; j <= 3; j++) c[X][y].erase(c[X][y].begin());
		}
	}
	for (int x = 0; x < X; x++) {
		int t = c[x][Y].size(); if (!t) continue;
		if (t & 1) return void(cout << "No\n");
		while (!c[x][Y].empty()) {
			auto ii = c[x][Y].begin(), ij = next(ii);
			ans.emplace_back(*ii, *ij, 0), c[x + 1][Y].insert(*ii);
			for (int j = 1; j <= 2; j++) c[x][Y].erase(c[x][Y].begin());
		}
	}
	if (c[X][Y].size() != 1) cout << "No\n";
	else {
		cout << "Yes\n";
		cout << ans.size() << '\n';
		for (const auto &[i, j, k] : ans) {
			if (k) cout << 3 << ' ' << i << ' ' << j << ' ' << k << '\n';
			else cout << 2 << ' ' << i << ' ' << j << '\n';
		}
	}
}
int main() {
	ios::sync_with_stdio(0), cin.tie(0);
	int T; cin >> T; while (T--) solve();
}