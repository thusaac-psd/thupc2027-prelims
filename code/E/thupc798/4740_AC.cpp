#include <bits/stdc++.h>
using namespace std;

int main() {
	int n, m;
	cin >> n;
	m = (n + 1) / 2;
	cout << m << '\n';
	for (int i = 1; i <= m; i++) {
		cout << i << ' ' << i + m - 1 << '\n';
		cout.flush();
	}
	string s;
	cin >> s;
	if (s[0] == '1') {
		for (int i = 0; i < m; i++) {
			if (s[i] == '0') {
				cout << i << '\n';
				cout.flush();
				return 0;
			}
		}
		cout << m << '\n';
		cout.flush();
		return 0;
	}
	for (int i = 0; i < m; i++) {
		if (s[i] == '1') {
			cout << i + m << '\n';
			cout.flush();
			return 0;
		}
	}
	cout << m + m << '\n';
	cout.flush();
	return 0;
}