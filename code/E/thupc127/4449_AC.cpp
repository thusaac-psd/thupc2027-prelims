#include <bits/stdc++.h>
#define int long long
using namespace std;
int n, m, p;
string s;
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	m = (n + 1) / 2;
	cout << m << "\n";
	for (int i = 1; i <= m; i++) cout << i + 1 << " " << min(n, m + i) << "\n";
	cout.flush();
	cin >> s;
	if (s[0] == '0' && s.find('1') != string::npos) {
		int q = 0;
		while (q < m && s[q] == '0') q++;
		p = m + 1 + q;
	} else {
		int q = 0;
		while (q < m && s[q] == '1') q++;
		p = q + 1;
	}
	cout << p;
	cout.flush();
	return 0;
}