#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 10;
int n, m, p;
char s[N];
signed main() {
	cin >> n;
	m = (n + 1) / 2;
	cout << m << "\n";
	for (int i = 1; i <= m; ++i) cout << i << " " << min(n, m + i - 1) << "\n";
	cout.flush();
	cin >> s + 1;
	int c0 = 0, c1 = 0;
	for (int i = 1; i <= m; ++i) {
		if (s[i] == '1') c1++;
		else if (!c1) c0++;
	}
	p = c0 ? m + c0 : c1;
	cout << p;
	cout.flush();
	return 0;
}