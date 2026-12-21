#include <bits/stdc++.h>
using namespace std;
#define int long long


void solve() {
	int n;
	cin >> n;
	int len = (n + 1) / 2;
	vector<array<int, 2>> seg;
	for (int i = 1; i + len - 1 <= n; i++) {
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
	vector<int> d(n + 2);
	for (int i = 0; i < m; i++) {
		if (s[i] == '1') {
			d[seg[i][0]]++;
			d[seg[i][1] + 1]--;
		}
	}
	for (int i = 1; i <= n; i++) {
		d[i] += d[i - 1];
	}
	int p = max_element(d.begin(), d.end()) - d.begin();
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