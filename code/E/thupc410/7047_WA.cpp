#include <bits/stdc++.h>
using namespace std;
vector<pair<int, int> > a;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin >> n;
	if (n == 2) {
		cout << 1 << endl;
		cout << "1 1" << endl;
		int f;
		cin >> f;
		cout << (f ? 1 : 2) << endl;
		return 0;
	}
	int m = ((n + 1) >> 1);
	cout << m << endl;
	cout << "1 2" << endl;
	a.push_back({1, 2});
	for (int i = 1; i < m - 1; i++) {
		cout << (i << 1) << ' ' << ((i + 1) << 1) << endl;
		a.push_back({(i << 1), ((i + 1) << 1)});
	}
	cout << ((m - 1) << 1) << ' ' << (n - 1) << endl;
	a.push_back({((m - 1) << 1), (n - 1)});
	string s;
	cin >> s;
	int l = 1, r = n - 1, f = 0;
	for (int i = 0; i < m; i++) {
		if (s[i] == '1') {
			l = max(l, a[i].first);
			r = min(r, a[i].second);
			f = 1;
		} else {
			if (f) {
				break;
			} else {
				l = max(l, a[i].second + 1);
			}
		}
	}
	if (l == 1 && r == n - 1) {
		cout << n << endl;
	} else {
		cout << l << endl;
	}
	return 0;
}