#include <bits/stdc++.h>
using namespace std;
#define int long long


void solve() {
	int n;
	cin >> n;
	int len = n / 2;
	vector<array<int, 2>> seg;
	for (int i = 1; i + len - 1 < n; i++) {
		seg.push_back({i, i + len - 1});
	}
	int m = seg.size();
	cout << m << "\n";
	for (auto [l, r] : seg) {
		cout << l << " " << r << "\n";
	}
	cout.flush();
	string s;
	cin >> s;
	if (count(s.begin(), s.end(), '1') == 0) {
		cout << n << "\n";
		return ;
	}
	vector<int> d(n + 2), blo(n + 2);
	for (int i = 0; i < m; i++) {
		if (s[i] == '1') {
			d[seg[i][0]]++;
			d[seg[i][1] + 1]--;
		} else {
			blo[seg[i][0]]++;
			blo[seg[i][1] + 1]--;
		}
	}
	for (int i = 1; i <= n; i++) {
		d[i] += d[i - 1];
		blo[i] += blo[i - 1];
	}
	int mx = 0;
	for (int i = 1; i <= n; i++) {
		if (blo[i] == 0) {
			mx = max(mx, d[i]);
		}
	}
	int p = -1;
	for (int i = 1; i <= n; i++) {
		if (blo[i] == 0 && d[i] == mx) {
			p = i;
			break;
		}
	}
	cout << p << endl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T = 1;
	while (T--) {
		solve();
	}
}